#include "Desktop.h"
#include "TrainerIds.h"
#include <objidl.h>
#include <gdiplus.h>
#include <xinput.h>
#include <sstream>
#include <cstdlib>
#include <mmsystem.h>

static constexpr std::array<int, 4> SpeedPercent = Gameplay::SpeedPercent;

static constexpr int ClientWidth = 480;
static constexpr int ClientHeight = 640;

static Wide FromUtf8(const char* Message)
{
	int Size = MultiByteToWideChar(CP_UTF8, 0, Message, -1, nullptr, 0);
	Wide Result(Size, L'\0');

	if (Size)
	{
		MultiByteToWideChar(CP_UTF8, 0, Message, -1, Result.data(), Size);
	}

	if (!Result.empty())
	{
		Result.pop_back();
	}

	return Result;
}

static void PanelFill(HDC Context, const RECT& Bounds, COLORREF Color)
{
	SetDCBrushColor(Context, Color);
	FillRect(Context, &Bounds, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

static void PanelText(
	HDC Context, const RECT& Bounds, const wchar_t* Caption, HFONT Font, COLORREF Color, UINT Align = DT_CENTER)
{
	RECT Copy = Bounds;
	SelectObject(Context, Font);
	SetTextColor(Context, Color);
	DrawTextW(Context, Caption, -1, &Copy, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | Align);
}

static HFONT PanelFont(int Height, int Weight)
{
	return CreateFontW(-Height,
		0,
		0,
		0,
		Weight,
		FALSE,
		FALSE,
		FALSE,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		CLEARTYPE_QUALITY,
		DEFAULT_PITCH,
		GameText::SystemTypeface);
}

// Encoded record names can add over 200 characters to the directory path.
static Path StorageDirectory(const Path& Folder)
{
	const Wide Normal = std::filesystem::absolute(Folder).lexically_normal().wstring();

	if (Normal.starts_with(L"\\\\?\\") || Normal.starts_with(L"\\\\.\\"))
	{
		return Normal;
	}

	if (Normal.starts_with(L"\\\\"))
	{
		return L"\\\\?\\UNC\\" + Normal.substr(2);
	}

	return L"\\\\?\\" + Normal;
}

static Path DataDirectory(bool Automated)
{
	if (Automated)
	{
		return StorageDirectory(std::filesystem::current_path() /
			(Wide(Game.Project) + L"-Test-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
				std::to_wstring(GetTickCount64())));
	}

	Wide Module(MAX_PATH, L'\0');

	for (;;)
	{
		const DWORD Count = GetModuleFileNameW(nullptr, Module.data(), static_cast<DWORD>(Module.size()));

		if (!Count)
		{
			throw std::runtime_error(Diagnostic::ExecutablePathUnavailable);
		}

		if (Count < Module.size())
		{
			Module.resize(Count);
			return StorageDirectory(Path(Module).parent_path());
		}

		Module.resize(Module.size() * 2);
	}
}

Desktop::Desktop(bool Automated) : Test(Automated), Directory(DataDirectory(Automated))
{
	if (Test)
	{
		std::filesystem::create_directories(Directory);
	}

	Trace.open(Directory / L"Runtime.log", std::ios::binary | std::ios::trunc);
	Gdiplus::GdiplusStartupInput Options;

	if (Gdiplus::GdiplusStartup(&Gdi, &Options, nullptr) != Gdiplus::Ok)
	{
		throw std::runtime_error(Diagnostic::GdiStartupFailed);
	}

	if (!Bindings.Load(Directory / L"Controls.yaml"))
	{
		Log(GameText::ControlsFallback);
	}

	if (!Test)
	{
		ReadDisplay();
		HighResolutionTimer = timeBeginPeriod(1) == TIMERR_NOERROR;
	}

	Tick = std::chrono::steady_clock::now();
}

Desktop::~Desktop()
{
	Panel.Close();
	Audio(nullptr, 0);
	ReleaseBuffer();

	if (Window)
	{
		DestroyWindow(Window);
	}

	if (Normal)
	{
		DeleteObject(Normal);
	}

	if (Heading)
	{
		DeleteObject(Heading);
	}

	if (HighResolutionTimer)
	{
		timeEndPeriod(1);
	}

	Gdiplus::GdiplusShutdown(Gdi);
}

void Desktop::Audio(const Bytes* Data, int Loops)
{
	if (Test)
	{
		return;
	}

	if (!Data)
	{
		Music.Stop();
	}
	else if (!Music.Play(*Data, Loops, Muted || Paused))
	{
		Log(GameText::DesktopAudioLine1);
	}
}

void Desktop::Log(const Wide& Message)
{
	int Size = WideCharToMultiByte(CP_UTF8, 0, Message.data(), int(Message.size()), nullptr, 0, nullptr, nullptr);
	std::string Buffer(Size, ' ');

	if (Size)
	{
		WideCharToMultiByte(CP_UTF8, 0, Message.data(), int(Message.size()), Buffer.data(), Size, nullptr, nullptr);
	}

	Trace << LastFrame << " " << Buffer << std::endl;
}

void Desktop::Present(Engine& Session, int Frame)
{
	LastFrame = Frame;
	Story = Session.InStory();

	if (Test)
	{
		if (Preview || VerifyDisplay)
		{
			MeasureDisplay(Frame);
		}

		if (!Timing && Measurements.is_open() && Frame > 1)
		{
			SampleFrame(Session, Frame);
		}

		Script(Session, Frame);

		if (!Timing && Measurements.is_open())
		{
			Tick = std::chrono::steady_clock::now();
		}

		return;
	}

	Pump();
}

int Desktop::Run(const Wide& Command)
{
	Engine Session(*this);
	Active = &Session;
	try
	{
		if (Command == L"--art")
		{
			OpenWindow(false);
			Session.ExerciseRendering();
			return 0;
		}

		if (Command == L"--menus")
		{
			TestMenus();
			return 0;
		}

		if (Command == L"--test")
		{
			const Path GameDirectory = DataDirectory(false);
			Wide Program(GameDirectory.native().size() + MAX_PATH, L'\0');
			DWORD Capacity = static_cast<DWORD>(Program.size());

			if (!QueryFullProcessImageNameW(GetCurrentProcess(), 0, Program.data(), &Capacity) ||
				!std::filesystem::equivalent(GameDirectory, StorageDirectory(Path(Program.c_str()).parent_path())) ||
				std::filesystem::equivalent(GameDirectory, Directory))
			{
				throw std::runtime_error(Diagnostic::StorageDirectoryMismatch);
			}

			Session.Exercise();
			OpenWindow(false);
			TestControls();
			Log(L"PASS native");
			return 0;
		}

		if (Test)
		{
			std::wistringstream Options(Command);
			Wide Action;
			Options >> Action;

			Timing = Action == L"--pace" || Action == L"--pace4";
			Preview = Action == L"--preview" || Action == L"--preview4";
			RenderScale = Action == L"--pace4" || Action == L"--preview4" ? 4 : 2;
			VerifyDisplay = Action == L"--display";
			TrainerTest = Action == L"--assist";
			HunterTest = Action == L"--hunter" || TrainerTest;

			if (!Timing && !Preview && !VerifyDisplay && !HunterTest && Action != L"--profile" &&
				Action != L"--probe" && Action != L"--intro" && Action != L"--smoke")
			{
				return 2;
			}

			if (VerifyDisplay)
			{
				TestDisplay();
			}

			if (Timing)
			{
				OpenWindow(false);
				MaxFrames = 220;
				HighResolutionTimer = timeBeginPeriod(1) == TIMERR_NOERROR;
				Measurements.open(Directory / L"Presentation.csv");

				if (!Measurements)
				{
					throw std::runtime_error(Diagnostic::UnableToWritePresentationTiming);
				}

				Measurements << "DisplayFrame,GameFrame,ElapsedUs,Motion\n";
			}

			if (Action == L"--profile")
			{
				OpenWindow(false);
				Measurements.open(Directory / L"Frames.csv");

				if (!Measurements)
				{
					throw std::runtime_error(Diagnostic::UnableToWriteFrameSamples);
				}

				Measurements << "Frame,GameMs,SimulationAndPaintUs,WindowDrawUs\n";
			}

			Dump = Action == L"--probe" || Preview;
			IntroTest = Action == L"--intro";

			if (HunterTest)
			{
				MaxFrames = 110;
				Steps = {{10, -6}, {40, -6}, {70, -6}, {95, -6}};
			}
			else if (IntroTest)
			{
				MaxFrames = 370;
				Steps = {{10, VK_RETURN},
					{40, VK_RETURN},
					{70, VK_RETURN},
					{95, VK_RETURN},
					{120, VK_RETURN},
					{200, VK_RETURN},
					{250, 'J'},
					{270, 409}};
			}
			else if (Dump || (Timing && Command.size() > Action.size()))
			{
				if (!(Options >> MaxFrames) || MaxFrames <= 0)
				{
					return 2;
				}

				const Path Fixture = StorageDirectory(std::filesystem::current_path() / L"Fixture");

				if (std::filesystem::is_directory(Fixture))
				{
					for (const std::filesystem::directory_entry& File : std::filesystem::directory_iterator(Fixture))
					{
						if (File.is_regular_file() && File.path().extension() == L".rms")
						{
							std::filesystem::copy_file(File.path(), Directory / File.path().filename());
						}
					}
				}

				int Frame, Code;

				while (Options >> std::ws && !Options.eof())
				{
					if (!(Options >> Frame >> Code) || Frame < 0)
					{
						return 2;
					}

					Steps[Frame] = Code;
				}
			}
			else
			{
				Steps = {{10, -6},
					{40, -6},
					{70, -5},
					{95, -6},
					{120, -5},
					{145, -6},
					{165, -5},
					{185, -6},
					{205, -5},
					{240, -7},
					{260, -6},
					{280, -5},
					{305, -6},
					{330, -6},
					{350, -5},
					{370, -7},
					{390, -6},
					{410, -5},
					{430, -5},
					{450, -6},
					{470, -6},
					{490, -5},
					{510, -4},
					{540, -5},
					{560, -6},
					{590, -5},
					{610, -6},
					{630, -7},
					{660, -7},
					{690, -7},
					{1180, 103},
					{1200, -2},
					{1220, -6},
					{1240, -5}};

				for (int I = 0; I < 32; ++I)
				{
					Steps[704 + 14 * I] = (I % 3 == 2) ? -7 : -5;
				}
			}
		}
		else
		{
			OpenWindow(true);
		}

		Session.Boot();

		if (Test)
		{
			Log(L"frames " + std::to_wstring(LastFrame) + L" changes " + std::to_wstring(Changes));

			if (LastFrame < MaxFrames || (!IntroTest && (!SeenPixels || Changes < 2)))
			{
				return 3;
			}

			if (VerifyDisplay || Preview)
			{
				Log(L"Motion frames " + std::to_wstring(MotionFrames) + L" distinct midpoints " +
					std::to_wstring(IntermediateFrames) + L" pose frames " + std::to_wstring(PoseFrames));
			}

			if (Timing)
			{
				if (DisplayFrames < 100)
				{
					throw std::runtime_error(Diagnostic::InsufficientPresentationSamples);
				}

				Log(L"Submitted " + std::to_wstring(DisplayFrames) + L" frames at " +
					std::to_wstring(Video.FrameImage().Width) + L"x" + std::to_wstring(Video.FrameImage().Height));
			}

			Log(L"PASS game");
		}
	}

	catch (const Fault&)
	{
		Log(GameText::UnhandledGameException);

		if (!Test)
		{
			MessageBoxW(Window, GameText::DesktopRunLine1, Game.Title, MB_OK | MB_ICONERROR);
		}

		return 2;
	}

	catch (const std::exception& Error)
	{
		Log(FromUtf8(Error.what()));

		if (!Test)
		{
			MessageBoxW(Window, FromUtf8(Error.what()).c_str(), Game.Title, MB_OK | MB_ICONERROR);
		}

		return 1;
	}

	return 0;
}

void Desktop::Wait(int Delay)
{
	using Clock = std::chrono::steady_clock;
	constexpr std::chrono::nanoseconds FrameTime(16666667);

	const bool Fade = Transition;
	Transition = false;

	if (Test && (!Timing || LastFrame < MaxFrames - 120))
	{
		return;
	}

	if (Story && Active && Active->Skipping())
	{
		Delay = 1;
	}
	else if (Story && Previous.contains(FastForward))
	{
		Delay = std::max(1, Delay / 4);
	}

	if (RestartClock)
	{
		ResetTiming();
	}

	// Keep the logical clock and all scene callbacks intact. Only shorten the visible fade steps.
	const Clock::duration Normal = std::chrono::microseconds(int64_t(Delay) * 100000 / SpeedPercent[SpeedIndex]);
	const Clock::duration Interval = Fade ? std::min<Clock::duration>(FrameTime, Normal) : Normal;
	const Clock::time_point Start = Tick;
	Tick += Interval;

	// Refresh deadlines are independent of the native logic step and the story speed multiplier.
	while (Refresh < Tick)
	{
		// Prepare the next image in the available time before its presentation deadline.
		const double Phase =
			std::chrono::duration<double>(Refresh - Start).count() / std::chrono::duration<double>(Interval).count();
		Video.Compose(Phase);
		Music.WaitUntil(Refresh);

		if (!Test)
		{
			Pump();

			if (RestartClock)
			{
				ResetTiming();
				return;
			}
		}

		if (Timing)
		{
			HDC Context = GetDC(Window);
			Draw(Context);
			GdiFlush();
			ReleaseDC(Window, Context);
			const Clock::time_point Now = Clock::now();

			if (!DisplayFrames)
			{
				TimingStart = Now;
			}

			++DisplayFrames;
			Measurements << DisplayFrames << ',' << LastFrame << ','
						 << std::chrono::duration_cast<std::chrono::microseconds>(Now - TimingStart).count() << ','
						 << Video.HasMotion() << '\n';
		}
		else
		{
			InvalidateRect(Window, nullptr, FALSE);
			UpdateWindow(Window);
		}

		Refresh += FrameTime;

		if (Refresh + FrameTime < Clock::now())
		{
			Refresh = Clock::now();
		}
	}

	// Finish the next simulation step during the gap before its first refresh. Sleeping to
	// the logical boundary here would put that CPU work on the display deadline.

	if (Clock::now() - Tick > std::max(Interval, Clock::duration(FrameTime)))
	{
		ResetTiming();
	}
}

LRESULT CALLBACK Desktop::WindowProc(HWND Handle, UINT Event, WPARAM W, LPARAM L)
{
	if (Event == WM_NCCREATE)
	{
		Desktop* Owner = static_cast<Desktop*>(reinterpret_cast<CREATESTRUCTW*>(L)->lpCreateParams);
		SetWindowLongPtrW(Handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(Owner));
		Owner->Window = Handle;
	}

	Desktop* Owner = reinterpret_cast<Desktop*>(GetWindowLongPtrW(Handle, GWLP_USERDATA));

	if (!Owner)
	{
		return DefWindowProcW(Handle, Event, W, L);
	}

	if (Event == WM_SYSKEYDOWN || Event == WM_SYSKEYUP)
	{
		if (W != VK_F10 || (L & (1LL << 29)))
		{
			return DefWindowProcW(Handle, Event, W, L);
		}

		Owner->Route(int(W), Event == WM_SYSKEYDOWN);
		return 0;
	}
	else if (Event == WM_KEYDOWN || Event == WM_KEYUP)
	{
		if (Event == WM_KEYDOWN && (L & (1LL << 30)))
		{
			return 0;
		}

		Owner->Route(int(W), Event == WM_KEYDOWN);
		return 0;
	}
	else if (Event == WM_LBUTTONDOWN || Event == WM_RBUTTONDOWN)
	{
		SetCapture(Handle);
		Owner->Queue(Event == WM_LBUTTONDOWN ? 300 : 301, Event == WM_LBUTTONDOWN ? Confirm : Back, true);
		return 0;
	}
	else if (Event == WM_LBUTTONUP || Event == WM_RBUTTONUP)
	{
		Owner->Queue(Event == WM_LBUTTONUP ? 300 : 301, 0, false);

		if (!Owner->Pressed.contains(300) && !Owner->Pressed.contains(301) && GetCapture() == Handle)
		{
			ReleaseCapture();
		}

		return 0;
	}

	switch (Event)
	{
		case WM_SETCURSOR:
		{
			if (Owner->Panel.Open() && reinterpret_cast<HWND>(W) != Handle)
			{
				return FALSE;
			}

			if (LOWORD(L) == HTCLIENT)
			{
				SetCursor(Owner->Panel.Open() ? LoadCursorW(nullptr, IDC_ARROW) : nullptr);
				return TRUE;
			}

			return DefWindowProcW(Handle, Event, W, L);
		}
		case WM_GETMINMAXINFO:
		{
			reinterpret_cast<MINMAXINFO*>(L)->ptMinTrackSize = {256, 360};
			return 0;
		}
		case WM_CLOSE:
		{
			Owner->Closed = true;
			return 0;
		}
		case WM_SIZE:
		{
			Owner->Layout();
			return 0;
		}
		case WM_ERASEBKGND:
		{
			return 1;
		}
		case WM_PAINT:
		{
			PAINTSTRUCT State{};
			HDC Context = BeginPaint(Handle, &State);
			Owner->Draw(Context);
			EndPaint(Handle, &State);
			return 0;
		}
		case WM_KILLFOCUS:
		{
			Owner->HeldSources.clear();
			Owner->BackButton = {};
			Owner->Trigger = {};
			Owner->Pressed.clear();
			Owner->Pulses.clear();

			if (!Owner->Paused)
			{
				Owner->TogglePause();
			}

			return 0;
		}
		case WM_MOUSEMOVE:
		{
			if (Owner->MouseLocation != L)
			{
				Owner->MouseLocation = L;
				Owner->ControllerHints = false;
			}

			return 0;
		}
		case WM_CAPTURECHANGED:
		{
			Owner->Queue(300, 0, false);
			Owner->Queue(301, 0, false);
			return 0;
		}
		default:
		{
			return DefWindowProcW(Handle, Event, W, L);
		}
	}
}

void Desktop::ApplyController(const XINPUT_GAMEPAD& Pad)
{
	WORD Buttons = Connected ? Pad.wButtons : 0;

	bool BackHeld = (Buttons & XINPUT_GAMEPAD_BACK) != 0;
	bool TriggerHeld = Connected && Pad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD;
	bool FaceDown = (Buttons & (XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_X | XINPUT_GAMEPAD_Y)) != 0;
	HandleModifier(BackButton, 405, BackHeld, FaceDown);
	HandleModifier(Trigger, 420, TriggerHeld, FaceDown);

	for (int Index = 0; Index < 16; ++Index)
	{
		if (Index == 5)
		{
			continue;
		}

		bool Held = (Buttons & (1 << Index)) != 0;
		int Source = 400 + Index;
		// Keep the physical face button as the latch key, even if the modifier is released first.
		int Binding = Source;

		if (Index >= 12 && (TriggerHeld || BackHeld))
		{
			Binding = (TriggerHeld ? 444 : 440) + Index - 12;
		}

		Queue(Source, Bindings.Lookup(Binding, Story), Held);
	}

	Route(421, Connected && Pad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
	Route(426, Connected && Pad.sThumbLY > Gameplay::StickThreshold);
	Route(427, Connected && Pad.sThumbLY < -Gameplay::StickThreshold);
	Route(428, Connected && Pad.sThumbLX < -Gameplay::StickThreshold);
	Route(429, Connected && Pad.sThumbLX > Gameplay::StickThreshold);
	Route(431, Connected && Pad.sThumbRY > Gameplay::StickThreshold);
	Route(432, Connected && Pad.sThumbRY < -Gameplay::StickThreshold);
	Route(433, Connected && Pad.sThumbRX < -Gameplay::StickThreshold);
	Route(434, Connected && Pad.sThumbRX > Gameplay::StickThreshold);
}

void Desktop::Capture(const Bitmap& FrameBitmap, int Number)
{
	BITMAPFILEHEADER Header{};
	Header.bfType = 0x4D42;
	Header.bfOffBits = sizeof(Header) + sizeof(BITMAPINFOHEADER);
	Header.bfSize = Header.bfOffBits + DWORD(FrameBitmap.Pixels.size() * 4);
	BITMAPINFOHEADER Info{sizeof(Info), FrameBitmap.Width, -FrameBitmap.Height, 1, 32, BI_RGB};
	std::ofstream File(Directory / (std::to_wstring(Number) + L".bmp"), std::ios::binary);
	File.write(reinterpret_cast<const char*>(&Header), sizeof(Header));
	File.write(reinterpret_cast<const char*>(&Info), sizeof(Info));
	File.write(reinterpret_cast<const char*>(FrameBitmap.Pixels.data()), FrameBitmap.Pixels.size() * 4);
}

void Desktop::CycleSpeed()
{
	SpeedIndex = (SpeedIndex + 1) % int(SpeedPercent.size());
	RestartClock = true;

	if (!Test)
	{
		SaveDisplay();
	}

	UpdateTitle();
}

void Desktop::Draw(HDC Context)
{
	RECT Client{};
	GetClientRect(Window, &Client);

	if (!Client.right || !Client.bottom)
	{
		return;
	}

	// A single opaque DIB transfer needs no staging surface. Keep one for the pause overlay and letterbox.
	if (!Paused && Area.left == 0 && Area.top == 0 && Area.right == Client.right && Area.bottom == Client.bottom)
	{
		Render(Context, Client.right, Client.bottom);
		return;
	}

	if (BufferSize.cx != Client.right || BufferSize.cy != Client.bottom)
	{
		ReleaseBuffer();
		BufferContext = CreateCompatibleDC(Context);
		BufferBitmap = CreateCompatibleBitmap(Context, Client.right, Client.bottom);
		PreviousBitmap = BufferContext && BufferBitmap ? SelectObject(BufferContext, BufferBitmap) : nullptr;

		if (!PreviousBitmap)
		{
			ReleaseBuffer();
			Render(Context, Client.right, Client.bottom);
			return;
		}

		BufferSize = {Client.right, Client.bottom};
	}

	Render(BufferContext, Client.right, Client.bottom);
	BitBlt(Context, 0, 0, Client.right, Client.bottom, BufferContext, 0, 0, SRCCOPY);
}

void Desktop::HandleModifier(PadModifier& State, int Source, bool Held, bool FaceDown)
{
	if (State.Held && !Held && Connected && !State.Used)
	{
		Route(Source, true);
		Route(Source, false);
	}

	State.Held = Held;
	State.Used = Held && (State.Used || FaceDown);
}

void Desktop::Input(Engine& Session)
{
	std::set<int> Current;

	if (!Paused)
	{
		Current.swap(Pulses);

		for (int Code : Current)
		{
			Previous.erase(Code);
		}

		for (const std::pair<const int, int>& Key : Pressed)
		{
			if (Key.second && (Story || (Key.second != FastForward && Key.second != Skip)))
			{
				Current.insert(Key.second);
			}
		}
	}

	for (int Code : Previous)
	{
		if (Code <= Digit9 && !Current.contains(Code))
		{
			Session.Key(Code, false);
		}
	}

	for (int Code : Current)
	{
		if (Code <= Digit9 && !Previous.contains(Code))
		{
			Session.Key(Code, true);
		}
	}

	Previous.swap(Current);
}

void Desktop::Layout()
{
	RECT Client{0, 0, 240 * RenderScale, 320 * RenderScale};

	if (Window)
	{
		GetClientRect(Window, &Client);
	}

	Client.right = Panel.Layout(Client.right, Client.bottom);
	// Fit the entire 3:4 canvas. Leave equal bars on opposite sides when resized.
	int Unit = std::min(int(Client.right) / 3, int(Client.bottom) / 4);
	int X = (Client.right - Unit * 3) / 2;
	int Y = (Client.bottom - Unit * 4) / 2;
	Area = {X, Y, X + Unit * 3, Y + Unit * 4};

	if (Window && Unit > 0)
	{
		RenderScale = Unit * 3 > ClientWidth ? 4 : 2;
	}

	if (!Normal)
	{
		Normal = PanelFont(15, FW_MEDIUM);
		Heading = PanelFont(19, FW_BOLD);
	}
}

void Desktop::MeasureDisplay(int Frame)
{
	if (!Video.IsReady())
	{
		throw std::runtime_error(Diagnostic::MissingRecordedCanvas);
	}

	if ((VerifyDisplay && Mode == ViewMode::Pixel))
	{
		Video.Compose(1.0);
		const Bitmap& FrameBitmap = Video.FrameImage();
		const Bitmap& Screen = Active->Screen();

		for (int Y = 0; Y < FrameBitmap.Height; ++Y)
		{
			for (int X = 0; X < FrameBitmap.Width; ++X)
			{
				const uint32_t Expected = Screen.Pixels[size_t(Y / 2) * Screen.Width + X / 2];
				const uint32_t Found = FrameBitmap.Pixels[size_t(Y) * FrameBitmap.Width + X];

				if ((Expected ^ Found) & 0xffffff)
				{
					throw std::runtime_error(Diagnostic::IncorrectPixelAtFrame + std::to_string(Frame) + " (" +
						std::to_string(X) + "," + std::to_string(Y) + ")");
				}
			}
		}

		if (VerifyDisplay)
		{
			Mode = ViewMode::Detailed;
		}

		return;
	}

	if (VerifyDisplay && Frame % 100 == 0)
	{
		Mode = ViewMode::Pixel;
	}

	if (Video.HasMotion())
	{
		++MotionFrames;
		PoseFrames += Video.HasPoseMotion() ? 1 : 0;
		Video.Compose(0);
		const std::vector<uint32_t> Start = Video.FrameImage().Pixels;
		Video.Compose(0.5);
		const std::vector<uint32_t> Middle = Video.FrameImage().Pixels;
		Video.Compose(1.0);

		if (Middle != Start && Middle != Video.FrameImage().Pixels)
		{
			++IntermediateFrames;

			if (Preview && (IntermediateFrames == 1 || IntermediateFrames % 30 == 0))
			{
				Capture({Video.FrameImage().Width, Video.FrameImage().Height, Start}, 300000 + Frame);
				Capture({Video.FrameImage().Width, Video.FrameImage().Height, Middle}, 400000 + Frame);
				Capture(Video.FrameImage(), 500000 + Frame);
			}
		}
	}
	else
	{
		Video.Compose(1.0);
	}

	if (Preview && (Frame == 1 || Frame % 100 == 0 || Frame == MaxFrames || Steps.contains(Frame)))
	{
		Capture(Video.FrameImage(), 200000 + Frame);
	}
}

void Desktop::OpenWindow(bool Visible)
{
	WNDCLASSW Class{};
	Class.lpfnWndProc = WindowProc;
	Class.hInstance = GetModuleHandleW(nullptr);
	Class.hCursor = nullptr;
	Class.lpszClassName = L"OfflineMidletWindow";
	Class.hIcon = LoadIconW(Class.hInstance, MAKEINTRESOURCEW(102));
	RegisterClassW(&Class);
	RECT Size{0, 0, 240 * RenderScale, 320 * RenderScale};
	AdjustWindowRect(&Size, WS_OVERLAPPEDWINDOW, FALSE);
	Window = CreateWindowW(Class.lpszClassName,
		Game.Title,
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		Size.right - Size.left,
		Size.bottom - Size.top,
		nullptr,
		nullptr,
		Class.hInstance,
		this);

	if (!Window)
	{
		throw std::runtime_error(Diagnostic::WindowCreationFailed);
	}

	Layout();
	UpdateTitle();

	if (Visible)
	{
		ShowWindow(Window, SW_SHOW);
	}
}

void Desktop::PollController()
{
	XINPUT_STATE State{};
	Connected = false;

	if (GetForegroundWindow() == Window)
	{
		for (DWORD Index = 0; Index < 4; ++Index)
		{
			if (XInputGetState(Index, &State) == ERROR_SUCCESS)
			{
				Connected = true;
				break;
			}
		}
	}

	ApplyController(State.Gamepad);
}

void Desktop::ProcessMessage(MSG& Message)
{
	if (Panel.Open())
	{
		if (Message.message == WM_LBUTTONDOWN || Message.message == WM_RBUTTONDOWN || Message.message == WM_KEYDOWN)
		{
			ControllerHints = false;
		}

		const bool Down = Message.message == WM_KEYDOWN || Message.message == WM_SYSKEYDOWN;
		const bool Up = Message.message == WM_KEYUP || Message.message == WM_SYSKEYUP;
		const int Key = int(Message.wParam);

		wchar_t Type[16]{};

		if (Down || Up)
		{
			GetClassNameW(Message.hwnd, Type, int(std::size(Type)));
		}

		const bool Editing = std::wstring_view(Type) == L"Edit" && Key >= 32 && Key < 112;

		if ((Down || Up) && (Key == VK_ESCAPE || (!Editing && Bindings.Lookup(Key, Story) == OpenTrainer)))
		{
			if (Down && !(Message.lParam & (1LL << 30)))
			{
				ToggleTrainer();
			}

			if (Up)
			{
				Pressed.erase(Key);
				HeldSources.erase(Key);
			}

			return;
		}

		if (Panel.Handle(Message))
		{
			return;
		}
	}

	TranslateMessage(&Message);
	DispatchMessageW(&Message);
}

void Desktop::Pump()
{
	do
	{
		MSG Message{};

		while (PeekMessageW(&Message, nullptr, 0, 0, PM_REMOVE))
		{
			ProcessMessage(Message);

			if (Panel.WantsClose())
			{
				ToggleTrainer();
			}
		}

		if (Closed)
		{
			throw Finished{};
		}

		PollController();

		if (Paused)
		{
			if (Active && !Previous.empty())
			{
				Input(*Active);
			}

			Video.Compose(1.0);
			InvalidateRect(Window, nullptr, FALSE);
			UpdateWindow(Window);
			Sleep(20);
		}
	} while (Paused);
}

void Desktop::ReadDisplay()
{
	// Older files also carry a display mode. Only the speed preference survives.
	const Path Settings = Directory / L"Display.yaml";
	std::ifstream InputFile(Settings);

	if (!InputFile)
	{
		return;
	}

	int Percent = 0;
	std::string Row;

	while (std::getline(InputFile, Row))
	{
		std::istringstream Entry(Row.substr(0, Row.find('#')));
		std::string Key;

		if (!(Entry >> Key))
		{
			continue;
		}

		int Setting;
		std::string Extra;

		if (!(Entry >> Setting) || Entry >> Extra)
		{
			Log(GameText::DesktopReadDisplayLine1);
			return;
		}

		if (Key == "Mode:")
		{
			continue;
		}
		else if (Key == "Speed:" && !Percent)
		{
			Percent = Setting;
		}
		else
		{
			Log(GameText::DesktopReadDisplayLine2);
			return;
		}
	}

	const int Index = int(std::find(SpeedPercent.begin(), SpeedPercent.end(), Percent) - SpeedPercent.begin());

	if (Index == int(SpeedPercent.size()))
	{
		Log(GameText::DesktopReadDisplayLine3);
		return;
	}

	SpeedIndex = Index;
}

void Desktop::ReleaseBuffer()
{
	if (PreviousBitmap)
	{
		SelectObject(BufferContext, PreviousBitmap);
		PreviousBitmap = nullptr;
	}

	if (BufferBitmap)
	{
		DeleteObject(BufferBitmap);
		BufferBitmap = nullptr;
	}

	if (BufferContext)
	{
		DeleteDC(BufferContext);
		BufferContext = nullptr;
	}

	BufferSize = {};
}

void Desktop::Render(HDC Context, int Width, int Height)
{
	constexpr COLORREF Dark = RGB(Palette::DesktopDarkRed, Palette::DesktopDarkGreen, Palette::DesktopDarkBlue);

	if (Area.left || Area.top || Area.right != Width || Area.bottom != Height)
	{
		PanelFill(Context, {0, 0, Width, Height}, Dark);
	}

	const Bitmap& FrameBitmap =
		Video.IsReady() && !Video.FrameImage().Pixels.empty() ? Video.FrameImage() : Active->Screen();
	BITMAPINFO Info{};
	Info.bmiHeader = {sizeof(BITMAPINFOHEADER), FrameBitmap.Width, -FrameBitmap.Height, 1, 32, BI_RGB};
	const bool NativeSize = Area.right - Area.left == FrameBitmap.Width && Area.bottom - Area.top == FrameBitmap.Height;
	SetStretchBltMode(Context, NativeSize ? COLORONCOLOR : HALFTONE);

	if (!NativeSize)
	{
		SetBrushOrgEx(Context, 0, 0, nullptr);
	}

	StretchDIBits(Context,
		Area.left,
		Area.top,
		Area.right - Area.left,
		Area.bottom - Area.top,
		0,
		0,
		FrameBitmap.Width,
		FrameBitmap.Height,
		FrameBitmap.Pixels.data(),
		&Info,
		DIB_RGB_COLORS,
		SRCCOPY);

	if (Paused && !Panel.Open())
	{
		constexpr COLORREF Gold = RGB(Palette::DesktopGoldRed, Palette::DesktopGoldGreen, Palette::DesktopGoldBlue);
		constexpr COLORREF Paper = RGB(Palette::DesktopPaperRed, Palette::DesktopPaperGreen, Palette::DesktopPaperBlue);
		SetBkMode(Context, TRANSPARENT);
		int Center = (Area.top + Area.bottom) / 2;
		const bool ShowKeys = Area.right - Area.left >= 260;
		PanelFill(Context, {Area.left, Center - 44, Area.right, Center + (ShowKeys ? 72 : 44)}, Dark);
		PanelText(Context, {Area.left, Center - 34, Area.right, Center}, GameText::DesktopRenderLine1, Heading, Gold);
		PanelText(Context,
			{Area.left, Center, Area.right, Center + 34},
			(Bindings.Hint(Confirm, ControllerHints) + GameText::DesktopRenderLine2 +
				Bindings.Hint(Back, ControllerHints) + GameText::DesktopRenderLine3)
				.c_str(),
			Normal,
			Paper);

		if (ShowKeys)
		{
			PanelText(Context,
				{Area.left, Center + 32, Area.right, Center + 61},
				(Bindings.Hint(GameSpeed, ControllerHints) + GameText::DesktopRenderLine4 +
					Bindings.Hint(OpenTrainer, ControllerHints) + GameText::DesktopRenderLine5)
					.c_str(),
				Normal,
				Gold);
		}
	}
}

void Desktop::ResetTiming()
{
	Tick = std::chrono::steady_clock::now();
	Refresh = Tick;
	RestartClock = false;
}

void Desktop::Queue(int Source, int Code, bool IsDown)
{
	// A connected pad or a repeating held input does not supersede the last new action.
	if (IsDown && HeldSources.insert(Source).second)
	{
		ControllerHints = Source >= 400;
	}
	else if (!IsDown)
	{
		HeldSources.erase(Source);
	}

	if (!IsDown)
	{
		Pressed.erase(Source);
		return;
	}

	// Latch until release. A held bumper must never fire a shortcut when a cutscene ends.
	if (!Code || Pressed.contains(Source))
	{
		return;
	}

	if (Code == OpenTrainer)
	{
		ToggleTrainer();
		Pressed.emplace(Source, 0);
		return;
	}

	if (Panel.Open())
	{
		return;
	}

	if (Code == GameSpeed)
	{
		Pressed.emplace(Source, 0);
		CycleSpeed();
		return;
	}

	if (Code == Pause || Code == Mute || Paused)
	{
		Pressed.emplace(Source, 0);

		if (Code == Mute)
		{
			ToggleMute();
		}
		else if (Code == Pause || Code == Confirm || Code == Back)
		{
			TogglePause();
		}

		return;
	}

	// Accept a fresh tap on consecutive ticks, but do not repeat a held action through a second binding.
	bool AlreadyDown = false;

	for (const std::pair<const int, int>& Key : Pressed)
	{
		if (Key.second == Code)
		{
			AlreadyDown = true;
			break;
		}
	}

	Pressed.emplace(Source, Code);

	if (!AlreadyDown)
	{
		Pulses.insert(Code);
	}
}

void Desktop::Route(int Source, bool IsDown)
{
	Queue(Source, Bindings.Lookup(Source, Story), IsDown);
}

// The profiling replay excludes scripted input, file I/O, audio and sleeps. The window stays hidden.
void Desktop::SampleFrame(Engine& Session, int Number)
{
	using Clock = std::chrono::steady_clock;
	Video.Compose(1.0);
	Clock::time_point Painted = Clock::now();
	HDC Context = GetDC(Window);

	if (!Context)
	{
		throw std::runtime_error(Diagnostic::ProfilingDrawFailed);
	}

	Draw(Context);
	GdiFlush();
	ReleaseDC(Window, Context);
	Clock::time_point Drawn = Clock::now();
	Measurements << Number << ',' << Session.GameTime() << ','
				 << std::chrono::duration_cast<std::chrono::microseconds>(Painted - Tick).count() << ','
				 << std::chrono::duration_cast<std::chrono::microseconds>(Drawn - Painted).count() << '\n';
}

void Desktop::SaveDisplay()
{
	const Path File = Directory / L"Display.yaml";
	const Path Temporary = Directory / (L"Display-" + std::to_wstring(GetCurrentProcessId()) + L".tmp");
	std::ofstream Data(Temporary);
	Data << "Speed: " << SpeedPercent[SpeedIndex] << '\n';
	Data.close();

	if (!Data || !MoveFileExW(Temporary.c_str(), File.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		DeleteFileW(Temporary.c_str());
		Log(GameText::DesktopSaveDisplayLine1);
	}
}

void Desktop::Script(Engine& Session, int Frame)
{
	if (IntroTest)
	{
		TestIntro(Session, Frame);
		return;
	}

	if (MenuPass)
	{
		CheckMenu(Session, Frame);
		return;
	}

	const Bitmap& FrameBitmap = Session.Screen();
	uint32_t Hash = 0;

	for (size_t Index = 0; Index < FrameBitmap.Pixels.size(); Index += 11)
	{
		uint32_t Pixel = FrameBitmap.Pixels[Index] & 0xffffff;
		SeenPixels |= Pixel != 0;
		Hash = (Hash * 16777619) ^ Pixel;
	}

	if (PixelHash != int(Hash))
	{
		++Changes;
	}

	PixelHash = int(Hash);

	if (Dump && (Frame == 1 || Frame % 10 == 0 || Frame == MaxFrames || Steps.contains(Frame)))
	{
		Capture(FrameBitmap, Frame);
	}

	if (Steps.contains(Frame - 2) && Steps.at(Frame - 2) <= Digit9)
	{
		Session.Key(Steps.at(Frame - 2), false);
	}

	if (Steps.contains(Frame))
	{
		int Code = Steps.at(Frame);

		if (Code <= Digit9)
		{
			Session.Key(Code, true);
		}
	}

	if (Frame >= MaxFrames)
	{
		if (Dump)
		{
			Layout();
			const int Width = 240 * RenderScale;
			const int Height = 320 * RenderScale;
			HDC Buffer = CreateCompatibleDC(nullptr);
			BITMAPINFO Info{};
			Info.bmiHeader = {sizeof(BITMAPINFOHEADER), Width, -Height, 1, 32, BI_RGB};
			void* Data = nullptr;
			HBITMAP Full = CreateDIBSection(Buffer, &Info, DIB_RGB_COLORS, &Data, nullptr, 0);
			HGDIOBJ Original = SelectObject(Buffer, Full);
			Render(Buffer, Width, Height);
			GdiFlush();

			if (Data)
			{
				uint32_t* Start = static_cast<uint32_t*>(Data);
				Capture({Width, Height, std::vector<uint32_t>(Start, Start + Width * Height)}, 0);
			}

			SelectObject(Buffer, Original);
			DeleteObject(Full);
			DeleteDC(Buffer);
		}

		if (HunterTest)
		{
			Session.ExerciseHunter();
		}
		else
		{
			Session.Validate(!Dump && !Timing);
		}

		throw Finished{};
	}
}

void Desktop::TestControls()
{
	SendMessageW(Window, WM_SYSKEYDOWN, VK_F10, 0);
	SendMessageW(Window, WM_SYSKEYUP, VK_F10, 0);
	SendMessageW(Window, WM_KEYDOWN, VK_PAUSE, 0);
	SendMessageW(Window, WM_KEYUP, VK_PAUSE, 0);

	if (Paused || Bindings.Lookup(VK_F10, false) || Bindings.Lookup(VK_PAUSE, false))
	{
		throw std::runtime_error(Diagnostic::UnexpectedOldPauseBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_4, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_4, 0);

	if (!Paused)
	{
		throw std::runtime_error(Diagnostic::PauseBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_ESCAPE, 0);
	SendMessageW(Window, WM_KEYUP, VK_ESCAPE, 0);

	if (Paused || !Pulses.empty())
	{
		throw std::runtime_error(Diagnostic::PauseResumeLeakedAKey);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_6, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_6, 0);

	if (!Muted || !Pulses.empty())
	{
		throw std::runtime_error(Diagnostic::MuteBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_6, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_6, 0);

	for (int Position : {0, 1, 300, ClientWidth})
	{
		LPARAM Point = MAKELPARAM(Position, Position / 2);
		SendMessageW(Window, WM_MOUSEMOVE, 0, Point);
		SendMessageW(Window, WM_LBUTTONDOWN, MK_LBUTTON, Point);
		SendMessageW(Window, WM_LBUTTONUP, 0, Point);
		SendMessageW(Window, WM_RBUTTONDOWN, MK_RBUTTON, Point);
		SendMessageW(Window, WM_RBUTTONUP, 0, Point);

		if (Pulses != std::set<int>{Confirm, Back} || !Pressed.empty())
		{
			throw std::runtime_error(Diagnostic::PointerLocationAffectedActions);
		}

		Pulses.clear();
	}

	for (int Key :
		std::array<int, 15>{'K', 'M', 'N', 'Q', 'E', VK_RETURN, 'J', VK_ESCAPE, 'L', 'U', 'I', 'O', 'P', VK_F1, VK_F2})
	{
		SendMessageW(Window, WM_KEYDOWN, Key, 0);
		SendMessageW(Window, WM_KEYUP, Key, 0);
	}

	if (Pulses != std::set<int>{Attack, Confirm, Back, Digit1, Digit3, Digit7, Digit9, Digit0, Star, Hash} || Muted ||
		Bindings.Lookup('K', false) != Digit1 || Bindings.Lookup('M', false) != Digit3 ||
		Bindings.Lookup('1', false) != GameSpeed || Bindings.Lookup('2', false) != OpenTrainer ||
		Bindings.Lookup('3', false) || Bindings.Lookup('N', false) != Digit7 || Bindings.Lookup('7', false) ||
		Bindings.Lookup(VK_NUMPAD7, false) || Bindings.Lookup(VK_NUMPAD1, false) ||
		Bindings.Lookup(VK_NUMPAD3, false) || Paused || !Pressed.empty() || Bindings.Lookup('J', true) != FastForward ||
		Bindings.Lookup('L', true) != Skip || Bindings.Lookup('L', false) != Back ||
		Bindings.Lookup(VK_ESCAPE, false) != Back)
	{
		throw std::runtime_error(Diagnostic::KeyboardMapping);
	}

	Pulses.clear();
	Connected = true;
	XINPUT_GAMEPAD Pad{};
	Pad.wButtons = XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_X | XINPUT_GAMEPAD_Y |
		XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER;
	Pad.bRightTrigger = 180;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Attack, Confirm, Back, Digit1, Digit3, Digit7} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::ControllerMapping);
	}

	Pulses.clear();
	constexpr WORD Faces[] = {XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y, XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B};
	constexpr int Actions[] = {Digit9, Digit0, Star, Hash};

	for (int Index = 0; Index < 4; ++Index)
	{
		Pad = {};
		Pad.bLeftTrigger = 200;
		ApplyController(Pad);
		Pad.wButtons = Faces[Index];
		ApplyController(Pad);
		Pad.bLeftTrigger = 0;
		ApplyController(Pad);
		ApplyController({});

		if (Pulses != std::set<int>{Actions[Index]} || !Pressed.empty())
		{
			throw std::runtime_error(Diagnostic::TriggerChordLeakedAFaceButton);
		}

		Pulses.clear();
	}

	Pad = {};
	Pad.bLeftTrigger = 190;
	Pad.wButtons = XINPUT_GAMEPAD_A;
	ApplyController(Pad);
	Pad.wButtons = 0;
	ApplyController(Pad);
	Pad.wButtons = XINPUT_GAMEPAD_B;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Star, Hash} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::MultipleActionsOnOneTriggerHold);
	}

	Pulses.clear();
	Story = true;
	Pad = {};
	Pad.wButtons = XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER;
	ApplyController(Pad);
	Story = false;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{FastForward, Skip} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::CutsceneBindingsLeakedIntoGameplay);
	}

	Pulses.clear();
	Pad.wButtons = XINPUT_GAMEPAD_LEFT_SHOULDER;
	ApplyController(Pad);
	ApplyController({});
	Pad.wButtons = XINPUT_GAMEPAD_BACK;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Digit7} || Bindings.Lookup(405, false) || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::LeftShoulderDidNotReturnToDigit);
	}

	Pulses.clear();
	ApplyController(Pad);
	Pad.wButtons |= XINPUT_GAMEPAD_A;
	ApplyController(Pad);
	ApplyController({});

	if (!Pulses.empty() || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::ControllerChord);
	}

	Pulses.clear();
	Connected = false;
	std::ifstream File(Directory / L"Controls.yaml", std::ios::binary);
	std::ostringstream Profile;
	Profile << File.rdbuf();
	std::string Edited = Profile.str();
	Edited.replace(Edited.find("[J, PadRT]"), 10, "[Z, PadRT]");
	Controls Custom;
	Custom.Parse(Edited);

	if (Custom.Lookup('Z', false) != Attack || Custom.Lookup('J', false) || Custom.Lookup('J', true) != FastForward)
	{
		throw std::runtime_error(Diagnostic::CustomProfile);
	}

	Edited.replace(Edited.find("[Z, PadRT]"), 10, "[L, PadRT]");

	try
	{
		Custom.Parse(Edited);
		throw std::runtime_error(Diagnostic::ConflictingBindingAccepted);
	}

	catch (const std::invalid_argument&)
	{
		if (Custom.Lookup('Z', false) != Attack)
		{
			throw std::runtime_error(Diagnostic::BadProfileCorruptedTheCurrentMapping);
		}
	}

	if (Area.left != 0 || Area.top != 0 || Area.right != ClientWidth || Area.bottom != ClientHeight)
	{
		throw std::runtime_error(Diagnostic::GameMustFillTheInitialClientArea);
	}

	SetWindowPos(Window, nullptr, 0, 0, 560, 590, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	RedrawWindow(Window, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
	Layout();

	if (RenderScale != 2 || 4 * (Area.right - Area.left) != 3 * (Area.bottom - Area.top))
	{
		throw std::runtime_error(Diagnostic::ResizeDistortedTheCanvas);
	}

	SetWindowPos(Window, nullptr, 0, 0, 720, 840, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	Layout();

	if (RenderScale != 4 || 4 * (Area.right - Area.left) != 3 * (Area.bottom - Area.top))
	{
		throw std::runtime_error(Diagnostic::ResizeDistortedTheCanvas);
	}

	SetWindowPos(Window, nullptr, 0, 0, 500, 580, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	Layout();

	if (RenderScale != 2)
	{
		throw std::runtime_error(Diagnostic::ResizeDistortedTheCanvas);
	}
}

void Desktop::TestDisplay()
{
	if (Bindings.Lookup('1', false) != GameSpeed || Bindings.Lookup('2', false) != OpenTrainer ||
		Bindings.Lookup(VK_NUMPAD2, false) != Digit2 || Bindings.Lookup(VK_F2, false) ||
		Bindings.Lookup(VK_F3, false) || Bindings.Lookup(VK_F9, false) || Bindings.Lookup(VK_F11, false))
	{
		throw std::runtime_error(Diagnostic::PresentationShortcutMigration);
	}

	std::ifstream Defaults(Directory / L"Controls.yaml");
	std::ostringstream Contents;
	Contents << Defaults.rdbuf();
	std::string Profile = Contents.str();
	Profile.resize(Profile.find("GameSpeed:"));
	Profile.insert(Profile.find("Num2,"), "2, ");
	Controls Legacy;
	Legacy.Parse(Profile + "DisplayMode: [F2]\nGameSpeed: [F3]\nFullscreen: [F11]\nTrainer: [F9]\n");

	if (Legacy.Lookup('1', false) != GameSpeed || Legacy.Lookup('2', false) != OpenTrainer ||
		Legacy.Lookup(VK_F11, false))
	{
		throw std::runtime_error(Diagnostic::LegacySpeedAndTrainer);
	}

	Legacy.Parse(Profile);

	if (Legacy.Lookup('2', true) != OpenTrainer || Legacy.Lookup(VK_NUMPAD2, false) != Digit2)
	{
		throw std::runtime_error(Diagnostic::LegacyNumericBindings);
	}

	Route('1', true);
	Route('1', true);
	Route('1', false);
	SaveDisplay();
	SpeedIndex = 0;
	ReadDisplay();

	if (Mode != ViewMode::Detailed || SpeedIndex != 1 || !Pulses.empty() || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostic::SpeedPreferencesOrKeyLatch);
	}

	for (int Index = 1; Index < int(SpeedPercent.size()); ++Index)
	{
		CycleSpeed();
	}

	OpenWindow(false);
	Presentation Sample;
	Bitmap Canvas{240, 320, std::vector<uint32_t>(240 * 320, 0xff050506)};
	const std::array<uint32_t, 4> Sheet = {0xffff4400, 0xffff4400, 0xff227733, 0};
	Sample.Begin(Canvas, ViewMode::Detailed);
	Sample.Track({5, 2, 1, 10, 10});
	Sample.DrawSpriteRegion(10, 10, 2, 2, Sheet);
	Sample.End(Canvas);
	Sample.Begin(Canvas, ViewMode::Detailed);
	Sample.Track({5, 2, 1, 14, 10});
	Sample.DrawSpriteRegion(14, 10, 2, 2, Sheet);
	Sample.Track({});
	Sample.Solid(13, 10, 1, 1, 0xff0066ff);
	Sample.End(Canvas);
	Sample.Compose(0.5);
	const Bitmap& Half = Sample.FrameImage();

	if (Half.Width != 480 || Half.Height != 640 || Half.Pixels[20 * 480 + 24] != Sheet[0] ||
		Half.Pixels[20 * 480 + 26] != 0xff0066ff || Half.Pixels[20 * 480 + 28] != 0xff050506)
	{
		throw std::runtime_error(Diagnostic::IncorrectSpritePositionOrOverlayOrdering);
	}

	Sample.Begin(Canvas, ViewMode::Pixel);
	Sample.Track({5, 3, 1, 16, 10});
	Sample.DrawSpriteRegion(16, 10, 2, 2, Sheet);
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostic::ChangedActionMustResetMotion);
	}

	Sample.Forget(5);
	Sample.Begin(Canvas, ViewMode::Pixel);
	Sample.Track({5, 3, 1, 18, 10});
	Sample.DrawSpriteRegion(18, 10, 2, 2, Sheet);
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostic::RecycledActorInheritedMotion);
	}

	Sample.Reset();
	const SpriteRegion Sleeve{30, 2, 8, 2, 2, 0};

	for (int X : {10, 14})
	{
		Sample.Begin(Canvas, ViewMode::Detailed);
		Sample.Track({5, 3, 1, 8, 8});
		Sample.DrawSpriteRegion(X, 10, 2, 2, Sheet, Sleeve);
		Sample.End(Canvas);
	}

	Sample.Compose(0.5);

	if (!Sample.HasPoseMotion() || Sample.FrameImage().Pixels[20 * 480 + 24] != Sheet[0])
	{
		throw std::runtime_error(Diagnostic::StationaryActorLostMovingPart);
	}

	Sample.Begin(Canvas, ViewMode::Detailed);
	Sample.Track({5, 3, 1, 8, 8});
	Sample.DrawSpriteRegion(16, 10, 2, 2, Sheet, {30, 2, 8, 2, 2, 2});
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostic::NewSpriteTransformInheritedMotion);
	}

	Log(L"PASS hotkeys, speed, detailed mode, layers, poses, action cuts and recycled actors");
}

void Desktop::TestIntro(Engine& Session, int Frame)
{
	XINPUT_GAMEPAD Pad{};
	Connected = true;

	if (Steps.contains(Frame))
	{
		int Source = Steps.at(Frame);

		if (Source == 408 || Source == 409 || Source == 'J' || Source == 'L')
		{
			int Expected = Source == 408 || Source == 'J' ? FastForward : Skip;

			if (!Story || Bindings.Lookup(Source, Story) != Expected)
			{
				throw std::runtime_error(Diagnostic::StoryControlsDidNotActivate);
			}
		}

		if (Source == 408 || Source == 409)
		{
			Pad.wButtons = Source == 408 ? XINPUT_GAMEPAD_LEFT_SHOULDER : XINPUT_GAMEPAD_RIGHT_SHOULDER;
		}
		else
		{
			Route(Source, true);
			Route(Source, false);
		}
	}

	ApplyController(Pad);

	if (Frame == MaxFrames)
	{
		if (Story || Session.Skipping() || !Session.FinishedIntro() || !Previous.empty())
		{
			throw std::runtime_error(Diagnostic::IntroDidNotEndCleanlyInGameplay);
		}

		Log(L"PASS story controls and return to gameplay");
		throw Finished{};
	}
}

void Desktop::ToggleMute()
{
	Muted = !Muted;

	Music.Suspend(Muted || Paused);
	UpdateTitle();
}

void Desktop::TogglePause()
{
	Paused = !Paused;
	RestartClock = true;
	Pulses.clear();
	Music.Suspend(Muted || Paused);
}

void Desktop::ToggleTrainer()
{
	if (!Active)
	{
		return;
	}

	if (Panel.Open())
	{
		Panel.Close();
		Pressed.clear();
		Pulses.clear();

		if (!Test && GetForegroundWindow() == Window)
		{
			SetFocus(Window);
			SetCursor(nullptr);
		}

		if (ResumeAfterTrainer && (Test || GetForegroundWindow() == Window))
		{
			TogglePause();
		}
	}
	else
	{
		ResumeAfterTrainer = !Paused;

		if (ResumeAfterTrainer)
		{
			TogglePause();
		}

		Pressed.clear();
		Pulses.clear();

		if (!Panel.Start(Window, *Active))
		{
			Log(GameText::DesktopToggleTrainerLine1);

			if (ResumeAfterTrainer)
			{
				TogglePause();
			}

			return;
		}

		if (Bindings.Lookup('2', Story) != OpenTrainer)
		{
			SetDlgItemTextW(GetDlgItem(Window, TrainerDialog), IDCANCEL, GameText::DesktopToggleTrainerLine2);
		}

		if (!Test)
		{
			SetCursor(LoadCursorW(nullptr, IDC_ARROW));
		}
	}

	Layout();
	InvalidateRect(Window, nullptr, FALSE);
}

void Desktop::UpdateTitle()
{
	if (!Window)
	{
		return;
	}

	Wide Title = Game.Title;
	Title += GameText::DesktopUpdateTitleLine1;
	Title += GameText::TitleDivider + std::to_wstring(SpeedPercent[SpeedIndex]) + GameText::PercentSign;

	if (Muted)
	{
		Title += GameText::DesktopUpdateTitleLine2;
	}

	SetWindowTextW(Window, Title.c_str());
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR Arguments, int)
{
	Wide Command = Arguments;
	Command.erase(0, Command.find_first_not_of(L" \t\r\n"));
	Command.erase(Command.find_last_not_of(L" \t\r\n") + 1);

	const bool Automated = Command.starts_with(L"--");
	try
	{
		SetProcessDPIAware();
		Desktop Host(Automated);
		return Host.Run(Command);
	}

	catch (const std::exception& Error)
	{
		if (!Automated)
		{
			MessageBoxW(nullptr, FromUtf8(Error.what()).c_str(), Game.Title, MB_OK | MB_ICONERROR);
		}

		return 4;
	}
}
