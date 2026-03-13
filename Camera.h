#pragma once
#include "Timer.h"
#include "Vector2.h"
class Camera
{
public:
	
	~Camera() = default;
	
	Camera()
	{
		timer_shake.set_one_shot(true);
		timer_shake.set_callback([&]() {
			is_shaking = false;
			reset();
			});
	}

	void shake(float strength, int duration)
	{
		is_shaking = true;
		shake_strength = strength;
		timer_shake.set_wait_time(duration);
		timer_shake.restart();
	}

	const Vector2& get_position() const
	{
		return position;
	}

	void reset()
	{
		position.x = 0;
		position.y = 0;
	}

	void on_update(int delta)
	{
		timer_shake.up_date(delta);
		if (is_shaking)
		{
			position.x = ( - 50 + rand() % 100) / 50.0f* shake_strength;
			position.y = ( - 50 + rand() % 100) / 50.0f* shake_strength;
		}
	}
private:
	Vector2 position;     //摄像机位置
	Timer timer_shake;    //震动计时器
	bool is_shaking = false; //是否正在震动
	float shake_strength = 0; //震动幅度
};