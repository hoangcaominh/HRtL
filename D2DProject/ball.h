#pragma once

#include "mob.h"

// Ball class like the one in HRtP
class Ball final : public Mob
{
public:
	Ball(SpriteSheet sprite, DWORD flags);
	Ball(const Ball&) = delete;
	Ball& operator= (const Ball&) = delete;
	~Ball() override = default;

	Entity::Type GetType() const noexcept override;
	void Draw() override;

	void ManageCollision(Entity& entity) override;

	void Move() override;
	void BounceVertical(bool rotate_clockwise);
	void BounceHorizontal(bool rotate_clockwise);
	void BounceCircle(Entity& entity);
private:
	float sprite_angle, rotate_angle;
	static constexpr float rotate_const = 3.0f;
	float aspeed;
};
