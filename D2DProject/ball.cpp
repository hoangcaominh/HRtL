#include "pch.h"
#include "ball.h"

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

Entity::Type Ball::GetType() const
{
	return Entity::Type::BALL;
}

void Ball::Draw()
{
	// TODO: Adjust ball rotating speed based on angle
	sprite_angle += rotate_angle;
	if (sprite_angle > 180.0f)
		sprite_angle -= 360.0f;
	if (sprite_angle <= -180.0f)
		sprite_angle += 360.0f;

	GetSprite()->Rotate(sprite_angle, GetCenter());
	GetSprite()->DrawFrame(0, src, pos, scale);
	GetSprite()->LockTransform();
}

void Ball::ManageCollision(Entity& entity)
{
	if (entity.GetType() == Entity::Type::PLAYER && IsCollided(*this, entity))
	{
		if (flags & ENTITY_LETHAL)
		{
			throw std::runtime_error("Player is fucking dead!");
		}

		SetAngle(acos((GetHitbox().GetPos().x - entity.GetHitbox().GetPos().x) / GetDistance(entity)));
		if (entity.GetHitbox().GetPos().y < GetHitbox().GetPos().y)
			SetAngle(-angle);
	}

	if (!IsInBoundLeft())
	{
		if (angle > -PI && angle < -PI / 2)
			rotate_angle = rotate_const;
		else if (angle == PI)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
	if (!IsInBoundRight())
	{
		if (angle > 0 && angle < PI / 2)
			rotate_angle = rotate_const;
		else if (angle == 0.0f)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
	if (!IsInBoundTop())
	{
		if (angle > PI / 2 && angle < PI)
			rotate_angle = rotate_const;
		else if (angle == PI / 2)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
	if (!IsInBoundBottom())
	{
		if (angle > -PI / 2 && angle < 0)
			rotate_angle = rotate_const;
		else if (angle == -PI / 2)
			rotate_angle = 0.0f;
		else
			rotate_angle = -rotate_const;
	}
}

void Ball::Move()
{
	if (!IsInBoundLeft() || !IsInBoundRight())
	{
		BounceVertical();
	}
	if (!IsInBoundTop() || !IsInBoundBottom())
	{
		BounceHorizontal();
	}

	pos.x += speed * cos(angle);
	pos.y -= speed * sin(angle);
}

void Ball::BounceVertical()
{
	SetAngle(PI - angle);
}

void Ball::BounceHorizontal()
{
	SetAngle(-angle);
}
