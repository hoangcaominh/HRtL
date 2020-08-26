#include "pch.h"
#include "bumper_manager.h"

BumperManager::BumperManager(const std::shared_ptr<Graphics>& p_gfx)
	:
	bumper_set(std::vector<Bumper>()),
	protobumper_circle(Bumper(SpriteSheet(L"data/image/bumper0.png", p_gfx), 0)),
	protobumper_vertical(Bumper(SpriteSheet(L"data/image/bumper.png", p_gfx), Bumper::Type::VERTICAL, 60, 0)),
	protobumper_horizontal(Bumper(SpriteSheet(L"data/image/bumper.png", p_gfx), Bumper::Type::HORIZONTAL, 60, 0))
{
}

void BumperManager::Draw()
{
	for (size_t i = 0; i < bumper_set.size(); ++i)
	{
		bumper_set[i].Draw();
	}
}
