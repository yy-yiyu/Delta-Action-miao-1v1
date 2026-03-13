#pragma once

#include <graphics.h>
#include <ddraw.h>
#include "Camera.h"
#pragma comment (lib,"ddraw.lib")

#pragma comment(lib,"MSIMG32.LIB")



inline void flip_image(IMAGE* src, IMAGE* dst)
{
	int w = src->getwidth();
	int h = src->getheight();
	Resize(dst, w, h);
	DWORD* src_buffer = GetImageBuffer(src);
	DWORD* dst_buffer = GetImageBuffer(dst);
	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			int idx_src = y * w + x;
			int idx_dst = y * w + (w - x - 1);
			dst_buffer[idx_dst] = src_buffer[idx_src];
		}
	}

}

inline void putimage_alpha(int dst_x, int dst_y, IMAGE* img)
{
	if (!img) {
		
		return;
	}
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(GetWorkingImage()), dst_x, dst_y,w,h,
		GetImageHDC(img),0,0,w,h,{AC_SRC_OVER,0,255,AC_SRC_ALPHA});

}

inline void putimage_alpha(const Camera& camera,int dst_x, int dst_y, IMAGE* img)
{
	int w = img->getwidth();
	int h = img->getheight();
	const Vector2& cam_pos = camera.get_position();
	AlphaBlend(GetImageHDC(GetWorkingImage()), (dst_x-cam_pos.x) ,(dst_y- cam_pos.y), w, h,
		GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });
}







inline bool ChangeDisSize(int cx, int cy)	// 分辨率设置为 cx × cy，退出程序时自动还原
{
	LPDIRECTDRAW DXW;
	HRESULT ddrval;
	ddrval = DirectDrawCreate(NULL, &DXW, NULL);
	if (DD_OK != DD_OK) return FALSE;	// 创建DirectDraw对象失败返回
	ddrval = DXW->SetCooperativeLevel(NULL, DDSCL_NORMAL);
	if (DD_OK != DD_OK) return FALSE;	// 取得窗口模式失败返回
	ddrval = DXW->SetDisplayMode(cx, cy, 16);
	if (DD_OK != DD_OK) return FALSE;	// 设置显示模式失败返回
}


inline void Full_screen()
{
	int rW, rH; // 定义屏幕宽度和高度变量
	rW = GetSystemMetrics(SM_CXSCREEN); // 屏幕宽度 像素
	rH = GetSystemMetrics(SM_CYSCREEN); // 屏幕高度 像素

	HWND hwnd = initgraph(rW, rH); // 初始化绘图窗口并获取窗口句柄（以 EasyX 为例）

	LONG l_WinStyle = GetWindowLong(hwnd, GWL_STYLE); // 获取窗口信息
	// 设置窗口信息 最大化 取消标题栏及边框
	SetWindowLong(hwnd, GWL_STYLE, (l_WinStyle | WS_POPUP | WS_MAXIMIZE) & ~WS_CAPTION & ~WS_THICKFRAME & ~WS_BORDER);// 直接修改窗口样式

	SetWindowPos(hwnd, HWND_TOP, 0, 0, rW, rH, 0);
}





inline void sketch_image(IMAGE* src, IMAGE* dst)
{
	int w = src->getwidth();
	int h = src->getheight();
	Resize(dst, w, h);
	DWORD* src_buffer = GetImageBuffer(src);
	DWORD* dst_buffer = GetImageBuffer(dst);
	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			int idx_src = y * w + x;
			dst_buffer[idx_src] = BGR(RGB(255, 255, 255)) | (src_buffer[idx_src] & 0xFF000000);
		}
	}
}