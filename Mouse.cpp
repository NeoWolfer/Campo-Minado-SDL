#include <sdl.h>
#include "Mouse.h"

Mouse* Mouse::pInstance = 0;

Mouse::Mouse()
{
    iX = 0;
    iY = 0;
    this->bLButtonPressed = false;
    this->bMButtonPressed = false;
    this->bRButtonPressed = false;
}

Mouse* Mouse::CreateInstance()
{
    if(Mouse::pInstance == 0)
    {
        Mouse::pInstance = new Mouse();
    }

    return Mouse::pInstance;
}

int Mouse::GetX()
{
    return this->iX;
}

void Mouse::SetX(int x)
{
    this->iX = x;
}

int Mouse::GetY()
{
    return this->iY;
}

void Mouse::SetY(int y)
{
    this->iY = y;
}

bool Mouse::GetLButtonPressed()
{
    return this->bLButtonPressed;
}

void Mouse::SetLButtonPressed(bool pressed)
{
    this->bLButtonPressed = pressed;
}

bool Mouse::GetMButtonPressed()
{
    return this->bMButtonPressed;
}

void Mouse::SetMButtonPressed(bool pressed)
{
    this->bMButtonPressed = pressed;
}

bool Mouse::GetRButtonPressed()
{
    return this->bRButtonPressed;
}

void Mouse::SetRButtonPressed(bool pressed)
{
    this->bRButtonPressed = pressed;
}
