#include "pch.h"
#include "player.h"
#include "bumper.h"
#include "utility.h"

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

Entity::Type Player::GetType() const noexcept
{
	return Type::PLAYER;
}

void Player::Draw()
{
	if (flags & ENTITY_INVISIBLE)
		return;

	GetSprite()->DrawFrame((frame / 5) % (8 - (src.x / width)), src, pos, scale);
	++frame;
}

void Player::DefaultDraw()
{
	src = FrameSelect(0, 0);
}

void Player::ManageCollision(Entity& entity)
{
	if (IsCollided(*this, entity))
	{
		Entity::Type type = entity.GetType();
		if (type == Entity::Type::BUMPER)
		{
			Bumper* bumper = static_cast<Bumper*>(&entity);
			if (bumper->GetBumperType() == Bumper::Type::CIRCULAR)
			{
				float angle = acos((GetHitbox().GetPos().x - bumper->GetHitbox().GetPos().x) / GetDistance(*bumper));
				if (GetMLeft() || GetMRight())
				{
					if (GetHitbox().GetPos().y > bumper->GetHitbox().GetPos().y)
						angle = -angle;
					if (angle > 0)
						SetMUp(true);
					else if (angle < 0)
						SetMDown(true);
				}
				if (GetMUp() || GetMDown())
				{
					if (angle > PI / 2)
						SetMLeft(true);
					else if (angle < PI / 2)
						SetMRight(true);
				}
			}
			else
			{
				if (GetMLeft() || GetMRight())
				{
					bool prevent_brr = Utility::IsInRangeEqual(bumper->GetHitbox().GetPosTL().x, GetHitbox().GetPos().x, bumper->GetHitbox().GetPosBR().x);
					if (Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().x - bumper->GetHitbox().GetPosBR().x, GetHitbox().GetRadius()))
						SetMLeft(false);
					if (Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().x - GetHitbox().GetPos().x, GetHitbox().GetRadius()))
						SetMRight(false);
					if (GetHitbox().GetPos().y < bumper->GetHitbox().GetPosTL().y && !prevent_brr)
						SetMUp(true);
					if (GetHitbox().GetPos().y > bumper->GetHitbox().GetPosBR().y && !prevent_brr)
						SetMDown(true);
				}
				if (GetMUp() || GetMDown())
				{
					bool prevent_brr = Utility::IsInRangeEqual(bumper->GetHitbox().GetPosTL().y, GetHitbox().GetPos().y, bumper->GetHitbox().GetPosBR().y);
					if (GetHitbox().GetPos().x < bumper->GetHitbox().GetPosTL().x && !prevent_brr)
						SetMLeft(true);
					if (GetHitbox().GetPos().x > bumper->GetHitbox().GetPosBR().x && !prevent_brr)
						SetMRight(true);
					if (Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().y - bumper->GetHitbox().GetPosBR().y, GetHitbox().GetRadius()))
						SetMUp(false);
					if (Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().y - GetHitbox().GetPos().y, GetHitbox().GetRadius()))
						SetMDown(false);
				}
			}
		}
	}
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
