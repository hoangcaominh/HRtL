#pragma once

#include <d2d1.h>
#include <cmath>
#include <random>
#include <chrono>

const float PI = 2 * acos(0.0f);

namespace Utility
{
	D2D1_RECT_F GetRectF(float x, float y, float width, float height) noexcept;
	D2D1_RECT_F GetRectF(int x, int y, int width, int height) noexcept;
	float DegToRad(float angle) noexcept;
	float FormatRad(float angle) noexcept;
	float FormatDeg(float angle) noexcept;

	template<typename T>
	bool IsInRangeEqual(const T& left, const T& val, const T& right)
	{
		return left <= val && val <= right;
	}

	class RNG
	{
	public:
		static unsigned int GetSeed();
		static std::mt19937 GetGenerator();

		// RNG initialization
		static void Init();

		// Default int32_t RNG, int32_t range
		static int RNGI();

		// Default float RNG, from 0.0f to 1.0f inclusively
		static float RNGF();

		// RNG float value from -180 degree to 180 degree inclusively
		static float RandDeg();

		// RNG float value from -PI to PI inclusively
		static float RandRad();

		// RNG int32_t value from min to max inclusively
		static int Rand(int min, int max);

		// RNG float value from min to max inclusively
		static float RandF(float min, float max);
	private:
		RNG() = delete;

		// The seed
		static unsigned int seed;
		// The RNG generator
		static std::mt19937 generator;

		// Some default distributions

		static const std::uniform_int_distribution<int> RNG_dist;
		static const std::uniform_real_distribution<float> RNGF_dist;
		static const std::uniform_real_distribution<float> RandDeg_dist;
		static const std::uniform_real_distribution<float> RandRad_dist;
	};
}
