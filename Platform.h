#pragma once
#include "Camera.h"
#include "scene_manager.h"

class Platform
{
public:
	Platform() = default;
	~Platform() = default;

	void on_draw(const Camera& camera) const
	{
		putimage_alpha(camera, render_position.x, render_position.y, img);
	}

public:
	struct Collisionshape
	{
		float y;
		float left,right;
	};

public:
	Collisionshape shape;
	IMAGE* img = nullptr;
	POINT render_position = { 0 };
};