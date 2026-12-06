#include "WindowsApplication.h"
#include "WindowsUtils.h"
#include "Renderer/RHI/Vulkan/Vulkan.h"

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
	width = ResolutionX;
	height = ResolutionY;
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

void WindowsApplication::ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
}
