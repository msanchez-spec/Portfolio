#include "Button.h"
#include "InputManager.h"

Button::Button(SDL_Renderer* r, const char* fp) : Image(r, fp)
{
    m_isClickable = true;
}

bool Button::IsHovered()
{
    InputManager& im = InputManager::Get();

    Vector2 mousePos = im.GetMousePosition();

    return (mousePos.x >= m_x && mousePos.x <= m_x + m_width && mousePos.y >= m_y && mousePos.y <= m_y + m_height);
}

bool Button::IsClicked()
{
    InputManager& input = InputManager::Get();
    
    return IsHovered() && input.IsMouseDown(SDL_BUTTON_LEFT) && m_isClickable;
}

bool Button::IsReleased()
{
    InputManager& input = InputManager::Get();

    return IsHovered() && input.IsMouseReleased(SDL_BUTTON_LEFT);
}

void Button::Draw(SDL_Renderer* renderer)
{
    if (m_isClickable == false)
    {
        Image::Draw(renderer, GetFrame(2, 0));
        return;
    }

    if (IsHovered()) 
    {
        SDL_Rect src = GetFrame(1, 0);
        SDL_Rect dst{ m_x - 5, m_y - 5, m_width + 10, m_height + 10 };
        SDL_RenderCopy(renderer, m_texture, &src, &dst);
    }
    else
    {
        Image::Draw(renderer, GetFrame(0, 0));
    }
}

