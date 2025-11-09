#pragma once

/*文字的长度*/
#define BUF_LEN 256
/*画的最大个数*/
#define MAX_DRAW 4096
//分配最大内存
#define MAX_DRAW_MEN  MAX_DRAW * sizeof(DrawInfo) + 4096




struct DrawTextStr
{
	float	m_X;
	float	m_Y;
	int m_StrokeColor;
	int m_Color;
	char	m_Str[BUF_LEN];
};


struct DrawCircleFillStr
{
	float		m_X;
	float		m_Y;
	float		m_Radius;
	int		m_Color;
	int		m_Segments;
};


struct DrawCircleStr
{
	float		m_X;
	float		m_Y;
	float		m_Radius;
	int		m_Color;
	int		m_Segments;
	float m_thickness;
};

struct DrawRectStr
{
	float m_X;
	float m_Y;
	float m_W;
	float m_H;
	int m_Color;
	float m_thickness;
};

struct DrawRectExStr
{
	float m_X;
	float m_Y;
	float m_W;
	float m_H;
	int	m_Color;
	float	m_thickness;
};

struct DrawFilledRectStr
{
	float m_X;
	float m_Y;
	float m_W;
	float m_H;
	int	m_Color;
};

struct DrawLineStr
{
	float m_X1;
	float m_Y1;
	float m_X2;
	float m_Y2;
	int	m_Color;
	float thickness;
};

struct FPS {
	float Fps;
};

/*图形种类枚举*/
enum DRAWTYPE { Text_M, Text2_M, CircleFill_M, Circle_M, Rect_M, RectEx_M, FilledRect_M, Line_M, FPS_M };

//图形的信息
struct DrawInfo
{
	DRAWTYPE m_DrawType;
	union
	{
		DrawTextStr			Text;
		DrawCircleFillStr	CircleFill;
		DrawCircleStr		Circle;
		DrawRectStr			Rect;
		DrawRectExStr		RectEx;
		DrawFilledRectStr	FilledRect;
		DrawLineStr			Line;
		FPS					Fps;
	}From;
};


//对画图状态 以及画的东西描述
typedef struct DRAWARR
{
	/*
	* 两个标志
	*/
	bool		m_DrawExe;//true exe可以画 false停止画
	bool		m_DrawDll;//true exe可以画 false停止画
	/*
	* 这边可以自己扩展相应的结构体描述图像
	*/
	int			 m_DrawCount;
	unsigned long long  Tick;
	unsigned long long  hook_fun_address;
	unsigned long long  hook_fun_address1;
	unsigned long long  hook_fun_address2;
	unsigned long long c;
	unsigned long long tick2;
	DrawInfo	m_DrawInfoArr[MAX_DRAW];
}DRAWARR, * PDRWARR;

namespace draw {
    /// <summary>
    /// 初始化IMGUI字体共享内存
    /// </summary>
    /// <returns></returns>
	bool init(int win7);
    void draw_call();
	extern PDRWARR m_pDrawAll;
	extern PDRWARR m_pDrawRecord;

};