#include "Behavior.h"
#include "Symbols.h"
#include "Desktop.h"
#include <limits>

static constexpr GameValue ObjectTag = 0x5D32000000000000LL;
static constexpr GameValue ReferenceMask = 0x00000000FFFFFFFFLL;

Frame::Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Resolve(Receiver);
	Owner.Top = this;
}

Frame::Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Init(ClassType);
	Owner.Top = this;
}

Frame::~Frame()
{
	Owner.Top = Previous;
}

void Frame::FollowWidget(GameValue Widget, GameValue Context, GameValue X, GameValue Y, GameValue Content)
{
	Anchor = {Widget,
		Content,
		0,
		X + Owner.Field(Context, FieldId::DrawingContextOffsetX),
		Y + Owner.Field(Context, FieldId::DrawingContextOffsetY),
		true};
}

Engine::Engine(Desktop& InHost)
	: Host(InHost), Ready(Game.Types.size()), Globals(Game.Statics),
	  Surface(std::make_shared<Bitmap>(240, 320, std::vector<uint32_t>(240 * 320)))
{
	Host.Video.Reset();
	HRSRC ResourceId = FindResourceW(nullptr, MAKEINTRESOURCEW(101), RT_RCDATA);
	HGLOBAL Data = LoadResource(nullptr, ResourceId);

	if (!Data)
	{
		throw std::runtime_error(Diagnostic::MissingMedia);
	}

	MediaData = {static_cast<const uint8_t*>(LockResource(Data)), SizeofResource(nullptr, ResourceId)};

	for (const ResourceInfo& Item : Game.Media)
	{
		if (Item.Start > MediaData.size() || Item.Length > MediaData.size() - Item.Start ||
			Item.ArtworkStart > MediaData.size() || Item.ArtworkLength > MediaData.size() - Item.ArtworkStart)
		{
			throw std::runtime_error(Diagnostic::InvalidMediaBounds);
		}
	}

	Time = Host.Testing()
		? 1700000000000LL
		: std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
			  .count();
	Seed = Time;
	Device = New(Kind::Display);
	DefaultFont = New(Kind::Font);
	Resolve(DefaultFont).Scalar = Rendering::DefaultFontHeight;
	Output = New(Kind::Graphics);
	Resolve(Output).Picture = Surface;

	Globals[Shared::SystemPrintStreamOut] = New(Kind::PrintStream);
}

void Engine::Boot()
{
	Midlet = New(Game.Entry);
	UndeadAppLogic::InitializeUndeadAppState(*this, Midlet);
	UndeadAppLogic::StartApp(*this, Midlet);

	if (!Canvas || !Runner)
	{
		throw std::runtime_error(Diagnostic::CanvasOrLoopDidNotInitialize);
	}

	try
	{
		GameLoopLogic::Run(*this, Runner);
	}

	catch (const Finished&)
	{
		// The original client marks a slot as occupied on shutdown, even at the sound prompt.
		GameValue Scene = Field(Runner, FieldId::GameLoopScene);

		if (Is(Scene, Kind::BattleScene) || Is(Scene, Kind::TownScene))
		{
			UndeadAppLogic::DestroyApp(*this, Midlet, 1);
		}
	}
}

void Engine::Exercise()
{
	const GameValue RewardHero = New(Kind::HeroStats);
	HeroStatsLogic::AddSkillPoints(*this, RewardHero, 3);
	HeroStatsLogic::AddSkillPoints(*this, RewardHero, 0);
	HeroStatsLogic::AddSkillPoints(*this, RewardHero, QuestRewards::Chapter18SkillPoint);
	constexpr GameValue ExpectedPoints = 3 + QuestRewards::Chapter18SkillPoint;

	if (Field(RewardHero, FieldId::HeroStatsSkillPoints) != ExpectedPoints ||
		Field(RewardHero, FieldId::HeroStatsTotalSkillPoints) != ExpectedPoints)
	{
		throw std::runtime_error(Diagnostic::InvalidSkillAward);
	}

	const GameValue Modifier = New(Kind::ItemAttribute);
	constexpr GameValue RolledAmount = 137;
	Field(Modifier, FieldId::ItemAttributeAmount) = RolledAmount;

	for (const AttributeRange& Range : AffixRules::AccuracyBonus.Rolled)
	{
		for (int Edge : {Range.First, Range.Last})
		{
			Field(Modifier, FieldId::ItemAttributeKind) = Edge;

			if (ItemAttributeLogic::AccuracyBonus(*this, Modifier) != RolledAmount)
			{
				throw std::runtime_error(Diagnostic::RolledAffixMismatch);
			}
		}
	}

	for (const AttributeBonus& Bonus : AffixRules::DefenseBonus.Fixed)
	{
		Field(Modifier, FieldId::ItemAttributeKind) = Bonus.KindId;

		if (ItemAttributeLogic::DefenseBonus(*this, Modifier) != Bonus.Amount)
		{
			throw std::runtime_error(Diagnostic::FixedAffixMismatch);
		}
	}

	const GameValue Stream = New(Kind::ByteArrayOutputStream);
	OpenByteOutput(Stream);
	const GameValue Writer = New(Kind::DataOutputStream);
	AttachStream(Writer, Stream);
	WriteByte(Writer, -7);
	WriteShort(Writer, -1234);
	WriteInt(Writer, 0x12345678);
	WriteBoolean(Writer, 1);
	const GameValue Payload = WrittenBytes(Stream);
	const GameValue Source = New(Kind::ByteArrayInputStream);
	OpenByteInput(Source, Payload);
	const GameValue Reader = New(Kind::DataInputStream);
	AttachStream(Reader, Source);

	if (ReadByte(Reader) != -7 || ReadShort(Reader) != -1234 || ReadInt(Reader) != 0x12345678 || !ReadBoolean(Reader))
	{
		throw std::runtime_error(Diagnostic::StreamMismatch);
	}

	GameValue ArrayId = Array(Kind::ArrayOfByte, 4);
	At(ArrayId, 0) = -1;
	At(ArrayId, 3) = 77;
	// Exercise the longest permitted key, including the temporary suffix used for atomic writes.
	const GameValue StoreName = String(Wide(48, L'存'));
	GameValue File = OpenRecordStore(StoreName, 1);
	GameValue Index = AppendRecord(File, ArrayId, 0, 4);
	Stores.clear();
	File = OpenRecordStore(StoreName, 0);
	GameValue Row = ReadRecord(File, Index);

	if (At(Row, 0) != -1 || At(Row, 3) != 77 || Length(Row) != 4 || Div(INT32_MIN, -1, false, false) != INT32_MIN)
	{
		throw std::runtime_error(Diagnostic::RecordRoundtripOrArithmeticFailed);
	}

	if (Host.Testing())
	{
		std::filesystem::remove(Host.Folder() / Resolve(File).String);
		Host.Log(L"PASS longest record name, atomic write and reload");
	}

	bool Caught = false;
	try
	{
		At(Row, -1);
	}

	catch (const Fault& Error)
	{
		Caught = Is(Error.ExceptionObject, Kind::Exception);
	}

	if (!Caught)
	{
		throw std::runtime_error(Diagnostic::BoundsCheckFailed);
	}

	Resolve(Output).Brush = {0, 0, 240, 320, 0, DefaultFont};
	SetBrushColor(Output, 0x4090cd);
	FillRectangle(Output, 4, 3, 2, 2);

	if ((Surface->Pixels[724] & 0xffffff) != 0x4090cd || Surface->Pixels[726] != 0)
	{
		throw std::runtime_error(Diagnostic::RasterBoundsFailed);
	}

	if (Resource(L"/../outside") || Resource(L"/META-INF/MANIFEST.MF") || Resource(L"/cpid.txt"))
	{
		throw std::runtime_error(Diagnostic::UnexpectedResource);
	}

	int Scores = 0;

	for (const ResourceInfo& Item : Game.Media)
	{
		std::span<const uint8_t> Data = MediaData.subspan(Item.Start, Item.Length);

		if (Data.size() >= 4 && Data[0] == 'M' && Data[1] == 'T' && Data[2] == 'h' && Data[3] == 'd')
		{
			MidiPlayer::Exercise(Data);
			++Scores;
		}
	}

	if (Scores != 10)
	{
		throw std::runtime_error(Diagnostic::UnexpectedMidiCoverage);
	}

	Host.Log(L"PASS MIDI tracks " + std::to_wstring(Scores));
	Collect();
}

void Engine::Validate(bool Strict)
{
	GameValue Scene = Field(Runner, FieldId::GameLoopScene);
	bool Ok = FrameNumber >= 800 && Is(Scene, Kind::BattleScene);
	Host.Log(Diagnostic::WideSceneNumberPrefix + std::to_wstring(ObjectKind(Scene)));

	if (Strict)
	{
		SaveGameLogic::SaveSystem(*this);
		SaveGameLogic::SaveHeroes(*this);
		Stores.clear();
		GameValue System = SaveGameLogic::LoadSystem(*this);
		GameValue Hero = SaveGameLogic::LoadHeroes(*this);
		Host.Log(L"Reload system " + std::to_wstring(System) + L" hero " + std::to_wstring(Hero));
		Ok = Ok && System && Hero;
	}

	if (Strict)
	{
		Host.Log(L"Checks " + std::to_wstring(Ok) + L" unexpected faults " + std::to_wstring(Failures));
	}

	if (Strict && (!Ok || Failures))
	{
		throw std::runtime_error(Diagnostic::GameplayOrOfflineContentCheckFailed);
	}
}

// Presentation may already have advanced the game clock. Never spin on a virtual timestamp.
void Engine::WaitForTick(GameValue Started, GameValue Interval)
{
	GameValue Remaining = Interval - (Time - Started);

	if (Remaining > 0)
	{
		int Delay = int(std::min<GameValue>(Remaining, 1000));
		Host.Wait(Delay);
		Time += Delay;
	}

	// Input arriving during any of this tick's refreshes belongs to the next simulation step.
	if (PendingInput)
	{
		PendingInput = false;

		if (!Host.Testing() || Host.IntroTest)
		{
			Host.Input(*this);
		}

		UpdateStory();
	}
}

void Engine::MarkTransition()
{
	Host.Transition = true;
}

void Engine::RecordPose(GameValue Actor, const PoseTiming& Pose)
{
	Host.Video.RecordPose(Actor, Pose);
}

void Engine::SetSpriteMotion(GameValue Sprite, SpriteMotion Mode)
{
	Resolve(Sprite).Motion = Mode;
}

GameValue Engine::String(const Wide& Content)
{
	GameValue Ref = New(Kind::String);
	Resolve(Ref).String = Content;
	return Ref;
}

Wide Engine::ToString(GameValue Ref)
{
	if (!Ref)
	{
		return GameText::NullObject;
	}

	const Object& Item = Resolve(Ref);
	return Item.String;
}

GameValue Engine::Array(int Type, GameValue Size)
{
	if (Size < 0 || Size > 8388608)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	GameValue Ref = New(Type);
	Resolve(Ref).Data.resize(size_t(Size));
	Allocated += size_t(Size) * sizeof(GameValue);
	return Ref;
}

GameValue Engine::ArrayOf(int Type, std::initializer_list<GameValue> Values)
{
	const GameValue Ref = Array(Type, GameValue(Values.size()));
	Fill(Ref, 0, Values);
	return Ref;
}

GameValue& Engine::At(GameValue Ref, GameValue Offset)
{
	Object& Item = Resolve(Ref);

	if (uint64_t(Offset) >= Item.Data.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException,
			std::to_wstring(Offset) + GameText::FractionDivider + std::to_wstring(Item.Data.size()));
	}

	return Item.Data[size_t(Offset)];
}

GameValue Engine::CopyRow(int RowType, std::span<const int> Cells)
{
	const GameValue Row = Array(RowType, GameValue(Cells.size()));
	WriteRow(Row, 0, Cells);
	return Row;
}

GameValue& Engine::Field(GameValue Ref, int Index)
{
	return Resolve(Ref).Data.at(Index);
}

void Engine::Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values)
{
	for (GameValue Element : Values)
	{
		At(Array, Start++) = Element;
	}
}

void Engine::FillRows(GameValue Destination, GameValue First, int RowType, std::span<const std::span<const int>> Rows)
{
	for (std::span<const int> Row : Rows)
	{
		At(Destination, First++) = CopyRow(RowType, Row);
	}
}

GameValue Engine::Intern(std::wstring_view Content)
{
	std::map<Wide, GameValue, std::less<>>::const_iterator Found = Literals.find(Content);

	if (Found != Literals.end())
	{
		return Found->second;
	}

	Wide Key(Content);
	GameValue Ref = String(Key);
	Literals.emplace(std::move(Key), Ref);
	return Ref;
}

GameValue Engine::Length(GameValue Ref)
{
	return GameValue(Resolve(Ref).Data.size());
}

GameValue Engine::Matrix(Kind::Index RowType, std::array<GameValue, 2> Shape)
{
	const GameValue Rows = Array(Kind::ArrayOfObject, Shape[0]);

	for (GameValue& Row : Resolve(Rows).Data)
	{
		Row = Array(RowType, Shape[1]);
	}

	return Rows;
}

GameValue Engine::New(int Type)
{
	Init(Type);
	size_t Index;

	if (Free.empty())
	{
		Index = Heap.size();
		Heap.push_back(nullptr);
	}
	else
	{
		Index = Free.back();
		Host.Video.Forget(ObjectTag | GameValue(Index));
		Free.pop_back();
	}

	Heap[Index] = std::make_unique<Object>();
	Heap[Index]->Type = Type;
	Heap[Index]->Data.resize(Game.Types[Type].Slots);
	Allocated += sizeof(Object) + Heap[Index]->Data.size() * sizeof(GameValue);
	return ObjectTag | GameValue(Index);
}

int Engine::ObjectKind(GameValue Receiver)
{
	return Resolve(Receiver).Type;
}

GameValue& Engine::Static(int Type, int Index)
{
	Init(Type);
	return Globals.at(Index);
}

void Engine::WriteRow(GameValue Destination, GameValue First, std::span<const int> Cells)
{
	for (int Cell : Cells)
	{
		At(Destination, First++) = Cell;
	}
}

GameValue Engine::Divide(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, false);
}

GameValue Engine::Remainder(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, true);
}

void Engine::Check(GameValue Ref, int Type)
{
	if (Ref && !Is(Ref, Type))
	{
		Fail(Kind::ClassCastException);
	}
}

GameValue Engine::Div(GameValue Left, GameValue Right, bool Long, bool Modulo)
{
	if (!Right)
	{
		Fail(Kind::ArithmeticException);
	}

	if (Right == -1 && Left == (Long ? INT64_MIN : INT32_MIN))
	{
		return Modulo ? 0 : Left;
	}

	return Modulo ? Left % Right : Left / Right;
}

bool Engine::Is(GameValue Ref, int Type)
{
	return Ref && Matches(Resolve(Ref).Type, Type);
}

void Engine::Raise(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	throw Fault{Ref};
}

void Engine::Init(int Type)
{
	if (!Type || Ready[Type])
	{
		return;
	}

	Ready[Type] = 1;
	const ClassInfo& Info = Game.Types[Type];
	Init(Info.Parent);

	if (Info.Initialize)
	{
		Info.Initialize(*this);
	}
}

bool Engine::Matches(int Actual, int Target) const
{
	if (Target == Kind::Object || Actual == Target)
	{
		return true;
	}

	if (Game.Types[Actual].ArrayType && Game.Types[Target].ArrayType)
	{
		return true;
	}

	if (Target == Kind::Throwable || Target == Kind::Exception)
	{
		return Game.Types[Actual].ExceptionType;
	}

	if (Target == Kind::IOException && Actual == Kind::EOFException)
	{
		return true;
	}

	if (Target == Kind::VolumeControl && Actual == Kind::Player)
	{
		return true;
	}

	for (int I = Actual; I; I = Game.Types[I].Parent)
	{
		if (I == Target)
		{
			return true;
		}

		for (int Contract : Game.Types[I].Interfaces)
		{
			if (Matches(Contract, Target))
			{
				return true;
			}
		}
	}

	return false;
}

void Engine::Collect()
{
	for (GameValue Ref : {Midlet, Canvas, Runner, Device, Output, DefaultFont, Audio})
	{
		Mark(Ref);
	}

	for (GameValue Ref : Globals)
	{
		Mark(Ref);
	}

	for (const std::pair<const Wide, GameValue>& Literal : Literals)
	{
		Mark(Literal.second);
	}

	for (Frame* Current = Top; Current; Current = Current->Previous)
	{
		for (const GameValue* Root : Current->Roots)
		{
			Mark(*Root);
		}
	}

	while (!Pending.empty())
	{
		Object* Item = Pending.back();
		Pending.pop_back();
		Mark(Item->Link);
		Mark(Item->Brush.Font);

		for (GameValue Ref : Item->Keys)
		{
			Mark(Ref);
		}

		for (GameValue Ref : Item->Data)
		{
			Mark(Ref);
		}
	}

	for (size_t I = 0; I < Heap.size(); ++I)
	{
		if (Heap[I] && !Heap[I]->Marked)
		{
			Heap[I].reset();
			Free.push_back(I);
		}
		else if (Heap[I])
		{
			Heap[I]->Marked = false;
		}
	}

	Allocated = 0;
}

void Engine::Fail(Kind::Index Error, const Wide& Detail)
{
	GameValue Exception = New(Error);
	const Text ErrorName = Game.Types[Error].Name;
	Wide Message = Wide(ErrorName.begin(), ErrorName.end()) + GameText::Space + Detail;
	Resolve(Exception).String = Message;

	if (Error != Kind::IOException && Error != Kind::EOFException && Error != Kind::RecordStoreException &&
		Error != Kind::RecordStoreNotFoundException && Error != Kind::ClassNotFoundException)
	{
		++Failures;
	}

	if (++LastFault < 40 && (Host.Testing() || Failures))
	{
		for (Frame* Position = Top; Position; Position = Position->Previous)
		{
			Text Method = Position->Function;
			Message += GameText::Space + Wide(Method.begin(), Method.end());
		}

		Host.Log(Message);
	}

	if (LastFault > 1024)
	{
		throw std::runtime_error(Diagnostic::RepeatedGameExceptions);
	}

	throw Fault{Exception};
}

void Engine::Mark(GameValue Ref)
{
	if ((Ref & ~ReferenceMask) == ObjectTag)
	{
		size_t Index = size_t(Ref & ReferenceMask);

		if (Index < Heap.size() && Heap[Index] && !Heap[Index]->Marked)
		{
			Heap[Index]->Marked = true;
			Pending.push_back(Heap[Index].get());
		}
	}
}

Object& Engine::Resolve(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	size_t Index = size_t(Ref & ReferenceMask);

	if ((Ref & ~ReferenceMask) != ObjectTag || Index >= Heap.size() || !Heap[Index])
	{
		throw std::runtime_error(Diagnostic::InvalidObjectHandle);
	}

	return *Heap[Index];
}

GameValue Engine::ByteArray(const Bytes& Source)
{
	GameValue Ref = Array(Kind::ArrayOfByte, GameValue(Source.size()));
	std::vector<GameValue>& Target = Resolve(Ref).Data;

	for (size_t I = 0; I < Source.size(); ++I)
	{
		Target[I] = int8_t(Source[I]);
	}

	return Ref;
}

Bytes Engine::Copy(GameValue Ref, GameValue Start, GameValue Size)
{
	const std::vector<GameValue>& Values = Resolve(Ref).Data;

	if (Start < 0 || Size < 0 || Start > GameValue(Values.size()) || Size > GameValue(Values.size()) - Start)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	Bytes Result(static_cast<size_t>(Size));

	for (size_t I = 0; I < Result.size(); ++I)
	{
		Result[I] = uint8_t(Values[size_t(Start) + I]);
	}

	return Result;
}

bool Engine::Equal(GameValue Left, GameValue Right)
{
	if (Left == Right)
	{
		return true;
	}

	if (!Left || !Right || Resolve(Left).Type != Resolve(Right).Type)
	{
		return false;
	}

	return ObjectKind(Left) == Kind::String && Resolve(Left).String == Resolve(Right).String;
}

GameValue Engine::Resource(Wide Name)
{
	if (!Name.starts_with(GameText::FractionDivider))
	{
		Name.insert(0, 1, L'/');
	}

	for (const ResourceInfo& File : Game.Media)
	{
		if (File.Name == Name)
		{
			GameValue Ref = New(Kind::InputStream);
			std::span<const uint8_t> Slice = MediaData.subspan(File.Start, File.Length);
			Resolve(Ref).Buffer = std::make_shared<Bytes>(Slice.begin(), Slice.end());
			Resolve(Ref).String = Name;
			return Ref;
		}
	}

	if (Host.Testing())
	{
		Host.Log(Diagnostic::WideMissingResourcePrefix + Name);
	}

	return 0;
}

void Engine::Present()
{
	Object& Context = Resolve(Output);
	Context.Brush = {0, 0, 240, 320, 0, DefaultFont};

	{
		const GameValue BackBuffer = Field(Canvas, FieldId::GameCanvasBackBuffer);
		const Bitmap* Target = BackBuffer ? Resolve(BackBuffer).Picture.get() : nullptr;
		Host.Video.Begin(Target ? *Target : *Surface,
			Host.Mode,
			Host.RenderScale,
			Runner ? Field(Runner, FieldId::GameLoopScene) : 0);
	}

	try
	{
		GameCanvasLogic::Paint(*this, Canvas, Output);
	}

	catch (...)
	{
		Host.Video.Reset();
		throw;
	}

	Host.Video.End(*Surface);

	if (Allocated > 2 * 1024 * 1024 || FrameNumber % 90 == 0)
	{
		Collect();
	}

	if (FrameNumber % 60 == 0)
	{
		LastFault = 0;
	}

	Host.Present(*this, ++FrameNumber);
	PendingInput = true;
}
