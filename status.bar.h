#pragma once
#include "util.h"

class  StatusBar 
{
public:
	StatusBar()=default;
	~StatusBar()=default;
		

	void set_avatar(IMAGE* img)
	{
		img_avatar = img;
	}

	void set_position(int x, int y)
	{
		position.x = x;
		position.y = y;
	}

	void set_hp(int hp)
	{
		this->hp = hp;
	}

	void set_mp(int mp)
	{
		this->mp = mp;
	}

	void on_draw()
	{
		

		setfillcolor(RGB(5, 5, 5));
		solidroundrect(position.x + 10, position.y + 200, position.x + 10 + width + 3 * 2, position.y + 226,8,8);
		solidroundrect(position.x + 10, position.y + 235, position.x + 10 + width + 3 * 2, position.y + 261, 8, 8);
		setfillcolor(RGB(67,47 ,47 ));
		solidroundrect(position.x + 10, position.y + 200, position.x + 10 + width + 3 *2, position.y + 223, 8, 8);
		solidroundrect(position.x + 10, position.y + 235, position.x + 10 + width +  3* 2, position.y + 258, 8, 8);

		float hp_bar_width = width * max(0, hp) / 100.0f;
		float mp_bar_width = width * min(100, mp) / 100.0f;
		setfillcolor(RGB(197, 61, 67));
		solidroundrect(position.x + 10, position.y + 200, position.x + 10 + (int)hp_bar_width, position.y + 223, 8, 8);
		
		setfillcolor(RGB(83, 131, 195));
		
		solidroundrect(position.x + 10, position.y + 235, position.x + 10 + (int)mp_bar_width, position.y + 258, 8, 8);



	}

private:
	int hp = 0;
	int mp = 0;
	POINT position = {0};
	IMAGE* img_avatar = nullptr; 
	const int width = 100;

};

	