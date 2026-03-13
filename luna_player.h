#pragma once
#include "player.h"
#include "shouliudan.h"
#include "lunabullet.h"

#include <iostream>

extern Atlas atlas_luna_walk_right;
extern Atlas atlas_luna_walk_left;
extern Atlas atlas_luna_shejian_left;					//露娜射箭左 
extern Atlas atlas_luna_shejian_right;					//露娜射箭右
extern Atlas atlas_luna_shouliudan_left;				//露娜手榴弹左
extern Atlas atlas_luna_shouliudan_right;				//露娜手榴弹右

class LunaPlayer : public Player
{
public:
	LunaPlayer()
	{
		animation_run_right.set_atlas(&atlas_luna_walk_right);
		animation_run_left.set_atlas(&atlas_luna_walk_left);
		animation_run_right.set_interval(55);
		animation_run_left.set_interval(55);

		size.x = 64;
		size.y = 64;

		animation_attack_left.set_atlas(&atlas_luna_shejian_left);
		animation_attack_right.set_atlas(&atlas_luna_shejian_right);
		animation_attack_left.set_interval(100);
		animation_attack_right.set_interval(100);
		animation_skill_left.set_atlas(&atlas_luna_shouliudan_left);
		animation_skill_right.set_atlas(&atlas_luna_shouliudan_right);
		animation_skill_left.set_interval(100);
		animation_skill_right.set_interval(100);
		animation_skill_left.set_loop(false);
		animation_skill_right.set_loop(false);
		 
		animation_skill_left.set_callback([&]() {
			is_attacking_ex = false;
			});
		animation_skill_right.set_callback([&]() {
			is_attacking_ex = false;
			});
		attack_cd = 1;
	}

	~LunaPlayer() = default;


	void on_update(int delta) 
	{
		Player::on_update(delta);
		
	}
	
	void on_attack() 
	{
		
			Bullet* bullet = new luna_bullet();

			printf("子弹创建成功！子弹地址：%p\n", bullet); // 打印子弹对象地址
			printf("角色朝向：%s，子弹初始位置：x=%.2f, y=%.2f\n",
				facing_right ? "右" : "左", position.x, position.y);

			Vector2 bullet_position;
			const Vector2 bullet_size = bullet->get_size(); // 修正变量名拼写错误（原bullst_size）

			// 子弹生成位置：在角色左右侧（根据朝向）
			bullet_position.x = facing_right ? position.x + size.x - bullet_size.x / 2 : position.x - bullet_size.x / 2;
			bullet_position.y = position.y;

			// 核心修复：给子弹设置有效移动速度（用run_speed而非velocity）
			float bullet_horizontal_speed = facing_right ? run_speed : -run_speed;
			bullet->set_velocity(bullet_horizontal_speed, 0.05f); // y轴微小速度模拟重力

			// 设置子弹位置、碰撞目标、回调
			bullet->set_position(bullet_position.x, bullet_position.y);
			bullet->set_collide_target(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);
			bullet->set_callback([&]() { mp += 40; });

			// 将子弹加入全局列表（确保能被更新/绘制）
			bullet_list.push_back(bullet);

		
	}

	void on_skill()
	{
		is_attacking_ex = true;
		
		facing_right ? animation_skill_right.reset() : animation_skill_left.reset();

		Bullet* bullet = new Shouliudan();
		bullet->set_collide_target(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);

		Vector2 bullet_positiom, bullet_velocity;

		const Vector2& bullst_size = bullet->get_size();

		bullet_positiom.x = facing_right ? position.x + size.x - bullst_size.x / 2 : position.x - bullst_size.x / 2;
		bullet_positiom.y = position.y;

		bullet_velocity.x = facing_right ? run_speed : -run_speed;
		bullet_velocity.y = -0.1f;

		bullet->set_position(bullet_positiom.x, bullet_positiom.y);
		bullet->set_velocity(bullet_velocity.x, bullet_velocity.y);
		bullet->set_collide_target(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);
		bullet_list.push_back(bullet);

	}

private:
	const float speed_shouliudan = 0.4f;

};