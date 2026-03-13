#pragma once
#include "Scene.h"
#include "scene_manager.h"
#include "Atlas.h"
#include "Animation.h"
#include "Camera.h"
#include <iostream>
using namespace std;


extern IMAGE img_menu_buckground;						//主菜单背景图
extern SceneManager scenen_manager;

class MenuScene : public Scene
{
public:
MenuScene(){}
~MenuScene(){}

void on_enter()                                          //场景进入时的初始化逻辑
{
	
		
	
}
 void on_update(int delta)                                         //处理数据
 {
	 


 }                      

void on_draw(const Camera& camera)		//渲染绘图
{
	putimage(0, 0, &img_menu_buckground);
}                       
 void on_input(const ExMessage& msg) {
	
	 if (msg.message == WM_KEYUP) //如果按下任意键
	 {
		 scenen_manager.swich_to(SceneManager::SceneType::Selector); //切换到选择场景
	 }
 }                   //场景处理玩家输入
 void on_exit() //场景退出时的卸载逻辑
 {
	 
 }                          
private:

	
};