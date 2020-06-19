#pragma once

#include "exception.h"
#include "sprite_sheet.h"
#include <memory>
#include <vector>

class MainMenu
{
public:
	class Option
	{
	public:
		Option(const char* name);
	};
private:
	std::unique_ptr<SpriteSheet> menu_sprite;
	std::vector<Option> options;
};