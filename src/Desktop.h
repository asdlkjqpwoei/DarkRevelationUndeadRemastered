#pragma once
#include "Controls.h"
#include "MidiPlayer.h"
#include "Presentation.h"
#include "TrainerWindow.h"
#include <windows.h>
#include <set>
#include <xinput.h>

struct PadModifier
{
	bool Held = false;
	bool Used = false;
};

class Desktop
{
	public:
		explicit Desktop(bool Automated);
		~Desktop();

		inline const Path& Folder() const { return Directory; }

		inline bool Testing() const { return Test; }

		void Audio(const Bytes* Data, int Loops);
		void Log(const Wide& Message);
		void Present(Engine& Session, int Frame);
		int Run(const Wide& Command);
		void Wait(int Delay);

	protected:
		static LRESULT CALLBACK WindowProc(HWND Window, UINT Event, WPARAM W, LPARAM L);

		void ApplyController(const XINPUT_GAMEPAD& Pad);
		void Capture(const Bitmap& FrameBitmap, int Number);
		void CheckMenu(Engine& Session, int Frame);
		void CheckShop(Engine& Session, int Frame);
		void CycleSpeed();
		void Draw(HDC Context);
		void HandleModifier(PadModifier& State, int Source, bool Held, bool FaceDown);
		void Input(Engine& Session);
		void Layout();
		void MeasureDisplay(int Frame);
		void OpenWindow(bool Visible);
		void PollController();
		void ProcessMessage(MSG& Message);
		void Pump();
		void ReadDisplay();
		void ReleaseBuffer();
		void Render(HDC Context, int Width, int Height);
		void ResetTiming();

		void Queue(int Source, int Code, bool IsDown);
		void Route(int Source, bool IsDown);
		void SampleFrame(Engine& Session, int Number);
		void SaveDisplay();
		void Script(Engine& Session, int Frame);
		void TestControls();
		void TestDisplay();
		void TestIntro(Engine& Session, int Frame);
		void TestMenus();
		void ToggleMute();
		void TogglePause();
		void ToggleTrainer();
		void UpdateTitle();

	private:
		friend class Engine;
		bool Test;
		Presentation Video;
		ViewMode Mode = ViewMode::Detailed;
		int RenderScale = 2;
		HDC BufferContext = nullptr;
		HBITMAP BufferBitmap = nullptr;
		HGDIOBJ PreviousBitmap = nullptr;
		SIZE BufferSize{};
		bool ControllerHints = false;
		LPARAM MouseLocation = -1;
		std::set<int> HeldSources;
		int SpeedIndex = 0;
		bool Timing = false;
		bool Transition = false;
		bool Preview = false;
		bool VerifyDisplay = false;
		bool HighResolutionTimer = false;
		bool RestartClock = true;
		int MotionFrames = 0;
		int PoseFrames = 0;
		int IntermediateFrames = 0;
		int DisplayFrames = 0;
		std::chrono::steady_clock::time_point Refresh;
		std::chrono::steady_clock::time_point TimingStart;
		Path Directory;
		std::ofstream Trace;
		std::ofstream Measurements;
		ULONG_PTR Gdi = 0;
		HWND Window = nullptr;
		HFONT Normal = nullptr;
		HFONT Heading = nullptr;
		Engine* Active = nullptr;
		std::map<int, int> Pressed;
		std::set<int> Previous;
		std::set<int> Pulses;
		RECT Area{};
		Controls Bindings;
		bool Story = false;
		bool Connected = false;
		bool Paused = false;
		bool Closed = false;
		bool Muted = false;
		bool Dump = false;
		bool IntroTest = false;
		bool HunterTest = false;
		bool TrainerTest = false;
		bool ResumeAfterTrainer = false;
		TrainerWindow Panel;
		bool SeenPixels = false;
		PadModifier BackButton;
		PadModifier Trigger;
		MidiPlayer Music;
		int MaxFrames = 1370;
		int MenuPass = 0;
		int LastFrame = 0;
		int Changes = 0;
		int PixelHash = 0;
		std::map<int, int> Steps;
		std::chrono::steady_clock::time_point Tick;
};
