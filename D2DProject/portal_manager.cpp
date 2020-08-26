#include "pch.h"
#include "portal_manager.h"
#include "ball.h"
#include "utility.h"

PortalManager::PortalManager(Portal portal)
	:
	portal_set(std::vector<Portal>()),
	protoportal(portal),
	delay(0)
{
}

void PortalManager::Draw()
{
	for (size_t i = 0; i < portal_set.size(); ++i)
	{
		portal_set[i].Draw();
	}
}

void PortalManager::ManageCollision(Entity& entity)
{
	Ball* ball = static_cast<Ball*>(&entity);
	
	for (size_t i = 0; i < portal_set.size(); ++i)
	{
		if (IsCollided(portal_set[i], entity) && portal_set[i].cooldown == 0)
		{
			Portal& out = portal_set[Utility::RNG::Rand(0, portal_set.size() - 1)];

			// portal_set[i].activated = true;
			// out.activated = true;

			delay = 20;
			ball->SetCenter(out.GetCenter());
			ball->SetFlags(ENTITY_INVISIBLE);
			ball->SetSpeed(0.0f);
				
			portal_set[i].cooldown = out.cooldown = 45;
		}
		portal_set[i].cooldown = portal_set[i].cooldown ? --portal_set[i].cooldown : 0;
	}
	delay = delay ? --delay : 0;
	if (delay == 1)
	{
		ball->SetFlagsPrev();
		ball->SetSpeedPrev();
	}
}
