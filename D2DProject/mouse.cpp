#include "pch.h"
#include "mouse.h"

// mouse event definition

enum class Mouse::Event::Type
{
	LB_PRESS,
	LB_RELEASE,
	RB_PRESS,
	RB_RELEASE,
	WHEEL_UP,
	WHEEL_DOWN,
	MOVE,
	ENTER,
	LEAVE,
	INVALID
};

Mouse::Event::Event() noexcept
	:
	type(Type::INVALID),
	is_left_pressed(false),
	is_right_pressed(false),
	x(0), y(0)
{

}

Mouse::Event::Event(Mouse::Event::Type type, const Mouse& parent) noexcept
	:
	type(type),
	is_left_pressed(parent.is_left_pressed),
	is_right_pressed(parent.is_right_pressed),
	x(parent.x), y(parent.y)
{

}

bool Mouse::Event::IsValid() const noexcept
{
	return type != Type::INVALID;
}

Mouse::Event::Type Mouse::Event::GetType() const noexcept
{
	return Event::type;
}
std::pair<int, int> Mouse::Event::GetPos() const noexcept
{
	return { x, y };
}
int Mouse::Event::GetPosX() const noexcept
{
	return x;
}
int Mouse::Event::GetPosY() const noexcept
{
	return y;
}
bool Mouse::Event::IsLeftPressed() const noexcept
{
	return is_left_pressed;
}
bool Mouse::Event::IsRightPressed() const noexcept
{
	return is_right_pressed;
}

// mouse definition

std::pair<int, int> Mouse::GetPos() const noexcept
{
	return { x, y };
}

int Mouse::GetPosX() const noexcept
{
	return x;
}

int Mouse::GetPosY() const noexcept
{
	return y;
}

bool Mouse::IsLeftPressed() const noexcept
{
	return is_left_pressed;
}

bool Mouse::IsRightPressed() const noexcept
{
	return is_right_pressed;
}

bool Mouse::IsInWindow() const noexcept
{
	return is_in_window;
}

std::optional<Mouse::Event> Mouse::Read() noexcept
{
	if (buffer.size() > 0u)
	{
		Event e = buffer.front();
		buffer.pop();
		return e;
	}
	return {};
}

bool Mouse::IsEmpty() const noexcept
{
	return buffer.empty();
}

void Mouse::Clear()
{
	buffer = std::queue<Event>();
}

void Mouse::OnMouseMove(int x, int y) noexcept
{
	this->x = x;
	this->y = y;
	buffer.push(Event(Event::Type::MOVE, *this));
	TrimBuffer();
}

void Mouse::OnMouseEnter() noexcept
{
	is_in_window = true;
	buffer.push(Event(Event::Type::ENTER, *this));
	TrimBuffer();
}

void Mouse::OnMouseLeave() noexcept
{
	is_in_window = false;
	buffer.push(Event(Event::Type::LEAVE, *this));
	TrimBuffer();
}

void Mouse::OnLeftPressed(int x, int y) noexcept
{
	is_left_pressed = true;
	buffer.push(Event(Event::Type::LB_PRESS, *this));
	TrimBuffer();
}

void Mouse::OnLeftReleased(int x, int y) noexcept
{
	is_left_pressed = false;
	buffer.push(Event(Event::Type::LB_RELEASE, *this));
	TrimBuffer();
}

void Mouse::OnRightPressed(int x, int y) noexcept
{
	is_right_pressed = true;
	buffer.push(Event(Event::Type::RB_PRESS, *this));
	TrimBuffer();
}

void Mouse::OnRightReleased(int x, int y) noexcept
{
	is_right_pressed = false;
	buffer.push(Event(Event::Type::RB_RELEASE, *this));
	TrimBuffer();
}

void Mouse::OnWheelUp(int x, int y) noexcept
{
	buffer.push(Event(Event::Type::WHEEL_UP, *this));
	TrimBuffer();
}

void Mouse::OnWheelDown(int x, int y) noexcept
{
	buffer.push(Event(Event::Type::WHEEL_DOWN, *this));
	TrimBuffer();
}

void Mouse::OnWheelDelta(int x, int y, int delta) noexcept
{
	wheel_delta_carry += delta;
	// generates events for every 120
	while (wheel_delta_carry >= WHEEL_DELTA)
	{
		wheel_delta_carry -= WHEEL_DELTA;
		OnWheelUp(x, y);
	}
	while (wheel_delta_carry <= -WHEEL_DELTA)
	{
		wheel_delta_carry += WHEEL_DELTA;
		OnWheelDown(x, y);
	}
}

void Mouse::TrimBuffer() noexcept
{
	while (buffer.size() > BUFFER_SIZE)
	{
		buffer.pop();
	}
}
