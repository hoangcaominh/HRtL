#pragma once

#include "mob.h"

// Player class to create characters/shottypes
class Player : public Mob
{
public:
	Player(SpriteSheet sprite, DWORD flag);
	Player(const Player&) = delete;
	Player& operator= (const Player&) = delete;
	~Player() override = default;

	Entity::Type GetType() const override final;
	void Draw() override;

	void ManageCollision(Entity& entity) override final;

	void DefaultMove();
	void MoveLeft();
	void MoveRight();
	void MoveUp();
	void MoveDown();
private:
	int frame;
};
