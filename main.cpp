#include "Scene.h"
#include "MenuScene.h"
#include "GameScene.h"
#include "scene_manager.h"
#include "SelectorScene.h"
#include "Atlas.h"
#include "util.h"
#include "Camera.h"
#include "Platform.h"
#include "player.h"
#include "Bullet.h"

#include <unordered_map>
#include <graphics.h>



IMAGE img_menu_buckground;						//主菜单背景图
IMAGE enter_btn;								//按任意键开始游戏按钮

IMAGE img_1P;									//1P指示
IMAGE img_2P;									//2P指示


IMAGE img_selector_background;					//选择背景图
IMAGE img_1P_selecter_btn_idle_left;            //1P选择默认左按钮
IMAGE img_1P_selecter_btn_idle_right;			//1P选择默认右按钮
IMAGE img_1P_selecter_btn_down_left;			//1P选择按下左按钮
IMAGE img_1P_selecter_btn_down_right;			//1P选择按下右按钮
IMAGE img_2P_selecter_btn_idle_left;			//2P选择默认左按钮
IMAGE img_2P_selecter_btn_idle_right;			//2P选择默认右按钮		
IMAGE img_2P_selecter_btn_down_left;			//2P选择按下左按钮
IMAGE img_2P_selecter_btn_down_right;			//2P选择按下右按钮

IMAGE img_fight_background;						//战斗背景图


Atlas atlas_weilong_walk_left;					//威龙走路左
Atlas atlas_weilong_walk_right;					//威龙走路右
Atlas atlas_weilong_c4_left;					//威龙扔c4左
Atlas atlas_weilong_c4_right;					//威龙扔c4右
Atlas altas_weilong_penqi_left;					//威龙喷气左
Atlas altas_weilong_penqi_right;				//威龙喷气右
Atlas atlas_c4;									//c4
Atlas atlas_c4_boom;							//c4爆炸

Atlas atlas_luna_walk_left;						//露娜走路左
Atlas atlas_luna_walk_right;					//露娜走路右
Atlas atlas_luna_shejian_left;					//露娜射箭左 
Atlas atlas_luna_shejian_right;					//露娜射箭右
Atlas atlas_luna_shouliudan_left;				//露娜手榴弹左
Atlas atlas_luna_shouliudan_right;				//露娜手榴弹右
Atlas dianjian_left;							//电箭左
Atlas dianjian_right;							//电箭右
Atlas light;									//电击
Atlas shouliudan;								//手榴弹
Atlas shouliudan_boom;							//手榴弹爆炸




Scene* menu_scene = nullptr;
Scene* game_scene = nullptr;
Scene* selector_scene = nullptr;

SceneManager scenen_manager;
Camera main_camera;

std::vector<Platform> platform_list;

Player* player_1 = nullptr;
Player* player_2 = nullptr;

std::vector <Bullet*> bullet_list;
std::vector <Bullet*> c4_bullet_list;

void flip_atlas(Atlas& src, Atlas& dst)
{
	dst.clear();

	for (int i = 0; i < src.get_size(); i++)
	{
		IMAGE img_flippde;
		flip_image( src.get_image(i), &img_flippde);
		dst.add_image(img_flippde);
	}
}

void load_game_resources()
{
	loadimage(&img_menu_buckground, _T("resources/main.png"));
	loadimage(&enter_btn, _T("resources/enter.png"));
	
	loadimage(&img_1P, _T("resources/1P.png"));
	loadimage(&img_2P,_T("resources/2P.png"));

	loadimage(&img_selector_background, _T("resources/chose.png"));
	loadimage(&img_1P_selecter_btn_idle_right, _T("1P_selector_btn_idle.png"));
	loadimage(&img_1P_selecter_btn_down_right, _T("1P_selector_btn_down.png"));
	flip_image(&img_1P_selecter_btn_idle_right, &img_1P_selecter_btn_idle_left);
	flip_image(&img_1P_selecter_btn_down_right, &img_1P_selecter_btn_down_left);
	loadimage(&img_2P_selecter_btn_idle_right, _T("resources/2P_selector_btn_idle.png"));
	loadimage(&img_2P_selecter_btn_down_right, _T("resources/2P_selector_btn_down.png"));
	flip_image(&img_2P_selecter_btn_idle_right, &img_2P_selecter_btn_idle_left);
	flip_image(&img_2P_selecter_btn_down_right, &img_2P_selecter_btn_down_left);

	atlas_weilong_walk_right.load_from_file(_T("resources/weilong/weilong_walk/weilong_walk_%d.png"), 5);
	flip_atlas(atlas_weilong_walk_right, atlas_weilong_walk_left);
	atlas_weilong_c4_right.load_from_file(_T("resources/weilong/weilong_c4/weilong_c4_%d.png"), 2);
	flip_atlas(atlas_weilong_c4_right, atlas_weilong_c4_left);
	altas_weilong_penqi_right.load_from_file(_T("resources/weilong/weilong_penqi/weilong_penqi_%d.png"), 6);
	flip_atlas(altas_weilong_penqi_right, altas_weilong_penqi_left);
	atlas_c4.load_from_file(_T("resources/weilong/c4/c4/c4_%d.png"), 2);
	atlas_c4_boom.load_from_file(_T("resources/weilong/c4/boom_%d.png"),7);

	atlas_luna_walk_right.load_from_file(_T("resources/luna/luna_walk/luna_walk_%d.png"), 5);
	flip_atlas(atlas_luna_walk_right, atlas_luna_walk_left);
	atlas_luna_shejian_right.load_from_file(_T("resources/luna/luna_shejian/luna_shejian_%d.png"), 3);
	flip_atlas(atlas_luna_shejian_right, atlas_luna_shejian_left);
	atlas_luna_shouliudan_right.load_from_file(_T("resources/luna/luna_shouliudan/luna_shouliudan_%d.png"), 2);
	flip_atlas(atlas_luna_shouliudan_right, atlas_luna_shouliudan_left);
	dianjian_right.load_from_file(_T("resources/luna/dianjian_%d.png"),1);
	flip_atlas(dianjian_right, dianjian_left);
	light.load_from_file(_T("resources/luna/light/light_%d.png"), 7);
	shouliudan.load_from_file(_T("resources/luna/shouliudan/shouliudan_%d.png"), 1);
	shouliudan_boom.load_from_file(_T("resources/luna/shouliudan/boomshouliudan_boom_%d.png"), 7);

	loadimage(&img_fight_background, _T("resources/fight.png"));
}


int main()
{
	

	ExMessage msg;
	const int FPS = 60;

	load_game_resources();

	initgraph(420, 250,EW_SHOWCONSOLE);
	
	BeginBatchDraw();


	menu_scene = new MenuScene();
	game_scene = new GameScene();
	selector_scene = new SelectorScene();


	scenen_manager.set_current_scene(menu_scene);

	while (true)
	{

		DWORD frame_start_time = GetTickCount();  //GetTickCount();从程序运行到现在的时间

		while (peekmessage(&msg))/*peekmessage() 是 EasyX 函数，用于检查是否有窗口消息（比如用户点击关闭、移动鼠标），如果有就把消息存到msg里。*/
		{
			
			scenen_manager.on_input(msg);

		}

		static DWORD last_tick_time= GetTickCount();
		DWORD current_tick_time= GetTickCount();
		DWORD delta_tick = current_tick_time - last_tick_time;
		scenen_manager.on_update(delta_tick);
		last_tick_time = current_tick_time;

	

		cleardevice(); //清空当前图形窗口的内容
		scenen_manager.on_draw(main_camera); //调用当前场景的绘图函数，传入摄像机对象，场景根据摄像机位置调整绘图坐标，实现视角移动效果
		FlushBatchDraw(); //将 “批量绘图模式” 下内存里的内容，**一次性输出到屏幕上**


		DWORD frame_end_time = GetTickCount();
		DWORD frame_delta_time = frame_end_time - frame_start_time;
		if (frame_delta_time < 1000 / FPS)
			Sleep(1000 / FPS - frame_delta_time); //这几行是计算每帧需要的时间，如果快了，等待到需要的时间点

		
	}

	EndBatchDraw(); //关闭 EasyX 的批量绘图模式

	return 0;
}