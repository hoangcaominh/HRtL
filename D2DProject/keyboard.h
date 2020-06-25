#pragma once

#include <queue>
#include <bitset>
#include <optional>

class Keyboard
{
	friend class Window;
public:
	class Event
	{
	public:
		enum class Type;

		Event() noexcept;
		Event(Type type, unsigned char keycode) noexcept;
		bool IsPress() const noexcept;
		bool IsRelease() const noexcept;
		bool IsInvalid() const noexcept;
		unsigned char GetKeycode() const noexcept;
	private:
		Type type;
		unsigned char keycode;
	};

	Keyboard() = default;
	Keyboard(const Keyboard&) = delete;
	Keyboard& operator= (const Keyboard&) = delete;
	// key event
	/// <summary>
	/// Check if a certain key is pressed
	/// </summary>
	/// <param name="keycode">The</param>
	bool IsKeyPressed(unsigned char keycode) const noexcept;
	std::optional<Event> ReadKey() noexcept;
	bool IsKeyEmpty() const noexcept;
	void ClearKey() noexcept;
	/// <summary>
	/// Check if there are any keys pressed
	/// </summary>
	bool IsAnyKeyPressed() const noexcept;
	// char event
	std::optional<unsigned char> ReadChar() noexcept;
	bool IsCharEmpty() noexcept;
	void ClearChar() noexcept;
	void Clear() noexcept;
	// autorepeat control
	void EnableAutoRepeat() noexcept;
	void DisableAutoRepeat() noexcept;
	bool IsAutoRepeatEnabled() const noexcept;
private:
	void OnKeyPressed(unsigned char keycode) noexcept;
	void OnKeyReleased(unsigned char keycode) noexcept;
	void OnChar(char c) noexcept;
	void ClearState() noexcept;
	template<typename T>
	static void TrimBuffer(std::queue<T>& buffer) noexcept;

	static constexpr unsigned int N_KEYS = 256u;
	static constexpr unsigned int BUFFER_SIZE = 16u;
	bool auto_repeat = false;
	std::bitset<N_KEYS> key_state;
	std::queue<Event> key_buffer;
	std::queue<unsigned char> char_buffer;
};
