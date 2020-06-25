#include "pch.h"
#include "player.h"

Player::Player(SpriteSheet sprite, DWORD flags)
	:
	frame(0)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 400.0f, 300.0f };
	src = { 0, 0 };
	bound = { -1, -1, 800, 600 };
	width = sprite.GetSpriteWidth();
	height = sprite.GetSpriteHeight();
	scale = 2.0f;
	speed = 3.0f;
	hitbox = Hitbox(this, { (float)width / 2, (float)height / 2 }, 5.0f);
	this->flags = flags;
}

Entity::Type Player::GetType() const
{
	return Type::PLAYER;
}

void Player::Draw()
{
	GetSprite()->DrawFrame((frame / 5) % (8 - (src.x / width)), src, pos, scale);
	++frame;
}

void Player::ManageCollision(Entity& entity)
{
}

void Player::DefaultMove()
{
	src = FrameSelect(0, 0);
}

void Player::MoveLeft()
{
	src = FrameSelect(4, 1);
	if (IsInBoundLeft())
	{
		pos.x -= speed;
	}
}

void Player::MoveRight()
{
	src = FrameSelect(4, 2);
	if (IsInBoundRight())
	{
		pos.x += speed;
	}
}

void Player::MoveUp()
{
	if (IsInBoundTop())
	{
		pos.y -= speed;
	}
}

void Player::MoveDown()
{
	if (IsInBoundBottom())
	{
		pos.y += speed;
	}
}
