#pragma once

#include "window.h"
#include "sprite_sheet.h"
#include "direct_draw.h"
#include "replay.h"
#include "player.h"
#include "ball.h"
#include "card_manager.h"
#include "bumper_manager.h"
#include "portal_manager.h"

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
	int cooldown = 240, stage = 0;
	void Work();
	void Draw();

	std::shared_ptr<Window> p_window;
	int frame = 0;
	std::vector<std::wstring> STAGES;
	// player
	Player player;
	// ball
	Ball ball;
	// card manager
	CardManager card_manager;
	// bumper manager
	BumperManager bumper_manager;
	// portal manager
	PortalManager portal_manager;

	// text
	std::unique_ptr<DirectDraw> p_ddraw;
};
