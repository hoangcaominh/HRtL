#pragma once

#include "card.h"
#include <vector>

class CardManager
{
	friend class Game;
public:
	CardManager(Card card);
	CardManager(const CardManager&) = delete;
	CardManager& operator= (const CardManager&) = delete;
	~CardManager() = default;

	/// <summary>
	/// Draw a stage's bumper set
	/// </summary>
	void Draw();
	/// <summary>
	/// Check for the card set collision with an entity
	/// </summary>
	/// <param name="entity">The entity to check collision with</param>
	void ManageCollision(Entity& entity);
	/// <summary>
	/// Check if there are no active cards on screen
	/// </summary>
	bool AllClear() const noexcept;
	/// <summary>
	/// Call Activate() on every card
	/// </summary>
	void Reset() noexcept;
private:
	std::vector<Card> card_set;
	Card protocard;
	bool all_clear;
};
