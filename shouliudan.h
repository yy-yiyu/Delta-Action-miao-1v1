#pragma once
#include "Bullet.h"
#include "Animation.h"


extern Atlas shouliudan;								//手榴弹
extern Atlas shouliudan_boom;							//手榴弹爆炸

extern Camera main_camera;




class Shouliudan :public Bullet
{
public:
	Shouliudan()
	{
		size.x = 32;
		size.y = 32;

		damage = 30;

		animation_fly.set_atlas(&shouliudan);
		animation_fly.set_interval(50);
		animation_boom.set_atlas(&shouliudan_boom);
		animation_boom.set_interval(50);
		animation_boom.set_loop(false);
		animation_boom.set_callback([&]() {
			can_remove = true;
			});

		IMAGE* fame_idle = animation_fly.get_frame();
		IMAGE* fame_break = animation_boom.get_frame();
		explosion_render_offset.x = (fame_break->getwidth() - fame_idle->getwidth()) / 2.0f;
		explosion_render_offset.y = (fame_break->getheight() - fame_idle->getheight()) / 2.0f;

	}
	~Shouliudan() = default;

	void on_collide() override
	{
		Bullet::on_collide();

		main_camera.shake(5, 250);



	}

	void on_update(int delta) override
	{
		if (valid)
		{
			velocity.y += gravity * delta;
			position += velocity * (float)delta;

		}

		if (!valid)
		{
			animation_boom.on_update(delta);
		}
		else
		{
			animation_fly.on_update(delta);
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
			animation_boom.on_draw(camera, position.x - explosion_render_offset.x, position.y - explosion_render_offset.y);
		}
	}


private:
	Animation animation_fly;
	Animation animation_boom;
	Vector2 explosion_render_offset;

	const float gravity = 0.0005f; //重力加速度
};
