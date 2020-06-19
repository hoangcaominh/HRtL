#include "pch.h"
#include "App.h"

App::App()
	:
	p_window(std::make_shared<Window>(800, 600, L"Highly Responsive to LeSanae")),
	p_ddraw(std::make_unique<DirectDraw>(p_window->GetGfx())),
	option(0),
	ingame(false)
{
	p_ddraw->FormatText(L"", nullptr, 32.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
#ifdef _DEBUG
	ingame = true;
	p_game.reset(new Game(p_window));
#endif // _DEBUG
}

int App::Main()
{
	while (TRUE)
	{
		// process messages and do not block for new messages
		if (const auto error_code = Window::ProcessMessage())
		{
			return *error_code;
		}

		// main execution
		if (p_window->IsFocused())
		{
			p_window->GetGfx()->BeginDraw();
			p_window->GetGfx()->ClearScreen(0.0f, 0.0f, 0.5f);
			Process();
			p_window->GetGfx()->EndDraw();
		}
	}
}

void App::Process()
{
	if (!ingame)
	{
		for (int i = 0; i < OPTION_COUNT; ++i)
		{
			(option == i) ? p_ddraw->SetBrushColor(D2D1::ColorF::Enum::Yellow) : p_ddraw->SetBrushColor(D2D1::ColorF::Enum::Gray);
			p_ddraw->DrawText(OPTIONS[i], D2D1::RectF(5.0f, i * 60.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
		}

		if (GetKeyState('Z') < 0)
		{
			switch (option)
			{
			case 0:
				p_game.reset(new Game(p_window));
				ingame = true;
				break;
			case 1:
				PostQuitMessage(0);
				break;
			default:
				break;
			}
		}
		if (GetKeyState(VK_UP) < 0)
		{
			option = (option == 0) ? OPTION_COUNT - 1 : option - 1;
		}
		if (GetKeyState(VK_DOWN) < 0)
		{
			option = (option == OPTION_COUNT - 1) ? 0 : option + 1;
		}
	}
	else
	{
		p_game->Main();
		if (GetKeyState(VK_ESCAPE) < 0)
		{
			p_game.release();
			ingame = false;
		}
	}
}
