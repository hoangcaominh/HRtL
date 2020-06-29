#pragma once

#include <d2d1.h>
#include <cmath>

const float PI = 2 * acos(0.0f);

namespace Utility
{
	D2D1_RECT_F GetRectF(float x, float y, float width, float height) noexcept;
	D2D1_RECT_F GetRectF(int x, int y, int width, int height) noexcept;
	float AngleToRad(float angle) noexcept;

	template<typename T>
	bool IsInbetweenEqual(const T& left, const T& val, const T& right)
	{
		return left <= val && val <= right;
	}
}
