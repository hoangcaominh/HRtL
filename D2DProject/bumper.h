#pragma once

#include "entity.h"

class Bumper : public Entity
{
public:
	enum class Type
	{
		CIRCULAR,
		VERTICAL,
		HORIZONTAL
	};

	// Create a CIRCULAR type bumper
	Bumper(SpriteSheet sprite, DWORD flags);
	// Create a LINE type bumper
	Bumper(SpriteSheet sprite, Type type, int length, DWORD flags);
	Bumper(const Bumper&) = default;
	Bumper& operator= (const Bumper&) = default;
	~Bumper() = default;

	Entity::Type GetType() const noexcept override;
	void Draw() override;
	void ManageCollision(Entity& entity) override;

	/// <summary>
	/// Get the length of the bumper
	/// </summary>
	int GetLength() const;
	/// <summary>
	/// Set the length of the bumper
	/// </summary>
	void SetLength(int length);
	/// <summary>
	/// Get bumper type
	/// </summary>
	Type GetBumperType() const;
	bool ball_collided;
private:
	Type type;
	int length;
};
