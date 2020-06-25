#include "pch.h"
#include "keyboard.h"

// keyboard event definition

enum class Keyboard::Event::Type
{
	PRESS,
	RELEASE,
	INVALID
};

Keyboard::Event::Event() noexcept : type(Type::INVALID), keycode(0u)
{

}

Keyboard::Event::Event(Type type, unsigned char keycode) noexcept : type(type), keycode(keycode)
{

}

bool Keyboard::Event::IsPress() const noexcept
{
	return type == Type::PRESS;
}
bool Keyboard::Event::IsRelease() const noexcept
{
	return type == Type::RELEASE;
}
bool Keyboard::Event::IsInvalid() const noexcept
{
	return type == Type::INVALID;
}
unsigned char Keyboard::Event::GetKeycode() const noexcept
{
	return keycode;
}

// keyboard definition

bool Keyboard::IsKeyPressed(unsigned char keycode) const noexcept
{
	return key_state[keycode];
}

std::optional<Keyboard::Event> Keyboard::ReadKey() noexcept
{
	if (key_buffer.size() > 0u)
	{
		Event e = key_buffer.front();
		key_buffer.pop();
		return e;
	}
	return {};
}

bool Keyboard::IsKeyEmpty() const noexcept
{
	return key_buffer.empty();
}

void Keyboard::ClearKey() noexcept
{
	key_buffer = std::queue<Event>();
}

bool Keyboard::IsAnyKeyPressed() const noexcept
{
	return key_state.any();
}

std::optional<unsigned char> Keyboard::ReadChar() noexcept
{
	if (char_buffer.size() > 0u)
	{
		unsigned char c = char_buffer.front();
		char_buffer.pop();
		return c;
	}
	return {};
}

bool Keyboard::IsCharEmpty() noexcept
{
	return char_buffer.empty();
}

void Keyboard::ClearChar() noexcept
{
	char_buffer = std::queue<unsigned char>();
}

void Keyboard::Clear() noexcept
{
	ClearKey();
	ClearChar();
}

void Keyboard::EnableAutoRepeat() noexcept
{
	auto_repeat = true;
}

void Keyboard::DisableAutoRepeat() noexcept
{
	auto_repeat = false;
}

bool Keyboard::IsAutoRepeatEnabled() const noexcept
{
	return auto_repeat;
}

void Keyboard::OnKeyPressed(unsigned char keycode) noexcept
{
	key_state[keycode] = true;
	key_buffer.push(Event(Event::Type::PRESS, keycode));
	TrimBuffer(key_buffer);
}

void Keyboard::OnKeyReleased(unsigned char keycode) noexcept
{
	key_state[keycode] = false;
	key_buffer.push(Event(Event::Type::RELEASE, keycode));
	TrimBuffer(key_buffer);
}

void Keyboard::OnChar(char c) noexcept
{
	char_buffer.push(c);
	TrimBuffer(char_buffer);
}

void Keyboard::ClearState() noexcept
{
	key_state.reset();
}

template<typename T>
inline void Keyboard::TrimBuffer(std::queue<T>& buffer) noexcept
{
	while (buffer.size() > BUFFER_SIZE)
	{
		buffer.pop();
	}
}
