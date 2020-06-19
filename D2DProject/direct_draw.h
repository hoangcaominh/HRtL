#pragma once

#include "graphics.h"
#include "exception.h"
#include "entity.h"
#include <wrl.h>

class DirectDraw
{
public:
	DirectDraw(const std::shared_ptr<Graphics>& p_gfx);
	DirectDraw(const DirectDraw&) = delete;
	DirectDraw& operator= (const DirectDraw&) = delete;
	~DirectDraw() = default;

	class TextException : public Exception
	{
		using Exception::Exception;
	};
	class HResultException : public TextException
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

	void CreateBrush(const D2D1::ColorF::Enum& color, FLOAT a = 1.0f);
	void FormatText(
		const wchar_t* fontFamilyName,
		IDWriteFontCollection* fontCollection,
		float fontSize,
		DWRITE_FONT_WEIGHT fontWeight,
		DWRITE_FONT_STYLE fontStyle,
		DWRITE_FONT_STRETCH fontStretch,
		const wchar_t* localName = L"en-US"
	);
	void SetBrushColor(const D2D1::ColorF::Enum&& color, FLOAT a = 1.0f);

	void DrawText(const wchar_t* text, const D2D1_RECT_F& rectf);
	void DrawLine(POINTF A, POINTF B, float stroke_width = 1.0f);
	void DrawEllipse(POINTF center, float x_radius, float y_radius, float stroke_width = 1.0f);
	void DrawRectangle(D2D1_RECT_F rect, float stroke_width = 1.0f);
	void FillEllipse(POINTF center, float x_radius, float y_radius);

	void DrawHitbox(Entity& entity);
private:
	std::shared_ptr<Graphics> p_gfx;
	Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> p_brush;
	Microsoft::WRL::ComPtr<IDWriteTextFormat> p_textformat;
	Microsoft::WRL::ComPtr<IDWriteFactory> p_writefactory;
	HRESULT hr;
};