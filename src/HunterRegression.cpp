#include "Behavior.h"
#include "Desktop.h"
#include "Symbols.h"

static void VerifyFlight(Engine& Session, GameValue Room, GameValue Hero, bool Left)
{
	const GameValue Arrow = Session.New(Kind::ArrowAttack);
	const GameValue Origin = Left ? 940 : 20;
	ArrowAttackLogic::LaunchHunterArrow(Session, Arrow, Hero, Origin, 100, 28, Left ? 2 : 0, 23);
	Behavior::WidgetGroupAddChild(Session, Room, Arrow);

	// Use the actual collision implementation and a combatant with a four-pixel half lane.
	const GameValue Sweep = ArrowAttackLogic::CreateSweep(Session, Arrow, Origin, Origin + (Left ? -23 : 23));
	WidgetLogic::MoveTo(Session, Hero, Origin, 114);

	if (!HitTestLogic::IntersectsTarget(Session, Sweep, Hero))
	{
		throw std::runtime_error("Arrow missed an adjacent lane");
	}

	WidgetLogic::MoveTo(Session, Hero, Origin, 128);

	if (HitTestLogic::IntersectsTarget(Session, Sweep, Hero))
	{
		throw std::runtime_error("Arrow reached a distant lane");
	}

	// Reuse the real enemy definition lookup, including short enemies below the old arc.
	const GameValue Enemy = Session.New(Kind::EnemyActor);
	WidgetLogic::InitializeWidgetState(Session, Enemy);
	const GameValue Encounters = Session.Static(Kind::GameData, Shared::GameDataEncounters);
	int Checked = 0;

	for (GameValue Index = 0; Index < Session.Length(Encounters); ++Index)
	{
		if (!Session.At(Encounters, Index))
		{
			continue;
		}

		Session.Field(Enemy, FieldId::EnemyActorEncounterIndex) = Index;
		const GameValue HalfWidth = Behavior::CombatantHitOffsetX(Session, Enemy);
		const GameValue HalfLane = Behavior::CombatantHitOffsetY(Session, Enemy);

		if (HalfWidth <= 0 || HalfLane <= 0 || Behavior::CombatantHitHeight(Session, Enemy) <= 0)
		{
			continue;
		}

		Session.Field(Enemy, FieldId::WidgetLeft) = Origin + (Left ? -12 : 12);
		Session.Field(Enemy, FieldId::WidgetTop) = 100 + HalfLane + 12;

		if (!HitTestLogic::IntersectsTarget(Session, Sweep, Enemy))
		{
			throw std::runtime_error("Grounded enemy missed by arrow sweep");
		}

		Session.Field(Enemy, FieldId::WidgetTop) = 100 - HalfLane - 20;

		if (HitTestLogic::IntersectsTarget(Session, Sweep, Enemy))
		{
			throw std::runtime_error("Arrow crossed an unrelated enemy lane");
		}

		++Checked;
	}

	if (Checked == 0)
	{
		throw std::runtime_error("No active enemy definitions");
	}

	for (int Step = 1; Step <= 41; ++Step)
	{
		Behavior::WidgetTick(Session, Arrow);
		const GameValue X = Behavior::WidgetScreenX(Session, Arrow);
		const GameValue Y = Behavior::WidgetScreenY(Session, Arrow);
		const GameValue Height = BattleSpriteLogic::GetElevation(Session, Arrow);
		const bool Alive = Behavior::WidgetIsVisible(Session, Arrow) != 0;

		if (X != Origin + Step * (Left ? -23 : 23) || Y != 100 || Height != 28 || Alive != (Step < 41))
		{
			throw std::runtime_error("Unexpected arrow path at step " + std::to_string(Step));
		}
	}
}

static GameValue LaunchShot(Engine& Session, GameValue Hero, GameValue Room, int Skill, bool Left)
{
	const GameValue Origin = Left ? 940 : 20;
	const GameValue Facing = Left ? 2 : 0;
	WidgetLogic::MoveTo(Session, Hero, Origin, 100);
	BattleSpriteLogic::FaceDirection(Session, Hero, Facing);
	GameValue Shot = 0;

	if (Skill == 10 || Skill == 11 || Skill == 12)
	{
		Shot = Session.New(Kind::ArrowAttack);
		ArrowAttackLogic::LaunchHunterArrow(Session, Shot, Hero, Origin, 100, 28, Facing, 23);
		ArrowAttackLogic::SetHitOptions(Session, Shot, Skill == 10, Skill == 11, Skill == 12);
	}
	else
	{
		switch (Skill)
		{
			case 2:
			{
				Shot = Session.New(Kind::BladeWave);
				BladeWaveLogic::SpawnBladeWave(Session, Shot, Hero, Origin, 100, Facing);
				break;
			}
			case 16:
			{
				Shot = Session.New(Kind::BladeAttack);
				BladeAttackLogic::SpawnBladeAttack(Session, Shot, Hero, Origin, 100, Facing);
				break;
			}
			case 19:
			{
				Shot = Session.New(Kind::FireAttack);
				FireAttackLogic::SpawnFireAttack(Session, Shot, Hero, Origin, 100, 80, Facing);
				break;
			}
			case 20:
			{
				const GameValue First = WidgetGroupLogic::ChildCount(Session, Room);
				Session.Field(Hero, FieldId::ManaHeroCastStep) = Session.Effect(SkillEffects::FireballShots) - 1;
				Session.Field(Hero, FieldId::AnimatedSpriteAction) = 5;
				ManaHeroLogic::OnFrameChanged(Session, Hero, 2);
				Behavior::AnimatedSpriteStartAction(Session, Hero, 0);
				Shot = WidgetGroupLogic::ChildAt(Session, Room, First);
				Session.Check(Shot, Kind::FireSpell);
				return Shot;
			}
			case 24:
			{
				Shot = Session.New(Kind::IceShard);
				IceShardLogic::SpawnIceShard(Session, Shot, Hero, Origin, 100, Facing);
				break;
			}
			case 26:
			{
				Shot = Session.New(Kind::IceProjectile);
				IceProjectileLogic::SpawnIceProjectile(Session, Shot, Hero, Origin, 100, 90);
				break;
			}
			case 29:
			{
				const GameValue First = WidgetGroupLogic::ChildCount(Session, Room);
				Session.Field(Hero, FieldId::AnimatedSpriteAction) = 11;
				ManaHeroLogic::OnFrameChanged(Session, Hero, 9);
				Behavior::AnimatedSpriteStartAction(Session, Hero, 0);
				Shot = WidgetGroupLogic::ChildAt(Session, Room, First);
				Session.Check(Shot, Kind::MeteorSpell);
				return Shot;
			}
			default:
			{
				throw std::runtime_error("Unexpected ranged skill");
			}
		}
	}

	Behavior::WidgetGroupAddChild(Session, Room, Shot);
	return Shot;
}

static GameValue AddCombatTarget(
	Engine& Session, GameValue Hero, GameValue Room, GameValue Encounter, GameValue X, GameValue Lane)
{
	const GameValue Enemy = Session.New(Kind::EnemyActor);
	EnemyActorLogic::SpawnEnemy(Session, Enemy, BattleSpriteLogic::GetBattle(Session, Hero), Encounter, 0, 0, 0);
	EnemyActorLogic::SetCombatStats(Session, Enemy, 1, 25000000, 10000, 0);
	Session.Field(Enemy, FieldId::EnemyActorUpdatePhase) = 0;
	WidgetLogic::SetDrawEnabled(Session, Enemy, 1);
	WidgetLogic::MoveTo(Session, Enemy, X, Lane);
	Behavior::WidgetGroupAddChild(Session, Room, Enemy);

	if (!Behavior::CombatantCanBeHit(Session, Enemy))
	{
		throw std::runtime_error("Inactive combat test target");
	}

	return Enemy;
}

struct KnightTarget
{
	int Forward;
	int Lane;
	int Elevation;
	int Encounter;
	bool ExpectedHit;
};

static void PrepareKnight(Engine& Session, GameValue Knight, bool Left)
{
	const GameValue Origin = 480;
	CombatantLogic::ResetMotion(Session, Knight);
	BattleSpriteLogic::SetHitFlashTicks(Session, Knight, 0);
	BattleSpriteLogic::SetElevation(Session, Knight, 0);
	WidgetLogic::MoveTo(Session, Knight, Origin, 100);
	BattleSpriteLogic::FaceDirection(Session, Knight, Left ? 2 : 0);
	Session.Field(Knight, FieldId::HeroActorResource) = 0;
	Behavior::AnimatedSpriteStartAction(Session, Knight, 0);
}

static void VerifyKnightCombo(Engine& Session, GameValue Room, GameValue Knight, bool Left)
{
	PrepareKnight(Session, Knight, Left);
	const GameValue Enemy =
		AddCombatTarget(Session, Knight, Room, 0, Behavior::WidgetScreenX(Session, Knight) + (Left ? -72 : 72), 118);
	GameValue Rage = 0;

	for (int Action : {2, 5, 6, 7})
	{
		Behavior::CombatantStartAttack(Session, Knight);

		if (AnimatedSpriteLogic::GetAction(Session, Knight) != Action)
		{
			throw std::runtime_error("Knight missed the chain input window");
		}

		const GameValue Before = Behavior::CombatantHealth(Session, Enemy);

		for (int Tick = 0; Tick < 40; ++Tick)
		{
			Behavior::WidgetTick(Session, Knight);
			CombatantLogic::AddSmokeEffect(Session, Enemy);

			if (AnimatedSpriteLogic::GetAction(Session, Knight) != Action ||
				(Action != 7 && AnimatedSpriteLogic::IsLastFrame(Session, Knight)))
			{
				break;
			}
		}

		Rage += CombatRules::KnightRagePerHit;

		if (Behavior::CombatantHealth(Session, Enemy) >= Before || HeroActorLogic::GetResource(Session, Knight) != Rage)
		{
			throw std::runtime_error("Knight combo damage or rage at action " + std::to_string(Action) +
				", speed bonus " + std::to_string(Session.Options().AttackBonus));
		}
	}

	WidgetGroupLogic::RemoveChild(Session, Room, Enemy);
}

static void VerifyKnightSwing(
	Engine& Session, GameValue Room, GameValue Knight, int Action, bool Left, const KnightTarget& Target)
{
	PrepareKnight(Session, Knight, Left);
	const GameValue Origin = Behavior::WidgetScreenX(Session, Knight);
	const GameValue Enemy = AddCombatTarget(
		Session, Knight, Room, Target.Encounter, Origin + (Left ? -Target.Forward : Target.Forward), 100 + Target.Lane);
	BattleSpriteLogic::SetElevation(Session, Enemy, Target.Elevation);
	const GameValue Before = Behavior::CombatantHealth(Session, Enemy);
	Behavior::AnimatedSpriteStartAction(Session, Knight, Action);
	GameValue Peak = 0;

	for (int Tick = 0; Tick < 40 && AnimatedSpriteLogic::GetAction(Session, Knight) == Action; ++Tick)
	{
		Behavior::WidgetTick(Session, Knight);
		Peak = std::max(Peak, BattleSpriteLogic::GetElevation(Session, Knight));
	}

	const bool Damaged = Behavior::CombatantHealth(Session, Enemy) < Before;
	const GameValue ExpectedRage = Target.ExpectedHit ? CombatRules::KnightRagePerHit : 0;

	if (Damaged != Target.ExpectedHit || HeroActorLogic::GetResource(Session, Knight) != ExpectedRage ||
		(Action == 7 && Peak == 0) || AnimatedSpriteLogic::GetAction(Session, Knight) != 0)
	{
		throw std::runtime_error("Knight swing " + std::to_string(Action) + (Left ? " left " : " right ") + "target " +
			std::to_string(Target.Forward) + "/" + std::to_string(Target.Lane) + "/" +
			std::to_string(Target.Elevation) + " jump " + std::to_string(Peak) + " damaged " + std::to_string(Damaged) +
			" rage " + std::to_string(HeroActorLogic::GetResource(Session, Knight)));
	}

	WidgetGroupLogic::RemoveChild(Session, Room, Enemy);
}

static void VerifyShot(Engine& Session, GameValue Hero, GameValue Room, int Skill, bool Left, GameValue Distance)
{
	const GameValue Spell = SaveGameLogic::ReadSlotSkill(Session, Skill % 10);
	const GameValue Rank = Session.Field(Spell, FieldId::HeroSkillLevel);
	Session.Field(Spell, FieldId::HeroSkillLevel) = 1;
	const GameValue TargetX = Left ? 940 - Distance : 20 + Distance;
	GameValue Enemy = 0;

	if (Distance > 0)
	{
		Enemy = AddCombatTarget(Session, Hero, Room, 0, TargetX, 100);
	}

	const GameValue Before = Enemy ? Behavior::CombatantHealth(Session, Enemy) : 0;
	const GameValue Shot = LaunchShot(Session, Hero, Room, Skill, Left);
	const std::string Id = std::to_string(Skill) + (Left ? " left" : " right");

	if (Skill == 29 && Session.Field(Shot, FieldId::MeteorSpellImpactX) != TargetX)
	{
		throw std::runtime_error("Meteor missed remote target");
	}

	for (int Tick = 0; Tick < 240 && Behavior::WidgetIsVisible(Session, Shot); ++Tick)
	{
		Behavior::WidgetTick(Session, Shot);
	}

	const GameValue X = Behavior::WidgetScreenX(Session, Shot);

	if (Behavior::WidgetIsVisible(Session, Shot) || (!Enemy && X != (Left ? 0 : 959)))
	{
		throw std::runtime_error("Projectile lifetime " + Id + " at " + std::to_string(X));
	}

	if (Enemy)
	{
		if (Behavior::CombatantHealth(Session, Enemy) >= Before)
		{
			throw std::runtime_error("No distant damage " + Id + " at " + std::to_string(X));
		}

		WidgetGroupLogic::RemoveChild(Session, Room, Enemy);
	}

	Session.Field(Spell, FieldId::HeroSkillLevel) = Rank;
}

static void VerifyLoot(Engine& Session, GameValue Combat, GameValue Room)
{
	const GameValue Loot = Session.Field(Combat, FieldId::DungeonLootCollection);
	const GameValue Gold = SaveGameLogic::Gold(Session);
	Behavior::CombatDropCoins(Session, Combat, 0, 73);

	if (SaveGameLogic::Gold(Session) != Gold + 73 || LootCollectionLogic::CoinCount(Session, Loot))
	{
		throw std::runtime_error("Coins were not paid exactly once");
	}

	const GameValue Point = Session.New(Kind::Point);
	PointLogic::SetCoordinates(Session, Point, 800, 85);
	const GameValue Weapon = SaveGameLogic::EquippedItem(Session, 0);
	const GameValue First = SaveGameLogic::BagItem(Session, 0, 0);
	EquipmentLogic::Clear(Session, First);
	Behavior::CombatPlaceDroppedItem(Session, Combat, Point, Weapon);

	if (EquipmentLogic::IsEmpty(Session, First) || LootCollectionLogic::DroppedItemCount(Session, Loot))
	{
		throw std::runtime_error("A distant item was not paid directly");
	}

	for (int Index = 1; Index < 64; ++Index)
	{
		const GameValue Slot = SaveGameLogic::BagItem(Session, Index / 16, Index % 16);
		EquipmentLogic::CopyFrom(Session, Slot, Weapon);
	}

	Behavior::CombatPlaceDroppedItem(Session, Combat, Point, Weapon);
	const GameValue Pending = WidgetGroupLogic::TopChild(Session, Room);

	if (!Session.Is(Pending, Kind::LootLayer) || LootCollectionLogic::DroppedItemCount(Session, Loot) != 1)
	{
		throw std::runtime_error("Full bag lost the pending drop");
	}

	Behavior::WidgetTick(Session, Pending);
	EquipmentLogic::Clear(Session, First);

	for (int Tick = 0; Tick < 10; ++Tick)
	{
		Behavior::WidgetTick(Session, Pending);
	}

	if (EquipmentLogic::IsEmpty(Session, First) || LootCollectionLogic::DroppedItemCount(Session, Loot) ||
		Behavior::WidgetIsVisible(Session, Pending))
	{
		throw std::runtime_error("Pending item did not transfer after freeing space");
	}

	EquipmentLogic::Clear(Session, First);
	Behavior::WidgetTick(Session, Pending);

	if (!EquipmentLogic::IsEmpty(Session, First))
	{
		throw std::runtime_error("Previously claimed item duplicated");
	}
}

static void VerifyHeroPose(
	Engine& Session, GameValue Hero, GameValue Context, Bitmap& Canvas, Presentation& Video, bool Left)
{
	BattleSpriteLogic::FaceDirection(Session, Hero, Left ? 2 : 0);
	Behavior::AnimatedSpriteStartAction(Session, Hero, 1);
	const int Step = Left ? -8 : 8;
	const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);
	std::vector<uint32_t> Middle;
	Video.Reset();

	for (int Index = 0; Index < 3; ++Index)
	{
		const int Y = 180 + (Index == 1 ? Step : Index == 2 ? Step / 2 : 0);
		// The original private frame setter shares its Java signature with HeroActorMove.
		AnimatedSpriteLogic::SetFrame(Session, Hero, Index ? 1 : 0, 0);
		WidgetLogic::MoveTo(Session, Hero, 120, Y);
		Video.Begin(Canvas, ViewMode::Detailed);
		Session.FillRectangle(Graphics, 0, 0, 240, 320);
		Behavior::WidgetDraw(Session, Hero, Context);
		Video.End(Canvas);

		if (Index == 1)
		{
			if (!Video.HasMotion())
			{
				throw std::runtime_error("Missing hero movement");
			}

			Video.Compose(0.5);
			Middle = Video.FrameImage().Pixels;
		}
	}

	Video.Compose(1);

	if (Middle != Video.FrameImage().Pixels || std::count(Middle.begin(), Middle.end(), Middle.front()) > 306500)
	{
		throw std::runtime_error("Hunter and weapon did not share the same intermediate position");
	}
}

static void VerifyIdleLoop(
	Engine& Session, GameValue Hero, GameValue Context, Bitmap& Canvas, Presentation& Video, bool Left)
{
	BattleSpriteLogic::FaceDirection(Session, Hero, Left ? 2 : 0);
	Behavior::AnimatedSpriteStartAction(Session, Hero, 0);
	WidgetLogic::MoveTo(Session, Hero, 120, 180);
	const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);
	const GameValue Clip = AnimatedSpriteLogic::GetClip(Session, Hero);
	Video.Reset();
	std::vector<uint32_t> Previous;

	for (int Step = 0; Step <= 4; ++Step)
	{
		const int Frame = Step % 4;
		const int Hold = int(AnimationClipLogic::HoldTicks(Session, Clip, 0, Frame));

		for (int Elapsed = 0; Elapsed <= Hold; ++Elapsed)
		{
			AnimatedSpriteLogic::SetFrame(Session, Hero, Frame, Elapsed);
			Video.Begin(Canvas, ViewMode::Detailed);
			Session.FillRectangle(Graphics, 0, 0, 240, 320);
			Behavior::WidgetDraw(Session, Hero, Context);
			Video.End(Canvas);
			Video.Compose(0);

			if (Step && !Video.HasPoseMotion())
			{
				throw std::runtime_error("Missing whole-body idle transition");
			}

			// Flattening overlapping antialiased edges can round a channel twice.
			for (size_t Pixel = 0; Step && Pixel < Previous.size(); ++Pixel)
			{
				const uint32_t Color = Video.FrameImage().Pixels[Pixel];

				for (int Shift : {0, 8, 16})
				{
					if (std::abs(int(Color >> Shift & 255) - int(Previous[Pixel] >> Shift & 255)) > 2)
					{
						throw std::runtime_error("Idle body or weapon jumped on frame " + std::to_string(Frame));
					}
				}
			}

			Video.Compose(1);
			Previous = Video.FrameImage().Pixels;
		}
	}
}

static void VerifySnipe(
	Engine& Session, GameValue Hero, GameValue Room, GameValue Context, Bitmap& Canvas, Presentation& Video)
{
	const GameValue Shot = Session.New(Kind::BladeAttack);
	BladeAttackLogic::SpawnBladeAttack(Session, Shot, Hero, 80, 160, 0);
	Behavior::WidgetGroupAddChild(Session, Room, Shot);
	const GameValue Slash = Session.New(Kind::SlashEffect);
	SlashEffectLogic::SpawnSlashEffect(Session, Slash, Hero, 0, 0, 6, 0);
	Behavior::WidgetGroupAddChild(Session, Room, Slash);
	const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);

	for (GameValue Actor : {Shot, Slash})
	{
		Video.Reset();

		for (int Step = 0; Step < 3; ++Step)
		{
			WidgetLogic::MoveTo(Session, Actor, 80 + (Actor == Shot ? (Step == 2 ? 110 : Step * 31) : 0), 160);
			AnimatedSpriteLogic::SetFrame(Session, Actor, Actor == Slash ? Step : 0, 0);
			Video.Begin(Canvas, ViewMode::Detailed);
			Session.FillRectangle(Graphics, 0, 0, 240, 320);
			Behavior::WidgetDraw(Session, Actor, Context);
			Video.End(Canvas);

			if (Step == 1)
			{
				Video.Compose(0);
				const std::vector<uint32_t> Start = Video.FrameImage().Pixels;
				Video.Compose(0.5);
				const std::vector<uint32_t> Middle = Video.FrameImage().Pixels;
				Video.Compose(1);

				if (!Video.HasMotion() || Start == Middle || Middle == Video.FrameImage().Pixels)
				{
					throw std::runtime_error(Actor == Shot ? "Accelerated snipe projectile snapped"
														   : "Snipe flash lacked intermediate poses");
				}
			}

			if (Step == 2 && Actor == Shot && Video.HasMotion())
			{
				throw std::runtime_error("Effect interpolated across a teleport");
			}
		}
	}
}

static void VerifyTownCursor(Engine& Session, GameValue Context, Bitmap& Canvas)
{
	const GameValue View = Session.New(Kind::TownView);
	WidgetGroupLogic::InitializeGroupBounds(Session, View, 0, 0, 240, 320);
	const GameValue Cursor = Session.New(Kind::TownMap);
	TownMapLogic::PrepareTownMap(Session, Cursor, View, 120, 160);
	const GameValue Points = TownViewLogic::Coordinates(Session);
	const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);

	for (GameValue Index = 0; Index < Session.Length(Points); ++Index)
	{
		const GameValue Point = Session.At(Points, Index);
		const GameValue X = Session.At(Point, 0);
		const GameValue Y = Session.At(Point, 1);
		Session.Field(Cursor, FieldId::TownMapSelection) = Index;
		Session.Field(Cursor, FieldId::WidgetLeft) = X;
		Session.Field(Cursor, FieldId::WidgetTop) = Y;
		Session.FillRectangle(Graphics, 0, 0, 240, 320);
		Behavior::WidgetDraw(Session, Cursor, Context);
		const std::vector<uint32_t> Centered = Canvas.Pixels;
		Session.Field(Cursor, FieldId::WidgetLeft) = X + 12;
		Session.Field(Cursor, FieldId::WidgetTop) = Y - 12;
		Session.FillRectangle(Graphics, 0, 0, 240, 320);
		Behavior::WidgetDraw(Session, Cursor, Context);

		if (Centered != Canvas.Pixels || Session.Field(Cursor, FieldId::WidgetLeft) != X + 12 ||
			std::count(Centered.begin(), Centered.end(), Centered.front()) >= 240 * 320)
		{
			throw std::runtime_error("Town cursor lost its icon or trapped the input");
		}
	}
}

static void VerifyGate(Engine& Session, GameValue Combat, GameValue Context, Bitmap& Canvas, Presentation& Video)
{
	const GameValue Gate = Session.New(Kind::ExitGate);
	ExitGateLogic::InitializeExitGateState(Session, Gate, Combat, 0, 120, 175, 36, 24, 1);
	const GameValue Pillars = Session.Field(Gate, FieldId::ExitGateBattleSprites);
	const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);
	std::vector<uint32_t> First;
	Video.Reset();

	for (int Index = 0; Index < 2; ++Index)
	{
		Video.Begin(Canvas, ViewMode::Detailed);
		Session.FillRectangle(Graphics, 0, 0, 240, 320);
		DrawingContextLogic::Translate(Session, Context, -8 * Index, -4 * Index);

		for (int Side = 0; Side < 2; ++Side)
		{
			Behavior::WidgetDraw(Session, Session.At(Pillars, Side), Context);
		}

		Video.End(Canvas);
		Video.Compose(0.5);

		if (Index == 0)
		{
			First = Video.FrameImage().Pixels;
		}
	}

	const Bitmap& Second = Video.FrameImage();

	if (Video.HasMotion() || First == Second.Pixels)
	{
		throw std::runtime_error("Gate pillars should follow only the camera");
	}

	for (int Y = 0; Y < Second.Height - 8; ++Y)
	{
		for (int X = 0; X < Second.Width - 16; ++X)
		{
			if (Second.Pixels[size_t(Y) * Second.Width + X] != First[size_t(Y + 8) * Second.Width + X + 16])
			{
				throw std::runtime_error("Gate moved away from its scenery");
			}
		}
	}
}

static void VerifyFloorAdvance(Engine& Session)
{
	const GameValue Scene = Session.New(Kind::BattleScene);
	BattleSceneLogic::BeginStageBattle(Session, Scene, 14, 0);
	const GameValue Floor = CombatLogic::CreateFloorCombat(Session, 0);
	Session.Field(Scene, FieldId::BattleSceneCombat) = Floor;
	Behavior::WidgetGroupAddChild(Session, Scene, Floor);
	const GameValue Hero = CombatLogic::GetHero(Session, Floor);
	const GameValue Unlocks = Session.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty);
	const GameValue Slot = Session.Static(Kind::SaveGame, Shared::SaveGameSlot);

	for (int Level : {1, 2})
	{
		const GameValue OldArena = CombatLogic::GetArena(Session, Floor);
		const GameValue Enemies = Session.Field(OldArena, FieldId::BattlefieldEnemies);

		if (Session.Length(Enemies) < 2)
		{
			throw std::runtime_error("Missing floor encounter");
		}

		const GameValue Last = Session.At(Enemies, 0);

		for (GameValue Index = 1; Index < Session.Length(Enemies); ++Index)
		{
			WidgetLogic::SetVisible(Session, Session.At(Enemies, Index), 0);
		}

		Behavior::CombatOnEnemyDefeated(Session, Floor, Session.At(Enemies, 1));
		Behavior::WidgetTick(Session, Floor);

		if (CombatLogic::GetArena(Session, Floor) != OldArena)
		{
			throw std::runtime_error("Floor advanced with a living enemy");
		}

		WidgetLogic::SetVisible(Session, Last, 0);
		Behavior::CombatOnEnemyDefeated(Session, Floor, Last);
		Behavior::WidgetTick(Session, Floor);
		const GameValue Arena = CombatLogic::GetArena(Session, Floor);

		if (Arena == OldArena || Session.Field(Floor, FieldId::CombatStageIndex) != Level ||
			Session.At(Unlocks, Slot) < Level || WidgetLogic::ParentGroup(Session, Hero) != Arena ||
			CombatLogic::IsFadeActive(Session, Floor) || !BattlefieldLogic::CountVisibleEnemies(Session, Arena))
		{
			throw std::runtime_error("Cleared floor did not advance immediately");
		}
	}
}

static void VerifyDungeonReturn(Engine& Session)
{
	const GameValue Scene = Session.New(Kind::BattleScene);
	BattleSceneLogic::BeginStageBattle(Session, Scene, 1, 0);
	const GameValue Dungeon = CombatLogic::CreateDungeon(Session, 1, 0);
	Session.Field(Scene, FieldId::BattleSceneCombat) = Dungeon;
	WidgetLogic::OnAttach(Session, Dungeon, Scene);
	const GameValue Progress = SaveGameLogic::ReadProgress(Session);
	const GameValue Stages =
		Session.At(Session.Field(Progress, FieldId::ProgressDataStageValues), SaveGameLogic::GetDifficulty(Session));
	Session.At(Stages, 1) = 0;
	const GameValue First = WidgetGroupLogic::ChildCount(Session, Scene);
	DungeonLogic::AddStageResults(Session, Dungeon);
	const GameValue Results = WidgetGroupLogic::ChildAt(Session, Scene, First);
	Session.Check(Results, Kind::StageResults);
	StageResultsLogic::HandleInput(Session, Results, 1, 16);

	if (Session.At(Stages, 1) || WidgetGroupLogic::ChildCount(Session, Scene) != First + 1)
	{
		throw std::runtime_error("Dungeon bypassed the reward screen");
	}

	Session.Field(Results, FieldId::StageResultsCurrentAction) = 5;
	StageResultsLogic::HandleInput(Session, Results, 1, 2);
	StageResultsLogic::HandleInput(Session, Results, 1, 2);
	StageResultsLogic::HandleInput(Session, Results, 1, 16);
	StageResultsLogic::HandleInput(Session, Results, 1, 16);

	if (Session.At(Stages, 1) != 1 || Behavior::WidgetIsVisible(Session, Results) ||
		WidgetGroupLogic::ChildCount(Session, Scene) != First + 2)
	{
		throw std::runtime_error("Dungeon completion or repeated confirmation");
	}

	const GameValue Transition = WidgetGroupLogic::ChildAt(Session, Scene, First + 1);
	Session.Check(Transition, Kind::SceneTransition);
	Session.Check(Session.Field(Transition, FieldId::SceneTransitionScene), Kind::WorldScene);
	const GameValue Records = Session.Field(SaveGameLogic::ReadHeroRecord(Session), FieldId::HeroRecordRecords);
	const GameValue Grade = Session.Field(Results, FieldId::StageResultsScore);
	const GameValue Before = Session.At(Records, Grade);
	WidgetGroupLogic::RemoveChild(Session, Scene, Results);

	if (Session.At(Records, Grade) != Before + 1)
	{
		throw std::runtime_error("Missing dungeon grade");
	}
}

void Engine::ExerciseHunter()
{
	SaveGameLogic::SelectSlot(*this, 1);
	const GameValue Combat = New(Kind::Dungeon);
	const GameValue Room = New(Kind::Battlefield);
	const GameValue Effects = New(Kind::WidgetGroup);
	const GameValue Loot = New(Kind::LootCollection);
	const GameValue Tiles = New(Kind::DungeonTiles);
	const GameValue Cell = New(Kind::Point);
	BattlefieldLogic::InitializeBattlefieldState(*this, Room, Combat, 0, 960, 200);
	WidgetGroupLogic::InitializeWidgetGroupState(*this, Effects);
	LootCollectionLogic::InitializeLootCollectionState(*this, Loot);
	PointLogic::SetCoordinates(*this, Cell, 1, 1);
	Field(Combat, FieldId::CombatArena) = Room;
	Field(Combat, FieldId::CombatEffectLayer) = Effects;
	Field(Combat, FieldId::DungeonLootCollection) = Loot;
	Field(Combat, FieldId::DungeonDungeonTiles) = Tiles;
	Field(Tiles, FieldId::DungeonTilesCurrentCell) = Cell;
	const GameValue Hero = HeroActorLogic::CreateCurrentHero(*this, Combat);
	Check(Hero, Kind::EnergyHero);
	Field(Combat, FieldId::CombatHero) = Hero;
	Behavior::WidgetGroupAddChild(*this, Room, Hero);

	if (Host.TrainerTest)
	{
		ExerciseTrainer(Combat, Hero);
		return;
	}

	VerifyFlight(*this, Room, Hero, false);
	VerifyFlight(*this, Room, Hero, true);
	Host.Log(L"PASS two 960-pixel flights, lane bounds and despawn");
	VerifyLoot(*this, Combat, Room);
	Host.Log(L"PASS instant gold and items, full bag recovery, no duplicate");
	const GameValue SurfaceImage = CreateBitmap(240, 320);
	const GameValue GraphicsId = BitmapContext(SurfaceImage);
	const GameValue Context = New(Kind::DrawingContext);
	DrawingContextLogic::BindGraphics(*this, Context, GraphicsId);
	Bitmap& CanvasImage = *Resolve(SurfaceImage).Picture;
	VerifyHeroPose(*this, Hero, Context, CanvasImage, Host.Video, false);
	VerifyHeroPose(*this, Hero, Context, CanvasImage, Host.Video, true);
	Host.Log(L"PASS vertical weapon alignment in both directions");

	const GameValue Scene = New(Kind::BattleScene);
	Field(Room, FieldId::WidgetParent) = Scene;
	Field(Combat, FieldId::CombatEnemyLayer) = Effects;
	const GameValue Combo = New(Kind::ComboDisplay);
	ComboDisplayLogic::BuildComboDisplay(*this, Combo, Combat);
	Field(Combat, FieldId::CombatComboDisplay) = Combo;
	const GameValue Bar = New(Kind::BattleHotbar);
	BattleHotbarLogic::BuildBattleHotbar(*this, Bar, Combat, 0);
	Field(Combat, FieldId::CombatBattleHotbar) = Bar;
	const GameValue Generator = Static(Kind::GameRandom, Shared::GameRandomGenerator);
	const GameValue PreviousRoll = Resolve(Generator).Scalar;

	for (int Profession : {1, 0, 2})
	{
		SaveGameLogic::SelectSlot(*this, Profession);
		const GameValue Actor = Profession == 1 ? Hero : HeroActorLogic::CreateCurrentHero(*this, Combat);

		if (Actor != Hero)
		{
			Behavior::WidgetGroupAddChild(*this, Room, Actor);
		}

		VerifyIdleLoop(*this, Actor, Context, CanvasImage, Host.Video, false);
		VerifyIdleLoop(*this, Actor, Context, CanvasImage, Host.Video, true);
		Field(Combat, FieldId::CombatHero) = Actor;

		if (Profession == 0)
		{
			// Test both sizes of enemy, point-blank contact, the blade tip and the limits of the arc.
			constexpr KnightTarget Targets[] = {{48, 0, 0, 0, true},
				{0, 0, 0, 0, true},
				{104, 0, 0, 0, true},
				{72, 19, 0, 0, true},
				{72, -19, 0, 0, true},
				{64, 0, 48, 22, true},
				{-50, 0, 0, 0, false},
				{48, 36, 0, 0, false},
				{155, 0, 0, 0, false},
				{48, 0, 150, 0, false}};

			for (int Action : {7, 2, 5, 6})
			{
				for (bool Left : {false, true})
				{
					for (const KnightTarget& Target : Targets)
					{
						Resolve(Generator).Scalar = 123456;
						VerifyKnightSwing(*this, Room, Actor, Action, Left, Target);
					}
				}
			}

			const int PreviousBonus = Assistance.AttackBonus;

			for (int Bonus : {0, 300})
			{
				Assistance.AttackBonus = Bonus;

				for (bool Left : {false, true})
				{
					Resolve(Generator).Scalar = 123456;
					VerifyKnightCombo(*this, Room, Actor, Left);
				}
			}

			Assistance.AttackBonus = PreviousBonus;
			Host.Log(L"PASS complete knight combo at 1x and 4x attack speed with knockback");
			Host.Log(L"PASS four knight swings in both directions, grounded and airborne hits, arc limits and rage");
		}

		for (int Skill : {2, 10, 11, 12, 16, 19, 20, 24, 26, 29})
		{
			if (Skill / 10 != Profession)
			{
				continue;
			}

			for (bool Left : {false, true})
			{
				if (Skill != 29 && (Skill < 10 || Skill > 12))
				{
					VerifyShot(*this, Actor, Room, Skill, Left, 0);
				}

				// Keep the real evasion roll deterministic for every target.
				for (GameValue Distance : {860, 938})
				{
					Resolve(Generator).Scalar = 123456;
					VerifyShot(*this, Actor, Room, Skill, Left, Distance);
				}
			}
		}
	}

	Resolve(Generator).Scalar = PreviousRoll;
	Field(Combat, FieldId::CombatHero) = Hero;
	Host.Log(L"PASS ten ranged skills in both directions, distant damage and room edges");
	SaveGameLogic::SelectSlot(*this, 1);
	HeroActorLogic::SetActiveHero(*this, Hero);
	VerifySnipe(*this, Hero, Room, Context, CanvasImage, Host.Video);
	Host.Log(L"PASS all three idle loops in both directions, snipe flash and accelerated projectile");
	Host.Video.Reset();
	VerifyTownCursor(*this, Context, CanvasImage);
	Host.Log(L"PASS all six town icon frames");
	VerifyGate(*this, Combat, Context, CanvasImage, Host.Video);
	Host.Video.Reset();
	Host.Log(L"PASS both gate columns track the room");
	VerifyFloorAdvance(*this);
	Host.Log(L"PASS two consecutive immediate tower advances with unlocks and the same hero");
	VerifyDungeonReturn(*this);
	Host.Log(L"PASS immediate dungeon return after rewards, recorded completion, grade and repeat confirm");
}
