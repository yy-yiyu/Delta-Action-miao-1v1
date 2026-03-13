#pragma once
#include <functional>

class Timer
{
public:
	Timer() = default;
	~Timer() = default;


	void restart()
	{
		pass_time = 0;
		shotted = false;
	}

	void set_wait_time(int ms)
	{
		wait_time = ms;
	}

	void set_one_shot(bool flag)
	{
		one_shot = flag;
	}

	void set_callback(std::function<void()> func)
	{
		this->callback = func;
	}

	void pause()
	{
		paused = true;
	}

	void resume()
	{
		paused = false;
	}

	void up_date(int delta)
	{
		if (paused ) return;
		pass_time += delta;
		if (pass_time >= wait_time)
		{
			if ((!one_shot||(one_shot&&shotted))&&callback) callback();
			shotted = true;
			pass_time = 0;
				
		}
	}
	
private:
	int pass_time = 0;		//已经过去的时间
	int wait_time = 0;		//需要等待的时间
	bool paused = false;	//是否暂停
	bool shotted = false;	//是否触发
	bool one_shot = false;	//单次触发
	std::function<void()> callback;	//回调函数
};