#pragma once
#include <functional>
#include <vector>

#include "Array.h"
#include "Math/Vector.h"

constexpr int NUM_KEYBOARD_KEYS = 256;

enum class KeyCode : uint8
{
	Escape = 0x1B,
	Enter = 0x0D,
	Space = 0x20,
	Up = 0x26,
	Down = 0x28,
	Left = 0x25,
	Right = 0x27,
	BackSpace = 0x08,
	Tab = 0x09,
	Shift = 0x10,
	Ctrl = 0x11,
	Alt = 0x12,
	Lmb = 0x01,
	Rmb = 0x02,
	Mmb = 0x03,
	WheelUp = 0x04,
	WheelDown = 0x05,
	Grave = 192,
	F1 = 0x70,
	F2 = 0x71,
	F3 = 0x72,
	F4 = 0x73,
	F5 = 0x74,
	F6 = 0x75,
	F7 = 0x76,
	F8 = 0x77,
	F9 = 0x78,
	F10 = 0x79,
	F11 = 0x7A,
	F12 = 0x7B,
	PageUp = 0x21,
	PageDown = 0x22,
	End = 0x23,
	Home = 0x24,

	Num = 0xFF,
};

constexpr uint8 ToChar(KeyCode keyCode)
{
	return static_cast<uint8>(keyCode); 
}

struct KeyState
{
	bool IsDown;
	bool JustChanged;
};

using InputCallback = std::function<void()>;

class Input
{
public:
	
	std::vector<uint8> CharInput;
	bool IsWindowFocused = true;

	//Updates
	
	static void RegisterKeyDown(uint8 keyIndex);
	static void RegisterKeyDown(KeyCode keyIndex) { RegisterKeyDown(ToChar(keyIndex)); }
	static void RegisterKeyUp(uint8 keyIndex);
	static void RegisterKeyUp(KeyCode keyIndex) { RegisterKeyUp(ToChar(keyIndex)); }
	static void RegisterKeyChar(uint8 keyChar);
	static void BeginFrame();
	static void EndFrame();

	//Queries
	static bool IsKeyDown(uint8 keyIndex);
	static bool IsKeyDown(KeyCode keyIndex) { return IsKeyDown(ToChar(keyIndex)); }
	static bool WasKeyJustPressed(uint8 keyIndex);
	static bool WasKeyJustPressed(KeyCode keyIndex) { return WasKeyJustPressed(ToChar(keyIndex)); }
	static bool WasKeyJustReleased(uint8 keyIndex);
	static bool WasKeyJustReleased(KeyCode keyIndex) { return WasKeyJustReleased(ToChar(keyIndex)); }
	static std::vector<uint8> GetAllKeyJustPressed();
	static std::vector<uint8> GetAllCharInput();

	//Mouse
	static void SetCursorPosition(const Vector2i& position);
	static Vector2i GetCursorPosition();
	static Vector2f GetNormalizedCursorPosition(const Vector2i& windowTopLeftPosition, const Vector2i& windowSize);
	static void ShowMouseCursor(bool isNowVisible);
	static Vector2f& GetMouseSensitivity();

	static void GetInput(std::string& inputStream);

	//Window
	static Vector2i GetScreenCenter();
	static Input* GetInstance();
	static void OnGainFocus();
	static void OnLostFocus();
	static bool IsFocused();
	static void RegisterOnGainFocusCallback(InputCallback&& callback);
	static void RegisterOnLostFocusCallback(InputCallback&& callback);
private:
	EnumArray<KeyCode, KeyState> AreKeyPressed;
	Vector2f MouseSensitivity = {0.25f,0.25f};
	std::vector<InputCallback> OnGainFocusCallback;
	std::vector<InputCallback> OnLostFocusCallback;
};