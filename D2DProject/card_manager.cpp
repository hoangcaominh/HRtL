#include "pch.h"
#include "card_manager.h"

CardManager::CardManager(Card card)
	:
	protocard(card),
	card_set(std::vector<Card>()),
	pos({ 0.0f, 0.0f }),
	all_clear(true)
{
}

void CardManager::Draw()
{
	for (size_t i = 0; i < card_set.size(); i++)
	{
		card_set[i].Draw();
	}
}

void CardManager::ManageCollision(Entity& entity)
{
	bool temp = true;
	for (size_t i = 0; i < card_set.size(); i++)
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
	for (size_t i = 0; i < card_set.size(); i++)
	{
		card_set[i].Activate();
	}
	all_clear = false;
}

void CardManager::SetStage(const wchar_t* filename)
{
	card_set.clear();

	std::ifstream file(filename);
	if (!file)
	{
		throw std::runtime_error("Stage not found");
	}

	file >> pos.x >> pos.y;

	int size = 0, x, y, level;
	file >> size;
	all_clear = size == 0;
	while (size--)
	{
		file >> x >> y >> level;
		protocard.SetCorner({ pos.x + x * protocard.GetWidth(), pos.y + y * protocard.GetHeight() });
		protocard.SetLevelMax(level);
		protocard.Activate();
		card_set.push_back(protocard);
	}
}
