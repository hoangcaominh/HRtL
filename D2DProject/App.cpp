#include "pch.h"
#include "App.h"

using namespace D2D1;

App::App()
	:
	p_window(std::make_shared<Window>(800, 600, L"Highly Responsive to LeSanae")),
	p_ddraw(std::make_unique<DirectDraw>(p_window->GetGfx())),
	option(0),
	cooldown(25),
	maxcooldown(25),
	ingame(false)
{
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

void App::info_print_config()
{
	p_ddraw->FormatText(L"", nullptr, 18.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
	p_ddraw->SetBrushColor(ColorF::Enum::White);
}

double App::clock_to_ms(clock_t ticks)
{
	return (ticks / (double)CLOCKS_PER_SEC) * 1000.0;
}

void App::Process()
{
	if (!ingame)
	{
		p_ddraw->FormatText(L"", nullptr, 32.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
		for (int i = 0; i < OPTION_COUNT; ++i)
		{
			(option == i) ? p_ddraw->SetBrushColor(ColorF::Enum::Yellow) : p_ddraw->SetBrushColor(ColorF::Enum::Gray);
			p_ddraw->DrawText(OPTIONS[i], RectF(5.0f, i * 60.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
		}

		if (bool up = p_window->keyboard.IsKeyPressed(VK_UP), down = p_window->keyboard.IsKeyPressed(VK_DOWN); up || down)
		{
			if (cooldown == 0)
			{
				if (up)
				{
					option = (option == 0) ? OPTION_COUNT - 1 : option - 1;
				}
				if (down)
				{
					option = (option == OPTION_COUNT - 1) ? 0 : option + 1;
				}
				cooldown = maxcooldown;
			}
			else
			{
				cooldown = (cooldown) ? cooldown - 1 : 0;
			}
			maxcooldown = 5;
		}
		else
		{
			maxcooldown = 30;
			cooldown = 0;
		}
		if (p_window->keyboard.IsKeyPressed('Z'))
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
		if (p_window->keyboard.IsKeyPressed('X'))
		{
			if (option == OPTION_COUNT - 1)
			{
				// PostQuitMessage(0);
			}
			else
			{
				option = OPTION_COUNT - 1;
			}
		}

		info_print_config();
		p_ddraw->DrawText(L"ver 0.002a", RectF(0, (float)p_window->GetHeight() - 24.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
		// p_ddraw->DrawText(std::to_wstring(cooldown).c_str(), RectF(0, (float)p_window->GetHeight() - 24.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
		// p_ddraw->DrawText(std::to_wstring(Utility::RNG::RNG()).c_str(), RectF(0, (float)p_window->GetHeight() - 24.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
	}
	else
	{
		if (p_game->Main() != 0)
		{
			ingame = false;
		}
	}
}
