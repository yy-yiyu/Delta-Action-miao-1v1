#pragma once
#include "Vector2.h"
#include "player_id.h"
#include "Camera.h"

#include <graphics.h>
#include <functional>


class Bullet
{
public:
	Bullet() = default;
	~Bullet() = default;

	void set_damage(int damage)
	{
		this->damage = damage;
	}

	int get_damage()
	{
		return damage;
	}

	void set_position(float x, float y)
	{
		position.x = x;
		position.y = y;
	}

	const Vector2& get_position() const
	{
		return position;
	}

	const Vector2& get_size() const
	{
		return size;
	}

	void set_velocity(float x, float y)
	{
		velocity.x = x;
		velocity.y = y;
	}

	void set_collide_target(Player_id target_id)
	{
		this->target_id = target_id;
	}

	Player_id get_collide_target() const
	{
		return target_id;
	}

	void set_callback(std::function<void()> callback)
	{
		this->callback = callback;
	}

	void set_valid(bool valid)
	{
		this->valid = valid;
	}

	bool get_valid() const
	{
		return valid;
	}

	bool check_can_remove() const
	{
		return can_remove;
	}

	virtual void on_collide()
	{
		if (callback)
		{
			callback();
		}
		
	}

	virtual bool check_collide(const Vector2& position, const Vector2& size) 
	{
		return this->position.x + this->size.x / 2 >= position.x 
			&& this->position.x + this->size.x / 2 <= position.x + size.x
			&& this->position.y + this->size.y / 2 >= position.y
			&& this->position.y + this->size.y / 2 <= position.y+size.y;
	}

	virtual void on_update(int delta)
	{
		
	}
	
	virtual void on_draw(const Camera & camera)  const
	{

	}

protected:

	bool check_if_exit_screen()
	{
		return position.x + size.x <= -100 || position.x >= getwidth() + 100
			|| position.y + size.y < -100 || position.y >= getheight() + 100;
	}




	Vector2 size;
	Vector2 position;
	Vector2 velocity;
	int damage = 10;
	bool valid = true; //子弹是否有效，失效的子弹会被删除
	bool can_remove = false; //子弹是否可以被移除
	std::function<void()> callback; 
	Player_id target_id=Player_id::P1; //子弹的目标玩家
};