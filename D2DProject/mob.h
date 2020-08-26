#pragma once

#include "entity.h"

class Mob : public Entity
{
public:
	explicit Mob();
	Mob(const Mob&) = default;
	Mob& operator= (const Mob&) = default;
	virtual ~Mob() override = default;

	virtual Entity::Type GetType() const noexcept override;
	/// <summary>
	/// Get the speed of the mob
	/// </summary>
	float GetSpeed() const noexcept;
	/// <summary>
	/// Set the speed of the mob
	/// </summary>
	void SetSpeed(float speed) noexcept;
	/// <summary>
	/// Undo the most recent speed set
	/// </summary>
	void SetSpeedPrev() noexcept;
	/// <summary>
	/// Get the angle of the mob
	/// </summary>
	float GetAngle() const noexcept;
	/// <summary>
	/// Set the angle of the mob
	/// </summary>
	void SetAngle(float angle) noexcept;
	/// <summary>
	/// Undo the most recent angle set
	/// </summary>
	void SetAnglePrev() noexcept;
	/// <summary>
	/// Get the boundary where the mob can exist
	/// </summary>
	RECT GetBound() const noexcept;
	/// <summary>
	/// Set the boundary where the mob can exist
	/// </summary>
	void SetBound(RECT rect) noexcept;
	/// <summary>
	/// Check if the mob is within the boundary on the left
	/// </summary>
	bool IsInBoundLeft() const noexcept;
	/// <summary>
	/// Check if the mob is within the boundary on the right
	/// </summary>
	bool IsInBoundRight() const noexcept;
	/// <summary>
	/// Check if the mob is within the boundary on the top
	/// </summary>
	bool IsInBoundTop() const noexcept;
	/// <summary>
	/// Check if the mob is within the boundary on the bottom
	/// </summary>
	bool IsInBoundBottom() const noexcept;
	/// <summary>
	/// Check if the mob is in the boundary
	/// </summary>
	bool IsInBound() const noexcept;
	/// <summary>
	/// Functions for collision between 2 entites
	/// </summary>
	/// <param name="entity">The entity to check collision with</param>
	virtual void ManageCollision(Entity& entity) override = 0;
	/// <summary>
	/// Mob movement
	/// </summary>
	virtual void Move() = 0;
protected:
	float speed, speed_prev, angle, angle_prev;
	RECT bound = {}; // Tthe region where the mob can stay active
};