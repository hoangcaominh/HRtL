#pragma once

#include "mob.h"

// Player class to create characters/shottypes
class Player final : public Mob
{
public:
	Player(SpriteSheet sprite, DWORD flag);
	Player(const Player&) = delete;
	Player& operator= (const Player&) = delete;
	~Player() override = default;

	Entity::Type GetType() const override;
	void Draw() override;

	void ManageCollision(Entity& entity) override;
	void Move() override;

	void MoveLeft();
	void MoveRight();
	void MoveUp();
	void MoveDown();
private:
	void OnMoveLeft();
	void OnMoveRight();
	void OnMoveUp();
	void OnMoveDown();

	int frame;
	bool move_left = true, move_right = true, move_up = true, move_down = true;
};
