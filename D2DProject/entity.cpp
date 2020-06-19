#include "pch.h"
#include "entity.h"

// hitbox defninition

Entity::Hitbox::Hitbox(Entity& entity, POINTF offset, float width, float height)
    :
    entity(entity),
    type(Type::RECTANGLE),
    offset(offset),
    width(width),
    height(height),
    radius(0.0f)
{
}

Entity::Hitbox::Hitbox(Entity& entity, POINTF offset, float radius)
    :
    entity(entity),
    type(Type::CIRCLE),
    offset(offset),
    width(0.0f),
    height(0.0f),
    radius(radius)
{
}

Entity::Hitbox::Hitbox(const Hitbox& hitbox)
    :
    entity(hitbox.entity),
    type(hitbox.type),
    offset(hitbox.offset),
    width(hitbox.width),
    height(hitbox.height),
    radius(hitbox.radius)
{
}

Entity::Hitbox& Entity::Hitbox::operator=(const Hitbox& hitbox)
{
    if (this != &hitbox)
    {
        entity = hitbox.entity;
        type = hitbox.type;
        offset = hitbox.offset;
        width = hitbox.width;
        height = hitbox.height;
        radius = hitbox.radius;
    }
    return *this;
}

POINTF Entity::GetPos() const noexcept
{
    return { pos.x + hitbox.GetOffset().x * scale, pos.y + hitbox.GetOffset().y * scale };
}

POINTF Entity::GetPosTL() const noexcept
{
    return { GetPos().x - hitbox.GetWidth() / 2, GetPos().y - hitbox.GetHeight() / 2 };
}

POINTF Entity::GetPosBR() const noexcept
{
    return { GetPos().x + hitbox.GetWidth() / 2, GetPos().y + hitbox.GetHeight() / 2 };
}

Entity::Hitbox::Type Entity::Hitbox::GetType() const noexcept
{
    return type;
}

POINTF Entity::Hitbox::GetOffset() const noexcept
{
    // return { offset.x * entity.scale , offset.y * entity.scale };
    return offset;
}

void Entity::Hitbox::SetOffset(POINTF offset) noexcept
{
    // this->offset = { offset.x / entity.scale , offset.y / entity.scale };
    this->offset = offset;
}

float Entity::Hitbox::GetWidth() const noexcept
{
    assert(type == Type::RECTANGLE);
    // return width * entity.scale;
    return width;
}

void Entity::Hitbox::SetWidth(float width) noexcept
{
    assert(type == Type::RECTANGLE);
    //this->width = width / entity.scale;
    this->width = width;
}

float Entity::Hitbox::GetHeight() const noexcept
{
    assert(type == Type::RECTANGLE);
    //return height * entity.scale;
    return height;
}

void Entity::Hitbox::SetHeight(float height) noexcept
{
    assert(type == Type::RECTANGLE);
    //this->height = height / entity.scale;
    this->height = height;
}

float Entity::Hitbox::GetRadius() const noexcept
{
    assert(type == Type::CIRCLE);
    //return radius * entity.scale;
    return radius;
}

void Entity::Hitbox::SetRadius(float radius) noexcept
{
    assert(type == Type::CIRCLE);
    //this->radius = radius / entity.scale;
    this->radius = radius;
}

// entity definition

Entity::Entity()
    :
    p_sprite(nullptr),
    pos({}), src({}),
    width(0), height(0),
    scale(0.0f),
    hitbox(*this, GetCenter(), 0, 0),
    flags(0)
{
}

Entity::Entity(const Entity& entity)
    :
    p_sprite(entity.p_sprite),
    pos(entity.pos), src(entity.src),
    width(entity.width), height(entity.height),
    scale(entity.scale),
    hitbox(entity.hitbox),
    flags(entity.flags)
{
}
/*
Entity& Entity::operator=(const Entity& entity)
{
    if (this != &entity)
    {
        p_sprite = entity.p_sprite;
        pos = entity.pos; src = entity.src;
        width = entity.width; height = entity.height;
        scale = entity.scale;
        hitbox = entity.hitbox;
        flags = entity.flags;
    }
    return *this;
}
*/
POINTF Entity::GetCorner() const noexcept
{
    return pos;
}

void Entity::SetCorner(POINTF pos) noexcept
{
    this->pos = pos;
}

POINTF Entity::GetCenter() const noexcept
{
    return { pos.x + (float)GetWidth() / 2, pos.y + (float)GetHeight() / 2 };
}

void Entity::SetCenter(POINTF pos) noexcept
{
    this->pos = { pos.x - (float)GetWidth() / 2, pos.y - (float)GetHeight() / 2 };
}

POINT Entity::GetCornerInt() const noexcept
{
    return { (int)pos.x, (int)pos.y };
}

void Entity::SetCornerInt(POINT pos) noexcept
{
    this->pos = { (float)pos.x, (float)pos.y };
}

POINT Entity::GetCenterInt() const noexcept
{
    return { (int)pos.x + GetWidth() / 2, (int)pos.y + GetHeight() / 2 };
}

void Entity::SetCenterInt(POINT pos) noexcept
{
    this->pos = { (float)(pos.x - GetWidth()) / 2, (float)(pos.y - GetHeight()) / 2 };
}

int Entity::GetWidth() const noexcept
{
    return (int)(width * scale);
}

int Entity::GetHeight() const noexcept
{
    return (int)(height * scale);
}

Entity::Hitbox Entity::GetHitbox() const noexcept
{
    return hitbox;
}

float Entity::GetDistance(Entity& entity) const noexcept
{
    return sqrt((entity.GetPos().x - GetPos().x) * (entity.GetPos().x - GetPos().x) +
        (entity.GetPos().y - GetPos().y) * (entity.GetPos().y - GetPos().y));
}

float Entity::GetScale() const noexcept
{
    return scale;
}

void Entity::SetScale(float scale) noexcept
{
    this->scale = scale;
}

bool Entity::IsCollided(Entity& e1, Entity& e2) noexcept
{
    if (e1.GetHitbox().GetType() == Hitbox::Type::CIRCLE && e2.GetHitbox().GetType() == Hitbox::Type::CIRCLE)
        return (e1.GetPos().x - e2.GetPos().x) * (e1.GetPos().x - e2.GetPos().x) +
        (e1.GetPos().y - e2.GetPos().y) * (e1.GetPos().y - e2.GetPos().y) <
        (e1.GetHitbox().GetRadius() + e2.GetHitbox().GetRadius()) * (e1.GetHitbox().GetRadius() + e2.GetHitbox().GetRadius());
    if (e1.GetHitbox().GetType() == Hitbox::Type::RECTANGLE && e2.GetHitbox().GetType() == Hitbox::Type::RECTANGLE)
        return e1.GetPos().x - e2.GetPos().x < e2.GetWidth() &&
        e2.GetPos().x - e1.GetPos().x < e1.GetWidth() &&
        e1.GetPos().y - e2.GetPos().y < e2.GetHeight() &&
        e2.GetPos().y - e1.GetPos().y < e1.GetHeight();
    else
    {
        POINTF center;
        if (e1.GetHitbox().GetType() == Hitbox::Type::CIRCLE && e2.GetHitbox().GetType() == Hitbox::Type::RECTANGLE)
        {
            center = e1.GetPos();
            if (e1.GetPos().x < e2.GetPosTL().x)
                center.x = e2.GetPosTL().x;
            else if (e1.GetPos().x >= e2.GetPosBR().x)
                center.x = e2.GetPosBR().x;
            if (e1.GetPos().y < e2.GetPosTL().y)
                center.y = e2.GetPosTL().y;
            else if (e1.GetPos().y >= e2.GetPosBR().y)
                center.y = e2.GetPosBR().y;
            return (e1.GetPos().x - center.x) * (e1.GetPos().x - center.x) +
                (e1.GetPos().y - center.y) * (e1.GetPos().y - center.y) <
                e1.GetHitbox().GetRadius() * e1.GetHitbox().GetRadius();
        }
        else if (e1.GetHitbox().GetType() == Hitbox::Type::RECTANGLE && e2.GetHitbox().GetType() == Hitbox::Type::CIRCLE)
        {
            center = e2.GetPos();
            if (e2.GetPos().x < e1.GetPosTL().x)
                center.x = e1.GetPosTL().x;
            else if (e2.GetPos().x >= e1.GetPosBR().x)
                center.x = e1.GetPosBR().x;
            if (e2.GetPos().y < e1.GetPosTL().y)
                center.y = e1.GetPosTL().y;
            else if (e2.GetPos().y >= e1.GetPosBR().y)
                center.y = e1.GetPosBR().y;
            return (e2.GetPos().x - center.x) * (e2.GetPos().x - center.x) +
                (e2.GetPos().y - center.y) * (e2.GetPos().y - center.y) <
                e2.GetHitbox().GetRadius() * e2.GetHitbox().GetRadius();
        }
        else
            return false;
    }
}

POINT Entity::FrameSelect(int row, int column, int x_offset, int y_offset)
{
    return POINT{ x_offset + width * row, y_offset + height * column };
}

std::shared_ptr<SpriteSheet>& Entity::GetSprite()
{
    if (!p_sprite)
    {
        throw std::runtime_error("Entity has no sprite");
    }
    return p_sprite;
}

DWORD Entity::GetFlags() const noexcept
{
    return flags;
}

void Entity::SetFlags(DWORD flags) noexcept
{
    this->flags = flags;
}
