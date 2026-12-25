#pragma once
#include "Gameplay.h"
#include "Symbols.h"
#include <tuple>
#include "GameText.h"
#include "GameTables.h"
#include "Tuning.h"
#include "Trainer.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <map>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using GameValue = int64_t;
using Bytes = std::vector<uint8_t>;
using Text = std::string_view;
using Wide = std::wstring;
using Path = std::filesystem::path;
class Engine;
class Desktop;
class Presentation;

using AttributeReader = GameValue (*)(Engine&, GameValue);
using ItemPresenter = void (*)(Engine&, GameValue, GameValue);
using ItemTransfer = bool (*)(Engine&, GameValue);
using PanelInitializer = void (*)(Engine&, GameValue, GameValue, GameValue, GameValue);
using ViewInitializer = void (*)(Engine&, GameValue);

// Preserve left-to-right evaluation when two arguments may modify shared game state.
template <typename Result, typename... Inputs>
Result OrderedCall(
	Result (*Action)(Engine&, Inputs...), Engine& Runtime, const std::array<GameValue, sizeof...(Inputs)>& Parameters)
{
	return std::apply(Action, std::tuple_cat(std::tie(Runtime), Parameters));
}

struct ClassInfo
{
	Text Name;
	int Parent;
	int Slots;
	void (*Initialize)(Engine&);
	std::vector<int> Interfaces;
	bool ArrayType = false;
	bool ExceptionType = false;
};

struct ResourceInfo
{
	std::wstring_view Name;
	size_t Start;
	size_t Length;
	size_t ArtworkStart = 0;
	size_t ArtworkLength = 0;
};

struct GameInfo
{
	std::span<const ClassInfo> Types;
	std::span<const ResourceInfo> Media;
	int Entry;
	int Statics;
	const wchar_t* Project;
	const wchar_t* Title;
};

extern const GameInfo Game;

struct Fault
{
	GameValue ExceptionObject;
};

struct Finished
{
};

struct Bitmap
{
	int Width = 0;
	int Height = 0;
	std::vector<uint32_t> Pixels;
	bool Immutable = false;
	std::shared_ptr<const Bitmap> Artwork;
};

struct BrushState
{
	int X = 0;
	int Y = 0;
	int Right = 0;
	int Bottom = 0;
	uint32_t Color = 0;
	GameValue Font = 0;
};

enum class SpriteMotion
{
	Articulated,
	Effect,
	Rigid,
	Scenery
};

struct Object
{
	int Type = 0;
	bool Marked = false;
	SpriteMotion Motion = SpriteMotion::Articulated;
	GameValue Scalar = 0;
	GameValue Link = 0;
	std::vector<GameValue> Data;
	std::vector<GameValue> Keys;
	Wide String;
	std::shared_ptr<Bytes> Buffer;
	size_t Position = 0;
	std::shared_ptr<Bitmap> Picture;
	BrushState Brush;
	int Loop = 1;
};

struct PoseTiming
{
	GameValue Clip = 0;
	int Frame = 0;
	int Elapsed = 0;
	int Hold = 0;
};

struct SpriteAnchor
{
	static constexpr int MaxTravel = Rendering::MaximumSpriteTravel;
	GameValue Actor = 0;
	GameValue Action = 0;
	GameValue Facing = 0;
	GameValue X = 0;
	GameValue Y = 0;
	bool Widget = false;
};

class Frame
{
	public:
		Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(const Frame&) = delete;
		Frame& operator=(const Frame&) = delete;
		~Frame();

		inline Engine& Runtime() const { return Owner; }

		inline void SetAnchor(const SpriteAnchor& Pose) { Anchor = Pose; }

		void FollowWidget(GameValue Widget, GameValue Context, GameValue X, GameValue Y, GameValue Content = 0);

	private:
		friend class Engine;
		Engine& Owner;
		Text Function;
		// Only frames that present a screen need to retain objects across collection.
		std::span<GameValue* const> Roots;
		Frame* Previous;
		SpriteAnchor Anchor;
};

struct RecordFile
{
	int Next = 1;
	std::map<int, Bytes> Rows;
};

struct Glyph
{
	int Width;
	int Height;
	std::vector<uint8_t> Mask;
};

class Engine
{
	public:
		explicit Engine(Desktop& InHost);

		void Boot();
		void Exercise();
		void ExerciseHunter();
		void ExerciseRendering();
		void ExerciseTrainer(GameValue Combat, GameValue Hero);
		bool FinishedIntro();
		bool InStory();
		void Key(int Code, bool Down);
		void Validate(bool Strict);
		void WaitForTick(GameValue Started, GameValue Interval);

		void ApplyHeroBase(GameValue Stats);
		int Effect(const SkillParameter& Parameter) const;
		GameValue EquipmentRollOrigin(GameValue Definition);
		void LoadTables();
		void ManageHero(TrainerPage& Page, const TrainerCommand& Command);
		GameValue RecoveryOverride(int Profession) const;

		void DrawShortcut(GameValue Context, GameValue Slot, GameValue X, GameValue Y);
		void DrawStartup(GameValue Prompt);
		Wide ExpandHints(const Wide& Line, bool Controller) const;

		void AdvanceHeroAnimation(GameValue Actor);
		void MarkTransition();
		GameValue MoveDistance(GameValue Distance, bool Horizontal);
		void RecordPose(GameValue Actor, const PoseTiming& Pose);
		void SetSpriteMotion(GameValue Sprite, SpriteMotion Mode);

		inline GameValue DisplayDevice(GameValue Application) const { return Device; }

		inline GameValue GameTime() const { return Time; }

		inline const TrainerOptions& Options() const { return Assistance; }

		inline const Bitmap& Screen() const { return *Surface; }

		inline bool Skipping() const { return SkipStory; }

		GameValue String(const Wide& Content);
		Wide ToString(GameValue Ref);

		GameValue Array(int Type, GameValue Size);
		GameValue ArrayOf(int Type, std::initializer_list<GameValue> Values);
		GameValue& At(GameValue Ref, GameValue Offset);
		GameValue CopyRow(int RowType, std::span<const int> Cells);
		GameValue& Field(GameValue Ref, int Index);
		void Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values);
		void FillRows(GameValue Destination, GameValue First, int RowType, std::span<const std::span<const int>> Rows);
		GameValue Intern(std::wstring_view Content);
		GameValue Length(GameValue Ref);
		GameValue Matrix(Kind::Index RowType, std::array<GameValue, 2> Shape);
		GameValue New(int Type);
		int ObjectKind(GameValue Receiver);
		GameValue& Static(int Type, int Index);
		void WriteRow(GameValue Destination, GameValue First, std::span<const int> Cells);

		GameValue Divide(GameValue Left, GameValue Right, bool Long = false);

		GameValue Remainder(GameValue Left, GameValue Right, bool Long = false);

		void Check(GameValue Ref, int Type);
		GameValue Div(GameValue Left, GameValue Right, bool Long, bool Modulo);
		bool Is(GameValue Ref, int Type);

		[[noreturn]] void Raise(GameValue Ref);

		GameValue AbsoluteInt(GameValue Number);
		GameValue AppendCharacter(GameValue Builder, GameValue Character);
		void AppendElement(GameValue List, GameValue Element);
		GameValue AppendNumber(GameValue Builder, GameValue Number);
		GameValue AppendRecord(GameValue StoreId, GameValue Data, GameValue Offset, GameValue ByteCount);
		GameValue AppendText(GameValue Builder, GameValue Line);
		void AttachStream(GameValue Wrapper, GameValue Stream);
		GameValue AvailableHeapBytes(GameValue RuntimeObject);
		void BindGameLoop(GameValue Thread, GameValue Loop);
		GameValue CharacterAt(GameValue Line, GameValue Index);
		GameValue Characters(GameValue Line);
		void ClearCollection(GameValue Collection);
		void ClosePlayer(GameValue Player);
		GameValue CreatePlayer(GameValue Stream, GameValue ContentType);
		GameValue EnumerateValues(GameValue Table);
		GameValue ExceptionMessage(GameValue Exception);
		void ExitGame(GameValue Application);
		GameValue FinishText(GameValue Builder);
		GameValue GameAction(GameValue InputCanvas, GameValue KeyCode);
		GameValue HasKey(GameValue Table, GameValue Key);
		GameValue HasNext(GameValue Cursor);
		GameValue HasSuffix(GameValue Line, GameValue Suffix);
		void InitializeList(GameValue List, GameValue Capacity);
		GameValue LastElement(GameValue List);
		void LogException(GameValue Exception);
		GameValue LookupEntry(GameValue Table, GameValue Key);
		GameValue NextElement(GameValue Cursor);
		GameValue NextRandomInt(GameValue Generator);
		GameValue NumberText(GameValue Number);
		GameValue ObjectDescription(GameValue Instance);
		void OpenByteInput(GameValue Stream, GameValue Source);
		void OpenByteOutput(GameValue Stream);
		GameValue OpenRecordStore(GameValue StoreName, GameValue CreateIfMissing);
		GameValue OpenResource(GameValue ResourceName);
		GameValue PlayerControl(GameValue Player, GameValue ControlName);
		void PrefetchPlayer(GameValue Player);
		void PreparePlayer(GameValue Player);
		void PresentCanvas(GameValue InputCanvas);
		GameValue PutEntry(GameValue Table, GameValue Key, GameValue Element);
		uint32_t ReadBigEndian(GameValue Stream, size_t Width);
		GameValue ReadBoolean(GameValue Reader);
		GameValue ReadByte(GameValue Reader);
		GameValue ReadInt(GameValue Reader);
		GameValue ReadModifiedUtf(GameValue Stream);
		GameValue ReadRecord(GameValue StoreId, GameValue RowId);
		GameValue ReadShort(GameValue Reader);
		GameValue ReadUnsignedByte(GameValue Reader);
		GameValue RecordCount(GameValue StoreId);
		void ReleasePlayer(GameValue Player);
		size_t RemainingBytes(GameValue Stream);
		GameValue RemoveElement(GameValue List, GameValue Element);
		void RemoveElementAt(GameValue List, GameValue Index);
		GameValue ReplaceRecord(
			GameValue StoreId, GameValue RowId, GameValue Data, GameValue Offset, GameValue ByteCount);
		void SeedRandom(GameValue Generator);
		void SetCanvas(GameValue DeviceHandle, GameValue NextCanvas);
		void SetElement(GameValue List, GameValue Element, GameValue Index);
		void SetErrorText(GameValue Panel, GameValue Title, GameValue Message, GameValue Limit, GameValue OptionsMask);
		void SetExceptionMessage(GameValue Exception, GameValue Detail);
		void SetLoopCount(GameValue Player, GameValue Count);
		GameValue SetVolumeLevel(GameValue Player, GameValue Volume);
		void StartGameLoop(GameValue Thread);
		void StartPlayer(GameValue PlayerId);
		void StopPlayer(GameValue Player);
		Bytes& StreamData(GameValue Stream);
		GameValue Substring(GameValue Line, GameValue First, GameValue End);
		void SuspendPlayer(GameValue PlayerId, GameValue NextState);
		GameValue TextEquals(GameValue Left, GameValue Right);
		GameValue TextLength(GameValue Line);
		GameValue TotalHeapBytes(GameValue RuntimeObject);
		GameValue VolumeLevel(GameValue Player);
		void WriteBigEndian(GameValue Stream, GameValue Number, int Width);
		void WriteBoolean(GameValue Writer, GameValue Number);
		void WriteByte(GameValue Writer, GameValue Number);
		void WriteInt(GameValue Writer, GameValue Number);
		void WriteShort(GameValue Writer, GameValue Number);
		GameValue WrittenBytes(GameValue Stream);

		GameValue BitmapContext(GameValue Image);
		GameValue BitmapHeight(GameValue Image);
		GameValue BitmapWidth(GameValue Image);
		GameValue BrushFont(GameValue Context);
		void ChangeClip(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			bool Reset);
		GameValue CharacterWidth(GameValue Font, GameValue Character);
		GameValue ClipHeight(GameValue Context);
		GameValue ClipWidth(GameValue Context);
		GameValue ClipX(GameValue Context);
		GameValue ClipY(GameValue Context);
		GameValue CreateBitmap(GameValue RequestedWidth, GameValue RequestedHeight);
		void DrawImage(GameValue ContextId, GameValue Image, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		void DrawLine(GameValue ContextId, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		void DrawRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		void DrawRegion(GameValue ContextId,
			GameValue Image,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment);
		void DrawTextLine(
			GameValue ContextId, GameValue Caption, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		void DrawTransformedImage(GameValue ContextId,
			GameValue Image,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment,
			GameValue Flags);
		void FillEllipse(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			GameValue StartAngle,
			GameValue SweepAngle);
		void FillRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue FontHeight(GameValue Font);
		void IntersectClip(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue OpenBitmapResource(GameValue ResourceName);
		GameValue SelectFont(GameValue Face, GameValue Style, GameValue Size);
		void SetBrushColor(GameValue Context, GameValue Color);
		void SetBrushFont(GameValue Context, GameValue Font);
		void SetClip(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		Presentation* TrackDraw(Bitmap& Target, const BrushState& State);

	protected:
		void ApplyTables(const BalanceTables& Tables);
		Wide ChangeTables(const TrainerCommand& Command, GameValue Hero);
		void ReadTables(TrainerPage& Page, GameValue Hero);

		void Init(int Type);
		bool Matches(int Actual, int Target) const;

		void Collect();
		[[noreturn]] void Fail(Kind::Index Error, const Wide& Detail = L"");
		void Mark(GameValue Ref);
		Object& Resolve(GameValue Ref);

		GameValue ByteArray(const Bytes& Source);
		Bytes Copy(GameValue Ref, GameValue Start, GameValue Size);
		bool Equal(GameValue Left, GameValue Right);

		GameValue Resource(Wide Name);

		std::shared_ptr<Bitmap> Decode(std::span<const uint8_t> Data);
		void DrawStartupChoice(int Center, int Action, std::wstring_view Label);
		void DrawStartupText(std::wstring_view Label, int Center, int Y, int Height, int Width, uint32_t Color);
		const Glyph& FontGlyph(int Height, wchar_t Letter, bool Smooth = false);
		std::shared_ptr<Bitmap> LoadPicture(Wide Name);
		void Present();
		void Store(const Wide& Name, const RecordFile& File);
		void UpdateStory();

	private:
		friend class Frame;
		Desktop& Host;
		Frame* Top = nullptr;

		std::vector<uint8_t> Ready;
		std::vector<GameValue> Globals;
		std::map<Wide, GameValue, std::less<>> Literals;
		std::vector<std::unique_ptr<Object>> Heap;
		std::vector<size_t> Free;
		std::vector<Object*> Pending;
		std::map<Wide, RecordFile> Stores;
		std::map<int, Glyph> Glyphs;
		std::map<Wide, std::weak_ptr<Bitmap>> Images;
		std::shared_ptr<Bitmap> StartupCover;
		std::shared_ptr<Bitmap> Surface;
		std::span<const uint8_t> MediaData;
		GameValue Midlet = 0;
		GameValue Canvas = 0;
		GameValue Runner = 0;
		GameValue Device = 0;
		GameValue Output = 0;
		GameValue DefaultFont = 0;
		GameValue Audio = 0;
		GameValue Time = 0;
		int StoryKey = 0;
		int StoryTicks = 0;
		bool AdvanceHeld = false;
		bool SkipStory = false;
		int FrameNumber = 0;
		bool PendingInput = false;
		int LastFault = 0;
		TrainerOptions Assistance;
		BalanceTables Standard, Adjusted;
		std::array<int, 540> OriginalRollBases{};
		bool TablesLoaded = false;
		bool TableError = false;
		int CastRemainder = 0;
		int AttackRemainder = 0;
		int MovementRemainder = 0;
		int HorizontalRemainder = 0;
		int VerticalRemainder = 0;
		int Failures = 0;
		size_t Allocated = 0;
		uint64_t Seed = 0;
};
