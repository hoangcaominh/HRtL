#include "pch.h"
#include "sprite_sheet.h"
#include "dxerr.h"

using namespace D2D1;
using namespace Microsoft::WRL;

SpriteSheet::SpriteSheet(const wchar_t* filename, const std::shared_ptr<Graphics>& p_gfx) : p_gfx(p_gfx)
{
	// create a wic factory
	ComPtr<IWICImagingFactory> wic_factory;
	SS_THROW_FAILED(CoCreateInstance(
		CLSID_WICImagingFactory,
		nullptr,
		CLSCTX_INPROC_SERVER,
		IID_IWICImagingFactory,
		reinterpret_cast<LPVOID*>(wic_factory.ReleaseAndGetAddressOf())
	));

	// create a decoder
	ComPtr<IWICBitmapDecoder> wic_decoder;
	SS_THROW_FAILED(wic_factory->CreateDecoderFromFilename(
		filename,
		nullptr,
		GENERIC_READ, 
		WICDecodeMetadataCacheOnLoad,
		&wic_decoder
	));

	// read a frame from the image
	ComPtr<IWICBitmapFrameDecode> wic_frame;
	SS_THROW_FAILED(wic_decoder->GetFrame(0, &wic_frame));

	// create and setup a converter
	ComPtr<IWICFormatConverter> wic_converter;
	SS_THROW_FAILED(wic_factory->CreateFormatConverter(&wic_converter));
	SS_THROW_FAILED(wic_converter->Initialize(
		wic_frame.Get(),
		GUID_WICPixelFormat32bppPBGRA,
		WICBitmapDitherTypeNone,
		nullptr,
		0.0,
		WICBitmapPaletteTypeCustom
	));

	// use the converter to create D2D1Bitmap
	SS_THROW_FAILED(p_gfx->GetRenderTarget()->CreateBitmapFromWicBitmap(wic_converter.Get(), nullptr, &p_bmp));

	this->sprite_width = (int)p_bmp->GetSize().width;
	this->sprite_height = (int)p_bmp->GetSize().height;
	this->sprite_row_count = 1;
}

SpriteSheet::SpriteSheet(const wchar_t* filename, const std::shared_ptr<Graphics>& p_gfx, int sprite_width, int sprite_height) : SpriteSheet(filename, p_gfx)
{
	this->sprite_width = sprite_width;
	this->sprite_height = sprite_height;
	this->sprite_row_count = (int)p_bmp->GetSize().width / sprite_width;
}
/*
SpriteSheet::SpriteSheet(const SpriteSheet& spritesheet)
	:
	p_gfx(spritesheet.p_gfx),
	p_bmp(spritesheet.p_bmp),
	sprite_width(spritesheet.sprite_width),
	sprite_height(spritesheet.sprite_height),
	sprite_row_count(spritesheet.sprite_row_count),
	hr(spritesheet.hr)
{
}

SpriteSheet& SpriteSheet::operator=(const SpriteSheet& spritesheet)
{
	if (this != &spritesheet)
	{
		p_gfx = spritesheet.p_gfx;
		p_bmp = spritesheet.p_bmp;
		sprite_width = spritesheet.sprite_width;
		sprite_height = spritesheet.sprite_height;
		sprite_row_count = spritesheet.sprite_row_count;
		hr = spritesheet.hr;
	}
	return *this;
}
*/
SpriteSheet::HResultException::HResultException(int line, const char* file, HRESULT hr) noexcept : SSException(line, file), hr(hr)
{

}

const char* SpriteSheet::HResultException::what() const noexcept
{
	std::ostringstream oss;
	oss << GetType() << std::endl
		<< "Error Code: 0x" << std::hex << std::uppercase << GetErrorCode() << std::endl
		<< std::dec << "(" << (unsigned long)GetErrorCode() << ")" << std::endl
		<< "Error String: " << GetErrorString() << std::endl
		<< "Description: " << GetErrorDescription() << std::endl
		<< GetOriginalString();
	what_buffer = oss.str();
	return what_buffer.c_str();
}

const char* SpriteSheet::HResultException::GetType() const noexcept
{
	return "Sprite Sheet Exception";
}

HRESULT SpriteSheet::HResultException::GetErrorCode() const noexcept
{
	return hr;
}

std::string SpriteSheet::HResultException::GetErrorString() const noexcept
{
	return DXGetErrorStringA(hr);
}

std::string SpriteSheet::HResultException::GetErrorDescription() const noexcept
{
	char buffer[512];
	DXGetErrorDescriptionA(hr, buffer, sizeof(buffer));
	return buffer;
}

int SpriteSheet::GetSpriteWidth() const noexcept
{
	return sprite_width;
}

int SpriteSheet::GetSpriteHeight() const noexcept
{
	return sprite_height;
}

void SpriteSheet::DrawImage(POINT src, POINTF dest)
{
	p_gfx->GetRenderTarget()->DrawBitmap(
		p_bmp.Get(), // bitmap
		RectF(dest.x, dest.y, dest.x + p_bmp->GetSize().width, dest.y + p_bmp->GetSize().height), // destination rect
		1.0f, // opacity
		D2D1_BITMAP_INTERPOLATION_MODE::D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
		RectF((float)src.x, (float)src.y, (float)src.x + p_bmp->GetSize().width, (float)src.y + p_bmp->GetSize().height) // source rect
	);
}

void SpriteSheet::DrawFrame(unsigned int index, POINT src, POINTF dest, float multiplier)
{
	p_gfx->GetRenderTarget()->DrawBitmap(
		p_bmp.Get(), // bitmap
		RectF(dest.x, dest.y, dest.x + sprite_width * multiplier, dest.y + sprite_height * multiplier), // destination rect
		1.0f, // opacity
		D2D1_BITMAP_INTERPOLATION_MODE::D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
		RectF(
			(float)(src.x + (index % sprite_row_count) * sprite_width),
			(float)(src.y + (index / sprite_row_count) * sprite_height),
			(float)(src.x + (index % sprite_row_count) * sprite_width) + sprite_width,
			(float)(src.y + (index / sprite_row_count) * sprite_height) + sprite_height
		) // source rect
	);
}

void SpriteSheet::Scale(float width, float height, POINTF center)
{
	p_gfx->GetRenderTarget()->SetTransform(Matrix3x2F::Scale(SizeF(width, height), Point2F(center.x, center.y)));
}

void SpriteSheet::Rotate(float angle, POINTF center)
{
	p_gfx->GetRenderTarget()->SetTransform(Matrix3x2F::Rotation(angle, Point2F(center.x, center.y)));
}

void SpriteSheet::SetTransform(const D2D1_MATRIX_3X2_F& transform)
{
	p_gfx->GetRenderTarget()->SetTransform(transform);
}

void SpriteSheet::LockTransform()
{
	p_gfx->GetRenderTarget()->SetTransform(Matrix3x2F::Identity());
}

std::shared_ptr<Graphics>& SpriteSheet::GetGfx()
{
	return p_gfx;
}
