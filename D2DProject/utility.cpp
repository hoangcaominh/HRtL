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

float Utility::DegToRad(float angle) noexcept
{
	return angle * PI / 180;
}

float Utility::FormatRad(float angle) noexcept
{
	if (angle > PI)
		return angle - PI * 2;
	else if (angle < -PI)
		return angle + PI * 2;
	else
		return angle;
}

float Utility::FormatDeg(float angle) noexcept
{
	if (angle > 180.0f)
		return angle - 360.0f;
	else if (angle < -180.0f)
		return angle + 360.0f;
	else
		return angle;
}

// RNG definition
unsigned int Utility::RNG::seed;
std::mt19937 Utility::RNG::generator;

const std::uniform_int_distribution<int> Utility::RNG::RNG_dist(INT32_MIN, INT32_MAX);
const std::uniform_real_distribution<float> Utility::RNG::RNGF_dist(0.0f, 1.0f);
const std::uniform_real_distribution<float> Utility::RNG::RandDeg_dist(-180.0f, 180.0f);
const std::uniform_real_distribution<float> Utility::RNG::RandRad_dist(-PI, PI);

unsigned int Utility::RNG::GetSeed()
{
	return seed;
}

std::mt19937 Utility::RNG::GetGenerator()
{
	return generator;
}

void Utility::RNG::Init()
{
	seed = static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
	generator = std::mt19937(seed);
}

int Utility::RNG::RNGI()
{
	return RNG_dist(generator);
}

float Utility::RNG::RNGF()
{
	return RNGF_dist(generator);
}

float Utility::RNG::RandDeg()
{
	return RandDeg_dist(generator);
}

float Utility::RNG::RandRad()
{
	return RandRad_dist(generator);
}

int Utility::RNG::Rand(int min, int max)
{
	return int(roundf(RNGF() * (max - min))) + min;
}

float Utility::RNG::RandF(float min, float max)
{
	return RNGF() * (max - min) + min;
}
