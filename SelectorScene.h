#pragma once
#include "Scene.h"
#include "Animation.h"
#include "scene_manager.h"
#include "weilong_player.h"
#include "luna_player.h"
#include "player_id.h"

extern SceneManager scenen_manager;
extern IMAGE img_selector_background;					//选择背景图
extern Atlas atlas_weilong_walk_right;					//威龙走路右
extern Atlas atlas_luna_walk_right;					//露娜走路右
extern Player* player_1;
extern Player* player_2;

class SelectorScene : public Scene
{
public:
	SelectorScene()=default;
	~SelectorScene()=default;

	void on_enter()                                          //场景进入时的初始化逻辑
	{
		Animation_weilong.set_atlas(&atlas_weilong_walk_right);
		Animation_luna.set_atlas(&atlas_luna_walk_right);
		Animation_weilong.set_interval(100);
		Animation_luna.set_interval(100);


	}
	void on_update(int delta)                                         //处理数据
	{
		Animation_weilong.on_update(delta);
		Animation_luna.on_update(delta);


	}

	void on_draw(const Camera& camera)		//渲染绘图
	{
		putimage(0, 0, &img_selector_background);

		switch (player_type_1)
		{
		case PlayerType::weilong:
			Animation_weilong.on_draw(camera,80,80);
			break;	
		case PlayerType::luna:
			Animation_luna.on_draw(camera, 80, 80);
			break;
		}

		switch (player_type_2)
		{
		case PlayerType::weilong:
			Animation_weilong.on_draw(camera, 275, 80);
			break;
		case PlayerType::luna:
			Animation_luna.on_draw(camera, 275, 80);
			break;
		}

	}
	void on_input(const ExMessage& msg) {

		switch (msg.message)
		{
		case WM_KEYUP:
			switch (msg.vkcode)
			{
			case 'A':
				player_type_1 = (PlayerType)(((int)PlayerType::Invalid + (int)player_type_1 - 1) % (int)PlayerType::Invalid);
				break;
			case 'D':
				player_type_1 = (PlayerType)(((int)player_type_1 + 1) % (int)PlayerType::Invalid);
				break;
			case VK_LEFT:
				player_type_2 = (PlayerType)(((int)PlayerType::Invalid + (int)player_type_2 - 1) % (int)PlayerType::Invalid);;
				break;
			case VK_RIGHT:
				player_type_2 = (PlayerType)(((int)player_type_2 + 1) % (int)PlayerType::Invalid);
				break;
			case VK_RETURN:
				scenen_manager.swich_to(SceneManager::SceneType::Game);
				break;
		default:
			break;
			}
		}
	}                   //场景处理玩家输入
	void on_exit() //场景退出时的卸载逻辑
	{
		switch (player_type_1)
		{
		case PlayerType::weilong:
			player_1 = new WeilongPlayer();
			
			break;
		case PlayerType::luna:
			player_1 = new LunaPlayer();
			break;
		}
		player_1->set_id(Player_id::P1);

		switch (player_type_2)
		{
		case PlayerType::weilong:
			player_2 = new WeilongPlayer();
			break;
		case PlayerType::luna:
			player_2 = new LunaPlayer();
			break;
		}
		player_2->set_id(Player_id::P2);
	}
private:
	enum class PlayerType
	{
		weilong = 0,
		luna,
		Invalid
	};

private:

	Animation Animation_weilong;
	Animation Animation_luna;

	PlayerType player_type_1 = PlayerType::weilong;
	PlayerType player_type_2 = PlayerType::luna;

	
};

