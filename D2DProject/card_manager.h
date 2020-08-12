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

	void Draw();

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
	Card protocard;
	std::vector<Card> card_set;
	bool all_clear;
};
