#include "Input.h"

#include "Math/Math.h"
#include "Platform/Windows/WindowsApplication.h"

namespace
{
    Input sInput;
}

void Input::RegisterKeyDown(uint8 keyIndex)
{
	bool wasDown = sInput.AreKeyPressed[keyIndex].IsDown;
	sInput.AreKeyPressed[keyIndex].IsDown = true;

	if (sInput.AreKeyPressed[keyIndex].IsDown != wasDown)
		sInput.AreKeyPressed[keyIndex].JustChanged = true;
	else
		sInput.AreKeyPressed[keyIndex].JustChanged = false;
}

void Input::RegisterKeyUp(uint8 keyIndex)
{
	bool wasDown = sInput.AreKeyPressed[keyIndex].IsDown;
	sInput.AreKeyPressed[keyIndex].IsDown = false;

	if (sInput.AreKeyPressed[keyIndex].IsDown != wasDown)
		sInput.AreKeyPressed[keyIndex].JustChanged = true;
	else
		sInput.AreKeyPressed[keyIndex].JustChanged = false;
}

void Input::RegisterKeyChar(uint8 keyChar)
{
	sInput.CharInput.push_back(keyChar);
}

void Input::BeginFrame()
{
	//XboxInput::StaticBeginFrame();
}

void Input::EndFrame()
{
	sInput.AreKeyPressed[KeyCode::WheelUp].IsDown = false;
	sInput.AreKeyPressed[KeyCode::WheelDown].IsDown = false;
	for (uint32 keyIndex = 0; keyIndex < static_cast<uint32>(KeyCode::Num); ++keyIndex)
	{
		sInput.AreKeyPressed[keyIndex].JustChanged = false;
	}
	sInput.CharInput.clear();
	//XboxInput::StaticEndFrame();
}

bool Input::IsKeyDown(uint8 keyIndex)
{
	return sInput.AreKeyPressed[keyIndex].IsDown;
}

bool Input::WasKeyJustPressed(uint8 keyIndex)
{
	return IsKeyDown(keyIndex) && sInput.AreKeyPressed[keyIndex].JustChanged;
}

bool Input::WasKeyJustReleased(uint8 keyIndex)
{
	return !IsKeyDown(keyIndex) && sInput.AreKeyPressed[keyIndex].JustChanged;
}

std::vector<uint8> Input::GetAllKeyJustPressed()
{
	std::vector<uint8> keys;
	for (int index = 0; index < NUM_KEYBOARD_KEYS; index++)
	{
		if (WasKeyJustPressed((uint8)index))
		keys.push_back((uint8)index);
	}
	return keys;
}

std::vector<uint8> Input::GetAllCharInput()
{
	return sInput.CharInput;
}

void Input::SetCursorPosition(const Vector2i& position)
{
	SetCursorPos(position.x, position.y);
}

Vector2i Input::GetCursorPosition()
{
	POINT rawCursorPos;
	GetCursorPos(&rawCursorPos);
	return Vector2i(rawCursorPos.x, rawCursorPos.y);
}

Vector2f Input::GetNormalizedCursorPosition(const Vector2i& windowTopLeftPosition, const Vector2i& windowSize)
{
	Vector2i cursorPosition = GetCursorPosition();
	float x = Math::RangeMap((float)cursorPosition.x, (float)windowTopLeftPosition.x, (float)windowTopLeftPosition.x + (float)windowSize.x, 0.f, 1.f);
	float y = 1.f - Math::RangeMap((float)cursorPosition.y, (float)windowTopLeftPosition.y, (float)windowTopLeftPosition.y + (float)windowSize.y, 0.f, 1.f);
	return Vector2f(x, y);
}

void Input::ShowMouseCursor(bool isNowVisible)
{
	Application* application = Application::GetInstance();
	if (application == nullptr)
	{
		return;
	}

	if (isNowVisible)
	{
		application->ShowCursor();
	}
	else
	{
		application->HideCursor();
	}
}

Vector2f& Input::GetMouseSensitivity()
{
	return sInput.MouseSensitivity;
}

void Input::GetInput(std::string& inputStream)
{
	std::vector<uint8> pressedKeys = GetAllCharInput();
	for (const auto& key : pressedKeys)
	{
		if (
			   key == static_cast<uint8>(KeyCode::Escape)
			|| key == static_cast<uint8>(KeyCode::Enter)
			|| key == static_cast<uint8>(KeyCode::Space)
			|| key == static_cast<uint8>(KeyCode::Up)
			|| key == static_cast<uint8>(KeyCode::Down)
			|| key == static_cast<uint8>(KeyCode::Left)
			|| key == static_cast<uint8>(KeyCode::Right)
			|| key == static_cast<uint8>(KeyCode::Tab)
			|| key == static_cast<uint8>(KeyCode::Shift)
			|| key == static_cast<uint8>(KeyCode::Ctrl)
			|| key == static_cast<uint8>(KeyCode::Alt)
			|| key == static_cast<uint8>(KeyCode::Lmb)
			|| key == static_cast<uint8>(KeyCode::Rmb)
			|| key == static_cast<uint8>(KeyCode::Mmb)
			|| key == static_cast<uint8>(KeyCode::WheelUp)
			|| key == static_cast<uint8>(KeyCode::WheelDown)
			|| key == static_cast<uint8>(KeyCode::Grave)
			|| key == static_cast<uint8>(KeyCode::F1)
			|| key == static_cast<uint8>(KeyCode::F2)
			|| key == static_cast<uint8>(KeyCode::F3)
			|| key == static_cast<uint8>(KeyCode::F4)
			|| key == static_cast<uint8>(KeyCode::F5)
			|| key == static_cast<uint8>(KeyCode::F6)
			|| key == static_cast<uint8>(KeyCode::F7)
			|| key == static_cast<uint8>(KeyCode::F8)
			|| key == static_cast<uint8>(KeyCode::F9)
			|| key == static_cast<uint8>(KeyCode::F10)
			|| key == static_cast<uint8>(KeyCode::F11)
			|| key == static_cast<uint8>(KeyCode::F12)
			|| key == static_cast<uint8>(KeyCode::PageUp)
			|| key == static_cast<uint8>(KeyCode::PageDown)
			|| key == static_cast<uint8>(KeyCode::End)
			|| key == static_cast<uint8>(KeyCode::Home)
			)
			continue;
		if (key == static_cast<uint8>(KeyCode::BackSpace))
		{
			if(!inputStream.empty())
				inputStream.pop_back();
			continue;
		}
		inputStream.push_back(static_cast<char>(key));
			
	}
}

Vector2i Input::GetScreenCenter()
{
	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
	GetClientRect(desktopWindowHandle, &desktopRect);
	Vector2i screenCenter;
	screenCenter.x = (desktopRect.right - desktopRect.left) / 2;
	screenCenter.y = (desktopRect.bottom - desktopRect.top) / 2;
	return screenCenter;
}

Input * Input::GetInstance()
{
	return &sInput;
}

void Input::OnGainFocus()
{
	sInput.IsWindowFocused = true;
	for (const auto& callback : sInput.OnGainFocusCallback)
	{
		callback();
	}
}

void Input::OnLostFocus()
{
	sInput.IsWindowFocused = false;
	for (const auto& callback : sInput.OnLostFocusCallback)
	{
		callback();
	}
}

bool Input::IsFocused()
{
	return sInput.IsWindowFocused;
}

void Input::RegisterOnGainFocusCallback(InputCallback&& callback)
{
	sInput.OnGainFocusCallback.emplace_back(std::move(callback));
}

void Input::RegisterOnLostFocusCallback(InputCallback&& callback)
{
	sInput.OnLostFocusCallback.emplace_back(std::move(callback));
}
