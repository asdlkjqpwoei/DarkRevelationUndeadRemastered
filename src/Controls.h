#pragma once
#include "Engine.h"

enum ActionCode : int
{
	Up = -1,
	Down = -2,
	Left = -3,
	Right = -4,
	Attack = -5,
	Confirm = -6,
	Back = -7,
	FastForward = -8,
	Skip = -9,
	Hash = 35,
	Star = 42,
	Digit0 = 48,
	Digit1,
	Digit2,
	Digit3,
	Digit4,
	Digit5,
	Digit6,
	Digit7,
	Digit8,
	Digit9,
	Pause = 200,
	Mute,
	GameSpeed,
	OpenTrainer
};

class Controls
{
	public:
		Wide Hint(int Code, bool Controller) const;
		int Lookup(int Source, bool Story) const;

		bool Load(const Path& File);
		void Parse(const std::string& Document);

	protected:
		static int SourceId(Text Token);
		static Text Trim(Text Token);

	private:
		std::map<int, Wide> KeyboardNames;
		std::map<int, Wide> PadNames;
		std::map<int, int> Normal;
		std::map<int, int> StoryKeys;
};
