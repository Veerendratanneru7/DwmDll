#include "draw.h"
#include "..\imgui\imgui.h"
#include "..\xorstr.hpp"



void ImDrawTextUF8(const char* text, float x, float y, unsigned int  col)
{
    ImGui::GetBackgroundDrawList()->AddText(
        ImVec2(x, y),
        col,
        text
    );
}

void ImDrawStrokeTextUF8(const char* text, float x, float y, unsigned int  Strokecol, unsigned int  col)
{
	ImGui::GetBackgroundDrawList()->AddText(
		ImVec2(x+1, y),
		Strokecol,
		text
	);
	ImGui::GetBackgroundDrawList()->AddText(
		ImVec2(x, y+1),
		Strokecol,
		text
	);
	ImGui::GetBackgroundDrawList()->AddText(
		ImVec2(x-1, y),
		Strokecol,
		text
	);
	ImGui::GetBackgroundDrawList()->AddText(
		ImVec2(x, y-1),
		Strokecol,
		text
	);
	ImGui::GetBackgroundDrawList()->AddText(
		ImVec2(x, y),
		col,
		text
	);
}


void ImDrawCircleFilled(float X, float Y, float Radius, unsigned int  col, int Segments)
{
    ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(X, Y), Radius, col, Segments);
}

void  ImDrawCircle(float X, float Y, float Radius, unsigned int  col, int Segments, float thickness)
{
    ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(X, Y), Radius, col, Segments, thickness);
}

void ImDrawLine(float x, float y, float x1, float y1, unsigned int  col, float thickness)
{
    ImGui::GetBackgroundDrawList()->AddLine(
        ImVec2(x, y),
        ImVec2(x1, y1),
        col,
        thickness
    );
}

void ImDrawRect(float X, float Y, float W, float H, unsigned int  col, float thickness)
{
    ImGui::GetBackgroundDrawList()->AddRect(ImVec2(X, Y), ImVec2(X + W, Y + H), col, 0, 0, thickness);
}

void ImDrawFillRect(float X, float Y, float W, float H, unsigned int  col)
{
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(X, Y), ImVec2(X + W, Y + H), col);
}


void ImDrawRecEx(float X, float Y, float W, float H, unsigned int  col, float thickness)
{
    float _W = W / 4.5f, _H = H / 3.5f;
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X, Y), ImVec2(X + _W, Y), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X, Y), ImVec2(X, Y + _H), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X + W - _W, Y), ImVec2(X + W, Y), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X + W, Y), ImVec2(X + W, Y + _H), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X, Y + H), ImVec2(X + _W, Y + H), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X, Y + H), ImVec2(X, Y + H - _H), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X + W - _W, Y + H), ImVec2(X + W, Y + H), col, thickness);
    ImGui::GetBackgroundDrawList()->AddLine(ImVec2(X + W, Y + H), ImVec2(X + W, Y + H - _H), col, thickness);
}

unsigned int RgbToRgbA(unsigned int RGB, unsigned char A)
{
    unsigned int RGBA = RGB;
    unsigned char* ColorA = (unsigned char*)&RGBA;
    ColorA[3] = A;  //设置颜色透明度
    return RGBA;
}

float GetFps(void) {
    return ImGui::GetIO().Framerate;
}

namespace draw{


	PDRWARR m_pDrawRecord = nullptr;
    PDRWARR m_pDrawAll = nullptr;
    bool init(int win7) {
        ImGuiIO & io = ImGui::GetIO();
        io.BackendPlatformName = xorstr_("DSADASDdwmDSADSAD");
        float fontsize = 14.0f;
		if (win7)
		{
			ImFont* font = io.Fonts->AddFontFromFileTTF(xorstr_("c:\\Windows\\Fonts\\msyh.ttf"), 16.0f, NULL, io.Fonts->GetGlyphRangesChineseFull());
		}
		else
		{
			ImFont* font = io.Fonts->AddFontFromFileTTF(xorstr_("c:\\Windows\\Fonts\\msyh.ttc"), 16.0f, NULL, io.Fonts->GetGlyphRangesChineseFull());
		}
        return  true;
    }
    void draw_call()
    {


		/*

        static  int A = 0;

        //这是本身dwm进行的绘制，就是调用imgui
        ImGui::GetBackgroundDrawList()->AddText(
            ImVec2(100 + A, 100 + A),
            0xff0000ff,
            "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
        );

        ImGui::GetForegroundDrawList()->AddRectFilled(ImVec2( 10+ A,10+ A ), {50,50},0xff0000ff );
        A++;
        if (A > 255) A = 0;
        //下面这部分是把外部exe的渲染内容也绘制出来
		*/
		if (m_pDrawRecord->m_DrawDll== true && m_pDrawRecord->m_DrawExe == false)
		{
			if (m_pDrawRecord->m_DrawCount < MAX_DRAW)
			{
				size_t len = m_pDrawRecord->m_DrawCount * sizeof(DrawInfo);
				memcpy(m_pDrawAll, m_pDrawRecord, len);
				m_pDrawAll->m_DrawCount = m_pDrawRecord->m_DrawCount;
				//画图标志检查
				m_pDrawRecord->m_DrawCount = 0;
				m_pDrawRecord->m_DrawDll = false;
				m_pDrawRecord->m_DrawExe = true;
			}
		}
		//画所有图形
		for (int i = 0; i < m_pDrawAll->m_DrawCount; i++)
		{
			switch (m_pDrawAll->m_DrawInfoArr[i].m_DrawType)
			{
			case Text_M:
			{
				DrawTextStr& Text = m_pDrawAll->m_DrawInfoArr[i].From.Text;
				ImDrawTextUF8(Text.m_Str, Text.m_X, Text.m_Y, Text.m_Color);
			}
			break;
			case Text2_M:
			{
				DrawTextStr& Text = m_pDrawAll->m_DrawInfoArr[i].From.Text;
				ImDrawStrokeTextUF8(Text.m_Str, Text.m_X, Text.m_Y, Text.m_StrokeColor, Text.m_Color);
			}
			break;
			case CircleFill_M:
			{
				DrawCircleFillStr& CircleFill = m_pDrawAll->m_DrawInfoArr[i].From.CircleFill;
				ImDrawCircleFilled(CircleFill.m_X, CircleFill.m_Y, CircleFill.m_Radius, CircleFill.m_Color, CircleFill.m_Segments);
			}
			break;
			case Circle_M:
			{
				DrawCircleStr& Circle = m_pDrawAll->m_DrawInfoArr[i].From.Circle;
				ImDrawCircle(Circle.m_X, Circle.m_Y, Circle.m_Radius, Circle.m_Color, Circle.m_Segments, Circle.m_thickness);
			}
			break;
			case Rect_M:
			{
				DrawRectStr& Rect = m_pDrawAll->m_DrawInfoArr[i].From.Rect;
				ImDrawRect(Rect.m_X, Rect.m_Y, Rect.m_W, Rect.m_H, Rect.m_Color, Rect.m_thickness);
			}
			break;
			case RectEx_M:
			{
				DrawRectExStr& RectEx = m_pDrawAll->m_DrawInfoArr[i].From.RectEx;
				ImDrawRecEx(RectEx.m_X, RectEx.m_Y, RectEx.m_W, RectEx.m_H, RectEx.m_Color, RectEx.m_thickness);
			}
			break;
			case FilledRect_M:
			{

				DrawFilledRectStr& FilledRect = m_pDrawAll->m_DrawInfoArr[i].From.FilledRect;
				ImDrawFillRect(FilledRect.m_X, FilledRect.m_Y, FilledRect.m_W, FilledRect.m_H, FilledRect.m_Color);
			}
			break;
			case Line_M:
			{
				DrawLineStr& Line = m_pDrawAll->m_DrawInfoArr[i].From.Line;
				ImDrawLine(Line.m_X1, Line.m_Y1, Line.m_X2, Line.m_Y2, Line.m_Color, Line.thickness);
			}
			break;
			case FPS_M:
			{
				FPS& Fps = m_pDrawAll->m_DrawInfoArr[i].From.Fps;
				Fps.Fps = GetFps();
			}
			break;
			default:
				break;
			}
		}    
    }
};

