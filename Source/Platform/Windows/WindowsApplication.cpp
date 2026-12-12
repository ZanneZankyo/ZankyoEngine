#include "WindowsApplication.h"
#include "WindowsUtils.h"
#include "Engine/Input.h"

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
			return window->ProcessMessages(windowHandle, wmMessageCode, wParam, lParam);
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

void WindowsApplication::HideCursor()
{
	SetCursorVisible(false);
}

void WindowsApplication::ShowCursor()
{
	SetCursorVisible(true);
}

void WindowsApplication::SetCursorVisible(bool isVisible)
{
	if (IsCursorVisible == isVisible)
	{
		return;
	}
	IsCursorVisible = isVisible;

	POINT cursorPosition{};
	RECT clientRect{};
	if (GetCursorPos(&cursorPosition) &&
		WindowFromPoint(cursorPosition) == WindowHandle &&
		ScreenToClient(WindowHandle, &cursorPosition) &&
		GetClientRect(WindowHandle, &clientRect) &&
		PtInRect(&clientRect, cursorPosition))
	{
		SetCursor(isVisible ? LoadCursor(nullptr, IDC_ARROW) : nullptr);
	}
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
	windowClassDesc.hCursor = LoadCursor(nullptr, IDC_ARROW);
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

	SetWindowLongPtr(WindowHandle, GWLP_USERDATA, (LONG_PTR)this);
	ShowWindow(WindowHandle, SW_SHOWMAXIMIZED);
	SetForegroundWindow(WindowHandle);
	SetFocus(WindowHandle);

	DisplayDeviceContext = GetDC(WindowHandle);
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

LRESULT WindowsApplication::ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
	unsigned char asKey = static_cast<unsigned char>(wParam);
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
	case WM_SETCURSOR:
		if (!IsCursorVisible && LOWORD(lParam) == HTCLIENT && reinterpret_cast<HWND>(wParam) == windowHandle)
		{
			SetCursor(nullptr);
			return TRUE;
		}
		break;

	case WM_SYSCOMMAND:
		// Bare Alt and F10 request the menu without a mnemonic.
		if ((wParam & 0xFFF0u) == SC_KEYMENU && lParam == 0)
		{
			return 0;
		}
		break;

	case WM_SYSKEYDOWN:
		if (wParam != VK_MENU)
		{
			break;
		}
		[[fallthrough]];
	case WM_KEYDOWN:
		Input::RegisterKeyDown(asKey);
		break;
	case WM_SYSKEYUP:
		if (wParam != VK_MENU)
		{
			break;
		}
		[[fallthrough]];
	case WM_KEYUP:
		Input::RegisterKeyUp(asKey);
		break;
	case WM_CHAR:
		Input::RegisterKeyChar(asKey);
		break;

	case WM_LBUTTONDOWN:
		Input::RegisterKeyDown(KeyCode::Lmb);
		break;
	case WM_LBUTTONUP:
		Input::RegisterKeyUp(KeyCode::Lmb);
		break;

	case WM_RBUTTONDOWN:
		Input::RegisterKeyDown(KeyCode::Rmb);
		break;
	case WM_RBUTTONUP:
		Input::RegisterKeyUp(KeyCode::Rmb);
		break;

	case WM_MBUTTONDOWN:
		Input::RegisterKeyDown(KeyCode::Mmb);
		break;
	case WM_MBUTTONUP:
		Input::RegisterKeyUp(KeyCode::Mmb);
		break;
	case WM_SETFOCUS:
		Input::OnGainFocus();
		/*if(e_getFocus != nullptr)
			e_getFocus();*/
		break;

	case WM_KILLFOCUS:
		Input::RegisterKeyUp(KeyCode::Alt);
		Input::OnLostFocus();
		/*if(e_lostFocus != nullptr)
			e_lostFocus();*/
		break;
	
	case WM_MOUSEWHEEL:
		{
			short wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
			if (wheelDelta > 0)
				Input::RegisterKeyDown(KeyCode::WheelUp);
			else if (wheelDelta < 0)
				Input::RegisterKeyDown(KeyCode::WheelDown);
			break;
		}
	default:
		break;

	}
	return DefWindowProc(windowHandle, wmMessageCode, wParam, lParam);
}
