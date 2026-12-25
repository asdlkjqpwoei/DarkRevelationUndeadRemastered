#pragma once
#include "Engine.h"
#include <windows.h>

class TrainerWindow
{
	public:
		inline bool Open() const { return Window != nullptr; }

		inline bool WantsClose() const { return Closing; }

		void Close();
		bool Handle(MSG& Message);
		int Layout(int Width, int Height);
		bool Start(HWND Parent, Engine& InSession);

	protected:
		static INT_PTR CALLBACK TrainerProc(HWND Window, UINT Event, WPARAM Param, LPARAM Data);

		void ChooseAttribute(int Row, int Magnitude);
		void ChooseItem();
		void ChooseSkill(bool FollowRank, bool ChangingCurve = false);
		void ChooseTemplate();
		void Command(int Id, int Notice);
		void Filter();
		void Initialize();
		void Load(TrainerAction Action);
		void RevealFocus();
		void Scroll(int Axis, int Position);
		void ShowPage(int Tab);
		void Submit(const TrainerCommand& Request);

	private:
		HWND Window = nullptr;
		Engine* Session = nullptr;
		std::unique_ptr<TrainerPage> Snapshot;
		int NaturalWidth = 0;
		int NaturalHeight = 0;
		bool Closing = false;
		int SelectedLocation = -1;
		std::array<bool, 69> Locations{};
};
