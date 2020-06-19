#pragma once

#include "exception.h"
#include "keyboard.h"
#include "mouse.h"
#include "graphics.h"
#include "sprite_sheet.h"

class Window
{
public:
	Window(int width, int height, const wchar_t* title);
	~Window();
	/*
	Window(const Window&) = delete;
	Window& operator= (const Window&) = delete;
	*/

	class WindowException : public Exception
	{
		using Exception::Exception;
	public:
		static std::string TranslateErrorCode(HRESULT hr) noexcept;
	};
	class HResultException : public WindowException
	{
	public:
		HResultException(int line, const char* file, HRESULT hr) noexcept;
		const char* what() const noexcept override;
		const char* GetType() const noexcept override;
		HRESULT GetErrorCode() const noexcept;
		std::string GetErrorString() const noexcept;
	private:
		HRESULT hr;
	};
	class NoGfxException : public WindowException
	{
		using WindowException::WindowException;
	public:
		const char* GetType() const noexcept override;
	};

	int GetWidth() const noexcept;
	int GetHeight() const noexcept;
	bool IsFocused() const noexcept;
	void SetTitle(const std::wstring& title);
	static std::optional<int> ProcessMessage();
	std::shared_ptr<Graphics>& GetGfx();

	Keyboard keyboard;
	Mouse mouse;
private:
	class WindowClass
	{
	public:
		static const wchar_t* GetName() noexcept;
		static HINSTANCE GetInstance() noexcept;
	private:
		WindowClass();
		~WindowClass();
		WindowClass(const WindowClass&) = delete;
		WindowClass& operator= (const WindowClass&) = delete;

		static WindowClass wndClass;
		static constexpr const wchar_t* wndClassName = L"WidnowProject";
		HINSTANCE hInstance;
	};

	static LRESULT CALLBACK MsgSetupHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
	static LRESULT CALLBACK MsgProcHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
	LRESULT MsgHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;

	HWND hWnd;
	int x, y, width, height;
	bool is_focused = true;
	std::shared_ptr<Graphics> p_gfx;
};

#define M_WINDOW_EXCEPTION(hr) Window::HResultException(__LINE__, __FILE__, hr)
#define M_WINDOW_LAST_EXCEPT() Window::HResultException(__LINE__, __FILE__, GetLastError())
#define M_WINDOW_NOGFX_EXCEPTION() Window::NoGfxException(__LINE__, __FILE__)

