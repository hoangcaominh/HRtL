#pragma once

#include "mob.h"

// Ball class like the one in HRtP
class Ball : public Mob
{
public:
	Ball(SpriteSheet sprite, DWORD flags);
	Ball(const Ball&) = delete;
	Ball& operator= (const Ball&) = delete;
	~Ball() override = default;

	Entity::Type GetType() const override final;
	void Draw() override;

	void ManageCollision(Entity& entity) override final;

	void Move();
private:
	float sprite_angle, rotate_angle;
	static constexpr float rotate_const = 3.0f;
};
