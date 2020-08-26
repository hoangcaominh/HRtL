#include "pch.h"
#include "card_manager.h"

CardManager::CardManager(Card card)
	:
	card_set(std::vector<Card>()),
	protocard(card),
	all_clear(true)
{
}

void CardManager::Draw()
{
	for (size_t i = 0; i < card_set.size(); ++i)
	{
		card_set[i].Draw();
	}
}

void CardManager::ManageCollision(Entity& entity)
{
	bool temp = true;
	for (size_t i = 0; i < card_set.size(); ++i)
	{
		if (card_set[i].IsActive())
		{
			card_set[i].ManageCollision(entity);
			temp = false;
		}
	}
	all_clear = temp;
}

bool CardManager::AllClear() const noexcept
{
	return all_clear;
}

void CardManager::Reset() noexcept
{
	for (size_t i = 0; i < card_set.size(); ++i)
	{
		card_set[i].Activate();
	}
	all_clear = false;
}
