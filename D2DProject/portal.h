#pragma once

#include "entity.h"

class Portal : public Entity
{
	friend class PortalManager;
public:
	Portal(SpriteSheet sprite, DWORD flags);
	Portal(const Portal&) = default;
	Portal& operator= (const Portal&) = default;
	~Portal() = default;

	Entity::Type GetType() const noexcept override;
	void Draw() override;
	void ManageCollision(Entity& entity) override;
	
private:
	int cooldown;
};
