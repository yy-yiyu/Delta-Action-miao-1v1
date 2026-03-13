#pragma once
#include "Scene.h"
#include "Platform.h"
#include "player.h"
#include "Bullet.h"
#include "status.bar.h"

#include <iostream>

using namespace std;

extern SceneManager scenen_manager;
extern IMAGE img_fight_background;						//战斗背景图
extern vector<Platform> platform_list;
extern std::vector<Platform> platform_list;
extern Player* player_1;
extern Player* player_2;
extern Camera main_camera;
extern std::vector <Bullet*> bullet_list;
extern std::vector <Bullet*> c4_bullet_list;

class GameScene :public Scene
{
public:
	GameScene()=default;
	~GameScene()=default;
	void on_enter()                                          //场景进入时的初始化逻辑
	{
		player_1->set_position( 50, 50);
		player_2->set_position(300, 50);





		platform_list.resize(4);

		Platform& large_platform = platform_list[0];
		large_platform.shape.y = 213;
		large_platform.shape.left = 0;
		large_platform.shape.right = 420;

		Platform& small_platform_1 = platform_list[1];
		small_platform_1.shape.y = 151;
		small_platform_1.shape.left = 29;
		small_platform_1.shape.right = 176;

		Platform& small_platform_2 = platform_list[2];
		small_platform_2.shape.y = 151;
		small_platform_2.shape.left = 253;
		small_platform_2.shape.right = 402;

		Platform& small_platform_3 = platform_list[3];
		small_platform_3.shape.y = 82;
		small_platform_3.shape.left = 132;
		small_platform_3.shape.right = 284;
		

		status_bar_1P.set_position(10, 0);
		status_bar_2P.set_position(230, 0);


	}
	void on_update(int delta)                                         //处理数据
	{
		player_1->on_update(delta);
		player_2->on_update(delta);

		main_camera.on_update(delta);
		for (auto it = bullet_list.begin(); it != bullet_list.end(); ) {
			Bullet* bullet = *it;
			bullet->on_update(delta);

			// 检查子弹是否可删除（出屏/碰撞）
			if (bullet->check_can_remove()) {
				delete bullet; // 释放内存，避免泄漏
				it = bullet_list.erase(it); // erase返回下一个迭代器，避免崩溃
			}
			else {
				++it;
			}



		}

		const Vector2& position_player_1 = player_1->get_position();
		const Vector2& position_player_2 = player_2->get_position();
		if (position_player_1.y >= getheight())
			player_1->set_hp(0);
		if (position_player_2.y >= getheight())
			player_2->set_hp(0);
		if (player_1->get_hp() <= 0 || player_2->get_hp() <= 0)
		{
			MessageBox(GetHWnd(), _T("游戏结束！"), _T("提示"), MB_OK);
			exit(0); 
		}

		status_bar_1P.set_hp(player_1->get_hp());
		status_bar_1P.set_mp(player_1->get_mp());
		status_bar_2P.set_hp(player_2->get_hp());
		status_bar_2P.set_mp(player_2->get_mp());

	}
	void on_draw(const Camera& camera)   //渲染绘图
	{
		putimage(0, 0, &img_fight_background);
		//for (const Platform& platf : platform_list)
			//platf.on_draw(camera);
	

		player_1->on_draw(camera);
		player_2->on_draw(camera);
		 
		bullet_list.erase(std::remove_if(bullet_list.begin(),bullet_list.end(),
			[](const Bullet* bullet)
			{
				bool deletable = bullet->check_can_remove();
				if (deletable)
				{
					delete bullet; // 释放内存，避免泄漏
				}
				return deletable;
			}), bullet_list.end());

		
		for (Bullet* bullet : bullet_list)
		{
			bullet->on_draw(camera);
		}

		status_bar_1P.on_draw();
		status_bar_2P.on_draw();


	}

	

	void on_input(const ExMessage& msg)  //场景处理玩家输入
	{
		player_1->on_input(msg);
		player_2->on_input(msg);
	
	
	}                  
	void on_exit() //场景退出时的卸载逻辑
	{
		
	}


private:
	StatusBar status_bar_1P;
	StatusBar status_bar_2P;
};
