#pragma once

#include "portal.h"
#include <vector>

class PortalManager
{
	friend class Game;
public:
	PortalManager(Portal portal);
	PortalManager(const PortalManager&) = delete;
	PortalManager& operator= (const PortalManager&) = delete;
	~PortalManager() = default;

	/// <summary>
	/// Draw a stage's portal set
	/// </summary>
	void Draw();
	/// <summary>
	/// Check for the portal set collision with an entity
	/// </summary>
	/// <param name="entity">The entity to check collision with</param>
	void ManageCollision(Entity& entity);
private:
	std::vector<Portal> portal_set;
	Portal protoportal;
	int delay;
};