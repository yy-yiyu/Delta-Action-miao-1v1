#pragma once
#include "Bullet.h"
#include "Animation.h"

extern Atlas dianjian_left;							//µç¼ý×ó
extern Atlas dianjian_right;							//µç¼ýÓÒ
extern Atlas light;									//µç»÷


class luna_bullet :public Bullet
{
public:
	luna_bullet()
	{
		size.x = 32;
		size.y = 32;

		damage = 10;

		animation_break.set_atlas(&light);
		animation_break.set_interval(50);
		animation_break.set_loop(false);
		animation_break.set_callback([&]() {
			can_remove = true;
			});

		if (velocity.x > 0)
		{
			animation_fly.set_atlas(&dianjian_right);
		}
		else
		{
			animation_fly.set_atlas(&dianjian_left);
		}
		animation_fly.set_interval(50);

	};
	~luna_bullet() = default;

	void on_update(int delta) override
	{
		position.x += velocity.x * delta;
		if (!valid)
		{
			animation_break.on_update(delta);
		}
		if (check_if_exit_screen())
		{
			can_remove = true;
		}
	}

	void on_draw(const Camera& camera) const
	{
		if (valid)
		{
			animation_fly.on_draw(camera, position.x, position.y);
		}
		else
		{
			animation_break.on_draw(camera, position.x, position.y);
		}
	}


private:
	Animation animation_fly;
	Animation animation_break;
}; 
