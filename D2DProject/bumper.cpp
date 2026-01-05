#include "pch.h"
#include "bumper.h"
#include "player.h"
#include "ball.h"
#include "utility.h"

using namespace D2D1;

Bumper::Bumper(SpriteSheet sprite, DWORD flags)
	:
	type(Type::CIRCULAR),
	length(0),
	ball_collided(false)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 0.0f, 0.0f };
	src = { 0, 0 };
	width = sprite.GetSpriteWidth();
	height = sprite.GetSpriteHeight();
	hitbox = Hitbox(this, { (float)width / 2, (float)height / 2}, (float)width / 2);
	scale = 1.0f;
	this->flags = flags;
}

Bumper::Bumper(SpriteSheet sprite, Type type, int length, DWORD flags)
	:
	type(type),
	length(length)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 0.0f, 0.0f };
	src = { 0, 0 };
	switch (type)
	{
	case Type::CIRCULAR:
		throw std::runtime_error("Cannot have length property in a CIRCULAR bumper object");
		break;
	case Type::VERTICAL:
		width = sprite.GetSpriteWidth();
		height = sprite.GetSpriteHeight();
		hitbox = Hitbox(this, { (float)width / 2, (float)length / 2 }, (float)width, (float)length);
		break;
	case Type::HORIZONTAL:
		width = sprite.GetSpriteHeight();
		height = sprite.GetSpriteWidth();
		hitbox = Hitbox(this, { (float)length / 2, (float)height / 2 }, (float)length, (float)height);
		break;
	default:
		// should not get any exception here
		break;
	}
	scale = 1.0f;
	this->flags = flags;
}

Entity::Type Bumper::GetType() const noexcept
{
	return Entity::Type::BUMPER;
}

void Bumper::Draw()
{
	if (flags & ENTITY_INVISIBLE)
		return;

	if (type == Type::CIRCULAR)
	{
		GetSprite()->DrawFrame(0, src, pos, scale);
	}
	else
	{
		D2D1_MATRIX_3X2_F transform = Matrix3x2F::Scale(SizeF(1.0f, (float)length), Point2F(pos.x, pos.y)), final_transform;
		// GetSprite()->Scale(1.0f, (float)length, pos);
		if (type == Type::HORIZONTAL)
		{
			// GetSprite()->Rotate(90.0f, { GetCorner().x + GetHitbox().GetOffset().y, GetCorner().y + GetHitbox().GetOffset().y });
			final_transform = transform * Matrix3x2F::Rotation(-90.0f, Point2F(GetCorner().x + GetHitbox().GetOffset().y, GetCorner().y + GetHitbox().GetOffset().y));
		}
		else
		{
			final_transform = transform;
		}
		GetSprite()->SetTransform(final_transform);
		GetSprite()->DrawFrame(0, src, pos, scale);
		GetSprite()->LockTransform();
	}
}

void Bumper::ManageCollision(Entity& entity)
{
}

int Bumper::GetLength() const
{
	return length;
}

void Bumper::SetLength(int length)
{
	if (type == Type::VERTICAL)
	{
		hitbox.SetOffset({ hitbox.GetOffset().x, hitbox.GetOffset().y - (this->length - length) / 2 });
		hitbox.SetHeight((float)length);
	}
	if (type == Type::HORIZONTAL)
	{
		hitbox.SetOffset({ hitbox.GetOffset().x - (this->length - length) / 2, hitbox.GetOffset().y });
		hitbox.SetWidth((float)length);
	}
	if (type != Type::CIRCULAR)
		this->length = length;
}

Bumper::Type Bumper::GetBumperType() const
{
	return type;
}
