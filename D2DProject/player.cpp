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

void Player::DefaultDraw()
{
	src = FrameSelect(0, 0);
}

void Player::ManageCollision(Entity& entity)
{

}

void Player::Move()
{
	MoveLeft();
	MoveRight();
	MoveUp();
	MoveDown();
}

void Player::MoveLeft()
{
	if (is_mleft && IsInBoundLeft())
	{
		pos.x -= speed;
	}
}

void Player::MoveRight()
{
	if (is_mright && IsInBoundRight())
	{
		pos.x += speed;
	}
}

void Player::MoveUp()
{
	if (is_mup && IsInBoundTop())
	{
		pos.y -= speed;
	}
}

void Player::MoveDown()
{
	if (is_mdown && IsInBoundBottom())
	{
		pos.y += speed;
	}
}

void Player::OnMoveLeft(bool signal)
{
	is_mleft = signal;
	if (signal)
		src = FrameSelect(4, 1);
}

void Player::OnMoveRight(bool signal)
{
	is_mright = signal;
	if (signal)
		src = FrameSelect(4, 2);
}

void Player::OnMoveUp(bool signal)
{
	is_mup = signal;
}

void Player::OnMoveDown(bool signal)
{
	is_mdown = signal;
}

bool Player::GetMLeft() const
{
	return is_mleft;
}

bool Player::GetMRight() const
{
	return is_mright;
}

bool Player::GetMUp() const
{
	return is_mup;
}

bool Player::GetMDown() const
{
	return is_mdown;
}

void Player::SetMLeft(bool signal)
{
	is_mleft = signal;
}

void Player::SetMRight(bool signal)
{
	is_mright = signal;
}

void Player::SetMUp(bool signal)
{
	is_mup = signal;
}

void Player::SetMDown(bool signal)
{
	is_mdown = signal;
}

bool Player::IsMoving()
{
	return is_mleft || is_mright || is_mup || is_mdown;
}
