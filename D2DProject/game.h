#pragma once

#include "window.h"
#include "sprite_sheet.h"
#include "direct_draw.h"
#include "replay.h"
#include "player.h"
#include "ball.h"
#include "card_manager.h"
#include "bumper.h"

class Game
{
	friend class App;
public:
	Game(const std::shared_ptr<Window>& p_window);
	Game(const Game&) = delete;
	Game& operator= (const Game&) = delete;
	~Game() = default;

	void Main();
private:
	std::shared_ptr<Window> p_window;

	int frame = 0;
	// player
	Player player;
	const float uspeed = 4.0f, fspeed = 2.0f, sspeed = 6.0f;
	// ball
	Ball ball;
	float rotate_angle = 0.0f, rotate_const = 3.0f;
	// card manager
	CardManager card_manager;
	int cooldown = 240, stage = 0;
	// bumper
	Bumper bumper;
	// text
	std::unique_ptr<DirectDraw> p_ddraw;
};
