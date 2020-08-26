#pragma once

#include "exception.h"
#include "sprite_sheet.h"
#include "window.h"

// entity macros
#define ENTITY_INVISIBLE 0b1
#define ENTITY_NOHITBOX 0b10
#define ENTITY_LETHAL 0b100

/// <summary>
/// An abstract class to create player class, enemy class and other classes
/// </summary>
class Entity
{
public:
	enum class Type
	{
		ENTITY,
		CARD,
		BUMPER,
		PORTAL,
		MOB,
		BALL,
		PLAYER,
	};

	class Hitbox
	{
	public:
		enum class Type
		{
			RECTANGLE,
			CIRCLE
		};

		/// <summary>
		/// Initialize a RECTANGLE type hitbox
		/// </summary>
		/// <param name="entity">The entity in which the hitbox is</param>
		/// <param name="offset">Relative position of the hitbox to the top left position of the sprite</param>
		/// <param name="width">The horizontal length of the hitbox</param>
		/// <param name="height">The vertical length of the hitbox</param>
		Hitbox(Entity* entity, POINTF offset, float width, float height);
		/// <summary>
		/// Initialize a CIRCLE type hitbox
		/// </summary>
		/// <param name="entity">The entity in which the hitbox is</param>
		/// <param name="offset">Relative position of the hitbox to the top left position of the sprite</param>
		/// <param name="radius">The radius of the hitbox</param>
		/// <returns></returns>
		Hitbox(Entity* entity, POINTF offset, float radius);
		/// <summary>
		/// Hitbox's copy constructor, with the exception of the entity's pointer being its own
		/// </summary>
		/// <param name="hitbox">Hitbox to copy</param>
		/// <param name="owner">Pointer to self's entity</param>
		Hitbox(const Hitbox& hitbox, Entity* owner);
		Hitbox& operator= (const Hitbox& hitbox);
		~Hitbox();

		/// <summary>
		/// Get the positon of both RECTANGLE and CIRCLE type hitbox
		/// </summary>
		POINTF GetPos() const noexcept;
		/// <summary>
		/// Get the top left corner position of the RECTANGLE type hitbox
		/// </summary>
		POINTF GetPosTL() const noexcept;
		/// <summary>
		/// Get the bottom right corner position of the RECTANGLE type hitbox
		/// </summary>
		POINTF GetPosBR() const noexcept;
		/// <summary>
		/// Get the type of the hitbox
		/// </summary>
		Type GetType() const noexcept;
		/* MAY THROW EXCEPTIONS IN LATER DEVELOPMENT
		/// <summary>
		/// Set the type of the hitbox
		/// </summary>
		void SetType() noexcept;
		*/
		/// <summary>
		/// Get the offset position of the hitbox
		/// </summary>
		POINTF GetOffset() const noexcept;
		/// <summary>
		/// Set the offset position of the hitbox
		/// </summary>
		void SetOffset(POINTF offset) noexcept;
		/// <summary>
		/// Get the width of the hitbox
		/// </summary>
		float GetWidth() const noexcept;
		/// <summary>
		/// Get the width of the hitbox
		/// </summary>
		void SetWidth(float width) noexcept;
		/// <summary>
		/// Get the height of the hitbox
		/// </summary>
		float GetHeight() const noexcept;
		/// <summary>
		/// Get the height of the hitbox
		/// </summary>
		void SetHeight(float height) noexcept;
		/// <summary>
		/// Get the radius of the hitbox
		/// </summary>
		float GetRadius() const noexcept;
		/// <summary>
		/// Get the radius of the hitbox
		/// </summary>
		void SetRadius(float radius) noexcept;
	private:
		Entity* entity;
		Type type;
		POINTF offset; // offset of the center position, referencing to the top left corner of the sprite
		float width, height, radius; // The width and height or the radius of the hitbox
		// float* p_scale; // pointer to the scale variable of the entity. The workaround way, SUPER DANGEROUS
	};

	Entity();
	Entity(const Entity& entity);
	Entity& operator= (const Entity& entity) = default;
	virtual ~Entity() = default;
	
	/// <summary>
	/// Get the classname of the entity
	/// </summary>
	virtual Entity::Type GetType() const noexcept;
	/// <summary>
	/// Get the top left corner position of the entity
	/// </summary>
	POINTF GetCorner() const noexcept;
	/// <summary>
	/// Set the top left corner position of the entity
	/// </summary>
	void SetCorner(POINTF pos) noexcept;
	/// <summary>
	/// Get the center position of the entity
	/// </summary>
	POINTF GetCenter() const noexcept;
	/// <summary>
	/// Set the center position of the entity
	/// </summary>
	void SetCenter(POINTF pos) noexcept;
	/// <summary>
	/// Get the top left corner position of the entity
	/// </summary>
	POINT GetCornerInt() const noexcept;
	/// <summary>
	/// Set the top left corner position of the entity
	/// </summary>
	void SetCornerInt(POINT pos) noexcept;
	/// <summary>
	/// Get the center position of the entity
	/// </summary>
	POINT GetCenterInt() const noexcept;
	/// <summary>
	/// Set the center position of the entity
	/// </summary>
	void SetCenterInt(POINT pos) noexcept;
	/// <summary>
	/// Undo the most recent position set
	/// </summary>
	void SetPosPrev() noexcept;
	/// <summary>
	/// Get the width of the output sprite
	/// </summary>
	int GetWidth() const noexcept;
	/// <summary>
	/// Get the height of the output sprite
	/// </summary>
	int GetHeight() const noexcept;
	/// <summary>
	/// Get the hitbox of the entity
	/// </summary>
	Hitbox& GetHitbox() noexcept;
	/// <summary>
	/// Get the distance between 2 entities based on hitboxes
	/// </summary>
	/// <param name="entity">The entity to get the distance</param>
	float GetDistance(Entity& entity) const noexcept;
	/// <summary>
	/// Get the scale of the entity
	/// </summary>
	float GetScale() const noexcept;
	/// <summary>
	/// Set the scale of the entity
	/// </summary>
	void SetScale(float scale) noexcept;
	/// <summary>
	/// Undo the most recent scale set
	/// </summary>
	void SetScalePrev() noexcept;
	/// <summary>
	/// Check whether two entities are collided with each other. Touching does not count
	/// </summary>
	/// <param name="entity">The entity to check for collision</param>
	friend bool IsCollided(Entity& e1, Entity& e2);
	/// <summary>
	/// Function handle when collision is detected
	/// </summary>
	/// <param name="entity">The entity to check for collision</param>
	virtual void ManageCollision(Entity& entity) = 0;

	/// <summary>
	/// Get the top left position of the selected frame. Zero base
	/// </summary>
	POINT FrameSelect(int row, int column, int x_offset = 0, int y_offset = 0);
	/// <summary>
	/// Get the pointer to the sprite object of the entity
	/// </summary>
	std::shared_ptr<SpriteSheet>& GetSprite();
	/// <summary>
	/// Draw the entity on screen
	/// </summary>
	virtual void Draw() = 0;

	/// <summary>
	/// Get the flags set for the entity
	/// </summary>
	DWORD GetFlags() const noexcept;
	/// <summary>
	/// Set the entity's flags
	/// </summary>
	void SetFlags(DWORD flags) noexcept;
	/// <summary>
	/// Undo the most recent flag set
	/// </summary>
	void SetFlagsPrev() noexcept;
protected:
	std::shared_ptr<SpriteSheet> p_sprite; // Pointer to the sprite object
	POINT src; // Position of the sprite frame, starting from top left
	int width, height; // Width and height of the sprite
	POINTF pos, pos_prev; // Position of the sprite on the window client
	Hitbox hitbox;
	float scale, scale_prev;
	DWORD flags, flags_prev;
};