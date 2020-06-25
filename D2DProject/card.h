#pragma once

#include "entity.h"

class Card : public Entity
{
public:
	Card(SpriteSheet sprite, DWORD flags);
	Card(SpriteSheet sprite, POINTF pos, DWORD flags);
	Card(SpriteSheet sprite, POINTF pos, int level, DWORD flags);
	Card(const Card&) = default;
	Card& operator= (const Card&) = default;
	~Card() override = default;

	Entity::Type GetType() const override final;
	void Draw() override;

	bool IsActive() const noexcept;
	void Activate() noexcept;
	void Deactivate() noexcept;
	void ManageCollision(Entity& entity) noexcept override final;
	/// <summary>
	/// Get the level of the card
	/// </summary>
	int GetLevel() const noexcept;
	/// <summary>
	/// Set the level of the card
	/// </summary>
	void SetLevel(int level) noexcept;
	/// <summary>
	/// Get the maximum level of the card
	/// </summary>
	int GetLevelMax() const noexcept;
	/// <summary>
	/// Set the maximum level of the card
	/// </summary>
	void SetLevelMax(int level_max) noexcept;
private:
	bool is_hit; // prevent the card from rapidly run Deactivate() during collision
	int level, level_max;
};
