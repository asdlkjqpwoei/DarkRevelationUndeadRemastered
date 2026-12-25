#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue GameLoopLogic::BackgroundImage(Engine& Runtime, GameValue IncomingGameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return 0;
}

void GameLoopLogic::BindRuntimeLoop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameLoopExitRequested) = 0;
	Runtime.Field(Self, FieldId::GameLoopSuspended) = 0;
	Runtime.Field(Self, FieldId::GameLoopTickMilliseconds) = Timing::InitialStepMs;
	Runtime.Field(Self, FieldId::GameLoopBootstrap) = 0;
	Runtime.Field(Self, FieldId::GameLoopWorker) = 0;
	Runtime.Field(Self, FieldId::GameLoopScene) = 0;
	Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton) = Self;
}

GameValue GameLoopLogic::CanvasOffsetX(Engine& Runtime, GameValue IncomingGameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return 0;
}

GameValue GameLoopLogic::CanvasOffsetY(Engine& Runtime, GameValue IncomingGameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return 0;
}

void GameLoopLogic::ChangeScene(Engine& Runtime, GameValue Loop, GameValue Next)
{
	GameValue* Live[] = {&Loop, &Next};
	Frame Scope(Runtime, Loop, __FUNCTION__, Live);

	try
	{
		GameValue Previous = Runtime.Field(Loop, FieldId::GameLoopScene);

		if (Previous)
		{
			Behavior::SceneOnLeave(Runtime, Previous);
			WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene));
			AssetLoaderLogic::ReleaseImages(Runtime);
		}

		if (Next)
		{
			Behavior::WidgetSetBounds(Runtime,
				Next,
				0,
				0,
				LayoutRules::GameLoopChangeSceneSetBoundsWidth,
				LayoutRules::GameLoopChangeSceneSetBoundsHeight);
			Behavior::SceneOnEnter(Runtime, Next);
		}

		Runtime.Field(Loop, FieldId::GameLoopScene) = Next;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		GameLoopLogic::Suspend(Runtime, Loop);
		GameValue App = AppBootstrapLogic::GetApplication(Runtime, Runtime.Field(Loop, FieldId::GameLoopBootstrap));
		GameValue Display = Runtime.DisplayDevice(App);
		GameValue ErrorScreen = Runtime.New(Kind::ErrorScreen);
		ErrorScreenLogic::InitializeErrorScreenState(
			Runtime, ErrorScreen, Runtime.ExceptionMessage(Error.ExceptionObject));
		Runtime.SetCanvas(Display, ErrorScreen);
		Runtime.LogException(Error.ExceptionObject);
	}
}

void GameLoopLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	SceneLogic::Draw(Runtime, Runtime.Field(Self, FieldId::GameLoopScene), Context);

	if (Runtime.Static(Kind::CanvasDefaults, Shared::CanvasDefaultsApplicationStarted) == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::AllocatedMemoryPrefix));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(Builder, Runtime.TotalHeapBytes(Runtime.New(Kind::Runtime)))),
		LayoutRules::GameLoopDrawDrawStringX,
		LayoutRules::GameLoopDrawDrawStringY,
		0);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder2 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::MaximumMemoryPrefix));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(Builder2, Runtime.AvailableHeapBytes(Runtime.New(Kind::Runtime)))),
		LayoutRules::GameLoopDrawDrawStringX,
		LayoutRules::GameLoopDrawDrawStringYStep2,
		0);
	const GameValue TextBuilder3 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder3 = Runtime.AppendText(TextBuilder3, Runtime.Intern(GameText::UsedMemoryPrefix));
	const GameValue RuntimeTotalMemory = Runtime.TotalHeapBytes(Runtime.New(Kind::Runtime));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(
			Builder3, LongMath::Subtract(RuntimeTotalMemory, Runtime.AvailableHeapBytes(Runtime.New(Kind::Runtime))))),
		LayoutRules::GameLoopDrawDrawStringX,
		LayoutRules::GameLoopDrawDrawStringYStep3,
		0);
}

GameValue GameLoopLogic::GetBootstrap(Engine& Runtime, GameValue GameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(GameLoop, FieldId::GameLoopBootstrap);
}

void GameLoopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	const GameValue GameLoop = Runtime.New(Kind::GameLoop);
	GameLoopLogic::BindRuntimeLoop(Runtime, GameLoop);
	Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton) = GameLoop;
}

GameValue GameLoopLogic::Instance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
}

void GameLoopLogic::OnHide(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::Suspend(Runtime, Self);
}

void GameLoopLogic::OnShow(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::Resume(Runtime, Self);
}

void GameLoopLogic::PressKey(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameLoopHeld) = LongMath::Or(Runtime.Field(Self, FieldId::GameLoopHeld), KeyCode);
	Runtime.Field(Self, FieldId::GameLoopPressed) =
		LongMath::Or(Runtime.Field(Self, FieldId::GameLoopPressed), KeyCode);
}

void GameLoopLogic::ReleaseKey(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Held = Runtime.Field(Self, FieldId::GameLoopHeld);
	Runtime.Field(Self, FieldId::GameLoopHeld) = LongMath::And(Held, IntMath::Xor(KeyCode, -1));
}

void GameLoopLogic::RequestExit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameLoopExitRequested) = 1;
}

void GameLoopLogic::Resume(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopSuspended) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::GameLoopSuspended) = 0;

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	Behavior::SceneOnResume(Runtime, Runtime.Field(Self, FieldId::GameLoopScene));
}

void GameLoopLogic::Run(Engine& Runtime, GameValue Loop)
{
	GameValue App = Runtime.Field(Loop, FieldId::GameLoopBootstrap);
	GameValue* Live[] = {&Loop, &App};
	Frame Scope(Runtime, Loop, __FUNCTION__, Live);

	while (!Runtime.Field(Loop, FieldId::GameLoopExitRequested))
	{
		if (Runtime.Field(Loop, FieldId::GameLoopSuspended))
		{
			Runtime.WaitForTick(Runtime.GameTime(), Timing::PausedPollMs);
			continue;
		}

		GameValue Started = Runtime.GameTime();

		try
		{
			if (Runtime.Field(Loop, FieldId::GameLoopScene))
			{
				GameValue Buttons = Runtime.Static(Kind::KeyMap, Shared::KeyMapDispatchOrder);

				// An input handler may open another scene. Resolve the recipient again for each event.
				for (GameValue Index = 0; Index < Runtime.Length(Buttons); ++Index)
				{
					GameValue Mask = Runtime.At(Buttons, Index);

					if (Runtime.Field(Loop, FieldId::GameLoopPressed) & Mask)
					{
						Behavior::SceneHandleInput(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene), 1, Mask);
					}

					if (Runtime.Field(Loop, FieldId::GameLoopHeld) & Mask)
					{
						Behavior::SceneHandleInput(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene), 2, Mask);
					}
				}

				Runtime.Field(Loop, FieldId::GameLoopPointerX) = -1;
				Runtime.Field(Loop, FieldId::GameLoopPointerY) = -1;
			}

			Runtime.Field(Loop, FieldId::GameLoopPressed) = 0;
			GameValue Scene = Runtime.Field(Loop, FieldId::GameLoopScene);

			if (Scene)
			{
				SceneLogic::Tick(Runtime, Scene);
			}

			GameValue Canvas = Runtime.Field(Loop, FieldId::GameLoopCanvas);

			if (Canvas)
			{

				Runtime.PresentCanvas(Canvas);
			}
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
			{
				throw;
			}

			Runtime.LogException(Error.ExceptionObject);
		}

		Runtime.WaitForTick(Started, Runtime.Field(Loop, FieldId::GameLoopTickMilliseconds));
	}

	GameLoopLogic::ChangeScene(Runtime, Loop, 0);
	Runtime.Field(Loop, FieldId::GameLoopWorker) = 0;
	Runtime.ExitGame(AppBootstrapLogic::GetApplication(Runtime, App));
}

GameValue GameLoopLogic::ScreenHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 320;
}

GameValue GameLoopLogic::ScreenWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 240;
}

void GameLoopLogic::SetPointer(Engine& Runtime, GameValue Self, GameValue Pointer, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameLoopPointerX) = Pointer;
	Runtime.Field(Self, FieldId::GameLoopPointerY) = PointerY;
}

void GameLoopLogic::SetTickInterval(Engine& Runtime, GameValue Self, GameValue Milliseconds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameLoopTickMilliseconds) = Milliseconds;
}

void GameLoopLogic::Start(Engine& Runtime, GameValue Loop, GameValue Bootstrap)
{
	GameValue* Live[] = {&Loop, &Bootstrap};
	Frame Scope(Runtime, Loop, __FUNCTION__, Live);
	Runtime.Field(Loop, FieldId::GameLoopBootstrap) = Bootstrap;
	GameValue FirstScene = AppBootstrapLogic::CreateFirstScene(Runtime, Bootstrap);
	GameLoopLogic::ChangeScene(Runtime, Loop, FirstScene);

	GameValue App = AppBootstrapLogic::GetApplication(Runtime, Bootstrap);
	GameValue Display = Runtime.DisplayDevice(App);
	GameValue Canvas = Runtime.New(Kind::GameCanvas);
	GameCanvasLogic::AllocateCanvas(Runtime, Canvas, Loop, 0, 240, 320);
	Runtime.Field(Loop, FieldId::GameLoopCanvas) = Canvas;
	Runtime.SetCanvas(Display, Canvas);

	GameValue Worker = Runtime.New(Kind::Thread);
	Runtime.BindGameLoop(Worker, Loop);
	Runtime.Field(Loop, FieldId::GameLoopWorker) = Worker;
	Runtime.StartGameLoop(Worker);
}

void GameLoopLogic::Suspend(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopSuspended) != 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::GameLoopHeld) = 0;
	Runtime.Field(Self, FieldId::GameLoopPressed) = 0;
	Runtime.Field(Self, FieldId::GameLoopSuspended) = 1;

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	Behavior::SceneOnSuspend(Runtime, Runtime.Field(Self, FieldId::GameLoopScene));
}

GameValue GameRandomLogic::Absolute(Engine& Runtime, GameValue Operand)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (Operand < 0)
	{
		return IntMath::Subtract(0, Operand);
	}

	return Operand;
}

GameValue GameRandomLogic::BuildTransitionTable(Engine& Runtime, GameValue ElapsedTime, GameValue IncomingElapsedTime)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue Numbers = Runtime.Array(Kind::ArrayOfInt, 64);

	for (GameValue Index = 0; Index < 64; Index = IntMath::Add(Index, 1))
	{
		const GameValue AdjustedIndex = LongMath::Add(0, GameRandomLogic::ScaleLong(Runtime, Index, 64, 0));
		const GameValue AdjustedIndex2 =
			LongMath::Add(0, GameRandomLogic::ScaleLong(Runtime, Index, 64, Palette::FadeRed));
		const GameValue AdjustedIndex3 =
			LongMath::Add(0, GameRandomLogic::ScaleLong(Runtime, Index, 64, Palette::FadeGreen));
		const GameValue AdjustedIndex4 =
			LongMath::Add(0, GameRandomLogic::ScaleLong(Runtime, Index, 64, Palette::FadeBlue));
		const GameValue ScaledAdjustedIndex = LongMath::ShiftLeft(LongMath::And(AdjustedIndex, 255), 24);
		const GameValue Flags =
			LongMath::Or(ScaledAdjustedIndex, LongMath::ShiftLeft(LongMath::And(AdjustedIndex2, 255), 16));
		const GameValue Flags2 = LongMath::Or(Flags, LongMath::ShiftLeft(LongMath::And(AdjustedIndex3, 255), 8));
		Runtime.At(Numbers, Index) = int32_t(LongMath::Or(Flags2, LongMath::And(AdjustedIndex4, 255)));
	}

	return Numbers;
}

GameValue GameRandomLogic::Clamp(Engine& Runtime, GameValue Candidate, GameValue LowerBound, GameValue UpperBound)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (LowerBound > UpperBound)
	{
		const GameValue UpperBound2 = UpperBound;
		UpperBound = LowerBound;
		LowerBound = UpperBound2;
	}

	if (Candidate > UpperBound)
	{
		return UpperBound;
	}

	if (Candidate < LowerBound)
	{
		return LowerBound;
	}

	return Candidate;
}

GameValue GameRandomLogic::ClampToZero(Engine& Runtime, GameValue LowerBound, GameValue Amount)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (LongMath::Compare(0, Amount) >= 0)
	{
		return 0;
	}

	return Amount;
}

GameValue GameRandomLogic::Cosine(Engine& Runtime, GameValue Degrees)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	return GameRandomLogic::Sine(Runtime, IntMath::Add(Degrees, 90));
}

GameValue GameRandomLogic::DirectionDegrees(
	Engine& Runtime, GameValue FromX, GameValue FromY, GameValue ToX, GameValue ToY)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue AdjustedValue = IntMath::Subtract(ToX, FromX);
	const GameValue AdjustedValue2 = IntMath::Subtract(ToY, FromY);

	if ((AdjustedValue >= 0) && (AdjustedValue2 > 0))
	{
		if (AdjustedValue < AdjustedValue2)
		{
			return IntMath::Subtract(90, GameRandomLogic::LookupAngle(Runtime, AdjustedValue, AdjustedValue2));
		}

		if (AdjustedValue > AdjustedValue2)
		{
			return GameRandomLogic::LookupAngle(Runtime, AdjustedValue2, AdjustedValue);
		}

		if (AdjustedValue != AdjustedValue2)
		{
			return 90;
		}

		return 45;
	}

	if ((AdjustedValue < 0) && (AdjustedValue2 >= 0))
	{
		if (GameRandomLogic::Absolute(Runtime, AdjustedValue) < AdjustedValue2)
		{
			return IntMath::Add(90, GameRandomLogic::LookupAngle(Runtime, AdjustedValue, AdjustedValue2));
		}

		if (GameRandomLogic::Absolute(Runtime, AdjustedValue) > AdjustedValue2)
		{
			return IntMath::Subtract(180, GameRandomLogic::LookupAngle(Runtime, AdjustedValue2, AdjustedValue));
		}

		if (GameRandomLogic::Absolute(Runtime, AdjustedValue) == AdjustedValue2)
		{
			return 135;
		}

		return 180;
	}

	if ((AdjustedValue <= 0) && (AdjustedValue2 < 0))
	{
		const GameValue Absolute = GameRandomLogic::Absolute(Runtime, AdjustedValue);

		if (Absolute < GameRandomLogic::Absolute(Runtime, AdjustedValue2))
		{
			return IntMath::Subtract(270, GameRandomLogic::LookupAngle(Runtime, AdjustedValue, AdjustedValue2));
		}

		const GameValue Absolute2 = GameRandomLogic::Absolute(Runtime, AdjustedValue);

		if (Absolute2 > GameRandomLogic::Absolute(Runtime, AdjustedValue2))
		{
			return IntMath::Add(180, GameRandomLogic::LookupAngle(Runtime, AdjustedValue2, AdjustedValue));
		}

		const GameValue Absolute3 = GameRandomLogic::Absolute(Runtime, AdjustedValue);

		if (Absolute3 == GameRandomLogic::Absolute(Runtime, AdjustedValue2))
		{
			return 225;
		}

		return 270;
	}

	if (AdjustedValue <= 0)
	{
		return 0;
	}

	if (AdjustedValue2 >= 0)
	{
		return 0;
	}

	if (AdjustedValue < GameRandomLogic::Absolute(Runtime, AdjustedValue2))
	{
		return IntMath::Add(270, GameRandomLogic::LookupAngle(Runtime, AdjustedValue, AdjustedValue2));
	}

	if (AdjustedValue > GameRandomLogic::Absolute(Runtime, AdjustedValue2))
	{
		return IntMath::Subtract(360, GameRandomLogic::LookupAngle(Runtime, AdjustedValue2, AdjustedValue));
	}

	return 315;
}

void GameRandomLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue Random = Runtime.New(Kind::Random);
	Runtime.SeedRandom(Random);
	Runtime.Static(Kind::GameRandom, Shared::GameRandomGenerator) = Random;
	const GameValue SineTable = Runtime.Array(Kind::ArrayOfInt, 91);
	Runtime.WriteRow(SineTable, 0, GameTables::GameRandomSineTable);
	Runtime.Static(Kind::GameRandom, Shared::GameRandomSineTable) = SineTable;
	Runtime.Static(Kind::GameRandom, Shared::GameRandomAngleTable) =
		Runtime.CopyRow(Kind::ArrayOfShort, GameTables::GameRandomAngleTable);
}

void GameRandomLogic::InitializeGameRandomState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue GameRandomLogic::LookupAngle(Engine& Runtime, GameValue Rise, GameValue Run)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue FixedPointRise = IntMath::ShiftLeft(GameRandomLogic::Absolute(Runtime, Rise), 10);
	const GameValue SlopeRatio = Runtime.Divide(FixedPointRise, GameRandomLogic::Absolute(Runtime, Run));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Static(Kind::GameRandom, Shared::GameRandomAngleTable));
		Index = IntMath::Add(Index, 1))
	{
		if (SlopeRatio <= Runtime.At(Runtime.Static(Kind::GameRandom, Shared::GameRandomAngleTable), Index))
		{
			return Index;
		}
	}

	return 0;
}

GameValue GameRandomLogic::Maximum(Engine& Runtime, GameValue Left, GameValue Right)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (Left < Right)
	{
		return Right;
	}

	return Left;
}

GameValue GameRandomLogic::Minimum(Engine& Runtime, GameValue Left, GameValue Right)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (Left < Right)
	{
		return Left;
	}

	return Right;
}

GameValue GameRandomLogic::MinimumLong(Engine& Runtime, GameValue Left, GameValue Right)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (LongMath::Compare(Left, Right) < 0)
	{
		return Left;
	}

	return Right;
}

GameValue GameRandomLogic::NextBelow(Engine& Runtime, GameValue Limit)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (Limit == 0)
	{
		return 0;
	}

	return GameRandomLogic::Absolute(Runtime,
		Runtime.Remainder(Runtime.NextRandomInt(Runtime.Static(Kind::GameRandom, Shared::GameRandomGenerator)), Limit));
}

GameValue GameRandomLogic::NextInRange(Engine& Runtime, GameValue Minimum, GameValue Maximum)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	return IntMath::Add(
		Minimum, GameRandomLogic::NextBelow(Runtime, IntMath::Add(IntMath::Subtract(Maximum, Minimum), 1)));
}

GameValue GameRandomLogic::Scale(Engine& Runtime, GameValue Numerator, GameValue Maximum, GameValue Range)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (Numerator == Maximum)
	{
		return Range;
	}

	if (IntMath::Or(IntMath::Or(Numerator, Maximum), Range) == 0)
	{
		return 0;
	}

	return Runtime.Divide(IntMath::Multiply(Numerator, Range), Maximum);
}

GameValue GameRandomLogic::ScaleLong(Engine& Runtime, GameValue Numerator, GameValue Denominator, GameValue Magnitude)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	if (LongMath::Compare(Numerator, Denominator) == 0)
	{
		return Magnitude;
	}

	if (LongMath::Compare(LongMath::Or(LongMath::Or(Numerator, Denominator), Magnitude), 0) == 0)
	{
		return 0;
	}

	return Runtime.Divide(LongMath::Multiply(Numerator, Magnitude), Denominator, true);
}

GameValue GameRandomLogic::Sine(Engine& Runtime, GameValue Degrees)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue WrappedDegrees = Runtime.Remainder(Degrees, 360);
	GameValue Index = WrappedDegrees;

	if (WrappedDegrees < 0)
	{
		Index = IntMath::Add(WrappedDegrees, 360);
	}

	if (Index <= 90)
	{
		return Runtime.At(Runtime.Static(Kind::GameRandom, Shared::GameRandomSineTable), Index);
	}

	if (Index <= 180)
	{
		const GameValue SineTable2 = Runtime.Static(Kind::GameRandom, Shared::GameRandomSineTable);
		return Runtime.At(SineTable2, IntMath::Subtract(180, Index));
	}

	if (Index <= 270)
	{
		const GameValue SineTable2 = Runtime.Static(Kind::GameRandom, Shared::GameRandomSineTable);
		return IntMath::Subtract(0, Runtime.At(SineTable2, IntMath::Subtract(Index, 180)));
	}

	const GameValue SineTable = Runtime.Static(Kind::GameRandom, Shared::GameRandomSineTable);
	return IntMath::Subtract(0, Runtime.At(SineTable, IntMath::Subtract(360, Index)));
}

GameValue GameRandomLogic::WrapParagraph(
	Engine& Runtime, GameValue Text, GameValue Font, GameValue Separator, GameValue MaximumWidth)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	const GameValue Lines = Runtime.New(Kind::Vector);
	const GameValue CharacterCount = Runtime.TextLength(Text);
	GameValue LineWidth = 0;
	GameValue CurrentLine = Runtime.New(Kind::StringBuffer);

	for (GameValue Index = 0; Index < CharacterCount; Index = IntMath::Add(Index, 1))
	{
		const GameValue Character = Runtime.CharacterAt(Text, Index);
		const GameValue CharacterWidth = Runtime.CharacterWidth(Font, Character);

		if (IntMath::Add(LineWidth, CharacterWidth) >= MaximumWidth || Character == Separator)
		{
			LineWidth = 0;
			Runtime.AppendElement(Lines, Runtime.FinishText(CurrentLine));
			CurrentLine = Runtime.New(Kind::StringBuffer);
		}

		if (Character != Separator)
		{
			Runtime.AppendCharacter(CurrentLine, Character);
			LineWidth = IntMath::Add(LineWidth, CharacterWidth);
		}
	}

	Runtime.AppendElement(Lines, Runtime.FinishText(CurrentLine));
	const GameValue Wrapped = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Lines));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Wrapped); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Element = Runtime.At(Lines, RowIndex);
		Runtime.Check(Element, Kind::String);
		Runtime.At(Wrapped, RowIndex) = Element;
	}

	return Wrapped;
}

GameValue GameRandomLogic::WrapText(Engine& Runtime, GameValue Text, GameValue Font, GameValue Width)
{
	Frame Scope(Runtime, Kind::GameRandom, __FUNCTION__);

	return GameRandomLogic::WrapParagraph(Runtime, Text, Font, 124, Width);
}

void KeyMapLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::KeyMap, __FUNCTION__);

	const GameValue DispatchOrder = Runtime.Array(Kind::ArrayOfInt, 22);
	Runtime.WriteRow(DispatchOrder, 0, GameTables::KeyMapDispatchOrder);
	Runtime.Static(Kind::KeyMap, Shared::KeyMapDispatchOrder) = DispatchOrder;
}

void KeyMapLogic::InitializeKeyMapState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void UndeadAppLogic::DestroyApp(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SaveGameLogic::SaveSystem(Runtime);
	SaveGameLogic::SaveHeroes(Runtime);
}

void UndeadAppLogic::InitializeUndeadAppState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::UndeadAppPaused) = 0;
}

void UndeadAppLogic::PauseApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::UndeadAppPaused) != 0)
	{
		return;
	}

	GameLoopLogic::Suspend(Runtime, GameLoopLogic::Instance(Runtime));
}

void UndeadAppLogic::StartApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::UndeadAppPaused) != 0)
	{
		GameLoopLogic::Resume(Runtime, GameLoopLogic::Instance(Runtime));
		return;
	}

	try
	{
		Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImageExtension) =
			Runtime.Intern(GameResource::ImageExtension);
		Runtime.Static(Kind::CanvasDefaults, Shared::CanvasDefaultsApplicationStarted) = 0;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtError);
	}

	GameLoopLogic::SetTickInterval(Runtime, GameLoopLogic::Instance(Runtime), Timing::WorldStepMs);
	const GameValue Instance = GameLoopLogic::Instance(Runtime);
	const GameValue AppBootstrap = Runtime.New(Kind::AppBootstrap);
	AppBootstrapLogic::InitializeAppBootstrapState(Runtime, AppBootstrap, Self);
	GameLoopLogic::Start(Runtime, Instance, AppBootstrap);
	Runtime.Field(Self, FieldId::UndeadAppPaused) = 1;
}
