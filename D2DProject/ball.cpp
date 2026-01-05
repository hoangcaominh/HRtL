#include "pch.h"
#include "ball.h"
#include "bumper.h"
#include "utility.h"

Ball::Ball(SpriteSheet sprite, DWORD flags)
	:
	sprite_angle(rotate_const),
	rotate_angle(rotate_const),
	aspeed(0.01f)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 300.0f, 300.0f };
	src = { 0, 0 };
	bound = { -1, -1, 800, 600 };
	width = sprite.GetSpriteWidth();
	height = sprite.GetSpriteHeight();
	scale = 1.0f;
	speed = 7.0f;
	angle = 0.0f;
	hitbox = Hitbox(this, { (float)width / 2, (float)height / 2 }, 24.0f);
	this->flags = flags;
}

Entity::Type Ball::GetType() const noexcept
{
	return Entity::Type::BALL;
}

void Ball::Draw()
{
	if (flags & ENTITY_INVISIBLE)
		return;

	// TODO: Adjust ball rotating speed based on angle
	sprite_angle = Utility::FormatDeg(sprite_angle + rotate_angle);

	GetSprite()->Rotate(sprite_angle, GetCenter());
	GetSprite()->DrawFrame(0, src, pos, scale);
	GetSprite()->LockTransform();
}

void Ball::ManageCollision(Entity& entity)
{
	if (IsCollided(*this, entity))
	{
		Entity::Type type = entity.GetType();
		if (type == Entity::Type::PLAYER)
		{
			if (flags & ENTITY_LETHAL)
			{
				throw std::runtime_error("Player is fucking dead!");
			}
			BounceCircle(entity);
		}
		if (type == Entity::Type::BUMPER)
		{
			Bumper* bumper = static_cast<Bumper*>(&entity);
			if (bumper->GetBumperType() == Bumper::Type::CIRCULAR)
			{
				BounceCircle(entity);
			}
			else
			{
				// fuck you physics
				if ((Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().x - bumper->GetHitbox().GetPosBR().x, GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().x - GetHitbox().GetPos().x, GetHitbox().GetRadius())))
				{
					if (!bumper->ball_collided)
					{
						bumper->ball_collided = true;
						BounceVertical(bumper->GetHitbox().GetPos().x < GetHitbox().GetPos().x);
					}
				}
				else
				{
					bumper->ball_collided = false;
				}
				if (Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().y - bumper->GetHitbox().GetPosBR().y, GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().y - GetHitbox().GetPos().y, GetHitbox().GetRadius()))
				{
					if (!bumper->ball_collided)
					{
						bumper->ball_collided = true;
						BounceHorizontal(bumper->GetHitbox().GetPos().y < GetHitbox().GetPos().y);
					}
				}
				else
				{
					bumper->ball_collided = false;
				}
			}
		}
	}
}

void Ball::Move()
{
	if (bool left = !IsInBoundLeft(), right = !IsInBoundRight(); left || right)
	{
		if (left)
		{
			BounceVertical(true);
		}
		if (right)
		{
			BounceVertical(false);
		}
	}
	if (bool top = !IsInBoundTop(), bottom = !IsInBoundBottom(); top || bottom)
	{
		if (top)
		{
			BounceHorizontal(true);
		}
		if (bottom)
		{
			BounceHorizontal(false);
		}
	}

	pos.x += speed * cos(angle);
	pos.y -= speed * sin(angle);
	//speed = speed > 0 ? speed - aspeed : 0;
}

void Ball::BounceVertical(bool is_leftside)
{
	if (is_leftside)
	{
		if (angle > -PI && angle < -PI / 2)
			rotate_angle = rotate_const;
		else if (angle == PI)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
	else
	{
		if (angle > 0 && angle < PI / 2)
			rotate_angle = rotate_const;
		else if (angle == 0.0f)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}

	angle = Utility::FormatRad(PI - angle);
}

void Ball::BounceHorizontal(bool is_top)
{
	if (is_top)
	{
		if (angle > PI / 2 && angle < PI)
			rotate_angle = rotate_const;
		else if (angle == PI / 2)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
	else
	{
		if (angle > -PI / 2 && angle < 0)
			rotate_angle = rotate_const;
		else if (angle == -PI / 2)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}

	angle = Utility::FormatRad(-angle);
}

void Ball::BounceCircle(Entity& entity)
{
	// TODO: this is correct, but will stick to the player if they are moving
	/*
	float angle_delta = acos((GetHitbox().GetPos().x - entity.GetHitbox().GetPos().x) / GetDistance(entity));
	if (entity.GetHitbox().GetPos().y < GetHitbox().GetPos().y)
		angle_delta = -angle_delta;
	SetAngle(PI - angle + 2 * angle_delta);
	*/
	angle = acos((GetHitbox().GetPos().x - entity.GetHitbox().GetPos().x) / GetDistance(entity));
	if (entity.GetHitbox().GetPos().y < GetHitbox().GetPos().y)
		angle = -angle;
	angle = Utility::FormatRad(angle);
}
