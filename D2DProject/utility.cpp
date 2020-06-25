#include "pch.h"
#include "utility.h"

using namespace D2D1;

D2D1_RECT_F Utility::GetRectF(float x, float y, float width, float height) noexcept
{
	return RectF(x, y, x + width - 1, y + height - 1);
}

D2D1_RECT_F Utility::GetRectF(int x, int y, int width, int height) noexcept
{
	return RectF((float)x, (float)y, (float)(x + width - 1), (float)(y + height - 1));
}

float Utility::AngleToRad(float angle) noexcept
{
	return angle * PI / 180;
}
