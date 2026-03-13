#pragma once
#include"Camera.h"
#include "Platform.h"
#include "Vector2.h"
#include "Animation.h"
#include "player_id.h"
#include "Bullet.h"

#include <graphics.h>
extern std::vector<Platform> platform_list;
extern std::vector <Bullet*> bullet_list;
extern std::vector <Bullet*> c4_bullet_list;


class Player
{ 
public:
	Player()
	{
		current_animation = &animation_run_right;

		timer_attack_cd.set_wait_time(attack_cd);
		timer_attack_cd.set_one_shot(true);
		timer_attack_cd.set_callback([&]() {
			can_attack = true;
			});


		timer_invulnerable.set_wait_time(750);
		timer_invulnerable.set_one_shot(true);
		timer_invulnerable.set_callback([&]() {
			is_invulnerable = false;
			});
		timer_invulnerable_blink.set_wait_time(75);
		timer_invulnerable_blink.set_callback([&]() {
			is_show_sketch_frame = !is_show_sketch_frame;
			});

	}
	~Player() = default;
	virtual void on_update(int delta)                                         //处理数据
	{


		int direction = is_right_key_down - is_left_key_down;
		if (direction != 0)
		{
			facing_right = direction > 0;
			
			current_animation = facing_right ? &animation_run_right : &animation_run_left;
			float distance = direction * run_speed * delta;
			on_run(distance);
		}
		else
		{
			current_animation = facing_right ? &animation_run_right : &animation_run_left;
		}


		if(is_attacking_ex)
		current_animation= facing_right ? &animation_skill_right : &animation_skill_left;

		current_animation->on_update(delta);

		timer_attack_cd.up_date(delta);
		timer_invulnerable.up_date(delta);
		timer_invulnerable_blink.up_date(delta);


		if (is_show_sketch_frame)
		{
			sketch_image(current_animation->get_frame(), &img_sketch);
		}



		move_and_collide(delta);




	}
	virtual void on_draw(const Camera& camera)   //渲染绘图
	{
		if (is_show_sketch_frame&& hp>0&& is_invulnerable)
		{
			putimage_alpha(camera, position.x, position.y, &img_sketch);
		}
		else
		current_animation->on_draw(camera, position.x, position.y);

	}

	int get_hp() const
	{
		return hp;
	}

	int get_mp() const
	{
		return mp;
	}

	virtual void on_input(const ExMessage& msg)  //场景处理玩家输入
	{
		switch(msg.message)
		{
		case WM_KEYDOWN:
			switch (id)
			{
			case Player_id::P1:

				switch (msg.vkcode)
				{
				case 'A':
					is_left_key_down = true;
					break;
				case 'D':
					is_right_key_down = true;
					break;
				case'W':
					
					on_jump();
					break;
				case 'F':
					if (can_attack)
					{
						
						on_attack();
						can_attack = false;
						timer_attack_cd.restart();
					}
					break;
				case 'G':
					if (mp >= 20)
					{
						
						on_skill();
						mp -= 20;
					}
					break; 
				default:
					break;
				}

				break;
			case Player_id::P2:
				switch (msg.vkcode)
				{
				case VK_LEFT:
					is_left_key_down = true;
					break;
				case VK_RIGHT:
					is_right_key_down = true;
					break;
				case VK_UP:
					on_jump();
					break;
				case VK_OEM_PERIOD:
					if (can_attack)
					{
						printf("检测到F键按下！触发on_attack\n");
						on_attack();
						can_attack = false;
						timer_attack_cd.restart();
					}
					break;
				case VK_OEM_2:
					if (mp >= 30)
					{
						on_skill();
						mp -= 30;
					}
					break;
				default:
					break;
				}
				break;
			}

			break;


		case WM_KEYUP:
			switch (id)
			{
			case Player_id::P1:

				switch(msg.vkcode)
				{
				case 'A':
					is_left_key_down = false;
					break;
				case 'D':
					is_right_key_down = false;
					break;
				default:
					break;
				}

				break;
			case Player_id::P2:
				switch (msg.vkcode)
				{
				case VK_LEFT:
					is_left_key_down = false;
					break;
				case VK_RIGHT:
					is_right_key_down = false;
					break;
				
				default:
					break;
				}
				break;
			}

			break;

		default:
			break;
		}
	}

	void set_id(Player_id id)
	{
		this->id = id;
	}

	void set_position(float x, float y)
	{
		position.x = x;
		position.y = y;
	}

	virtual void on_run(float distance)
	{
		if (is_attacking_ex)
		{
			return;
		}
		position.x += distance;
	}

	virtual void on_jump()
	{

		if (velocity.y != 0||is_attacking_ex)
		{
			return;
		}
		velocity.y += jump_velocity;
	}

	virtual void on_attack() {}
	virtual void on_skill() {}

	void set_hp(int hp)
	{
		this->hp = hp;
		
	}

	const Vector2& get_position() const
	{
		return position;
	}


protected:

	void make_invulnerable()
	{
		is_invulnerable = true;
		timer_invulnerable.restart();

	}

	void move_and_collide(float delta)
	{
		velocity.y += gravity * delta;
		position += velocity * (float)delta;
		if (velocity.y > 0)
		{
			for (const Platform& platform : platform_list)
			{
				const Platform::Collisionshape& shape = platform.shape;
				bool is_collide_x = (max(position.x + size.x, shape.right) - min(position.x, shape.left)
					<=size.x+(shape.right-shape.left));
				bool is_collide_y = (shape.y >= position.y && shape.y <= position.y + size.y);
				if (is_collide_x && is_collide_y)
				{
					float delta_pos_y = velocity.y * (float)delta; 
					float last_tick_foot_y = position.y + size.y - delta_pos_y;
					if (last_tick_foot_y <= shape.y)
					{
						position.y = shape.y - size.y;
						velocity.y = 0;
						break;
					}
				}

			}
			
		}


		
		if (!is_invulnerable)
		{
			for (Bullet* bullet : bullet_list)
			{
				if (!bullet->get_valid() || bullet->get_collide_target() != id)
					continue;
				if (bullet->check_collide(position, size))
				{
					make_invulnerable();
					bullet->on_collide();
					bullet->set_valid(false);
					hp -= bullet->get_damage();
					cout << "玩家" << (id == Player_id::P1 ? "1P" : "2P") << "受到攻击！HP剩余：" << hp << endl;
				}
			}

		}
	

	}



protected:

	int hp = 100;
	int mp = 100;

	Vector2 position;
	Animation animation_run_left;
	Animation animation_run_right;
	Animation animation_attack_left;
	Animation animation_attack_right;
	Animation animation_skill_left;
	Animation animation_skill_right;

	Animation* current_animation = nullptr;

	Player_id id = Player_id::P1;

	bool is_left_key_down = false;
	bool is_right_key_down = false;

	bool facing_right = true;


	const float run_speed = 0.3f;
	const float gravity = 1.6e-3f;
	const float jump_velocity = -0.5f;
	Vector2 velocity;
	Vector2 size;

	bool can_attack = true;
	int attack_cd = 200;
	Timer timer_attack_cd;

	bool is_attacking_ex = false; 


	bool is_invulnerable = false; //无敌状态，受到攻击时不会扣血
	bool is_show_sketch_frame = false;
	Timer timer_invulnerable;
	Timer timer_invulnerable_blink;

	IMAGE img_sketch; 
};