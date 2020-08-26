#include "pch.h"
#include "mob.h"

Mob::Mob()
    :
    speed(0.0f), speed_prev(0.0f),
    angle(0.0f), angle_prev(0.0f)
{
}

Entity::Type Mob::GetType() const noexcept
{
    return Type::MOB;
}

float Mob::GetSpeed() const noexcept
{
    return speed;
}

void Mob::SetSpeed(float speed) noexcept
{
    speed_prev = this->speed;
    this->speed = speed;
}

void Mob::SetSpeedPrev() noexcept
{
    std::swap(speed, speed_prev);
}

float Mob::GetAngle() const noexcept
{
    return Utility::FormatRad(angle);
}

void Mob::SetAngle(float angle) noexcept
{
    angle_prev = this->angle;
    this->angle = Utility::FormatRad(angle);
}

void Mob::SetAnglePrev() noexcept
{
    std::swap(angle, angle_prev);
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
