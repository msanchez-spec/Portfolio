#include <SDL.h>
#include <iostream>
#include "InputManager.h"
#include "Maths.h"

InputManager::InputManager()
{
	m_keyboardState = SDL_GetKeyboardState(NULL);
}

InputManager& InputManager::Get()
{
	static InputManager Instance;
	return Instance;
}

void InputManager::Update()
{
	memcpy(m_prevKeyboardState, m_keyboardState, SDL_NUM_SCANCODES * sizeof(Uint8));
	SDL_PumpEvents();

	m_prevMouseState = m_mouseState;
	m_mouseState = SDL_GetMouseState(NULL, NULL);
}

Vector2 InputManager::GetMousePosition()
{
	Vector2 mousePos;
	SDL_GetMouseState(&mousePos.x, &mousePos.y);
	return mousePos;
}

bool InputManager::IsKeyDown(SDL_Keycode key)
{
	SDL_Scancode scancode = SDL_GetScancodeFromKey(key);
	return m_prevKeyboardState[scancode] == 0 && m_keyboardState[scancode] == 1;
}
bool InputManager::IsKeyHeld(SDL_Keycode key)
{
	SDL_Scancode scancode = SDL_GetScancodeFromKey(key);
	return m_keyboardState[scancode];
}
bool InputManager::IsKeyReleased(SDL_Keycode key)
{
	SDL_Scancode scancode = SDL_GetScancodeFromKey(key);
	return m_prevKeyboardState[scancode] == 1 && m_keyboardState[scancode] == 0;
}

bool InputManager::IsMouseDown(int button)
{
	return (m_prevMouseState & SDL_BUTTON(button)) == 0 && (m_mouseState & SDL_BUTTON(button)) == 1;
}
bool InputManager::IsMouseHeld(int button)
{
	return (m_mouseState & SDL_BUTTON(button)) != 0;
}
bool InputManager::IsMouseReleased(int button)
{
	return (m_prevMouseState & SDL_BUTTON(button)) == 1 && (m_mouseState & SDL_BUTTON(button)) == 0;
}