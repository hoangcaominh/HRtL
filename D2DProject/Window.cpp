#include "pch.h"
#include "window.h"
#include "Resource.h"

// Window class declaration

Window::WindowClass Window::WindowClass::wndClass;

const wchar_t* Window::WindowClass::GetName() noexcept
{
	return wndClassName;
}

HINSTANCE Window::WindowClass::GetInstance() noexcept
{
	return wndClass.hInstance;
}

Window::WindowClass::WindowClass() : hInstance(GetModuleHandle(nullptr))
{
	WNDCLASSEX wcex = { 0 };

	wcex.cbSize = sizeof(wcex);
	wcex.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = MsgSetupHandle;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = GetInstance();
	wcex.hIcon = static_cast<HICON>(LoadImage(GetInstance(), MAKEINTRESOURCE(IDI_ICON1), IMAGE_ICON, 16, 16, 0));
	wcex.hIconSm = static_cast<HICON>(LoadImage(GetInstance(), MAKEINTRESOURCE(IDI_ICON1), IMAGE_ICON, 16, 16, 0));
	wcex.hCursor = nullptr;
	wcex.hbrBackground = nullptr;
	wcex.lpszMenuName = nullptr;
	wcex.lpszClassName = GetName();
	
	if (!RegisterClassEx(&wcex))
	{
		// essageBox(nullptr, "Failed to register class!", "Error", MB_OK | MB_ICONERROR);
		throw M_WINDOW_LAST_EXCEPT();
	}
}

Window::WindowClass::~WindowClass()
{
	UnregisterClass(wndClassName, GetInstance());
}

Window::Window(int width, int height, const wchar_t* title) : x(100), y(100), width(width), height(height)
{
	// resize window base on client size
	RECT rect = { x, y, x + width, y + height };
	if (AdjustWindowRectEx(&rect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE, 0) == 0)
	{
		throw M_WINDOW_LAST_EXCEPT();
	}

	hWnd = CreateWindowEx(
		0,
		WindowClass::GetName(),
		title,
		WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
		rect.left, rect.top,
		rect.right - rect.left, rect.bottom - rect.top,
		nullptr,
		nullptr,
		WindowClass::GetInstance(),
		this
	);

	if (!hWnd)
	{
		// MessageBox(nullptr, "Failed to create window!", "Error", MB_OK | MB_ICONERROR);
		throw M_WINDOW_LAST_EXCEPT();
	}

	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);

	// create graphics object
	p_gfx = std::make_shared<Graphics>(hWnd);
}

Window::~Window()
{
	DestroyWindow(hWnd);
}

int Window::GetWidth() const noexcept
{
	return width;
}

int Window::GetHeight() const noexcept
{
	return height;
}

bool Window::IsFocused() const noexcept
{
	return is_focused;
}

void Window::SetTitle(const std::wstring& title)
{
	if (SetWindowText(hWnd, title.c_str()) == 0)
	{
		throw M_WINDOW_LAST_EXCEPT();
	}
}

std::optional<int> Window::ProcessMessage()
{
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		if (msg.message == WM_QUIT)
		{
			// value passed in PostQuitMessage
			return msg.wParam;
		}

		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// return empty optional when not quitting app
	return {};
}

std::shared_ptr<Graphics>& Window::GetGfx()
{
	if (!p_gfx)
	{
		throw M_WINDOW_NOGFX_EXCEPTION();
	}
	return p_gfx;
}

LRESULT CALLBACK Window::MsgSetupHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
	// use create parameter passed in CreateWindow() to store window class pointer at WINAPI side
	if (msg == WM_NCCREATE)
	{
		// extract ptr to window class from creation data
		const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
		Window* const pWnd = static_cast<Window*>(pCreate->lpCreateParams);
		// set WinAPI-managed user data to store ptr to window instance
		SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));
		// set message proc to normal (non-setup) handler now that setup is finished
		SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::MsgProcHandle));
		// forward message to window instance handler
		return pWnd->MsgHandle(hWnd, msg, wParam, lParam);
	}
	// handle msg with default handler if we get msg before WM_NCCREATE message
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK Window::MsgProcHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
	// retrieve ptr to window class
	Window* const pWnd = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
	// forward msg to window class handler
	return pWnd->MsgHandle(hWnd, msg, wParam, lParam);
}

LRESULT Window::MsgHandle(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
	const POINTS pt = MAKEPOINTS(lParam);
	switch (msg)
	{
	case WM_CLOSE:
		PostQuitMessage(10);
		return 0;
	case WM_SETFOCUS:
		is_focused = true;
		// insert some fourth wall breaking monologues here
		break;
	case WM_KILLFOCUS:
		is_focused = false;
		keyboard.ClearState();
		break;
	// keyboard messages
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		if (!(lParam & 0x40000000) || keyboard.IsAutoRepeatEnabled())
		{
			keyboard.OnKeyPressed(static_cast<unsigned char>(wParam));
		}
		break;
	case WM_KEYUP:
	case WM_SYSKEYUP:
		keyboard.OnKeyReleased(static_cast<unsigned char>(wParam));
		break;
	case WM_CHAR:
		keyboard.OnChar(static_cast<unsigned char>(wParam));
		break;
	// mouse messages
	case WM_MOUSEMOVE:
		// in client region -> log move, and log enter + capture mouse (if not previously in window)
		if (pt.x >= 0 && pt.x < width && pt.y >= 0 && pt.y < height)
		{
			mouse.OnMouseMove(pt.x, pt.y);
			if (!mouse.IsInWindow())
			{
				SetCapture(hWnd);
				mouse.OnMouseEnter();
			}
		}
		// not in client -> log move / maintain capture if button down
		else
		{
			if (wParam & (MK_LBUTTON | MK_RBUTTON))
			{
				mouse.OnMouseMove(pt.x, pt.y);
			}
			// button up -> release capture / log event for leaving
			else
			{
				ReleaseCapture();
				mouse.OnMouseLeave();
			}
		}
		break;
	case WM_LBUTTONDOWN:
		mouse.OnLeftPressed(pt.x, pt.y);
		break;
	case WM_LBUTTONUP:
		mouse.OnLeftReleased(pt.x, pt.y);
		break;
	case WM_RBUTTONDOWN:
		mouse.OnRightPressed(pt.x, pt.y);
		break;
	case WM_RBUTTONUP:
		mouse.OnRightReleased(pt.x, pt.y);
		break;
	case WM_MOUSEWHEEL:
	{
		const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
		mouse.OnWheelDelta(pt.x, pt.y, delta);
		break;
	}
	//
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

// Window exception declaration

Window::HResultException::HResultException(int line, const char* file, HRESULT hr) noexcept : WindowException(line, file), hr(hr)
{

}

const char* Window::HResultException::what() const noexcept
{
	std::ostringstream oss;
	oss << GetType() << std::endl << "Error Code: " << GetErrorCode() << std::endl
		<< "Description: " << GetErrorString() << std::endl
		<< GetOriginalString();
	what_buffer = oss.str();
	return what_buffer.c_str();
}

const char* Window::HResultException::GetType() const noexcept
{
	return "Window Exception";
}

std::string Window::WindowException::TranslateErrorCode(HRESULT hr) noexcept
{
	char* p_msg_buf = nullptr;
	DWORD n_msg_len = FormatMessageA(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, 
		nullptr, 
		hr, 
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
		reinterpret_cast<LPSTR>(&p_msg_buf),
		0, 
		nullptr
	);
	if (n_msg_len == 0)
	{
		return "Unidentified error code";
	}
	std::string error_string = p_msg_buf;
	LocalFree(p_msg_buf);
	return error_string;
}

HRESULT Window::HResultException::GetErrorCode() const noexcept
{
	return hr;
}

std::string Window::HResultException::GetErrorString() const noexcept
{
	return TranslateErrorCode(hr);
}

const char* Window::NoGfxException::GetType() const noexcept
{
	return "Window Exception (No Graphics)";
}
