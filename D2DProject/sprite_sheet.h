#pragma once

#include "graphics.h"
#include "exception.h"
#include <wincodec.h>
#include <wrl.h>

class SpriteSheet
{
public:
	SpriteSheet(const wchar_t* filename, const std::shared_ptr<Graphics>& p_gfx);
	SpriteSheet(const wchar_t* filename, const std::shared_ptr<Graphics>& p_gfx, int sprite_width, int sprite_height);
	SpriteSheet(const SpriteSheet& spritesheet) = default;
	SpriteSheet& operator= (const SpriteSheet& spritesheet) = default;
	~SpriteSheet() = default;

	class SSException : public Exception
	{
		using Exception::Exception;
	};
	class HResultException : public SSException
	{
	public:
		HResultException(int line, const char* file, HRESULT hr) noexcept;
		const char* what() const noexcept override;
		const char* GetType() const noexcept override;
		HRESULT GetErrorCode() const noexcept;
		std::string GetErrorString() const noexcept;
		std::string GetErrorDescription() const noexcept;
	private:
		HRESULT hr;
	};

	//class DeviceRemovedException : public HResultException
	//{
	//	using HResultException::HResultException;
	//public:
	//	const char* GetType() const noexcept override;
	//};

	int GetSpriteWidth() const noexcept;
	int GetSpriteHeight() const noexcept;
	
	/// <summary>
	/// Draw the loaded image to the window client
	/// </summary>
	/// <param name="src">The top left corner position of the source image</param>
	/// <param name="dest">The top left corner position of the screen to draw</param>
	void DrawImage(POINT src = { 0, 0 }, POINTF dest = { 0.0f, 0.0f });
	/// <summary>
	/// Draw an indexed sprite from the loaded image to the window client
	/// </summary>
	/// <param name="index">Frame index. A row of subimages has a total of ImageWidth/SpriteWidth sprites</param>
	/// <param name="src">The top left corner position of the source image</param>
	/// <param name="dest">The top left corner position of the screen to draw</param>
	/// <param name="multiplier">The value to scale the size of the output frame</param>
	void DrawFrame(unsigned int index, POINT src = { 0, 0 }, POINTF dest = { 0.0f, 0.0f }, float multiplier = 1.0f);
	/// <summary>
	/// Scale the image, a bit more advanced than the class built-in scale property
	/// </summary>
	/// <param name="width">Scale multiplier for width</param>
	/// <param name="width">Scale multiplier for height</param>
	/// <param name="center">The center point on the window client.</param>
	void Scale(float width, float height, POINTF center = { 0.0f, 0.0f });
	/// <summary>
	/// Rotate the image
	/// </summary>
	/// <param name="angle">The angle the image is rotated</param>
	/// <param name="center">The center point on the window client.</param>
	void Rotate(float angle, POINTF center);
	/// <summary>
	/// Directly set the image transformation
	/// </summary>
	/// <param name="transform">The representing transformation</param>
	void SetTransform(const D2D1_MATRIX_3X2_F& transform);
	/// <summary>
	/// Lock the transformation to make other objects not affected by the called transform function
	/// </summary>
	void LockTransform();
	/// <summary>
	/// Get the graphics pointer of the sprite
	/// </summary>
	std::shared_ptr<Graphics>& GetGfx();
private:
	std::shared_ptr<Graphics> p_gfx;
	Microsoft::WRL::ComPtr<ID2D1Bitmap> p_bmp;
	int sprite_width, sprite_height, sprite_row_count;
	HRESULT hr;
};

#define SS_THROW_FAILED(hrval) if (FAILED(hr = (hrval))) throw SpriteSheet::HResultException(__LINE__, __FILE__, hr);
// #define SS_DEVICE_REMOVED_EXCEPT(hr) SpriteSheet::DeviceRemovedException(__LINE__, __FILE__, hr);
