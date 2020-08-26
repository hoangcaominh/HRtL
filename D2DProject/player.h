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

	Entity::Type GetType() const noexcept override;
	void Draw() override;
	void DefaultDraw();

	void ManageCollision(Entity& entity) override;
	void Move() override;

	void MoveLeft();
	void MoveRight();
	void MoveUp();
	void MoveDown();

	void OnMoveLeft(bool signal);
	void OnMoveRight(bool signal);
	void OnMoveUp(bool signal);
	void OnMoveDown(bool signal);
	bool GetMLeft() const;
	bool GetMRight() const;
	bool GetMUp() const;
	bool GetMDown() const;
	void SetMLeft(bool signal);
	void SetMRight(bool signal);
	void SetMUp(bool signal);
	void SetMDown(bool signal);
	bool IsMoving();

	const float uspeed = 4.0f, fspeed = 2.0f, sspeed = 6.0f;
private:
	int frame;
	bool is_mleft = false, is_mright = false, is_mup = false, is_mdown = false;
};
