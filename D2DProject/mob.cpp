#include "pch.h"
#include "mob.h"

Mob::Mob()
{
}

Entity::Type Mob::GetType() const
{
    return Type::MOB;
}

float Mob::GetSpeed() const noexcept
{
    return speed;
}

void Mob::SetSpeed(float speed) noexcept
{
    this->speed = speed;
}

float Mob::GetAngle() const noexcept
{
    return angle;
}

void Mob::SetAngle(float angle) noexcept
{
    if (angle >= PI)
        angle -= 2 * PI;
    else if (angle <= -PI)
        angle += 2 * PI;
    this->angle = angle;
}

RECT Mob::GetBound() const noexcept
{
    return bound;
}

void Mob::SetBound(RECT rect) noexcept
{
    bound = rect;
}

bool Mob::IsInBoundLeft() const noexcept
{
    return GetCornerInt().x > bound.left;
}

bool Mob::IsInBoundRight() const noexcept
{
    return GetCornerInt().x + GetWidth() <= bound.right;
}

bool Mob::IsInBoundTop() const noexcept
{
    return GetCornerInt().y > bound.top;
}

bool Mob::IsInBoundBottom() const noexcept
{
    return GetCornerInt().y + GetHeight() <= bound.bottom;
}

bool Mob::IsInBound() const noexcept
{
    return IsInBoundLeft() && IsInBoundRight() && IsInBoundTop() && IsInBoundBottom();
}
