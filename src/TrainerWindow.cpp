#include "TrainerWindow.h"
#include "TrainerIds.h"
#include <format>

#pragma comment(linker,                                                                                                \
	"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

static int Number(HWND Window, int Id, int Maximum = INT16_MAX)
{
	wchar_t Input[32]{};
	const int Size = GetDlgItemTextW(Window, Id, Input, int(std::size(Input)));

	if (Size < 1 || Size >= 31)
	{
		return -1;
	}

	int Parsed = 0;

	for (int Index = 0; Index < Size; ++Index)
	{
		const int Digit = Input[Index] - L'0';

		if (Digit < 0 || Digit > 9 || Digit > Maximum || Parsed > (Maximum - Digit) / 10)
		{
			return -1;
		}

		Parsed = Parsed * 10 + Digit;
	}

	return Parsed;
}

static bool ReadHeroValue(HWND Window, int Id, int& Value)
{
	if (!GetWindowTextLengthW(GetDlgItem(Window, Id)))
	{
		Value = -1;
		return true;
	}

	Value = Number(Window, Id);

	if (Value < 0)
	{
		SetDlgItemTextW(Window, StatusCaption, GameText::InvalidHeroOverride);
		return false;
	}

	return true;
}

static int Selected(HWND Window, int Id)
{
	const LRESULT Index = SendDlgItemMessageW(Window, Id, CB_GETCURSEL, 0, 0);
	return Index == CB_ERR ? -1 : int(SendDlgItemMessageW(Window, Id, CB_GETITEMDATA, WPARAM(Index), 0));
}

static void AddOption(HWND Window, int Id, const wchar_t* Name, int Index, bool Active)
{
	const LRESULT Row = SendDlgItemMessageW(Window, Id, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(Name));

	if (Row >= 0)
	{
		SendDlgItemMessageW(Window, Id, CB_SETITEMDATA, WPARAM(Row), Index);

		if (Active)
		{
			SendDlgItemMessageW(Window, Id, CB_SETCURSEL, WPARAM(Row), 0);
		}
	}
}

static int GoldInput(HWND Window)
{
	// ES_NUMBER also accepts pasted text. Parse the whole field before narrowing to the save format.
	wchar_t Text[32]{};
	const int Length = GetDlgItemTextW(Window, GoldEdit, Text, int(std::size(Text)));

	if (!Length || Length > 10)
	{
		return -1;
	}

	GameValue Balance = 0;

	for (int Index = 0; Index < Length; ++Index)
	{
		const wchar_t Digit = Text[Index];

		if (Digit < L'0' || Digit > L'9')
		{
			return -1;
		}

		Balance = Balance * 10 + Digit - L'0';
	}

	return Balance <= INT32_MAX ? int(Balance) : -1;
}

void TrainerWindow::Close()
{
	if (Window)
	{
		DestroyWindow(Window);
		Window = nullptr;
	}

	Closing = false;
	Session = nullptr;
	Snapshot.reset();
}

bool TrainerWindow::Handle(MSG& Message)
{
	if (!Window || (Message.hwnd != Window && !IsChild(Window, Message.hwnd)))
	{
		return false;
	}

	if (Message.message == WM_KEYDOWN && Message.wParam == VK_RETURN)
	{
		const int Id = GetDlgCtrlID(Message.hwnd);
		const int Button = Id == AttackEdit || Id == MovementEdit || Id == CastEdit ? ApplySettings
			: Id == RollEdit                                                        ? ApplyRoll
			: (Id >= PowerBase && Id <= StaminaBase) || (Id >= HeroHealthBaseEdit && Id <= HeroShockBaseEdit) ||
				Id == RecoveryEdit
			? SetHeroValues
			: ((Id >= LearnedEdit && Id <= EffectB && Id != CurveList) || Id == ParameterEditFirst ||
				  Id == ParameterEditSecond)
			? ApplySkill
			: Id >= TemplateBase && Id <= TemplatePrice ? ApplyTemplate
			: Id >= AmountFirst && Id <= AmountThird    ? ApplyAttributes
														: 0;

		if (Button || Id == AbilityEdit || Id == PointEdit || Id == SearchEdit || Id == GoldEdit)
		{
			if (Button && !(Message.lParam & (1LL << 30)))
			{
				SendDlgItemMessageW(Window, Button, BM_CLICK, 0, 0);
			}

			return true;
		}
	}

	const bool Handled = IsDialogMessageW(Window, &Message) != FALSE;

	if (Handled && Message.message == WM_KEYDOWN && Message.wParam == VK_TAB)
	{
		RevealFocus();
	}

	return Handled;
}

int TrainerWindow::Layout(int Width, int Height)
{
	if (!Window || Width <= 0 || Height <= 0)
	{
		return Width;
	}

	const int XBar = GetSystemMetrics(SM_CXVSCROLL);
	const int YBar = GetSystemMetrics(SM_CYHSCROLL);
	const int W = std::min(Width, NaturalWidth + (Height < NaturalHeight ? XBar : 0));
	const int H = std::min(Height, NaturalHeight + (Width < NaturalWidth ? YBar : 0));
	const bool Side = Width >= W + 480 + 16;
	const int Left = Side ? Width - W - 8 : (Width - W) / 2;
	const int OldX = GetScrollPos(Window, SB_HORZ);
	const int OldY = GetScrollPos(Window, SB_VERT);
	SetWindowPos(Window, HWND_TOP, Left, (Height - H) / 2, W, H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
	// Either scroll bar can consume the last few pixels needed by the other axis.
	const bool Horizontal = W < NaturalWidth || (H < NaturalHeight && W < NaturalWidth + XBar);
	const bool Vertical = H < NaturalHeight || (Horizontal && H < NaturalHeight + YBar);
	SCROLLINFO Bar{sizeof(SCROLLINFO),
		SIF_RANGE | SIF_PAGE | SIF_POS,
		0,
		NaturalWidth - 1,
		UINT(std::max(1, W - (Vertical ? XBar : 0))),
		OldX};
	SetScrollInfo(Window, SB_HORZ, &Bar, TRUE);
	Bar.nMax = NaturalHeight - 1;
	Bar.nPage = UINT(std::max(1, H - (Horizontal ? YBar : 0)));
	Bar.nPos = OldY;
	SetScrollInfo(Window, SB_VERT, &Bar, TRUE);
	ScrollWindowEx(Window,
		OldX - GetScrollPos(Window, SB_HORZ),
		OldY - GetScrollPos(Window, SB_VERT),
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
	return Side ? Left - 8 : Width;
}

bool TrainerWindow::Start(HWND Parent, Engine& InSession)
{
	if (Window)
	{
		return false;
	}

	Session = &InSession;
	SelectedLocation = -1;
	Snapshot = std::make_unique<TrainerPage>();
	Session->ManageHero(*Snapshot, {});
	Window = CreateDialogParamW(GetModuleHandleW(nullptr),
		MAKEINTRESOURCEW(TrainerDialog),
		Parent,
		TrainerProc,
		reinterpret_cast<LPARAM>(this));

	if (!Window)
	{
		Close();
		return false;
	}

	SetWindowLongPtrW(Window, GWLP_ID, TrainerDialog);
	RECT Size{};
	GetClientRect(Window, &Size);
	NaturalWidth = Size.right;
	NaturalHeight = Size.bottom;
	GetClientRect(Parent, &Size);
	Layout(Size.right, Size.bottom);

	if (IsWindowVisible(Parent))
	{
		SetFocus(GetDlgItem(Window, ShieldBox));
	}

	return true;
}

INT_PTR CALLBACK TrainerWindow::TrainerProc(HWND Handle, UINT Event, WPARAM Param, LPARAM Data)
{
	TrainerWindow* Owner = reinterpret_cast<TrainerWindow*>(GetWindowLongPtrW(Handle, DWLP_USER));

	if (Event == WM_INITDIALOG)
	{
		Owner = reinterpret_cast<TrainerWindow*>(Data);
		SetWindowLongPtrW(Handle, DWLP_USER, Data);
		Owner->Window = Handle;
		Owner->Initialize();
		return TRUE;
	}

	if (!Owner)
	{
		return FALSE;
	}

	if (Event == WM_HSCROLL || Event == WM_VSCROLL)
	{
		const int Axis = Event == WM_HSCROLL ? SB_HORZ : SB_VERT;
		SCROLLINFO Bar{sizeof(SCROLLINFO), SIF_ALL};
		GetScrollInfo(Handle, Axis, &Bar);
		int Target = Bar.nPos;

		switch (LOWORD(Param))
		{
			case SB_LINEUP:
			{
				Target -= 20;
				break;
			}
			case SB_LINEDOWN:
			{
				Target += 20;
				break;
			}
			case SB_PAGEUP:
			{
				Target -= int(Bar.nPage);
				break;
			}
			case SB_PAGEDOWN:
			{
				Target += int(Bar.nPage);
				break;
			}
			case SB_THUMBTRACK:
			{
				Target = Bar.nTrackPos;
				break;
			}
			case SB_THUMBPOSITION:
			{
				Target = Bar.nTrackPos;
				break;
			}
			default:
			{
				return FALSE;
			}
		}

		Owner->Scroll(Axis, Target);
		return TRUE;
	}

	switch (Event)
	{
		case WM_MOUSEWHEEL:
		{
			const int Axis = (GET_KEYSTATE_WPARAM(Param) & MK_SHIFT) ? SB_HORZ : SB_VERT;
			Owner->Scroll(Axis, GetScrollPos(Handle, Axis) - GET_WHEEL_DELTA_WPARAM(Param) * 48 / WHEEL_DELTA);
			return TRUE;
		}
		case WM_ERASEBKGND:
		{
			HDC Draw = reinterpret_cast<HDC>(Param);
			const int Offset = GetScrollPos(Handle, SB_VERT);
			RECT Client{};
			GetClientRect(Handle, &Client);
			FillRect(Draw, &Client, GetSysColorBrush(COLOR_BTNFACE));
			RECT Units{0, 0, 256, 31};
			MapDialogRect(Handle, &Units);
			const RECT Strip{0, -Offset, Client.right, Units.bottom - Offset};
			SetDCBrushColor(Draw, RGB(46, 32, 32));
			FillRect(Draw, &Strip, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
			return TRUE;
		}
		case WM_COMMAND:
		{
			Owner->Command(LOWORD(Param), HIWORD(Param));
			return TRUE;
		}
		case WM_CTLCOLORSTATIC:
		{
			const int Id = GetDlgCtrlID(reinterpret_cast<HWND>(Data));

			if (Id == TrainerHeading || Id == HeroCaption)
			{
				HDC Draw = reinterpret_cast<HDC>(Param);
				SetTextColor(Draw, Id == TrainerHeading ? RGB(255, 204, 126) : RGB(255, 245, 229));
				SetBkColor(Draw, RGB(46, 32, 32));
				SetDCBrushColor(Draw, RGB(46, 32, 32));
				return reinterpret_cast<INT_PTR>(GetStockObject(DC_BRUSH));
			}

			if (Id == GoldCaption || Id == StatusCaption || (Id >= BattleSection && Id <= AffixSection))
			{
				HDC Draw = reinterpret_cast<HDC>(Param);
				SetTextColor(Draw, Id == StatusCaption ? RGB(38, 83, 100) : RGB(126, 60, 24));
				SetBkColor(Draw, GetSysColor(COLOR_BTNFACE));
				return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_BTNFACE));
			}

			return FALSE;
		}
		case WM_CLOSE:
		{
			Owner->Closing = true;
			return TRUE;
		}
		default:
		{
			return FALSE;
		}
	}
}

void TrainerWindow::ChooseAttribute(int Row, int Magnitude)
{
	const int Index = Selected(Window, AttributeFirst + Row);
	const TrainerChoice* Choice =
		Index >= 0 && Index < Snapshot->DescriptorCount ? &Snapshot->Descriptors[Index] : nullptr;
	const bool Numeric = Choice && Choice->Scale;
	EnableWindow(GetDlgItem(Window, AmountFirst + Row), Numeric);

	if (Numeric)
	{
		SetDlgItemInt(Window, AmountFirst + Row, Magnitude < 0 ? Choice->Maximum : Magnitude, FALSE);
		const Wide Range = std::to_wstring(Choice->Minimum) + GameText::RangeInPanel + std::to_wstring(Choice->Maximum);
		SetDlgItemTextW(Window, RangeFirst + Row, Range.c_str());
	}
	else
	{
		SetDlgItemTextW(Window, AmountFirst + Row, L"");
		SetDlgItemTextW(Window,
			RangeFirst + Row,
			Choice ? GameText::TrainerWindowChooseAttributeLine1 : GameText::TrainerWindowChooseAttributeLine2);
	}
}

static void LoadDetails(HWND Window, const TrainerItem* Item)
{
	const std::array<const wchar_t*, 5> Qualities = {GameText::TrainerQualityWhite,
		GameText::TrainerQualityGreen,
		GameText::TrainerQualityBlue,
		GameText::TrainerQualityPurple,
		GameText::TrainerQualityGold};
	const bool HasSet = Item && Item->SetEffect.Index >= 0;

	for (int Id = QualityList; Id <= ApplyDetails; ++Id)
	{
		EnableWindow(GetDlgItem(Window, Id), Item != nullptr);
	}

	for (int Id = SetEffectList; Id <= RestoreSetEffect; ++Id)
	{
		EnableWindow(GetDlgItem(Window, Id), HasSet);
	}

	SendDlgItemMessageW(Window, QualityList, CB_RESETCONTENT, 0, 0);
	const Wide Set = HasSet ? Wide(Item->SetName) + GameText::TrainerSetShared : Wide(GameText::TrainerSetNone);
	SetDlgItemTextW(Window, SetNameLabel, Set.c_str());
	const int Effect = HasSet ? Item->SetEffect.Index : -1;
	const int Row = Effect < 0 ? -1 : Effect >= 108 ? Effect - 108 : Effect + 9;
	SendDlgItemMessageW(Window, SetEffectList, CB_SETCURSEL, Row, 0);
	const bool Numeric = HasSet && Effect < 108;
	const Wide Amount = Numeric ? std::to_wstring(Item->SetEffect.Amount) : L"";
	EnableWindow(GetDlgItem(Window, SetMagnitude), Numeric);
	SetDlgItemTextW(Window, SetMagnitude, Amount.c_str());

	for (int Index = 0; Index < 4; ++Index)
	{
		const Wide Value = Item ? std::to_wstring(Item->Details.Appraisal[Index]) : L"";
		SetDlgItemTextW(Window, AppraisalPower + Index, Value.c_str());
	}

	CheckDlgButton(Window, IdentifiedBox, Item && Item->Details.Identified ? BST_CHECKED : BST_UNCHECKED);

	if (!Item)
	{
		return;
	}

	const int Current = Item->Details.QualityOverride;
	Wide Automatic = GameText::TrainerQualityAuto;

	if (!Current)
	{
		Automatic += L"  ·  ";
		Automatic += Qualities.at(Item->Quality);
	}

	AddOption(Window, QualityList, Automatic.c_str(), 0, !Current);

	for (int Index = 0; Index < int(Qualities.size()); ++Index)
	{
		AddOption(Window, QualityList, Qualities[Index], Index + 1, Current == Index + 1);
	}
}

void TrainerWindow::ChooseItem()
{
	const int Index = Selected(Window, InventoryList);
	const bool Found = Index >= 0 && Index < Snapshot->ItemCount;
	SelectedLocation = Found ? Snapshot->Items[Index].Location : -1;
	LoadDetails(Window, Found ? &Snapshot->Items[Index] : nullptr);
	EnableWindow(GetDlgItem(Window, ApplyAttributes), Found);
	EnableWindow(GetDlgItem(Window, ApplyRoll), Found);
	EnableWindow(GetDlgItem(Window, RollEdit), Found);

	if (Found)
	{
		const TrainerItem& Item = Snapshot->Items[Index];
		SetDlgItemInt(Window, RollEdit, Item.Roll, FALSE);
		const Wide Caption = GameText::TrainerWindowChooseItemLine1 + std::to_wstring(Item.Base) +
			GameText::TrainerWindowChooseItemLine2 + std::to_wstring(Item.Roll) +
			GameText::TrainerWindowChooseItemLine3 + std::to_wstring(Item.Base + Item.Roll);
		SetDlgItemTextW(Window, RollCaption, Caption.c_str());
	}
	else
	{
		SetDlgItemTextW(Window, RollCaption, GameText::TrainerWindowChooseItemLine4);
	}

	for (int Row = 0; Row < 3; ++Row)
	{
		const int Id = AttributeFirst + Row;
		const Affix CurrentAffix = Found ? Snapshot->Items[Index].Attributes[Row] : Affix{};
		EnableWindow(GetDlgItem(Window, Id), Found);
		const int Count = int(SendDlgItemMessageW(Window, Id, CB_GETCOUNT, 0, 0));

		for (int Entry = 0; Entry < Count; ++Entry)
		{
			if (SendDlgItemMessageW(Window, Id, CB_GETITEMDATA, Entry, 0) == CurrentAffix.Index)
			{
				SendDlgItemMessageW(Window, Id, CB_SETCURSEL, Entry, 0);
				break;
			}
		}

		ChooseAttribute(Row, CurrentAffix.Amount);
	}
}

void TrainerWindow::ChooseSkill(bool FollowRank, bool ChangingCurve)
{
	const int Index = Selected(Window, SkillsList);

	if (Index < 0 || Index >= 10)
	{
		return;
	}

	const SkillEntry& Entry = Snapshot->Skills[Index];

	if (FollowRank)
	{
		SendDlgItemMessageW(Window, CurveList, CB_SETCURSEL, std::clamp(Entry.Effective, 1, 23) - 1, 0);
	}

	if (FollowRank || !ChangingCurve)
	{
		for (int Column = 0; Column < 2; ++Column)
		{
			SetDlgItemTextW(Window, ParameterCaptionFirst + Column, L"");
			SetDlgItemTextW(Window, ParameterEditFirst + Column, L"");
			EnableWindow(GetDlgItem(Window, ParameterEditFirst + Column), FALSE);
		}

		for (const SkillParameter& Parameter : SkillEffects::Entries)
		{
			if (Parameter.Skill == Entry.Definition)
			{
				SetDlgItemTextW(Window, ParameterCaptionFirst + Parameter.Column, Parameter.Label);
				SetDlgItemInt(Window, ParameterEditFirst + Parameter.Column, Entry.Rule.Fixed[Parameter.Column], FALSE);
				EnableWindow(GetDlgItem(Window, ParameterEditFirst + Parameter.Column), TRUE);
			}
		}

		SendDlgItemMessageW(Window, PrerequisiteList, CB_RESETCONTENT, 0, 0);
		const int Required = Entry.Rule.Prerequisite;
		AddOption(Window, PrerequisiteList, GameText::TrainerNoPrerequisite, -1, Required == -1);

		for (const SkillEntry& Other : Snapshot->Skills)
		{
			if (Other.Definition != Entry.Definition)
			{
				AddOption(Window, PrerequisiteList, Other.Name, Other.Definition, Required == Other.Definition);
			}
		}

		EnableWindow(GetDlgItem(Window, PrerequisiteRank), Required >= 0);
		const Wide Rank = Required >= 0 ? std::to_wstring(Entry.Rule.PrerequisiteLevel) : L"";
		SetDlgItemTextW(Window, PrerequisiteRank, Rank.c_str());
		SetDlgItemInt(Window, LearnedEdit, Entry.Rank, FALSE);
		SetDlgItemInt(Window, SkillRequirement, Entry.Rule.Level, FALSE);
		SetDlgItemInt(Window, SkillCost, Entry.Rule.Cost, FALSE);
		SetDlgItemInt(Window, SkillGrowthEdit, Entry.Rule.Growth, FALSE);
		SetDlgItemTextW(Window, DescriptionText, Entry.Description);
		SetDlgItemTextW(Window,
			EffectiveText,
			(GameText::TrainerWindowChooseSkillLine1 + std::to_wstring(Entry.Effective)).c_str());
	}

	const int Level = std::clamp(Selected(Window, CurveList), 1, 23);
	SetDlgItemInt(Window, EffectA, Entry.Rule.Curves[0][Level], FALSE);
	const bool Second = Entry.Rule.Channels > 1;
	EnableWindow(GetDlgItem(Window, EffectB), Second);
	SetDlgItemTextW(Window, EffectB, Second ? std::to_wstring(Entry.Rule.Curves[1][Level]).c_str() : L"");
}

void TrainerWindow::ChooseTemplate()
{
	const int Index = Selected(Window, CatalogList);
	const bool Found = Index >= 0 && Index < Snapshot->DefinitionCount;
	EnableWindow(GetDlgItem(Window, ApplyTemplate), Found);
	EnableWindow(GetDlgItem(Window, RestoreTemplate), Found);

	if (!Found)
	{
		SetDlgItemTextW(Window, TemplateInfo, GameText::TrainerWindowChooseTemplateLine1);

		for (int Id = TemplateBase; Id <= TemplatePrice; ++Id)
		{
			SetDlgItemTextW(Window, Id, L"");
		}

		return;
	}

	const TrainerChoice& Choice = Snapshot->Definitions[Index];
	SetDlgItemInt(Window, TemplateBase, Choice.Equipment.Base, FALSE);
	SetDlgItemInt(Window, TemplateLevel, Choice.Equipment.Level, FALSE);
	SetDlgItemInt(Window, TemplatePrice, Choice.Equipment.Price, FALSE);
	SetDlgItemTextW(Window,
		TemplateLabel,
		Choice.Weapon ? GameText::TrainerWindowChooseTemplateLine2 : GameText::TrainerWindowChooseTemplateLine3);
	wchar_t Info[128]{};
	swprintf_s(Info,
		GameText::TrainerWindowChooseTemplateLine4,
		Choice.Original.Base,
		Choice.Original.Level,
		Choice.Original.Price,
		Choice.Step);
	SetDlgItemTextW(Window, TemplateInfo, Info);
}

void TrainerWindow::Command(int Id, int Notice)
{
	if (Id == IDCANCEL)
	{
		Closing = true;
		return;
	}

	if (Closing)
	{
		return;
	}

	if (Id == SearchEdit && Notice == EN_CHANGE)
	{
		Filter();
		return;
	}

	if (Id >= AppraisalPower && Id <= AppraisalStamina && Notice == EN_CHANGE && Number(Window, Id) > 0)
	{
		CheckDlgButton(Window, IdentifiedBox, BST_CHECKED);
		return;
	}

	if (Notice == CBN_SELCHANGE)
	{
		if (Id == SkillsList || Id == CurveList)
		{
			ChooseSkill(Id == SkillsList, Id == CurveList);
		}
		else if (Id == PrerequisiteList)
		{
			const bool Required = Selected(Window, PrerequisiteList) >= 0;
			EnableWindow(GetDlgItem(Window, PrerequisiteRank), Required);

			if (!Required || Number(Window, PrerequisiteRank) < 1)
			{
				SetDlgItemTextW(Window, PrerequisiteRank, Required ? L"1" : L"");
			}
		}
		else if (Id == SetEffectList)
		{
			const int Effect = Selected(Window, Id);

			if (Effect >= 0 && Effect < Snapshot->DescriptorCount)
			{
				const TrainerChoice& Choice = Snapshot->Descriptors[Effect];
				Wide Hint = Choice.Name;
				EnableWindow(GetDlgItem(Window, SetMagnitude), Choice.Scale != 0);

				if (Choice.Scale)
				{
					SetDlgItemInt(Window, SetMagnitude, Choice.Maximum, FALSE);
					Hint += GameText::WideLine1 + std::to_wstring(Choice.Minimum) + GameText::RangeInPanel +
						std::to_wstring(Choice.Maximum);
				}
				else
				{
					SetDlgItemTextW(Window, SetMagnitude, L"");
				}

				SetDlgItemTextW(Window, StatusCaption, Hint.c_str());
			}
		}
		else if (Id == CatalogList)
		{
			ChooseTemplate();
		}
		else if (Id == InventoryList)
		{
			ChooseItem();
		}
		else if (Id >= AttributeFirst && Id <= AttributeThird)
		{
			ChooseAttribute(Id - AttributeFirst, -1);
			const int SelectedKind = Selected(Window, Id);

			if (SelectedKind >= 0)
			{
				SetDlgItemTextW(Window, StatusCaption, Snapshot->Descriptors[SelectedKind].Name);
			}
			else
			{
				SetDlgItemTextW(Window, StatusCaption, GameText::ClearSelectedAffix);
			}
		}

		return;
	}

	if (Notice != BN_CLICKED)
	{
		return;
	}

	if (Id >= CombatTab && Id <= ItemTab)
	{
		ShowPage(Id);
		return;
	}

	TrainerCommand Request;

	if (Id == ApplySettings || Id == ResetSettings)
	{
		Request.Action = TrainerAction::Options;

		if (Id != ResetSettings)
		{
			Request.Options = {int(IsDlgButtonChecked(Window, ShieldBox)),
				int(IsDlgButtonChecked(Window, LethalBox)),
				int(IsDlgButtonChecked(Window, SkillBox)),
				Number(Window, AttackEdit),
				Number(Window, MovementEdit),
				Number(Window, CastEdit)};
		}
	}
	else if (Id == IncreaseAbility || Id == DecreaseAbility || Id == IncreasePoints || Id == DecreasePoints)
	{
		Request.Action =
			Id == IncreasePoints || Id == DecreasePoints ? TrainerAction::Points : TrainerAction::AbilityPoints;
		Request.Amount = Number(Window, Request.Action == TrainerAction::Points ? PointEdit : AbilityEdit);

		if (Request.Amount <= 0)
		{
			SetDlgItemTextW(Window, StatusCaption, GameText::PositivePointAmount);
			return;
		}

		if (Id == DecreasePoints || Id == DecreaseAbility)
		{
			Request.Amount = -Request.Amount;
		}
	}
	else if (Id == IncreaseGold || Id == DecreaseGold || Id == SetBalance)
	{
		const int Amount = GoldInput(Window);

		if (Amount < 0 || (!Amount && Id != SetBalance))
		{
			SetDlgItemTextW(Window, StatusCaption, GameText::InvalidGoldAmount);
			return;
		}

		Request.Action = Id == SetBalance ? TrainerAction::SetGold : TrainerAction::AdjustGold;
		Request.Amount = Id == DecreaseGold ? -Amount : Amount;
	}
	else if (Id == ApplyTemplate || Id == RestoreTemplate)
	{
		Request.Action = Id == ApplyTemplate ? TrainerAction::SetEquipment : TrainerAction::ResetEquipment;
		Request.Definition = Selected(Window, CatalogList);
		Request.Equipment = {
			Number(Window, TemplateBase), Number(Window, TemplateLevel), Number(Window, TemplatePrice, 10000000)};
	}
	else if (Id == ApplySkill || Id == RestoreSkill)
	{
		Request.Action = Id == ApplySkill ? TrainerAction::SetSkill : TrainerAction::ResetSkill;
		Request.Definition = Selected(Window, SkillsList);
		Request.Rank = Number(Window, LearnedEdit);
		Request.CurveLevel = Selected(Window, CurveList);

		for (int Column = 0; Column < 2; ++Column)
		{
			if (IsWindowEnabled(GetDlgItem(Window, ParameterEditFirst + Column)))
			{
				Request.Skill.Fixed[Column] = Number(Window, ParameterEditFirst + Column);
			}
		}

		Request.Skill.Level = Number(Window, SkillRequirement);
		Request.Skill.Prerequisite = Selected(Window, PrerequisiteList);
		Request.Skill.PrerequisiteLevel = Request.Skill.Prerequisite < 0 ? 0 : Number(Window, PrerequisiteRank, 15);
		Request.Skill.Cost = Number(Window, SkillCost);
		Request.Skill.Growth = Number(Window, SkillGrowthEdit);
		Request.Effects = {Number(Window, EffectA), Number(Window, EffectB)};
	}
	else if (Id == ApplyDetails || Id == ApplySetEffect || Id == RestoreSetEffect || Id == ApplyRoll ||
		Id == ApplyAttributes)
	{
		const int Item = Selected(Window, InventoryList);

		if (Item < 0 || Item >= Snapshot->ItemCount)
		{
			return;
		}

		Request.Amount = SelectedLocation;
		Request.Definition = Snapshot->Items[Item].Definition;

		if (Id == ApplyDetails)
		{
			Request.Action = TrainerAction::SetDetails;
			Request.Details.QualityOverride = Selected(Window, QualityList);
			Request.Details.Identified = IsDlgButtonChecked(Window, IdentifiedBox) == BST_CHECKED;

			for (int Index = 0; Index < 4; ++Index)
			{
				Request.Details.Appraisal[Index] = Number(Window, AppraisalPower + Index, 127);
			}
		}
		else if (Id == ApplySetEffect || Id == RestoreSetEffect)
		{
			Request.Action = Id == ApplySetEffect ? TrainerAction::SetBonus : TrainerAction::ResetBonus;
			Request.SetEffect.Index = Selected(Window, SetEffectList);
			Request.SetEffect.Amount =
				IsWindowEnabled(GetDlgItem(Window, SetMagnitude)) ? Number(Window, SetMagnitude) : 0;
		}
		else
		{
			Request.Action = Id == ApplyRoll ? TrainerAction::SetRoll : TrainerAction::Edit;
			Request.Roll = Number(Window, RollEdit);

			for (int Row = 0; Row < 3; ++Row)
			{
				Request.Attributes[Row] = {Selected(Window, AttributeFirst + Row), Number(Window, AmountFirst + Row)};
			}
		}
	}
	else
	{
		switch (Id)
		{
			case RaiseLevel:
			{
				Request.Action = TrainerAction::Level;
				break;
			}
			case GiveItem:
			{
				Request.Action = TrainerAction::Give;
				Request.Definition = Selected(Window, CatalogList);
				break;
			}
			case RestoreHero:
			{
				Request.Action = TrainerAction::ResetHeroBase;
				break;
			}
			case SetHeroValues:
			{
				Request.Action = TrainerAction::SetHeroBase;

				for (int Index = 0; Index < 4; ++Index)
				{
					Request.HeroBase.Attributes[Index] = Number(Window, PowerBase + Index);
				}

				for (size_t Index = 0; Index < Request.HeroBase.Overrides.size(); ++Index)
				{
					if (!ReadHeroValue(Window, HeroHealthBaseEdit + int(Index), Request.HeroBase.Overrides[Index]))
					{
						return;
					}
				}

				if (!ReadHeroValue(Window, RecoveryEdit, Request.HeroBase.Recovery))
				{
					return;
				}

				break;
			}
			case RestoreAllEquipment:
			{
				Request.Action = TrainerAction::ResetAllEquipment;
				break;
			}
			case RestoreAllSkills:
			{
				Request.Action = TrainerAction::ResetAllSkills;
				break;
			}
			default:
			{
				return;
			}
		}
	}

	Submit(Request);
}

void TrainerWindow::Filter()
{
	const int Previous = Selected(Window, CatalogList);
	wchar_t Query[64]{};
	GetDlgItemTextW(Window, SearchEdit, Query, int(std::size(Query)));
	SendDlgItemMessageW(Window, CatalogList, CB_RESETCONTENT, 0, 0);
	bool First = true;

	for (int Index = 0; Index < Snapshot->DefinitionCount; ++Index)
	{
		const wchar_t* Name = Snapshot->Definitions[Index].Name;

		if (Name[0] && wcsstr(Name, Query))
		{
			AddOption(Window, CatalogList, Name, Index, First || Index == Previous);
			First = false;
		}
	}

	EnableWindow(GetDlgItem(Window, GiveItem), !First);
	ChooseTemplate();
}

// A single-line edit aligns its text to the top of the client area. Center its
// measured line and borders within the same row used by the static controls.
static void AlignInputs(HWND Window)
{
	HDC Context = GetDC(Window);
	const HFONT Font = reinterpret_cast<HFONT>(SendMessageW(Window, WM_GETFONT, 0, 0));
	const HGDIOBJ Previous = SelectObject(Context, Font);
	TEXTMETRICW Metrics{};
	GetTextMetricsW(Context, &Metrics);
	SelectObject(Context, Previous);
	ReleaseDC(Window, Context);

	for (HWND Child = GetWindow(Window, GW_CHILD); Child; Child = GetWindow(Child, GW_HWNDNEXT))
	{
		wchar_t Name[32]{};
		GetClassNameW(Child, Name, int(std::size(Name)));

		if (_wcsicmp(Name, L"Edit") != 0)
		{
			continue;
		}

		RECT Box{};
		RECT Client{};
		GetWindowRect(Child, &Box);
		MapWindowPoints(nullptr, Window, reinterpret_cast<POINT*>(&Box), 2);
		GetClientRect(Child, &Client);
		const int Padding = std::max(0, int(Client.bottom - Metrics.tmHeight));
		SetWindowPos(Child,
			nullptr,
			Box.left,
			Box.top + Padding / 2,
			Box.right - Box.left,
			Box.bottom - Box.top - Padding,
			SWP_NOACTIVATE | SWP_NOZORDER);
	}
}

void TrainerWindow::Initialize()
{
	AlignInputs(Window);
	SendDlgItemMessageW(Window, SetEffectList, CB_SETDROPPEDWIDTH, 540, 0);
	SendDlgItemMessageW(Window, PrerequisiteList, CB_SETDROPPEDWIDTH, 170, 0);

	for (int Effect = 108; Effect <= 116 && Effect < Snapshot->DescriptorCount; ++Effect)
	{
		AddOption(Window, SetEffectList, Snapshot->Descriptors[Effect].Name, Effect, false);
	}

	for (int Effect = 0; Effect < Snapshot->DescriptorCount; ++Effect)
	{
		const TrainerChoice& Choice = Snapshot->Descriptors[Effect];

		if (Choice.Scale)
		{
			AddOption(Window, SetEffectList, Choice.Name, Effect, false);
		}
	}

	SendDlgItemMessageW(Window, SearchEdit, EM_SETLIMITTEXT, 60, 0);
	SendDlgItemMessageW(Window, PointEdit, EM_SETLIMITTEXT, 5, 0);
	SetDlgItemInt(Window, PointEdit, 1, FALSE);
	SendDlgItemMessageW(Window, GoldEdit, EM_SETLIMITTEXT, 30, 0);
	SetDlgItemInt(Window, GoldEdit, 1000, FALSE);
	SendDlgItemMessageW(Window, CatalogList, CB_SETDROPPEDWIDTH, 420, 0);

	for (int Row = 0; Row < 3; ++Row)
	{
		const int Id = AttributeFirst + Row;
		SendDlgItemMessageW(Window, Id, CB_SETDROPPEDWIDTH, 500, 0);
		AddOption(Window, Id, GameText::TrainerWindowInitializeLine1, -1, true);

		for (int Index = 0; Index < Snapshot->DescriptorCount; ++Index)
		{
			const TrainerChoice& Entry = Snapshot->Descriptors[Index];

			if (Entry.Name[0])
			{
				AddOption(Window, Id, Entry.Name, Index, false);
			}
		}
	}

	SetDlgItemInt(Window, AbilityEdit, 1, FALSE);

	for (int Tab = HeroTab; Tab <= ItemTab; ++Tab)
	{
		EnableWindow(GetDlgItem(Window, Tab), Snapshot->Level > 0);
	}

	if (Snapshot->Level)
	{
		for (int Index = 0; Index < 10; ++Index)
		{
			AddOption(Window, SkillsList, Snapshot->Skills[Index].Name, Index, Index == 0);
		}

		for (int Level = 1; Level <= 23; ++Level)
		{
			AddOption(Window, CurveList, std::to_wstring(Level).c_str(), Level, Level == 1);
		}
	}

	Filter();
	Load(TrainerAction::Refresh);
	ShowPage(CombatTab);
	SetDlgItemTextW(Window, StatusCaption, Snapshot->Status);
}

void TrainerWindow::Load(TrainerAction Action)
{
	const TrainerPage& Page = *Snapshot;
	SetDlgItemTextW(Window, HeroCaption, Page.Hero);
	SetDlgItemTextW(Window, StatusCaption, Page.Status);

	const Wide Coins =
		Page.Level ? GameText::TrainerWindowLoadLine1 + std::to_wstring(Page.Gold) : GameText::TrainerWindowLoadLine2;
	SetDlgItemTextW(Window, GoldCaption, Coins.c_str());

	for (int Id = GoldEdit; Id <= SetBalance; ++Id)
	{
		EnableWindow(GetDlgItem(Window, Id), Page.Level > 0);
	}

	if (Action == TrainerAction::Refresh || Action == TrainerAction::Options)
	{
		const TrainerOptions& Options = Page.Options;
		CheckDlgButton(Window, ShieldBox, Options.Invulnerable);
		CheckDlgButton(Window, LethalBox, Options.Lethal);
		CheckDlgButton(Window, SkillBox, Options.FreeSkills);
		SetDlgItemInt(Window, AttackEdit, Options.AttackBonus, FALSE);
		SetDlgItemInt(Window, MovementEdit, Options.MovementBonus, FALSE);
		SetDlgItemInt(Window, CastEdit, Options.CastBonus, FALSE);
	}

	for (int Id = PointEdit; Id <= InventoryList; ++Id)
	{
		if (Id != GiveItem)
		{
			EnableWindow(GetDlgItem(Window, Id), Page.Level > 0);
		}
	}

	EnableWindow(GetDlgItem(Window, RaiseLevel), Page.Level > 0 && Page.Level < 99);

	for (int Id = AbilityEdit; Id <= DecreaseAbility; ++Id)
	{
		EnableWindow(GetDlgItem(Window, Id), Page.Level > 0);
	}

	if (Page.Level)
	{
		for (int Index = 0; Index < 4; ++Index)
		{
			SetDlgItemInt(Window, PowerBase + Index, Page.HeroBase.Attributes[Index], FALSE);
			const int First = PowerSpentText + Index * 4;
			const int Total =
				Page.HeroBase.Attributes[Index] + Page.Allocated[Index] + Page.Worn[Index] + Page.Passive[Index];
			SetDlgItemInt(Window, First, Page.Allocated[Index], TRUE);
			SetDlgItemInt(Window, First + 1, Page.Worn[Index], TRUE);
			SetDlgItemInt(Window, First + 2, Page.Passive[Index], TRUE);
			SetDlgItemInt(Window, First + 3, Total, TRUE);
		}

		for (int Index = 0; Index < 9; ++Index)
		{
			const int Override = Page.HeroBase.Overrides[Index];
			SetDlgItemTextW(Window, HeroHealthBaseEdit + Index, Override < 0 ? L"" : std::to_wstring(Override).c_str());
			const Wide Summary =
				std::to_wstring(Page.Bases[Index]) + GameText::ComparisonArrow + std::to_wstring(Page.Totals[Index]);
			SetDlgItemTextW(Window, HeroHealthOutput + Index, Summary.c_str());
		}

		const std::array<const wchar_t*, 3> Labels = {
			GameText::RageRecovery, GameText::EnergyRecovery, GameText::ManaRecovery};
		SetDlgItemTextW(Window, RecoveryCaption, Labels.at(Page.Profession));
		const int Recovery = Page.HeroBase.Recovery;
		SetDlgItemTextW(Window, RecoveryEdit, Recovery < 0 ? L"" : std::to_wstring(Recovery).c_str());
		const Wide Amount = std::format(L"{:.2f}", Page.Recovery);
		const Wide Rate = (Amount.ends_with(L".00") ? Amount.substr(0, Amount.size() - 3) : Amount) +
			(Page.Profession == 0 ? GameText::PerAttackHit : GameText::PerSecond);
		SetDlgItemTextW(Window, RecoveryOutput, Rate.c_str());

		if (Action == TrainerAction::SetEquipment || Action == TrainerAction::ResetEquipment ||
			Action == TrainerAction::ResetAllEquipment)
		{
			Filter();
		}

		ChooseSkill(Action != TrainerAction::SetSkill && Action != TrainerAction::ResetSkill);
	}

	if (Action == TrainerAction::Refresh || Action == TrainerAction::Give || Action == TrainerAction::Edit ||
		Action == TrainerAction::SetRoll || Action == TrainerAction::SetEquipment ||
		Action == TrainerAction::ResetEquipment || Action == TrainerAction::ResetAllEquipment ||
		Action == TrainerAction::SetDetails || Action == TrainerAction::SetBonus || Action == TrainerAction::ResetBonus)
	{
		// A new item may have filled a gap on any unlocked page. Select its actual slot.
		if (Action == TrainerAction::Give)
		{
			for (int Index = 0; Index < Page.ItemCount; ++Index)
			{
				const int Location = Page.Items[Index].Location;

				if (!Locations[Location])
				{
					SelectedLocation = Location;
					break;
				}
			}
		}

		Locations.fill(false);
		SendDlgItemMessageW(Window, InventoryList, CB_RESETCONTENT, 0, 0);

		for (int Index = 0; Index < Page.ItemCount; ++Index)
		{
			const TrainerItem& Entry = Page.Items[Index];
			Locations[Entry.Location] = true;
			AddOption(Window, InventoryList, Entry.Name, Index, Index == 0 || Entry.Location == SelectedLocation);
		}

		ChooseItem();
	}
}

void TrainerWindow::RevealFocus()
{
	HWND Focus = GetFocus();

	if (!IsChild(Window, Focus))
	{
		return;
	}

	RECT Box{}, Client{};
	GetWindowRect(Focus, &Box);
	MapWindowPoints(nullptr, Window, reinterpret_cast<POINT*>(&Box), 2);
	GetClientRect(Window, &Client);
	const int DX = Box.left < 0 ? Box.left : std::max(0L, Box.right - Client.right);
	const int DY = Box.top < 0 ? Box.top : std::max(0L, Box.bottom - Client.bottom);
	Scroll(SB_HORZ, GetScrollPos(Window, SB_HORZ) + DX);
	Scroll(SB_VERT, GetScrollPos(Window, SB_VERT) + DY);
}

void TrainerWindow::Scroll(int Axis, int Position)
{
	const int Previous = GetScrollPos(Window, Axis);
	SetScrollPos(Window, Axis, Position, TRUE);
	const int Shift = Previous - GetScrollPos(Window, Axis);

	if (Shift)
	{
		ScrollWindowEx(Window,
			Axis == SB_HORZ ? Shift : 0,
			Axis == SB_VERT ? Shift : 0,
			nullptr,
			nullptr,
			nullptr,
			nullptr,
			SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
	}
}

void TrainerWindow::ShowPage(int Tab)
{
	CheckRadioButton(Window, CombatTab, ItemTab, Tab);
	wchar_t Heading[48]{};
	GetDlgItemTextW(Window, Tab, Heading, int(std::size(Heading)));
	const Wide Title = Wide(GameText::TrainerCaption1) + GameText::TitleDivider + Heading;
	SetDlgItemTextW(Window, TrainerHeading, Title.c_str());
	const std::array<const wchar_t*, 3> RecoveryHints = {
		GameText::RagePageHint, GameText::EnergyPageHint, GameText::ManaPageHint};
	const std::array<const wchar_t*, 5> Guidance = {GameText::CombatPageHint,
		RecoveryHints.at(Snapshot->Profession),
		GameText::SkillsPageHint,
		GameText::EquipmentPageHint,
		GameText::InventoryPageHint};

	if (Snapshot->Level)
	{
		SetDlgItemTextW(Window, StatusCaption, Guidance.at(Tab - CombatTab));
	}
	// Each page starts at its heading in dialog tab order. Include its non-interactive labels.
	int Section = 0;

	for (HWND Child = GetWindow(Window, GW_CHILD); Child; Child = GetWindow(Child, GW_HWNDNEXT))
	{
		const int Id = GetDlgCtrlID(Child);

		if (Id == BattleSection)
		{
			Section = CombatTab;
		}

		if (Id == HeroSection)
		{
			Section = HeroTab;
		}

		if (Id == SkillSection)
		{
			Section = SkillsTab;
		}

		if (Id == ItemSection)
		{
			Section = CatalogTab;
		}

		if (Id == AffixSection)
		{
			Section = ItemTab;
		}

		if (Id == StatusCaption)
		{
			break;
		}

		if (Section)
		{
			ShowWindow(Child, Tab == Section ? SW_SHOWNA : SW_HIDE);
		}
	}

	InvalidateRect(Window, nullptr, TRUE);
}

void TrainerWindow::Submit(const TrainerCommand& Request)
{
	Session->ManageHero(*Snapshot, Request);
	Load(Request.Action);
}
