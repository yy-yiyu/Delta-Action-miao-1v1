#pragma once
#include "player.h"
#include "weilongbullet.h"
#include <iostream>

extern Atlas atlas_weilong_walk_right;
extern Atlas atlas_weilong_walk_left;
extern Atlas atlas_weilong_c4_left;					//威龙扔c4左
extern Atlas atlas_weilong_c4_right;					//威龙扔c4右
extern Atlas altas_weilong_penqi_left;					//威龙喷气左
extern Atlas altas_weilong_penqi_right;				//威龙喷气右

class WeilongPlayer : public Player
{
public:
	WeilongPlayer()
	{
		animation_run_right.set_atlas(&atlas_weilong_walk_right);
		animation_run_left.set_atlas(&atlas_weilong_walk_left);
		animation_run_right.set_interval(55);
		animation_run_left.set_interval(55);

		animation_attack_left.set_atlas(&atlas_weilong_c4_left);
		animation_attack_right.set_atlas(&atlas_weilong_c4_right);
		animation_attack_left.set_interval(100);
		animation_attack_right.set_interval(100);

		animation_skill_left.set_atlas(&altas_weilong_penqi_left);
		animation_skill_right.set_atlas(&altas_weilong_penqi_right);
		animation_skill_left.set_interval(15);
		animation_skill_right.set_interval(15);







		size.x = 64;
		size.y = 64;

		timer_attack_ex.set_wait_time(attack_ex_duration);
		timer_attack_ex.set_one_shot(true);
		timer_attack_ex.set_callback([&]() {
			is_attacking_ex = false;
			
			});


		attack_cd = 200;
	}
	~WeilongPlayer() = default;



	void on_update(int delta) override
	{
		Player::on_update(delta);
		
		if (is_attacking_ex)
		{
			skill_move_current_time += delta;
			if (skill_move_current_time <= skill_move_time )
			{
				float move_distance = (skill_move_direction / skill_move_time)* delta;
				position.x += facing_right ? move_distance : -move_distance;
			}
			else
			{
				is_attacking_ex = false;
				is_attacking_ex = false;
			}
		}


		if (is_dashing && dash_remaining > 0) {
			const float DASH_SPEED = 1.0f;
			// 单帧位移量（适配帧率，避免速度忽快忽慢）
			float dash_step = DASH_SPEED * delta;
			if (dash_step > dash_remaining) {
				dash_step = dash_remaining; // 最后一帧不超距离
			}

			// 计算新位置（按朝向移动）
			float move_x = facing_right ? dash_step : -dash_step;
			float new_x = position.x + move_x;

			// 边界检测（防止角色出屏）
			float screen_width = getwidth(); // 替换为你的屏幕宽度函数
			bool hit_wall = false;
			if (new_x < 0) {
				new_x = 0;
				hit_wall = true;
			}
			if (new_x + size.x > screen_width) {
				new_x = screen_width - size.x;
				hit_wall = true;
			}

			// 逐帧更新位置（平滑移动核心）
			position.x = new_x;
			dash_remaining -= dash_step;



			// 冲刺结束：距离耗尽 或 撞墙
			if (dash_remaining <= 0 || hit_wall) {
				is_dashing = false;
				is_attacking_ex = false;
				printf("冲刺结束！最终位置：x=%.2f，撞墙：%s\n", position.x, hit_wall ? "是" : "否");
			}
		}

		
	}
	
	void on_attack() 
	{
		c4_bullet(speed_c4);

	}

	void on_skill()
	{
		const float DASH_SPEED = 0.1f;       // 冲刺速度（普通移动6倍左右）
		const float DASH_TOTAL_DIST = 120.0f;// 总冲刺距离
		const int MP_COST = 20;              // 冲刺消耗MP


		if (is_dashing) {
			printf("冲刺中，无法再次使用技能！\n");
			return;
		}

		// 1. 仅校验MP（无CD，只要MP≥20就能触发）
		if (mp < MP_COST) {
			printf("冲刺失败！当前MP：%d，需要：%d\n", mp, MP_COST);
			return;
		}

		// 2. 消耗MP并启动冲刺（仅初始化状态，无瞬移）
		mp -= MP_COST;
		mp = max(0, mp);
		is_dashing = true;
		dash_remaining = DASH_TOTAL_DIST;

		is_attacking_ex = true;

		if (facing_right) {
			current_animation = &animation_skill_right; // 右冲刺动画
		}
		else {
			current_animation = &animation_skill_left;  // 左冲刺动画
		}

		current_animation->reset(); // 重置动画帧到第一帧

		printf("启动冲刺！消耗MP：%d，剩余MP：%d，朝向：%s\n", MP_COST, mp, facing_right ? "右" : "左");
	

	
	

	}
private:
	void c4_bullet(float speed)
	{
		Bullet* bullet = new weilong_bullet();

		Vector2 bullet_positiom, bullet_velocity;

		const Vector2& bullst_size = bullet->get_size();

		bullet_positiom.x = facing_right ? position.x + size.x - bullst_size.x / 2 : position.x - bullst_size.x / 2;
		bullet_positiom.y = position.y;

		bullet_velocity .x = facing_right ? run_speed : -run_speed;
		bullet_velocity.y = -0.1f;

		bullet->set_position(bullet_positiom.x, bullet_positiom.y);
		bullet->set_velocity(bullet_velocity.x, bullet_velocity.y);

		bullet->set_collide_target(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);

		bullet->set_callback([&]() {mp += 40; });

		bullet_list.push_back(bullet);
	}

	const float speed_c4 = 2.0f;
	const float skill_speed_penqi = 0.3f;
	const int attack_ex_duration = 2000;

	bool is_skill_active = false;
	float skill_move_direction = 80.0f;
	float skill_move_speed = 0.3f;
	float skill_move_time = 0.25f;
	float skill_move_current_time = 0;

	Timer timer_attack_ex;
	Timer timer_skill_cd;


	bool is_dashing = false;       // 是否正在冲刺
	float dash_remaining = 0.0f;   // 剩余冲刺距离
};