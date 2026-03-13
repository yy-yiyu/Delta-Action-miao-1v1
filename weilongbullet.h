#pragma once
#include "Bullet.h"
#include "Animation.h"

extern Atlas atlas_c4;									//c4
extern Atlas atlas_c4_boom;							//c4爆炸
extern Camera main_camera;



class weilong_bullet :public Bullet
{
public:
	weilong_bullet()
	{
		size.x = 32;
		size.y = 32;

		damage = 20;

		animation_fly.set_atlas(&atlas_c4);
		animation_fly.set_interval(50);


		animation_break.set_atlas(&atlas_c4_boom);
		animation_break.set_interval(50);
		animation_break.set_loop(false);
		animation_break.set_callback([&]() {
			can_remove = true;
			});

		IMAGE* fame_idle = animation_fly.get_frame();
		IMAGE* fame_break = animation_break.get_frame();
		explosion_render_offset.x = (fame_break->getwidth() - fame_idle->getwidth()) / 2;
		explosion_render_offset.y = (fame_break->getheight() - fame_idle->getheight()) / 2;



	};
	~weilong_bullet()=default;

	void on_update(int delta) override
	{
		if (valid)
		{
			velocity.y += gravity * delta;
			position += velocity * (float)delta;
			
		}
		
		if (!valid)
		{
			animation_break.on_update(delta);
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
			animation_break.on_draw(camera, position.x - explosion_render_offset.x, position.y - explosion_render_offset.y);
		}
	}

	void on_collide() override
	{
		Bullet::on_collide();

		main_camera.shake(5, 250);



	}

private:
	Animation animation_break; 
	Animation animation_fly;
	Vector2 explosion_render_offset; //爆炸位置

	const float gravity = 0.0005f; //重力加速度

};

