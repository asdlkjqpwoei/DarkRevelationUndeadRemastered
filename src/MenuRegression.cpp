#include "Behavior.h"
#include "Desktop.h"
#include "TrainerIds.h"
#include "Symbols.h"

static void CheckMenuLayer(Engine& Session, int Expected, int Tab = -1)
{
	const GameValue Loop = GameLoopLogic::Instance(Session);
	const GameValue Scene = Session.Field(Loop, FieldId::GameLoopScene);
	const GameValue Top = WidgetGroupLogic::TopChild(Session, Scene);

	if (!Session.Is(Top, Expected))
	{
		throw std::runtime_error("Unexpected menu layer, expected " + std::to_string(Expected));
	}

	if (Tab >= 0 &&
		(Session.Field(Top, FieldId::GameMenuSelectedTab) != Tab || !Behavior::WidgetIsDrawEnabled(Session, Top) ||
			PanelLogic::Phase(Session, Top) != 1))
	{
		throw std::runtime_error("Menu lost the selected tab after returning");
	}
}

void Desktop::CheckMenu(Engine& Session, int Frame)
{
	if (Frame == 110 && MenuPass == 1)
	{
		// Construct a hunter save using only the original slot and inventory routines.
		SaveGameLogic::SelectSlot(Session, 1);
		SaveGameLogic::CompleteTutorial(Session, 1);
		SaveGameLogic::SetTownProgress(Session, 3);
		GameValue Weapon = SaveGameLogic::EquippedItem(Session, 0);
		GameValue Bag = SaveGameLogic::BagItem(Session, 0, 0);
		EquipmentLogic::CopyFrom(Session, Bag, Weapon);
		EquipmentLogic::Upgrade(Session, Bag);
		SaveGameLogic::SaveSystem(Session);
		SaveGameLogic::SaveHeroes(Session);
		Log(L"Saved hunter with upgraded bow in bag");
		throw Finished{};
	}

	if (Steps.contains(Frame))
	{
		int Key = Steps.at(Frame);
		SendMessageW(Window, WM_KEYDOWN, Key, 0);
		SendMessageW(Window, WM_KEYUP, Key, 0);
	}

	Input(Session);

	if (Frame == 320 || Frame == 540 || Frame == 1280)
	{
		GameValue Loop = GameLoopLogic::Instance(Session);
		GameValue Scene = Session.Field(Loop, FieldId::GameLoopScene);
		int Expected = Frame == 1280 ? Kind::TitleScene : Kind::TownScene;

		if (!Session.Is(Scene, Expected) || SaveGameLogic::CurrentSlot(Session) != 1)
		{
			throw std::runtime_error("Continue or return to title did not reach the expected scene");
		}

		GameValue Weapon = SaveGameLogic::EquippedItem(Session, 0);
		GameValue Bag = SaveGameLogic::BagItem(Session, 0, 0);
		GameValue EquippedRank = EquipmentLogic::Rank(Session, Weapon);
		GameValue BagRank = EquipmentLogic::Rank(Session, Bag);
		bool ExpectedEquipment = MenuPass == 3 || Frame >= 540;

		if (EquippedRank != int(ExpectedEquipment) || BagRank != int(!ExpectedEquipment))
		{
			throw std::runtime_error("Equipment swap or persistence failed");
		}

		Log(Frame == 1280           ? L"Title reached"
				: ExpectedEquipment ? L"Hunter has bow equipped"
									: L"Hunter resumed in town");
	}

	if (MenuPass == 2)
	{
		switch (Frame)
		{
			case 540:
			{
				CheckMenuLayer(Session, Kind::Backpack);
				SendMessageW(Window, WM_KEYDOWN, '2', 0);
				SendMessageW(Window, WM_KEYUP, '2', 0);
				const HWND Editor = GetDlgItem(Window, TrainerDialog);
				SetDlgItemInt(Editor, GoldEdit, 80531, FALSE);
				SendDlgItemMessageW(Editor, SetBalance, BM_CLICK, 0, 0);
				MSG Hide{GetDlgItem(Editor, GoldEdit), WM_KEYDOWN, VK_ESCAPE, 0};
				ProcessMessage(Hide);

				if (Panel.Open() || Paused || SaveGameLogic::Gold(Session) != 80531)
				{
					throw std::runtime_error("Backpack gold edit or 2 key focus");
				}

				CheckMenuLayer(Session, Kind::Backpack);
				break;
			}
			case 578:
			{
				CheckMenuLayer(Session, Kind::GameMenu, 1);
				break;
			}
			case 625:
			{
				CheckMenuLayer(Session, Kind::SkillsPanel);
				break;
			}
			case 660:
			{
				CheckMenuLayer(Session, Kind::GameMenu, 2);
				break;
			}
			case 710:
			{
				CheckMenuLayer(Session, Kind::StatisticsPanel);
				break;
			}
			case 742:
			{
				CheckMenuLayer(Session, Kind::GameMenu, 3);
				break;
			}
			case 800:
			{
				CheckMenuLayer(Session, Kind::SystemMenu);
				break;
			}
			case 837:
			{
				CheckMenuLayer(Session, Kind::GameMenu, 4);
				break;
			}
			case 895:
			{
				CheckMenuLayer(Session, Kind::HeroStatus);
				break;
			}
			case 928:
			{
				CheckMenuLayer(Session, Kind::GameMenu, 0);
				break;
			}
			case 1006:
			{
				CheckMenuLayer(Session, Kind::TownController);
				Log(L"PASS all five submenu returns, tab selections and resume");
				break;
			}
			default:
			{
				break;
			}
		}
	}

	if (MenuPass == 3 && (Frame == 320 || Frame == 420 || Frame == 460 || Frame == 485))
	{
		CheckShop(Session, Frame);
	}

	if (Frame == MaxFrames)
	{
		throw Finished{};
	}
}

void Desktop::CheckShop(Engine& Session, int Frame)
{
	GameValue Loop = GameLoopLogic::Instance(Session);
	GameValue Scene = Session.Field(Loop, FieldId::GameLoopScene);
	GameValue Item = SaveGameLogic::BagItem(Session, 0, 15);

	if (Frame == 320)
	{
		GameValue Weapon = SaveGameLogic::EquippedItem(Session, 0);
		EquipmentLogic::CopyFrom(Session, Item, Weapon);

		if (SaveGameLogic::Gold(Session) != 80531)
		{
			throw std::runtime_error("Gold was not restored by Continue");
		}

		GameValue Shop = Session.New(Kind::EquipmentShop);
		EquipmentShopLogic::BuildEquipmentShop(Session, Shop);
		Behavior::WidgetGroupAddChild(Session, Scene, Shop);
		Steps = {{350, 'D'},
			{360, 'D'},
			{370, 'D'},
			{380, 'S'},
			{390, 'S'},
			{400, 'S'},
			{410, VK_RETURN},
			{425, 'S'},
			{435, 'S'},
			{445, 'S'},
			{455, 'S'},
			{470, VK_RETURN}};
		return;
	}

	GameValue Top = WidgetGroupLogic::TopChild(Session, Scene);

	if (Frame == 485)
	{
		if (!Session.Is(Top, Kind::EquipmentShop) || EquipmentLogic::IsEmpty(Session, Item))
		{
			throw std::runtime_error("Returning from the shop menu changed the item or closed the shop");
		}

		ToggleTrainer();
		const HWND Editor = GetDlgItem(Window, TrainerDialog);
		SetDlgItemInt(Editor, GoldEdit, 104, FALSE);
		SendDlgItemMessageW(Editor, DecreaseGold, BM_CLICK, 0, 0);
		ToggleTrainer();
		const GameValue Wallet = Session.Field(Top, FieldId::EquipmentShopGold);
		const GameValue Digits =
			Session.Field(Session.Field(Wallet, FieldId::GoldDisplayDigits), FieldId::GaugeSegmentDigits);

		if (SaveGameLogic::Gold(Session) != 80427 || Session.Length(Digits) != 5 || Session.At(Digits, 4) != 7)
		{
			throw std::runtime_error("Open shop did not reflect edited gold");
		}

		Log(L"PASS 2 key from backpack, gold after Continue and live shop balance");
		Log(L"Shop bottom-right cell displayed all five actions and returned safely");
		return;
	}

	if (!Session.Is(Top, Kind::ItemActions) || Session.Field(Top, FieldId::ItemActionsItem) != Item)
	{
		throw std::runtime_error("Did not open the last bag cell in the shop");
	}

	GameValue Left = WidgetLogic::AbsoluteX(Session, Top);
	GameValue Y = WidgetLogic::AbsoluteY(Session, Top);
	GameValue Right = Left + WidgetLogic::Width(Session, Top);
	GameValue Bottom = Y + WidgetLogic::Height(Session, Top);
	GameValue Choices = Session.Field(Top, FieldId::ChoiceMenuLabels);
	GameValue Selected = ChoiceListLogic::SelectedIndex(Session, Top);

	if (Left < 0 || Y < 0 || Right > GameLoopLogic::ScreenWidth(Session, Loop) ||
		Bottom > GameLoopLogic::ScreenHeight(Session, Loop) - 20 || Session.Length(Choices) != 5 ||
		Selected != (Frame == 420 ? 0 : 4))
	{
		throw std::runtime_error("Shop actions clipped or selection failed to reach the last row");
	}
}

void Desktop::TestMenus()
{
	OpenWindow(false);
	Steps = {{10, VK_RETURN},
		{40, VK_RETURN},
		{70, VK_RETURN},
		{95, VK_RETURN},
		{120, VK_RETURN},
		{200, VK_RETURN},
		{220, VK_RETURN},
		{240, VK_RETURN},
		{350, VK_ESCAPE},
		{375, 'D'},
		{390, VK_RETURN},
		{430, VK_RETURN},
		{450, 'S'},
		{470, VK_RETURN},
		{520, VK_RETURN},
		{550, 'L'},
		{580, 'D'},
		{595, VK_RETURN},
		{630, VK_ESCAPE},
		{665, 'D'},
		{680, VK_RETURN},
		{715, 'L'},
		{745, 'D'},
		{765, VK_RETURN},
		{805, VK_ESCAPE},
		{840, 'D'},
		{860, VK_RETURN},
		{900, VK_ESCAPE},
		{930, 'A'},
		{945, VK_RETURN},
		{975, VK_RETURN},
		{1010, VK_ESCAPE},
		{1040, 'A'},
		{1055, VK_RETURN},
		{1085, 'S'},
		{1095, 'S'},
		{1105, 'S'},
		{1115, 'S'},
		{1125, 'S'},
		{1145, VK_RETURN},
		{1175, VK_RETURN}};

	for (MenuPass = 1; MenuPass <= 3; ++MenuPass)
	{
		Engine Session(*this);
		Active = &Session;
		MaxFrames = MenuPass == 1 ? 110 : MenuPass == 2 ? 1280 : 485;
		LastFrame = 0;
		Session.Boot();
		Active = nullptr;

		if (LastFrame != MaxFrames)
		{
			throw std::runtime_error("Menu replay stopped early");
		}
	}

	Log(L"PASS continued, equipped, returned to title, restarted and verified the saved weapon");
}
