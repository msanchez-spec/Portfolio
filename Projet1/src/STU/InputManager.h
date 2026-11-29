#pragma once
#include "Maths.h"

enum SDL_Scancode;

class InputManager
{
public:
	static InputManager& Get();

	void Update();

	Vector2 GetMousePosition();

	bool IsKeyDown(SDL_Keycode key);
	bool IsKeyHeld(SDL_Keycode key);
	bool IsKeyReleased(SDL_Keycode key);

	bool IsMouseDown(int button);
	bool IsMouseHeld(int button);
	bool IsMouseReleased(int button);

private :
	InputManager();

	const Uint8* m_keyboardState;
	Uint8 m_prevKeyboardState[SDL_NUM_SCANCODES] = {0};

	Uint32 m_mouseState = 0;
	Uint32 m_prevMouseState = 0;
};

