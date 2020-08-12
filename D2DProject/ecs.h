#pragma once

class Component;
class Entity;

class Component
{
public:
	virtual ~Component() = default;


	virtual void Update() {}
	virtual void Draw() {}
	virtual void Collide() {}
};
