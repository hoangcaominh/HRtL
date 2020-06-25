#include "pch.h"
#include "bumper.h"

using namespace D2D1;

Bumper::Bumper(SpriteSheet sprite, Type type, int length, DWORD flags)
	:
	type(type),
	length(length)
{
	p_sprite = std::make_shared<SpriteSheet>(sprite);
	pos = { 200.0f, 200.0f };
	src = { 0, 0 };
	switch (type)
	{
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

Entity::Type Bumper::GetType() const
{
	return Entity::Type::BUMPER;
}

void Bumper::Draw()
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

void Bumper::ManageCollision(Entity& entity)
{
}
