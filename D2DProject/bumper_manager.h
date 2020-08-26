#pragma once

#include "bumper.h"
#include <vector>

class BumperManager
{
	friend class Game;
public:
	BumperManager(const std::shared_ptr<Graphics>& p_gfx);
	BumperManager(const BumperManager&) = delete;
	BumperManager& operator= (const BumperManager&) = delete;
	~BumperManager() = default;

	/// <summary>
	/// Draw a stage's bumper set
	/// </summary>
	void Draw();
private:
	std::vector<Bumper> bumper_set;
	Bumper protobumper_circle, protobumper_vertical, protobumper_horizontal;
};