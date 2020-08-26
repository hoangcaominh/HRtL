#include "pch.h"
#include "ball.h"
#include "bumper.h"
#include "utility.h"

Ball::Ball(SpriteSheet sprite, DWORD flags)
	:
	sprite_angle(rotate_const),
	rotate_angle(rotate_const)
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
				// because I'm too lazy to make this ultra-precise
				// but it's still stuck at the corner very precisely
				// TODO: Make the ball bounce correctly
				bool rebounced = false;

				// fuck you physics
				if (Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().x - bumper->GetHitbox().GetPosBR().x, GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().x - GetHitbox().GetPos().x, GetHitbox().GetRadius()))
				{
					if (!rebounced)
					{
						rebounced = true;
						pos.x += -speed * cos(angle);
						pos.y -= -speed * sin(angle);
					}
					BounceVertical();
				}
				if (Utility::IsInRangeEqual(0.0f, GetHitbox().GetPos().y - bumper->GetHitbox().GetPosBR().y, GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper->GetHitbox().GetPosTL().y - GetHitbox().GetPos().y, GetHitbox().GetRadius()))
				{
					if (!rebounced)
					{
						pos.x += -speed * cos(angle);
						pos.y -= -speed * sin(angle);
					}
					BounceHorizontal();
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
			if (angle > -PI && angle < -PI / 2)
				rotate_angle = rotate_const;
			else if (angle == PI)
				rotate_angle = 0.0f;
			else
				rotate_angle = -rotate_const;
		}
		if (right)
		{
			if (angle > 0 && angle < PI / 2)
				rotate_angle = rotate_const;
			else if (angle == 0.0f)
				rotate_angle = 0.0f;
			else
				rotate_angle = -rotate_const;
		}
		BounceVertical();
	}
	if (bool top = !IsInBoundTop(), bottom = !IsInBoundBottom(); top || bottom)
	{
		if (top)
		{
			if (angle > PI / 2 && angle < PI)
				rotate_angle = rotate_const;
			else if (angle == PI / 2)
				rotate_angle = 0.0f;
			else
				rotate_angle = -rotate_const;
		}
		if (bottom)
		{
			if (angle > -PI / 2 && angle < 0)
				rotate_angle = rotate_const;
			else if (angle == -PI / 2)
				rotate_angle = 0.0f;
			else
				rotate_angle = -rotate_const;
		}
		BounceHorizontal();
	}

	pos.x += speed * cos(angle);
	pos.y -= speed * sin(angle);
}

void Ball::BounceVertical()
{
	angle = Utility::FormatRad(PI - angle);
}

void Ball::BounceHorizontal()
{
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
