#include "WindowsApplication.h"
#include "WindowsUtils.h"

#if RHI_VULKAN
#include "Renderer/RHI/Vulkan/Vulkan.h"
#endif

namespace
{
	LRESULT CALLBACK ProcessWindowMessage(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
	{
		WindowsApplication *window = (WindowsApplication*)GetWindowLongPtr(windowHandle, GWLP_USERDATA);
		if (window != nullptr && window->IsOpen())
		{
			window->ProcessMessages(windowHandle, wmMessageCode, wParam, lParam);
		}
		return DefWindowProc(windowHandle, wmMessageCode, wParam, lParam);
	}

	static HINSTANCE GetCurrentHINSTANCE()
	{
		return GetModuleHandle(NULL);
	}
}

WindowsApplication::WindowsApplication(const std::string& applicationName)
	:Application(applicationName)
{
	OpenWindow();
#if RHI_VULKAN
	RenderHardwardInterface = new Vulkan();
#endif
}

WindowsApplication::~WindowsApplication()
{
	if (RenderHardwardInterface != nullptr)
	{
		delete RenderHardwardInterface;
		RenderHardwardInterface = nullptr;
	}
}

void WindowsApplication::Run(ApplicationEntryPoint gameEntryPoint)
{
	gameEntryPoint();
}

void WindowsApplication::GetFramebufferSize(int& width, int& height)
{
	RECT clientRect{};
	if (IsIconic(WindowHandle) || !GetClientRect(WindowHandle, &clientRect))
	{
		width = 0;
		height = 0;
		return;
	}
	width = clientRect.right - clientRect.left;
	height = clientRect.bottom - clientRect.top;
}

void WindowsApplication::RunMessagePump()
{
	MSG queuedMessage;
	while (true)
	{
		const BOOL wasMessagePresent = PeekMessage(&queuedMessage, NULL, 0, 0, PM_REMOVE);
		if (!wasMessagePresent)
			break;

		TranslateMessage(&queuedMessage);
		DispatchMessage(&queuedMessage);
	}
}

void WindowsApplication::SetWindowResizeCallback(void(* callback)())
{
	WindowResizeCallback = callback;
}

void WindowsApplication::OpenWindow()
{
	SetProcessDPIAware();
	
	WNDCLASSEX windowClassDesc = {};
	windowClassDesc.cbSize = sizeof(windowClassDesc);
	std::wstring wApplicationName = WindowsUtils::strToWStr(ApplicationName);
	windowClassDesc.lpszClassName = wApplicationName.c_str();
	windowClassDesc.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDesc.lpfnWndProc = static_cast<WNDPROC>(ProcessWindowMessage);
	windowClassDesc.hInstance = GetModuleHandle(nullptr);
	RegisterClassEx(&windowClassDesc);
	
	const DWORD windowStyleFlags = WS_CAPTION | WS_BORDER | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_OVERLAPPED;
	const DWORD windowStyleExFlags = WS_EX_APPWINDOW;

	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
	GetClientRect(desktopWindowHandle, &desktopRect);

	//get desktop resolution
	int desktopWidth = desktopRect.right - desktopRect.left;
	int desktopHeight = desktopRect.bottom - desktopRect.top;

	int windowWidth = ResolutionX;
	int windowHeight = ResolutionY;

	int windowOffsetX = (desktopWidth - windowWidth) / 2;
	int windowOffsetY = (desktopHeight - windowHeight) / 2;

	int left = windowOffsetX;
	int right = left + windowWidth;
	int top = windowOffsetY;
	int bottom = top + windowHeight;

	WindowPositionX = left;
	WindowPositionY = top;

	RECT windowRect = { left, top, right, bottom };
	AdjustWindowRectEx(&windowRect, windowStyleFlags, FALSE, windowStyleExFlags); //not affected by client border;
	
	WindowHandle = CreateWindowEx(
		windowStyleExFlags,
		windowClassDesc.lpszClassName,
		wApplicationName.c_str(),
		windowStyleFlags,
		windowRect.left,
		windowRect.top,
		windowRect.right - windowRect.left,
		windowRect.bottom - windowRect.top,
		NULL,
		NULL,
		GetCurrentHINSTANCE(),
		NULL);

	ShowWindow(WindowHandle, SW_SHOW);
	SetForegroundWindow(WindowHandle);
	SetFocus(WindowHandle);
	SetWindowLongPtr(WindowHandle, GWLP_USERDATA, (LONG_PTR)this);

	DisplayDeviceContext = GetDC(WindowHandle);

	HCURSOR cursor = LoadCursor(NULL, IDC_ARROW);
	SetCursor(cursor);
}

void WindowsApplication::ResizeWindow(int width, int height)
{
	ResolutionX = width;
	ResolutionY = height;
	if (auto* rhi = RHI::GetInstance())
	{
		rhi->FramebufferResized = true;
	}
}

void WindowsApplication::ProcessMessages(HWND, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
	unsigned char asKey = (unsigned char)wParam;
	switch (wmMessageCode)
	{

	case WM_CLOSE:
	case WM_DESTROY:
	case WM_QUIT:
		Close();
		break;
	case WM_SIZE:
		ResizeWindow(LOWORD(lParam), HIWORD(lParam));
		break;
/*
	case WM_KEYDOWN:
		InputSystem::RegisterKeyDown(asKey);
		break;
	case WM_KEYUP:
		InputSystem::RegisterKeyUp(asKey);
		break;
	case WM_CHAR:
		InputSystem::RegisterKeyChar(asKey);
		break;

	case WM_LBUTTONDOWN:
		InputSystem::RegisterKeyDown(KEYCODE_LMB);
		break;
	case WM_LBUTTONUP:
		InputSystem::RegisterKeyUp(KEYCODE_LMB);
		break;

	case WM_RBUTTONDOWN:
		InputSystem::RegisterKeyDown(KEYCODE_RMB);
		break;
	case WM_RBUTTONUP:
		InputSystem::RegisterKeyUp(KEYCODE_RMB);
		break;

	case WM_MBUTTONDOWN:
		InputSystem::RegisterKeyDown(KEYCODE_MMB);
		break;
	case WM_MBUTTONUP:
		InputSystem::RegisterKeyUp(KEYCODE_MMB);
		break;
	case WM_SETFOCUS:
		InputSystem::OnGainFocus();
		if(e_getFocus != nullptr)
			e_getFocus();
		break;

	case WM_KILLFOCUS:
		InputSystem::OnLostFocus();
		if(e_lostFocus != nullptr)
			e_lostFocus();
		break;
	
		

	case WM_MOUSEWHEEL:
		{
			short wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
			if (wheelDelta > 0)
				InputSystem::RegisterKeyDown(KEYCODE_WHEEL_UP);
			else if (wheelDelta < 0)
				InputSystem::RegisterKeyDown(KEYCODE_WHEEL_DOWN);
			break;
		}*/
	default:
		break;

	}
}

void WindowsApplication::Close()
{
	IsAppOpen = false;
}
