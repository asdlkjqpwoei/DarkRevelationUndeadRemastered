#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue BattleBackgroundLogic::BackdropType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Backdrops = Runtime.Static(Kind::GameData, Shared::GameDataBackdrops);
	const GameValue StageOffset = IntMath::Multiply(Runtime.Field(Self, FieldId::BattleBackgroundStageIndex), 7);
	const GameValue BackdropIndices = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices);
	return Runtime.Field(
		Runtime.At(Backdrops,
			IntMath::Add(
				StageOffset, Runtime.At(BackdropIndices, Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex)))),
		FieldId::BackdropDefinitionType);
}

GameValue BattleBackgroundLogic::BackdropX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BackdropIndices = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices);

	if (Runtime.At(BackdropIndices, Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex)) < 0)
	{
		return -100000;
	}

	const GameValue Backdrops = Runtime.Static(Kind::GameData, Shared::GameDataBackdrops);
	const GameValue StageOffset = IntMath::Multiply(Runtime.Field(Self, FieldId::BattleBackgroundStageIndex), 7);
	const GameValue BackdropIndices2 = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices);
	return Runtime.Field(
		Runtime.At(Backdrops,
			IntMath::Add(StageOffset,
				Runtime.At(BackdropIndices2, Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex)))),
		FieldId::BackdropDefinitionOffsetX);
}

GameValue BattleBackgroundLogic::BackdropY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BackdropIndices = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices);

	if (Runtime.At(BackdropIndices, Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex)) < 0)
	{
		return -100000;
	}

	const GameValue Backdrops = Runtime.Static(Kind::GameData, Shared::GameDataBackdrops);
	const GameValue StageOffset = IntMath::Multiply(Runtime.Field(Self, FieldId::BattleBackgroundStageIndex), 7);
	const GameValue BackdropIndices2 = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices);
	return Runtime.Field(
		Runtime.At(Backdrops,
			IntMath::Add(StageOffset,
				Runtime.At(BackdropIndices2, Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex)))),
		FieldId::BackdropDefinitionOffsetY);
}

void BattleBackgroundLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleBackground, __FUNCTION__);

	const GameValue ExitLayouts = Runtime.Array(Kind::ArrayOfObject, 30);
	Runtime.FillRows(ExitLayouts, 0, Kind::ArrayOfByte, GameTables::BattleBackgroundExitLayouts);
	Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundExitLayouts) = ExitLayouts;
	Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::BattleBackgroundBackdropIndices);
}

void BattleBackgroundLogic::InitializeBattleBackgroundState(
	Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue BackgroundIndex, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Backdrops = Runtime.Static(Kind::GameData, Shared::GameDataBackdrops);
	const GameValue StageOffset = IntMath::Multiply(BackgroundIndex, 7);
	LayerViewportLogic::InitializeLayerViewportState(Runtime,
		Self,
		AssetLoaderLogic::FindBackground(Runtime,
			Runtime.Field(
				Runtime.At(Backdrops,
					IntMath::Add(StageOffset,
						Runtime.At(
							Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundBackdropIndices), Index))),
				FieldId::BackdropDefinitionResourceName)),
		240,
		320);
	Runtime.Field(Self, FieldId::BattleBackgroundStageIndex) = BackgroundIndex;
	Runtime.Field(Self, FieldId::BattleBackgroundBackdropIndex) = Index;
}

GameValue BattlefieldLogic::AddChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AddChild = WidgetGroupLogic::AddChild(Runtime, Self, Widget);
	WidgetGroupLogic::RequestDepthSort(Runtime, Self);
	return AddChild;
}

void BattlefieldLogic::ChildAdded(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Is(Widget, Kind::EnemyActor) == 0)
	{
		return;
	}

	Runtime.AppendElement(Runtime.Field(Self, FieldId::BattlefieldEnemies), Widget);
}

void BattlefieldLogic::ChildRemoved(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Is(Widget, Kind::EnemyActor) == 0)
	{
		return;
	}

	Runtime.RemoveElement(Runtime.Field(Self, FieldId::BattlefieldEnemies), Widget);
}

GameValue BattlefieldLogic::CopyEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Elements = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Elements, Runtime.Length(Runtime.Field(Self, FieldId::BattlefieldEnemies)));

	for (GameValue EnemieIndex = 0; EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::BattlefieldEnemies));
		EnemieIndex = IntMath::Add(EnemieIndex, 1))
	{
		Runtime.AppendElement(Elements, Runtime.At(Runtime.Field(Self, FieldId::BattlefieldEnemies), EnemieIndex));
	}

	return Elements;
}

GameValue BattlefieldLogic::CountVisibleEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;

	for (GameValue EnemieIndex = 0; EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::BattlefieldEnemies));
		EnemieIndex = IntMath::Add(EnemieIndex, 1))
	{
		const GameValue Enemy = Runtime.At(Runtime.Field(Self, FieldId::BattlefieldEnemies), EnemieIndex);
		Runtime.Check(Enemy, Kind::EnemyActor);

		if (Behavior::WidgetIsVisible(Runtime, Enemy) != 0)
		{
			Index = IntMath::Add(Index, 1);
		}
	}

	return Index;
}

GameValue BattlefieldLogic::FindSummon(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue ChildCountIndex = 0; ChildCountIndex < WidgetGroupLogic::ChildCount(Runtime, Self);
		ChildCountIndex = IntMath::Add(ChildCountIndex, 1))
	{
		if (Runtime.Is(WidgetGroupLogic::ChildAt(Runtime, Self, ChildCountIndex), Kind::SummonSprite) != 0)
		{
			const GameValue ChildAt = WidgetGroupLogic::ChildAt(Runtime, Self, ChildCountIndex);
			Runtime.Check(ChildAt, Kind::SummonSprite);
			return ChildAt;
		}
	}

	return 0;
}

void BattlefieldLogic::InitializeBattlefieldState(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeGroupBounds(Runtime, Self, 0, Top, Width, Height);
	const GameValue Enemies = Runtime.New(Kind::Vector);
	Runtime.Field(Self, FieldId::BattlefieldEnemies) = Enemies;
}

void CoinSpriteLogic::InitializeCoinSpriteState(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatPoint)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	Runtime.Field(Self, FieldId::CoinSpriteCombat) = Combat;
	Runtime.Field(Self, FieldId::CoinSpriteCombatPoint) = CombatPoint;
	const GameValue X = Runtime.Field(CombatPointLogic::GetPosition(Runtime, CombatPoint), FieldId::PointX);
	WidgetLogic::MoveTo(
		Runtime, Self, X, Runtime.Field(CombatPointLogic::GetPosition(Runtime, CombatPoint), FieldId::PointY));

	if (CombatPointLogic::GetPointType(Runtime, CombatPoint) >= 500)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	if (CombatPointLogic::GetPointType(Runtime, CombatPoint) < 100)
	{
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
}

void CoinSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) <= 2)
	{
		Runtime.Field(Self, FieldId::CoinSpriteAnimationComplete) = 1;
		Behavior::AnimatedSpriteStartAction(
			Runtime, Self, IntMath::Add(AnimatedSpriteLogic::GetAction(Runtime, Self), 3));
		return;
	}

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void CoinSpriteLogic::Tick(Engine& Runtime, GameValue Coin)
{
	Frame Scope(Runtime, Coin, __FUNCTION__);

	if (Behavior::WidgetIsVisible(Runtime, Coin))
	{
		WidgetLogic::SetVisible(Runtime, Coin, 0);
		OrderedCall(Behavior::CombatCollectCoinDrop,
			Runtime,
			{Runtime.Field(Coin, FieldId::CoinSpriteCombat), Runtime.Field(Coin, FieldId::CoinSpriteCombatPoint)});
	}
}

bool CombatPointLogic::ContainsPoint(Engine& Runtime, GameValue Self, GameValue Point)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::CombatPointOrigin), FieldId::PointX);

	if (X != Runtime.Field(Point, FieldId::PointX))
	{
		return false;
	}

	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::CombatPointOrigin), FieldId::PointY);
	return Y == Runtime.Field(Point, FieldId::PointY);
}

GameValue CombatPointLogic::GetPointType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatPointPointType);
}

GameValue CombatPointLogic::GetPosition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatPointPosition);
}

void CombatPointLogic::InitializeCombatPointState(
	Engine& Runtime, GameValue Self, GameValue PointType, GameValue Origin, GameValue Destination)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatPointPointType) = PointType;
	const GameValue Origin2 = Runtime.New(Kind::Point);
	PointLogic::CopyPoint(Runtime, Origin2, Origin);
	Runtime.Field(Self, FieldId::CombatPointOrigin) = Origin2;
	const GameValue Position = Runtime.New(Kind::Point);
	PointLogic::CopyPoint(Runtime, Position, Destination);
	Runtime.Field(Self, FieldId::CombatPointPosition) = Position;
}

void DungeonTilesLogic::BuildRoomTiles(
	Engine& Runtime, GameValue Self, GameValue CombatController, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TileViewportLogic::InitializeTileViewportState(Runtime,
		Self,
		AssetLoaderLogic::FindTileMap(Runtime,
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::DungeonTiles, Shared::DungeonTilesRoomNames), StageIndex), RoomIndex)));
	const GameValue Columns = TileMapLogic::GetColumns(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	Runtime.Field(Self, FieldId::DungeonTilesVisitedRooms) = Runtime.Matrix(
		Kind::ArrayOfBool, {Columns, TileMapLogic::GetRows(Runtime, TileViewportLogic::GetTileMap(Runtime, Self))});
	const GameValue Elements = Runtime.New(Kind::Vector);
	const GameValue Columns2 = TileMapLogic::GetColumns(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue Rows = TileMapLogic::GetRows(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));

	for (GameValue Index = 0; Index < Columns2; Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index4 = 0; Index4 < Rows; Index4 = IntMath::Add(Index4, 1))
		{
			const GameValue Tile = MapTileLogic::GetTile(Runtime,
				TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self)),
				Index,
				Index4);
			GameValue RoomTileIndex = Tile;

			if (Tile >= 15)
			{
				RoomTileIndex = int16_t(IntMath::Subtract(Tile, 15));
				MapTileLogic::SetTile(Runtime,
					TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self)),
					Index,
					Index4,
					RoomTileIndex);
			}

			if ((RoomTileIndex > 0) && (RoomTileIndex <= 4))
			{
				const GameValue Point = Runtime.New(Kind::Point);
				PointLogic::SetCoordinates(Runtime, Point, Index, Index4);
				Runtime.AppendElement(Elements, Point);
			}

			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::DungeonTilesVisitedRooms), Index), Index4) = int8_t(0);
		}
	}

	const GameValue RandomTileIndex = GameRandomLogic::NextBelow(Runtime, Runtime.Length(Elements));
	const GameValue Element = Runtime.At(Elements, RandomTileIndex);
	Runtime.Check(Element, Kind::Point);
	Runtime.Field(Self, FieldId::DungeonTilesCurrentCell) = Element;
	Runtime.RemoveElementAt(Elements, RandomTileIndex);
	const GameValue RandomIndex = GameRandomLogic::NextBelow(Runtime, Runtime.Length(Elements));
	const GameValue Element2 = Runtime.At(Elements, RandomIndex);
	Runtime.Check(Element2, Kind::Point);
	Runtime.Field(Self, FieldId::DungeonTilesFirstRoom) = Element2;
	Runtime.RemoveElementAt(Elements, RandomIndex);
	Runtime.Field(Self, FieldId::DungeonTilesPoints) = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Elements));

	for (GameValue PointIndex = 0; PointIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonTilesPoints));
		PointIndex = IntMath::Add(PointIndex, 1))
	{
		const GameValue Points = Runtime.Field(Self, FieldId::DungeonTilesPoints);
		const GameValue Element3 = Runtime.At(Elements, PointIndex);
		Runtime.Check(Element3, Kind::Point);
		Runtime.At(Points, PointIndex) = Element3;
	}

	Runtime.ClearCollection(Elements);
	Runtime.Field(Self, FieldId::DungeonTilesAnimationClip) =
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetMiniiconXma));
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, Runtime.Field(Self, FieldId::DungeonTilesAnimationClip));
	Runtime.Field(Self, FieldId::DungeonTilesAnimatedSprite) = AnimatedSprite;
	TileMapLogic::LoadTiles(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
}

GameValue DungeonTilesLogic::CountRooms(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;
	const GameValue Columns = TileMapLogic::GetColumns(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue Rows = TileMapLogic::GetRows(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));

	for (GameValue Index2 = 0; Index2 < Columns; Index2 = IntMath::Add(Index2, 1))
	{
		for (GameValue Index3 = 0; Index3 < Rows; Index3 = IntMath::Add(Index3, 1))
		{
			if (MapTileLogic::GetTile(Runtime,
					TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self)),
					Index2,
					Index3) > 0)
			{
				Index = IntMath::Add(Index, 1);
			}
		}
	}

	return Index;
}

GameValue DungeonTilesLogic::CountVisitedRooms(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;
	const GameValue Columns = TileMapLogic::GetColumns(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue Rows = TileMapLogic::GetRows(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));

	for (GameValue Index2 = 0; Index2 < Columns; Index2 = IntMath::Add(Index2, 1))
	{
		for (GameValue Index3 = 0; Index3 < Rows; Index3 = IntMath::Add(Index3, 1))
		{
			if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::DungeonTilesVisitedRooms), Index2), Index3) != 0)
			{
				Index = IntMath::Add(Index, 1);
			}
		}
	}

	return Index;
}

GameValue DungeonTilesLogic::CurrentTile(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LayerAt = TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX);
	return MapTileLogic::GetTile(
		Runtime, LayerAt, X, Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY));
}

void DungeonTilesLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue Columns = TileMapLogic::GetColumns(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue Rows = TileMapLogic::GetRows(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue LayerAt = TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	MapTileLogic::DrawContent(
		Runtime, LayerAt, Context, WidgetScreenX2, Behavior::WidgetScreenY(Runtime, Self), 0, 0, Columns, Rows);
	const GameValue TileWidth = TileMapLogic::GetTileWidth(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue TileHeight = TileMapLogic::GetTileHeight(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue AnimationClip = Runtime.Field(Self, FieldId::DungeonTilesAnimationClip);
	const GameValue AdjustedScreenX = IntMath::Add(
		IntMath::Add(ScreenX,
			IntMath::Multiply(
				Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesFirstRoom), FieldId::PointX), TileWidth)),
		LayoutRules::DungeonTilesDrawContentScreenXOffset);
	AnimationClipLogic::DrawFrame(Runtime,
		AnimationClip,
		Context,
		1,
		0,
		AdjustedScreenX,
		IntMath::Add(
			IntMath::Add(ScreenY,
				IntMath::Multiply(
					Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesFirstRoom), FieldId::PointY), TileHeight)),
			LayoutRules::DungeonTilesDrawContentScreenYOffset),
		0);

	for (GameValue PointIndex = 0; PointIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonTilesPoints));
		PointIndex = IntMath::Add(PointIndex, 1))
	{
		const GameValue Point = Runtime.At(Runtime.Field(Self, FieldId::DungeonTilesPoints), PointIndex);
		const GameValue AnimationClip2 = Runtime.Field(Self, FieldId::DungeonTilesAnimationClip);
		const GameValue AdjustedScreenX2 =
			IntMath::Add(IntMath::Add(ScreenX, IntMath::Multiply(Runtime.Field(Point, FieldId::PointX), TileWidth)),
				LayoutRules::DungeonTilesDrawContentScreenXOffset);
		AnimationClipLogic::DrawFrame(Runtime,
			AnimationClip2,
			Context,
			2,
			0,
			AdjustedScreenX2,
			IntMath::Add(IntMath::Add(ScreenY, IntMath::Multiply(Runtime.Field(Point, FieldId::PointY), TileHeight)),
				LayoutRules::DungeonTilesDrawContentScreenYOffset),
			0);
	}

	Behavior::AnimatedSpriteTick(Runtime, Runtime.Field(Self, FieldId::DungeonTilesAnimatedSprite));
	const GameValue AnimatedSprite = Runtime.Field(Self, FieldId::DungeonTilesAnimatedSprite);
	const GameValue AdjustedScreenX3 = IntMath::Add(
		IntMath::Add(ScreenX,
			IntMath::Multiply(
				Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX), TileWidth)),
		LayoutRules::DungeonTilesDrawContentScreenXOffset);
	WidgetLogic::MoveTo(Runtime,
		AnimatedSprite,
		AdjustedScreenX3,
		IntMath::Add(
			IntMath::Add(ScreenY,
				IntMath::Multiply(
					Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY), TileHeight)),
			LayoutRules::DungeonTilesDrawContentScreenYOffset));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::DungeonTilesAnimatedSprite), Context);
}

GameValue DungeonTilesLogic::GetCurrentCell(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::DungeonTilesCurrentCell);
}

bool DungeonTilesLogic::HasExit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue PointIndex = 0; PointIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonTilesPoints));
		PointIndex = IntMath::Add(PointIndex, 1))
	{
		const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX);

		if (X ==
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::DungeonTilesPoints), PointIndex), FieldId::PointX))
		{
			const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY);

			if (Y ==
				Runtime.Field(
					Runtime.At(Runtime.Field(Self, FieldId::DungeonTilesPoints), PointIndex), FieldId::PointY))
			{
				return true;
			}
		}
	}

	return false;
}

void DungeonTilesLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DungeonTiles, __FUNCTION__);

	const GameValue RoomNames = Runtime.Array(Kind::ArrayOfObject, 4);
	const GameValue RoomNamesRow0 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(RoomNamesRow0,
		0,
		{Runtime.Intern(GameResource::Asset3X31Xmm),
			Runtime.Intern(GameResource::Asset3X32Xmm),
			Runtime.Intern(GameResource::Asset3X33Xmm),
			Runtime.Intern(GameResource::Asset3X34Xmm)});
	Runtime.At(RoomNames, 0) = RoomNamesRow0;
	const GameValue RoomNamesRow1 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(RoomNamesRow1,
		0,
		{Runtime.Intern(GameResource::Asset5X31Xmm),
			Runtime.Intern(GameResource::Asset5X32Xmm),
			Runtime.Intern(GameResource::Asset5X33Xmm),
			Runtime.Intern(GameResource::Asset5X34Xmm)});
	Runtime.At(RoomNames, 1) = RoomNamesRow1;
	const GameValue RoomNamesRow2 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(RoomNamesRow2,
		0,
		{Runtime.Intern(GameResource::Asset6X41Xmm),
			Runtime.Intern(GameResource::Asset6X42Xmm),
			Runtime.Intern(GameResource::Asset6X43Xmm),
			Runtime.Intern(GameResource::Asset6X44Xmm)});
	Runtime.At(RoomNames, 2) = RoomNamesRow2;
	const GameValue RoomNamesRow3 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(RoomNamesRow3,
		0,
		{Runtime.Intern(GameResource::Asset6X61Xmm),
			Runtime.Intern(GameResource::Asset6X62Xmm),
			Runtime.Intern(GameResource::Asset6X63Xmm),
			Runtime.Intern(GameResource::Asset6X64Xmm)});
	Runtime.At(RoomNames, 3) = RoomNamesRow3;
	Runtime.Static(Kind::DungeonTiles, Shared::DungeonTilesRoomNames) = RoomNames;
}

void DungeonTilesLogic::InitializeDungeonTilesState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DungeonTilesLogic::BuildRoomTiles(Runtime,
		Self,
		Combat,
		Index,
		GameRandomLogic::NextBelow(Runtime,
			Runtime.Length(Runtime.At(Runtime.Static(Kind::DungeonTiles, Shared::DungeonTilesRoomNames), Index))));
}

bool DungeonTilesLogic::IsFirstRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX);

	if (X != Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesFirstRoom), FieldId::PointX))
	{
		return false;
	}

	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY);
	return Y == Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesFirstRoom), FieldId::PointY);
}

bool DungeonTilesLogic::IsRoomVisited(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue VisitedRooms = Runtime.Field(Self, FieldId::DungeonTilesVisitedRooms);
	const GameValue CurrentCellEntry =
		Runtime.At(VisitedRooms, Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX));
	return Runtime.At(
		CurrentCellEntry, Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY));
}

void DungeonTilesLogic::LoadRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue VisitedRooms = Runtime.Field(Self, FieldId::DungeonTilesVisitedRooms);
	const GameValue CurrentCellEntry =
		Runtime.At(VisitedRooms, Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX));
	Runtime.At(CurrentCellEntry,
		Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY)) = int8_t(1);
	const GameValue LayerAt = TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX);
	const GameValue Tile = MapTileLogic::GetTile(
		Runtime, LayerAt, X, Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY));

	if (Tile >= 15)
	{
		return;
	}

	const GameValue LayerAt2 = TileMapLogic::GetLayerAt(Runtime, TileViewportLogic::GetTileMap(Runtime, Self));
	const GameValue X2 = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointX);
	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::DungeonTilesCurrentCell), FieldId::PointY);
	MapTileLogic::SetTile(Runtime, LayerAt2, X2, Y, IntMath::Add(Tile, 15));
}

void DungeonTilesLogic::MoveRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ExitDirection))
	{
		case 0:
		{
			const GameValue CurrentCell = Runtime.Field(Self, FieldId::DungeonTilesCurrentCell);
			Runtime.Field(CurrentCell, FieldId::PointY) =
				IntMath::Subtract(Runtime.Field(CurrentCell, FieldId::PointY), 1);
			return;
		}
		case 1:
		{
			const GameValue CurrentCell = Runtime.Field(Self, FieldId::DungeonTilesCurrentCell);
			Runtime.Field(CurrentCell, FieldId::PointY) = IntMath::Add(Runtime.Field(CurrentCell, FieldId::PointY), 1);
			return;
		}
		case 2:
		{
			const GameValue CurrentCell = Runtime.Field(Self, FieldId::DungeonTilesCurrentCell);
			Runtime.Field(CurrentCell, FieldId::PointX) =
				IntMath::Subtract(Runtime.Field(CurrentCell, FieldId::PointX), 1);
			return;
		}
		case 3:
		{
			const GameValue CurrentCell = Runtime.Field(Self, FieldId::DungeonTilesCurrentCell);
			Runtime.Field(CurrentCell, FieldId::PointX) = IntMath::Add(Runtime.Field(CurrentCell, FieldId::PointX), 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void DungeonTilesLogic::SetMap(Engine& Runtime, GameValue Self, GameValue TileMap)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TileViewportLogic::SetTileMap(Runtime, Self, TileMap);
	const GameValue PixelWidth = TileMapLogic::GetPixelWidth(Runtime, TileMap);
	WidgetLogic::ResizeTo(Runtime, Self, PixelWidth, TileMapLogic::GetPixelHeight(Runtime, TileMap));
}

void ExitGateLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::Draw(Runtime, Self, Context);

	if (Runtime.Field(Self, FieldId::ExitGateReady) != 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(
			Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat)));
		const GameValue ScreenY = Behavior::WidgetScreenY(
			Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat)));
		const GameValue BattleSprite = Runtime.Field(Self, FieldId::ExitGateBattleSprite);
		WidgetLogic::MoveTo(
			Runtime, BattleSprite, ScreenX, IntMath::Subtract(ScreenY, LayoutRules::ExitGateDrawScreenYInset));
	}

	if (Runtime.Field(Self, FieldId::ExitGateOpening) == 0)
	{
		return;
	}

	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX =
		IntMath::Add(WidgetScreenX2, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1));
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
	GameValue Total = IntMath::Add(WidgetScreenY2, IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1));

	if (Runtime.Field(Self, FieldId::ExitGateGateState) == 2 || Runtime.Field(Self, FieldId::ExitGateGateState) == 3)
	{
		Total = IntMath::Subtract(Total, IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 2));
	}

	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::ExitGateAnimatedSprite), AdjustedScreenX, Total);
	Behavior::AnimatedSpriteTick(Runtime, Runtime.Field(Self, FieldId::ExitGateAnimatedSprite));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::ExitGateAnimatedSprite), Context);
}

GameValue ExitGateLogic::GetGateState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ExitGateGateState);
}

void ExitGateLogic::InitializeExitGateState(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Orientation,
	GameValue AnchorX,
	GameValue AnchorY,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::ExitGateCombat) = Combat;
	const GameValue AdjustedValue = IntMath::Subtract(AnchorX, OffsetX);
	const GameValue AdjustedValue2 = IntMath::Subtract(AnchorY, OffsetY);
	const GameValue GateWidth = IntMath::ShiftLeft(OffsetX, 1);
	Behavior::WidgetSetBounds(Runtime, Self, AdjustedValue, AdjustedValue2, GateWidth, IntMath::ShiftLeft(OffsetY, 1));
	Runtime.Field(Self, FieldId::ExitGateBattleSprites) = Runtime.Array(Kind::ArrayOfObject, 2);

	for (GameValue Index = 0; Index < 2; Index = IntMath::Add(Index, 1))
	{
		const GameValue BattleSprites = Runtime.Field(Self, FieldId::ExitGateBattleSprites);
		const GameValue BattleSprite = Runtime.New(Kind::BattleSprite);
		BattleSpriteLogic::InitializeBattleSpriteState(
			Runtime, BattleSprite, Combat, Runtime.Intern(GameResource::AssetDoor02Xma));
		// The pillars are siblings of the actors but move with the backdrop, never independently.
		Runtime.SetSpriteMotion(BattleSprite, SpriteMotion::Scenery);
		Runtime.At(BattleSprites, Index) = BattleSprite;
		const GameValue BattleSpriteEntry = Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), Index);
		const GameValue GateAction = Enabled != 0;
		Behavior::AnimatedSpriteStartAction(Runtime, BattleSpriteEntry, GateAction);
		const GameValue Arena = CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat));
		BattlefieldLogic::AddChild(
			Runtime, Arena, Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), Index));
	}

	const int OrientationCode = int(Orientation);

	if (OrientationCode == 0 || OrientationCode == 1)
	{
		const GameValue BattleSpriteEntry = Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), 0);
		WidgetLogic::MoveTo(Runtime, BattleSpriteEntry, IntMath::Subtract(AnchorX, OffsetX), AnchorY);
		const GameValue BattleSprite3 = Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), 1);
		WidgetLogic::MoveTo(Runtime, BattleSprite3, IntMath::Add(AnchorX, OffsetX), AnchorY);
	}
	else if (OrientationCode == 2 || OrientationCode == 3)
	{
		const GameValue BattleSpriteEntry = Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), 0);
		WidgetLogic::MoveTo(Runtime, BattleSpriteEntry, AnchorX, IntMath::Subtract(AnchorY, OffsetY));
		const GameValue BattleSprite3 = Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), 1);
		WidgetLogic::MoveTo(Runtime, BattleSprite3, AnchorX, IntMath::Add(AnchorY, OffsetY));
	}

	Runtime.Field(Self, FieldId::ExitGateOpening) = Enabled;
	const GameValue BattleSprite2 = Runtime.New(Kind::BattleSprite);
	BattleSpriteLogic::InitializeBattleSpriteState(
		Runtime, BattleSprite2, Combat, Runtime.Intern(GameResource::AssetExitaXma));
	Runtime.Field(Self, FieldId::ExitGateBattleSprite) = BattleSprite2;
	const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat));
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer, Runtime.Field(Self, FieldId::ExitGateBattleSprite));
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::ExitGateBattleSprite), Orientation);
	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::ExitGateBattleSprite), 0);
	Runtime.Field(Self, FieldId::ExitGateGateState) = Orientation;
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJtjlXma)));
	Runtime.SetSpriteMotion(AnimatedSprite, SpriteMotion::Scenery);
	Runtime.Field(Self, FieldId::ExitGateAnimatedSprite) = AnimatedSprite;
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::ExitGateAnimatedSprite)));
	const GameValue AnimatedSprite2 = Runtime.Field(Self, FieldId::ExitGateAnimatedSprite);
	Behavior::AnimatedSpriteStartAction(Runtime, AnimatedSprite2, IntMath::Add(Orientation, 6));
	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::ExitGateAnimatedSprite), AnchorX, AnchorY);
}

bool ExitGateLogic::IsReady(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ExitGateReady);
}

void ExitGateLogic::Open(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ExitGateOpening) = 1;

	for (GameValue Index = 0; Index < 2; Index = IntMath::Add(Index, 1))
	{
		Behavior::AnimatedSpriteStartAction(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::ExitGateBattleSprites), Index), 1);
	}
}

void ExitGateLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::ExitGateOpening) == 0)
	{
		return;
	}

	const GameValue ScreenX =
		Behavior::WidgetScreenX(Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat)));
	const GameValue ScreenY =
		Behavior::WidgetScreenY(Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExitGateCombat)));

	if (Runtime.Field(Self, FieldId::ExitGateReady) != 0)
	{
		if (BoundsLogic::HandleInput(Runtime, WidgetLogic::GetBounds(Runtime, Self, 0), ScreenX, ScreenY) != 0)
		{
			return;
		}

		Runtime.Field(Self, FieldId::ExitGateReady) = 0;
		const GameValue BattleSprite = Runtime.Field(Self, FieldId::ExitGateBattleSprite);
		WidgetLogic::SetDrawEnabled(Runtime, BattleSprite, Runtime.Field(Self, FieldId::ExitGateReady));
		return;
	}

	if (BoundsLogic::HandleInput(Runtime, WidgetLogic::GetBounds(Runtime, Self, 0), ScreenX, ScreenY) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::ExitGateReady) = 1;
	const GameValue BattleSprite2 = Runtime.Field(Self, FieldId::ExitGateBattleSprite);
	WidgetLogic::SetDrawEnabled(Runtime, BattleSprite2, Runtime.Field(Self, FieldId::ExitGateReady));
}

bool GroundItemLogic::ContainsPoint(Engine& Runtime, GameValue Self, GameValue Point)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::GroundItemOrigin), FieldId::PointX);

	if (X != Runtime.Field(Point, FieldId::PointX))
	{
		return false;
	}

	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::GroundItemOrigin), FieldId::PointY);
	return Y == Runtime.Field(Point, FieldId::PointY);
}

GameValue GroundItemLogic::GetDisplayedEquipment(Engine& Runtime, GameValue GroundItem)
{
	Frame Scope(Runtime, Kind::GroundItem, __FUNCTION__);

	return Runtime.Field(GroundItem, FieldId::GroundItemEquipment);
}

GameValue GroundItemLogic::GetEquipment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::GroundItemEquipment);
}

GameValue GroundItemLogic::GetPosition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::GroundItemPosition);
}

void GroundItemLogic::InitializeGroundItemState(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue Origin, GameValue Destination)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GroundItemEquipment) = Equipment;
	const GameValue Origin2 = Runtime.New(Kind::Point);
	PointLogic::CopyPoint(Runtime, Origin2, Origin);
	Runtime.Field(Self, FieldId::GroundItemOrigin) = Origin2;
	const GameValue Position = Runtime.New(Kind::Point);
	PointLogic::CopyPoint(Runtime, Position, Destination);
	Runtime.Field(Self, FieldId::GroundItemPosition) = Position;
}

void GroundLabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
	DrawingContextLogic::SetColor(Runtime, Context, Runtime.Field(Self, FieldId::GroundLabelLabelIndex));
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, Runtime.Field(Self, FieldId::GroundLabelLabelOffset));
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		AdjustedScreenX,
		ScreenY,
		IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::GroundLabelLabelOffset)),
		ScreenY);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, Runtime.Field(Self, FieldId::GroundLabelLabelOffset));
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		ScreenX,
		AdjustedScreenY,
		ScreenX,
		IntMath::Add(ScreenY, Runtime.Field(Self, FieldId::GroundLabelLabelOffset)));
}

void GroundLabelLogic::InitializeGroundLabelState(
	Engine& Runtime, GameValue Self, GameValue LabelIndex, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::GroundLabelLabelOffset) = LayoutRules::GroundLabelInitialOffset;
	Runtime.Field(Self, FieldId::GroundLabelLabelIndex) = LabelIndex;
}

void GroundLabelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GroundLabelLabelOffset) < 0)
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
		return;
	}

	Runtime.Field(Self, FieldId::GroundLabelLabelOffset) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::GroundLabelLabelOffset), 1);
}

void LootCollectionLogic::AddCoin(Engine& Runtime, GameValue Self, GameValue CombatPoint)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(Runtime.Field(Self, FieldId::LootCollectionCoins), CombatPoint);
}

void LootCollectionLogic::AddDroppedItem(Engine& Runtime, GameValue Self, GameValue GroundItem)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(Runtime.Field(Self, FieldId::LootCollectionDroppedItems), GroundItem);
}

void LootCollectionLogic::AddItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue ElementIndex = 0;
		ElementIndex < Runtime.Length(Runtime.Field(Self, FieldId::LootCollectionDroppedItems));
		ElementIndex = IntMath::Add(ElementIndex, 1))
	{
		const GameValue DroppedItem =
			Runtime.At(Runtime.Field(Self, FieldId::LootCollectionDroppedItems), ElementIndex);
		Runtime.Check(DroppedItem, Kind::GroundItem);

		if (GroundItemLogic::GetDisplayedEquipment(Runtime, DroppedItem) == Equipment)
		{
			Runtime.RemoveElementAt(Runtime.Field(Self, FieldId::LootCollectionDroppedItems), ElementIndex);
			return;
		}
	}
}

GameValue LootCollectionLogic::CoinAt(Engine& Runtime, GameValue Self, GameValue CoinIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Coin = Runtime.At(Runtime.Field(Self, FieldId::LootCollectionCoins), CoinIndex);
	Runtime.Check(Coin, Kind::CombatPoint);
	return Coin;
}

GameValue LootCollectionLogic::CoinCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::LootCollectionCoins));
}

GameValue LootCollectionLogic::DroppedItemAt(Engine& Runtime, GameValue Self, GameValue DropIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DroppedItem = Runtime.At(Runtime.Field(Self, FieldId::LootCollectionDroppedItems), DropIndex);
	Runtime.Check(DroppedItem, Kind::GroundItem);
	return DroppedItem;
}

GameValue LootCollectionLogic::DroppedItemCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::LootCollectionDroppedItems));
}

void LootCollectionLogic::InitializeLootCollectionState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DroppedItems = Runtime.New(Kind::Vector);
	Runtime.Field(Self, FieldId::LootCollectionDroppedItems) = DroppedItems;
	const GameValue Coins = Runtime.New(Kind::Vector);
	Runtime.Field(Self, FieldId::LootCollectionCoins) = Coins;
}

void LootCollectionLogic::RemoveCoin(Engine& Runtime, GameValue Self, GameValue CombatPoint)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.RemoveElement(Runtime.Field(Self, FieldId::LootCollectionCoins), CombatPoint);
}

void LootLayerLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ItemIcons = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemIcons);
	const GameValue IconSourceX =
		IntMath::ShiftLeft(EquipmentLogic::IconIndex(Runtime, Runtime.Field(Self, FieldId::LootLayerEquipment)), 4);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		ItemIcons,
		IconSourceX,
		0,
		LayoutRules::LootLayerDrawContentDrawRegionWidth,
		LayoutRules::LootLayerDrawContentDrawRegionHeight,
		0,
		ScreenX,
		IntMath::Subtract(ScreenY, Runtime.Field(Self, FieldId::LootLayerElapsedTicks)),
		20);
}

void LootLayerLogic::InitializeLootLayerState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue GroundItem)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Equipment = GroundItemLogic::GetEquipment(Runtime, GroundItem);
	const GameValue X = Runtime.Field(GroundItemLogic::GetPosition(Runtime, GroundItem), FieldId::PointX);
	LootLayerLogic::PlaceEquipmentDrop(Runtime,
		Self,
		Combat,
		Equipment,
		X,
		Runtime.Field(GroundItemLogic::GetPosition(Runtime, GroundItem), FieldId::PointY));
}

void LootLayerLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue StartX = Runtime.Field(Self, FieldId::LootLayerStartX);
	WidgetLogic::MoveTo(Runtime, Self, StartX, Runtime.Field(Self, FieldId::LootLayerStartY));
}

void LootLayerLogic::OnTick(Engine& Runtime, GameValue Drop)
{
	Frame Scope(Runtime, Drop, __FUNCTION__);

	if (!Behavior::WidgetIsVisible(Runtime, Drop))
	{
		return;
	}

	const GameValue Combat = Runtime.Field(Drop, FieldId::LootLayerCombat);
	const GameValue Equipment = Runtime.Field(Drop, FieldId::LootLayerEquipment);
	GameValue& Retry = Runtime.Field(Drop, FieldId::LootLayerRemainingTicks);
	GameValue& Notified = Runtime.Field(Drop, FieldId::LootLayerInventoryFullReported);

	if (Notified && Retry > 0)
	{
		--Retry;
		return;
	}

	if (SaveGameLogic::AddToBag(Runtime, Equipment))
	{
		WidgetLogic::SetVisible(Runtime, Drop, 0);
		// Dungeon also removes the saved ground record when it displays this pickup.
		Behavior::CombatAddFloatingLabel(Runtime, Combat, Equipment);
		return;
	}

	Retry = Timing::InventoryFullRetryTicks;

	if (!Notified)
	{
		Notified = 1;
		const GameValue Layer = CombatLogic::GetEffectLayer(Runtime, Combat);
		const GameValue Hero = CombatLogic::GetHero(Runtime, Combat);
		const GameValue Message = Runtime.New(Kind::FloatingLabel);
		const GameValue X = Behavior::WidgetScreenX(Runtime, Hero);
		const GameValue Y = Behavior::WidgetScreenY(Runtime, Hero) - LayoutRules::InventoryFullNoticeHeight;
		FloatingLabelLogic::ShowDefaultFloatingText(
			Runtime, Message, Runtime.Intern(GameText::LootLayerOnTickLine1), X, Y, Timing::InventoryFullNoticeTicks);
		Behavior::WidgetGroupAddChild(Runtime, Layer, Message);
	}
}

void LootLayerLogic::PlaceEquipmentDrop(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue Equipment, GameValue GroundX, GameValue GroundY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::LootLayerEquipment) = Equipment;
	WidgetLogic::MoveTo(Runtime, Self, GroundX, GroundY);
	Runtime.Field(Self, FieldId::LootLayerCombat) = Combat;
	WidgetLogic::ResizeTo(Runtime, Self, LayoutRules::LootBoundsWidth, LayoutRules::LootBoundsHeight);
	Runtime.Field(Self, FieldId::LootLayerStartX) = GroundX;
	Runtime.Field(Self, FieldId::LootLayerStartY) = GroundY;
	Runtime.Field(Self, FieldId::LootLayerElapsedTicks) = 0;
	Runtime.Field(Self, FieldId::LootLayerRemainingTicks) = GameRandomLogic::NextInRange(Runtime,
		RandomRanges::LootLayerPlaceEquipmentDropRemainingTicksMinimum,
		RandomRanges::LootLayerPlaceEquipmentDropRemainingTicksMaximum);
}

void LootLayerLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::ParentGroup(Runtime, Self) != 0)
	{
		if (Left < 4)
		{
			Left = 4;
		}

		if (Left > IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
					   LayoutRules::LootLayerSetBoundsWidthInset))
		{
			Left = IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
				LayoutRules::LootLayerSetBoundsLeftInset);
		}

		if (Top < 4)
		{
			Top = 4;
		}

		if (Top > IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
					  LayoutRules::LootLayerSetBoundsHeightInset))
		{
			Top = IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
				LayoutRules::LootLayerSetBoundsTopInset);
		}
	}

	WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
}
