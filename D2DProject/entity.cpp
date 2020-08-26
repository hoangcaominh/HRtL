#include "pch.h"
#include "entity.h"

// hitbox defninition

Entity::Hitbox::Hitbox(Entity* entity, POINTF offset, float width, float height)
    :
    entity(entity),
    type(Type::RECTANGLE),
    offset(offset),
    width(width),
    height(height),
    radius(0.0f)
{
}

Entity::Hitbox::Hitbox(Entity* entity, POINTF offset, float radius)
    :
    entity(entity),
    type(Type::CIRCLE),
    offset(offset),
    width(0.0f),
    height(0.0f),
    radius(radius)
{
}

Entity::Hitbox::Hitbox(const Hitbox& hitbox, Entity* owner)
    :
    entity(owner),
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

Entity::Hitbox::~Hitbox()
{
    if (entity != nullptr)
    {
        entity = nullptr;
    }
}

POINTF Entity::Hitbox::GetPos() const noexcept
{
    return { entity->pos.x + GetOffset().x, entity->pos.y + GetOffset().y };
}

POINTF Entity::Hitbox::GetPosTL() const noexcept
{
    return { GetPos().x - GetWidth() / 2, GetPos().y - GetHeight() / 2 };
}

POINTF Entity::Hitbox::GetPosBR() const noexcept
{
    return { GetPos().x + GetWidth() / 2, GetPos().y + GetHeight() / 2 };
}

Entity::Hitbox::Type Entity::Hitbox::GetType() const noexcept
{
    return type;
}

POINTF Entity::Hitbox::GetOffset() const noexcept
{
    return { offset.x * entity->scale , offset.y * entity->scale };
}

void Entity::Hitbox::SetOffset(POINTF offset) noexcept
{
    this->offset = { offset.x / entity->scale , offset.y / entity->scale };
}

float Entity::Hitbox::GetWidth() const noexcept
{
    assert(type == Type::RECTANGLE);
    return width * entity->scale;
}

void Entity::Hitbox::SetWidth(float width) noexcept
{
    assert(type == Type::RECTANGLE);
    this->width = width / entity->scale;
}

float Entity::Hitbox::GetHeight() const noexcept
{
    assert(type == Type::RECTANGLE);
    return height * entity->scale;
}

void Entity::Hitbox::SetHeight(float height) noexcept
{
    assert(type == Type::RECTANGLE);
    this->height = height / entity->scale;
}

float Entity::Hitbox::GetRadius() const noexcept
{
    assert(type == Type::CIRCLE);
    return radius * entity->scale;
}

void Entity::Hitbox::SetRadius(float radius) noexcept
{
    assert(type == Type::CIRCLE);
    this->radius = radius / entity->scale;
}

// entity definition

Entity::Entity()
    :
    p_sprite(nullptr),
    pos({}), pos_prev({}), src({}),
    width(0), height(0),
    scale(0.0f), scale_prev(0.0f),
    hitbox(this, GetCenter(), 0, 0),
    flags(0), flags_prev(0)
{
}

Entity::Entity(const Entity& entity)
    :
    p_sprite(entity.p_sprite),
    pos(entity.pos), pos_prev(entity.pos), src(entity.src),
    width(entity.width), height(entity.height),
    scale(entity.scale), scale_prev(entity.scale),
    hitbox(entity.hitbox, this),
    flags(entity.flags), flags_prev(entity.flags)
{
}
Entity::Type Entity::GetType() const noexcept
{
    return Type::ENTITY;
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
    pos_prev = this->pos;
    this->pos = pos;
}

POINTF Entity::GetCenter() const noexcept
{
    return { pos.x + (float)GetWidth() / 2, pos.y + (float)GetHeight() / 2 };
}

void Entity::SetCenter(POINTF pos) noexcept
{
    pos_prev = this->pos;
    this->pos = { pos.x - (float)GetWidth() / 2, pos.y - (float)GetHeight() / 2 };
}

POINT Entity::GetCornerInt() const noexcept
{
    return { (int)pos.x, (int)pos.y };
}

void Entity::SetCornerInt(POINT pos) noexcept
{
    pos_prev = this->pos;
    this->pos = { (float)pos.x, (float)pos.y };
}

POINT Entity::GetCenterInt() const noexcept
{
    return { (int)pos.x + GetWidth() / 2, (int)pos.y + GetHeight() / 2 };
}

void Entity::SetCenterInt(POINT pos) noexcept
{
    pos_prev = this->pos;
    this->pos = { (float)(pos.x - GetWidth()) / 2, (float)(pos.y - GetHeight()) / 2 };
}

void Entity::SetPosPrev() noexcept
{
    std::swap(pos, pos_prev);
}

int Entity::GetWidth() const noexcept
{
    return (int)(width * scale);
}

int Entity::GetHeight() const noexcept
{
    return (int)(height * scale);
}

Entity::Hitbox& Entity::GetHitbox() noexcept
{
    return hitbox;
}

float Entity::GetDistance(Entity& entity) const noexcept
{
    return sqrt((entity.hitbox.GetPos().x - hitbox.GetPos().x) * (entity.hitbox.GetPos().x - hitbox.GetPos().x) +
        (entity.hitbox.GetPos().y - hitbox.GetPos().y) * (entity.hitbox.GetPos().y - hitbox.GetPos().y));
}

float Entity::GetScale() const noexcept
{
    return scale;
}

void Entity::SetScale(float scale) noexcept
{
    scale_prev = this->scale;
    this->scale = scale;
}

void Entity::SetScalePrev() noexcept
{
    std::swap(scale, scale_prev);
}

bool IsCollided(Entity& e1, Entity& e2)
{
    if (e1.hitbox.GetType() == Entity::Hitbox::Type::CIRCLE && e2.hitbox.GetType() == Entity::Hitbox::Type::CIRCLE)
        return (e1.hitbox.GetPos().x - e2.hitbox.GetPos().x) * (e1.hitbox.GetPos().x - e2.hitbox.GetPos().x) +
        (e1.hitbox.GetPos().y - e2.hitbox.GetPos().y) * (e1.hitbox.GetPos().y - e2.hitbox.GetPos().y) <
        (e1.hitbox.GetRadius() + e2.hitbox.GetRadius()) * (e1.hitbox.GetRadius() + e2.hitbox.GetRadius());
    if (e1.hitbox.GetType() == Entity::Hitbox::Type::RECTANGLE && e2.hitbox.GetType() == Entity::Hitbox::Type::RECTANGLE)
        return e1.hitbox.GetPos().x - e2.hitbox.GetPos().x < e2.GetWidth() &&
        e2.hitbox.GetPos().x - e1.hitbox.GetPos().x < e1.GetWidth() &&
        e1.hitbox.GetPos().y - e2.hitbox.GetPos().y < e2.GetHeight() &&
        e2.hitbox.GetPos().y - e1.hitbox.GetPos().y < e1.GetHeight();
    else
    {
        POINTF center;
        if (e1.hitbox.GetType() == Entity::Hitbox::Type::CIRCLE && e2.hitbox.GetType() == Entity::Hitbox::Type::RECTANGLE)
        {
            center = e1.hitbox.GetPos();
            if (e1.hitbox.GetPos().x < e2.hitbox.GetPosTL().x)
                center.x = e2.hitbox.GetPosTL().x;
            else if (e1.hitbox.GetPos().x >= e2.hitbox.GetPosBR().x)
                center.x = e2.hitbox.GetPosBR().x;
            if (e1.hitbox.GetPos().y < e2.hitbox.GetPosTL().y)
                center.y = e2.hitbox.GetPosTL().y;
            else if (e1.hitbox.GetPos().y >= e2.hitbox.GetPosBR().y)
                center.y = e2.hitbox.GetPosBR().y;
            return (e1.hitbox.GetPos().x - center.x) * (e1.hitbox.GetPos().x - center.x) +
                (e1.hitbox.GetPos().y - center.y) * (e1.hitbox.GetPos().y - center.y) <
                e1.hitbox.GetRadius() * e1.hitbox.GetRadius();
        }
        else if (e1.hitbox.GetType() == Entity::Hitbox::Type::RECTANGLE && e2.hitbox.GetType() == Entity::Hitbox::Type::CIRCLE)
        {
            center = e2.hitbox.GetPos();
            if (e2.hitbox.GetPos().x < e1.hitbox.GetPosTL().x)
                center.x = e1.hitbox.GetPosTL().x;
            else if (e2.hitbox.GetPos().x >= e1.hitbox.GetPosBR().x)
                center.x = e1.hitbox.GetPosBR().x;
            if (e2.hitbox.GetPos().y < e1.hitbox.GetPosTL().y)
                center.y = e1.hitbox.GetPosTL().y;
            else if (e2.hitbox.GetPos().y >= e1.hitbox.GetPosBR().y)
                center.y = e1.hitbox.GetPosBR().y;
            return (e2.hitbox.GetPos().x - center.x) * (e2.hitbox.GetPos().x - center.x) +
                (e2.hitbox.GetPos().y - center.y) * (e2.hitbox.GetPos().y - center.y) <
                e2.hitbox.GetRadius() * e2.hitbox.GetRadius();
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
    flags_prev = this->flags;
    this->flags = flags;
}

void Entity::SetFlagsPrev() noexcept
{
    std::swap(flags, flags_prev);
}
