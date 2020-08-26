#include "pch.h"
#include "card.h"

Card::Card(SpriteSheet sprite, DWORD flags)
	:
	is_hit(false),
	level(1),
	level_max(1)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 0.0f, 0.0f };
	src = { 0, 0 };
	width = sprite.GetSpriteWidth();
	height = sprite.GetSpriteHeight();
	scale = 0.1f;
	hitbox = Hitbox(this, { (float)width / 2, (float)height / 2 }, (float)width * 5 / 6, (float)height * 5 / 6);
	this->flags = flags;
}

Card::Card(SpriteSheet sprite, POINTF pos, DWORD flags) : Card(sprite, flags)
{
	this->pos = pos;
}

Card::Card(SpriteSheet sprite, POINTF pos, int level, DWORD flags) : Card(sprite, pos, flags)
{
	this->level = level_max = level;
}
/*
Card::Card(const Card& card)
	:
	is_hit(card.is_hit),
	level(card.level),
	level_max(card.level_max)
{
}
*/
Entity::Type Card::GetType() const noexcept
{
	return Type::CARD;
}

void Card::Draw()
{
	if (flags & ENTITY_INVISIBLE)
		return;

	if (IsActive())
	{
		GetSprite()->DrawFrame(level - 1, src, pos, scale);
	}
}

void Card::ManageCollision(Entity& entity)
{
	if (entity.GetType() == Entity::Type::BALL)
	{
		bool collided = IsCollided(*this, entity);
		if (collided && !is_hit)
		{
			Deactivate();
			is_hit = true;
		}
		else if (!collided && is_hit)
		{
			is_hit = false;
		}
	}
}

bool Card::IsActive() const noexcept
{
	return level > 0;
}

void Card::Activate() noexcept
{
	level = level_max;
}

void Card::Deactivate() noexcept
{
	level -= 1;
}

int Card::GetLevel() const noexcept
{
	return level;
}

void Card::SetLevel(int level) noexcept
{
	this->level = level;
}

int Card::GetLevelMax() const noexcept
{
	return level_max;
}

void Card::SetLevelMax(int level_max) noexcept
{
	this->level_max = level_max;
}
