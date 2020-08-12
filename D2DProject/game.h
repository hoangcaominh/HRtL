#pragma once

#include "window.h"
#include "sprite_sheet.h"
#include "direct_draw.h"
#include "replay.h"
#include "player.h"
#include "ball.h"
#include "card_manager.h"
#include "bumper_manager.h"

class Game
{
public:
	Game(const std::shared_ptr<Window>& p_window);
	Game(const Game&) = delete;
	Game& operator= (const Game&) = delete;
	~Game() = default;

	int Main();
private:
	void LoadStage(int stage);
	void Work();
	void Draw();

	std::shared_ptr<Window> p_window;
	int frame = 0;
	std::vector<std::wstring> STAGES;
	// player
	Player player;
	const float uspeed = 4.0f, fspeed = 2.0f, sspeed = 6.0f;
	// ball
	Ball ball;
	// card manager
	CardManager card_manager;
	int cooldown = 240, stage = 0;
	// bumper manager
	BumperManager bumper_manager;
	// text
	std::unique_ptr<DirectDraw> p_ddraw;
};
