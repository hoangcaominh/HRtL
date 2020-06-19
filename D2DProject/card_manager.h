#pragma once

#include "card.h"
#include <vector>
#include <bitset>

class CardManager
{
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
	/// <summary>
	/// Set stage
	/// </summary>
	void SetStage(const wchar_t* filename);
#ifdef _DEBUG
	Card GetCardAt(size_t index) const
	{
		return card_set[index];
	}
#endif
private:
	Card protocard;
	std::vector<Card> card_set;
	POINTF pos; // top left corner of the region of the manager
	bool all_clear;
};
