#include "GameText.h"
#include "Controls.h"
#include <windows.h>
#include <sstream>
#include <set>

Wide Controls::Hint(int Code, bool Controller) const
{
	if (Controller && PadNames.contains(Code))
	{
		return PadNames.at(Code);
	}

	if (KeyboardNames.contains(Code))
	{
		return KeyboardNames.at(Code);
	}

	return PadNames.contains(Code) ? PadNames.at(Code) : GameText::BindingMissing;
}

int Controls::Lookup(int Source, bool Story) const
{
	if (Story && StoryKeys.contains(Source))
	{
		return StoryKeys.at(Source);
	}

	return Normal.contains(Source) ? Normal.at(Source) : 0;
}

bool Controls::Load(const Path& File)
{
	HRSRC Resource = FindResourceW(nullptr, MAKEINTRESOURCEW(103), RT_RCDATA);
	HGLOBAL Loaded = LoadResource(nullptr, Resource);

	if (!Loaded)
	{
		throw std::runtime_error(Diagnostic::MissingControls);
	}

	std::string Defaults(static_cast<const char*>(LockResource(Loaded)), SizeofResource(nullptr, Resource));
	Parse(Defaults);

	if (!std::filesystem::exists(File))
	{
		std::ofstream Output(File, std::ios::binary);
		return bool(Output << Defaults);
	}

	std::ifstream Input(File, std::ios::binary);

	if (!Input || std::filesystem::file_size(File) > 65536)
	{
		return false;
	}

	std::ostringstream Contents;
	Contents << Input.rdbuf();

	try
	{
		Parse(Contents.str());
		return true;
	}

	catch (const std::invalid_argument&)
	{
		return false;
	}
}

// Accept the flat YAML mapping used by Controls.yaml. Commit only a complete, conflict-free profile.
void Controls::Parse(const std::string& Document)
{
	static const std::map<Text, int> Actions = {{"Attack", Attack},
		{"Confirm", Confirm},
		{"Back", Back},
		{"FastForward", FastForward},
		{"Skip", Skip},
		{"Up", Up},
		{"Down", Down},
		{"Left", Left},
		{"Right", Right},
		{"Digit0", Digit0},
		{"Digit1", Digit1},
		{"Digit2", Digit2},
		{"Digit3", Digit3},
		{"Digit4", Digit4},
		{"Digit5", Digit5},
		{"Digit6", Digit6},
		{"Digit7", Digit7},
		{"Digit8", Digit8},
		{"Digit9", Digit9},
		{"Star", Star},
		{"Hash", Hash},
		{"Pause", Pause},
		{"Mute", Mute},
		{"GameSpeed", GameSpeed},
		{"Trainer", OpenTrainer}};
	Controls Parsed;
	const bool LegacyProfile = Document.find("DisplayMode:") != std::string::npos ||
		Document.find("Fullscreen:") != std::string::npos || Document.find("Trainer:") == std::string::npos;
	std::set<int> Assigned;
	std::istringstream Stream(Document.starts_with("\xEF\xBB\xBF") ? Document.substr(3) : Document);
	std::string Line;

	while (std::getline(Stream, Line))
	{
		Text Row = Trim(Text(Line).substr(0, Line.find('#')));

		if (Row.empty())
		{
			continue;
		}

		size_t Break = Row.find(':');
		Text Name = Trim(Row.substr(0, Break));

		// Older profiles may contain obsolete display or reward shortcuts.
		if (Name == "DisplayMode" || Name == "Fullscreen" || Name == "Reward1" || Name == "Reward2" ||
			Name == "Reward3" || Name == "Reward4")
		{
			continue;
		}

		if (Break == Text::npos || !Actions.contains(Name))
		{
			throw std::invalid_argument(Diagnostic::UnknownAction);
		}

		int Action = Actions.at(Name);
		Text List = Trim(Row.substr(Break + 1));

		if (!List.starts_with('[') || !List.ends_with(']') || !Assigned.insert(Action).second)
		{
			throw std::invalid_argument(Diagnostic::ExpectedOneListPerAction);
		}

		std::map<int, int>& Layer = Action == FastForward || Action == Skip ? Parsed.StoryKeys : Parsed.Normal;
		List = Trim(List.substr(1, List.size() - 2));

		while (!List.empty())
		{
			size_t Comma = List.find(',');
			Text Key = Trim(List.substr(0, Comma));
			// Preserve a remapped profile, including explicitly unbound actions.
			if (LegacyProfile && Action == GameSpeed && Key == "F3")
			{
				Key = "1";
			}

			if (LegacyProfile && Action == OpenTrainer && Key == "F9")
			{
				Key = "2";
			}

			int Source = SourceId(Key);
			const bool LegacyTwo = Action == Digit2 && Source == '2' && LegacyProfile;

			if (LegacyTwo)
			{
				List = Comma == Text::npos ? Text{} : Trim(List.substr(Comma + 1));
				continue;
			}

			Wide Label(Key.begin(), Key.end());

			if (Source >= 400)
			{
				Label.erase(0, 3);

				if (Source <= 403)
				{
					Label = GameText::DpadPrefix + Wide(1, GameText::DirectionNames[Source - 400]);
				}

				Parsed.PadNames.try_emplace(Action, Label);
			}
			else
			{
				if (Source == VK_OEM_4 || Source == VK_OEM_6)
				{
					Label = Source == VK_OEM_4 ? GameText::LeftBracket : GameText::RightBracket;
				}

				Parsed.KeyboardNames.try_emplace(Action, Label);
			}

			if (!Source || !Layer.emplace(Source, Action).second)
			{
				throw std::invalid_argument(Diagnostic::UnknownOrConflictingBinding);
			}

			List = Comma == Text::npos ? Text{} : Trim(List.substr(Comma + 1));
		}
	}

	// Preserve existing profiles. Explicit empty lists disable a shortcut and earlier bindings take priority.
	const std::array<std::pair<int, int>, 2> Optional = {{{GameSpeed, '1'}, {OpenTrainer, '2'}}};

	for (const std::pair<int, int>& Binding : Optional)
	{
		if (Assigned.insert(Binding.first).second && !Parsed.StoryKeys.contains(Binding.second))
		{
			if (Parsed.Normal.emplace(Binding.second, Binding.first).second)
			{
				Parsed.KeyboardNames.emplace(Binding.first, Wide(1, wchar_t(Binding.second)));
			}
		}
	}

	if (Assigned.size() != Actions.size())
	{
		throw std::invalid_argument(Diagnostic::IncompleteControls);
	}

	*this = std::move(Parsed);
}

int Controls::SourceId(Text Token)
{
	if (Token.size() == 1 && ((Token[0] >= 'A' && Token[0] <= 'Z') || (Token[0] >= '0' && Token[0] <= '9')))
	{
		return Token[0];
	}

	if (Token.size() == 4 && Token.starts_with("Num") && Token[3] >= '0' && Token[3] <= '9')
	{
		return VK_NUMPAD0 + Token[3] - '0';
	}

	for (int Index = 0; Index < 12; ++Index)
	{
		if (Token == "F" + std::to_string(Index + 1))
		{
			return VK_F1 + Index;
		}
	}

	static const std::map<Text, int> Sources = {{"Enter", VK_RETURN},
		{"Esc", VK_ESCAPE},
		{"Space", VK_SPACE},
		{"Tab", VK_TAB},
		{"Backspace", VK_BACK},
		{"Shift", VK_SHIFT},
		{"Ctrl", VK_CONTROL},
		{"Pause", VK_PAUSE},
		{"LeftBracket", VK_OEM_4},
		{"RightBracket", VK_OEM_6},
		{"Up", VK_UP},
		{"Down", VK_DOWN},
		{"Left", VK_LEFT},
		{"Right", VK_RIGHT},
		{"PadUp", 400},
		{"PadDown", 401},
		{"PadLeft", 402},
		{"PadRight", 403},
		{"PadStart", 404},
		{"PadBack", 405},
		{"PadLS", 406},
		{"PadRS", 407},
		{"PadLB", 408},
		{"PadRB", 409},
		{"PadA", 412},
		{"PadB", 413},
		{"PadX", 414},
		{"PadY", 415},
		{"PadLT", 420},
		{"PadRT", 421},
		{"PadLeftUp", 426},
		{"PadLeftDown", 427},
		{"PadLeftLeft", 428},
		{"PadLeftRight", 429},
		{"PadRightUp", 431},
		{"PadRightDown", 432},
		{"PadRightLeft", 433},
		{"PadRightRight", 434},
		{"PadBack+A", 440},
		{"PadBack+B", 441},
		{"PadBack+X", 442},
		{"PadBack+Y", 443},
		{"PadLT+A", 444},
		{"PadLT+B", 445},
		{"PadLT+X", 446},
		{"PadLT+Y", 447}};
	return Sources.contains(Token) ? Sources.at(Token) : 0;
}

Text Controls::Trim(Text Token)
{
	size_t First = Token.find_first_not_of(" \t\r\n");
	return First == Text::npos ? Text{} : Token.substr(First, Token.find_last_not_of(" \t\r\n") - First + 1);
}
