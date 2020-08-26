#include "pch.h"
#include "portal.h"

Portal::Portal(SpriteSheet sprite, DWORD flags)
	:
	cooldown(0)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 0.0f, 0.0f };
	src = { 0, 0 };
	width = sprite.GetSpriteWidth();
	height = sprite.GetSpriteHeight();
	hitbox = Hitbox(this, { (float)width / 2, (float)height / 2 }, (float)width * 2 / 15);
	scale = 1.0f;
	this->flags = flags;
}

Entity::Type Portal::GetType() const noexcept
{
	return Entity::Type::PORTAL;
}

void Portal::Draw()
{
	if (flags & ENTITY_INVISIBLE)
		return;

	GetSprite()->DrawFrame(cooldown ? 1 : 0, src, pos, scale);
}

void Portal::ManageCollision(Entity& entity)
{

}
