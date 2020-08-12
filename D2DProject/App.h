#pragma once

#include "window.h"
#include "game.h"
#include <ctime>

#define OPTION_COUNT 2

class App
{
public:
	App();

	// main loop
	int Main();
private:
	// info printing
	void info_print_config();
	// fps
	static double clock_to_ms(clock_t ticks);

	void Process();
	std::shared_ptr<Window> p_window;

	// main menu
	std::unique_ptr<DirectDraw> p_ddraw;
	int option;
	static constexpr const wchar_t* OPTIONS[OPTION_COUNT] = {
		L"Start",
		L"Quit"
	};
	int cooldown, maxcooldown;

	// game
	std::unique_ptr<Game> p_game;
	bool ingame;
};