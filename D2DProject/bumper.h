#pragma once

#include "entity.h"

class Bumper : public Entity
{
public:
	enum class Type
	{
		VERTICAL,
		HORIZONTAL
	};

	// Bumper(SpriteSheet sprite, DWORD flags);
	Bumper(SpriteSheet sprite, Type type, int length, DWORD flags);
	Bumper(const Bumper&) = delete;
	Bumper& operator= (const Bumper&) = delete;
	~Bumper() override = default;

	virtual Entity::Type GetType() const override;
	void Draw() override;
	void ManageCollision(Entity& entity) override;
private:
	Type type;
	int length;
};
