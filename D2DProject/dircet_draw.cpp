#include "pch.h"
#include "direct_draw.h"
#include "dxerr.h"

DirectDraw::DirectDraw(const std::shared_ptr<Graphics>& p_gfx) : p_gfx(p_gfx)
{
	GFX_THROW_FAILED(DWriteCreateFactory(
		DWRITE_FACTORY_TYPE_SHARED,
		__uuidof(IDWriteFactory),
		reinterpret_cast<IUnknown**>(p_writefactory.ReleaseAndGetAddressOf())
	));

	FormatText(L"Arial", nullptr, 32.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);

	CreateBrush(D2D1::ColorF::White);
}

void DirectDraw::CreateBrush(const D2D1::ColorF::Enum& color, FLOAT a)
{
	GFX_THROW_FAILED(p_gfx->GetRenderTarget()->CreateSolidColorBrush(
		D2D1::ColorF(color, a),
		&p_brush
	));
}

void DirectDraw::FormatText(
	const wchar_t* fontFamilyName,
	IDWriteFontCollection* fontCollection,
	float fontSize,
	DWRITE_FONT_WEIGHT fontWeight,
	DWRITE_FONT_STYLE fontStyle,
	DWRITE_FONT_STRETCH fontStretch,
	const wchar_t* localName
)
{
	GFX_THROW_FAILED(p_writefactory->CreateTextFormat(
		fontFamilyName,
		fontCollection,
		fontWeight,
		fontStyle,
		fontStretch,
		fontSize,
		localName,
		&p_textformat
	));
}

void DirectDraw::SetBrushColor(const D2D1::ColorF::Enum&& color, FLOAT a)
{
	p_brush->SetColor(D2D1::ColorF(color, a));
}

void DirectDraw::DrawText(const wchar_t* text, const D2D1_RECT_F& rectf)
{
	p_gfx->GetRenderTarget()->DrawText(
		text,
		wcslen(text),
		p_textformat.Get(),
		rectf,
		p_brush.Get()
	);
}

void DirectDraw::DrawLine(POINTF A, POINTF B, float stroke_width)
{
	p_gfx->GetRenderTarget()->DrawLine(D2D1::Point2F(A.x, A.y), D2D1::Point2F(B.x, B.y), p_brush.Get(), stroke_width, nullptr);
}

void DirectDraw::DrawEllipse(POINTF center, float x_radius, float y_radius, float stroke_width)
{
	p_gfx->GetRenderTarget()->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y), x_radius, y_radius), p_brush.Get(), stroke_width, nullptr);
}

void DirectDraw::DrawRectangle(D2D1_RECT_F rect, float stroke_width)
{
	p_gfx->GetRenderTarget()->DrawRectangle(rect, p_brush.Get(), stroke_width, nullptr);
}

void DirectDraw::FillEllipse(POINTF center, float x_radius, float y_radius)
{
	p_gfx->GetRenderTarget()->FillEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y), x_radius, y_radius), p_brush.Get());
}

void DirectDraw::DrawHitbox(Entity& entity)
{
	switch (entity.GetHitbox().GetType())
	{
	case Entity::Hitbox::Type::CIRCLE:
		DrawEllipse({ entity.GetHitbox().GetPos().x, entity.GetHitbox().GetPos().y }, entity.GetHitbox().GetRadius(), entity.GetHitbox().GetRadius());
		break;
	case Entity::Hitbox::Type::RECTANGLE:
		DrawRectangle(D2D1::RectF(entity.GetHitbox().GetPosTL().x, entity.GetHitbox().GetPosTL().y, entity.GetHitbox().GetPosBR().x, entity.GetHitbox().GetPosBR().y));
		break;
	default:
		break;
	}
}

DirectDraw::HResultException::HResultException(int line, const char* file, HRESULT hr) noexcept : TextException(line, file), hr(hr)
{

}

const char* DirectDraw::HResultException::what() const noexcept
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

const char* DirectDraw::HResultException::GetType() const noexcept
{
	return "Direct Text Exception";
}

HRESULT DirectDraw::HResultException::GetErrorCode() const noexcept
{
	return hr;
}

std::string DirectDraw::HResultException::GetErrorString() const noexcept
{
	return DXGetErrorStringA(hr);
}

std::string DirectDraw::HResultException::GetErrorDescription() const noexcept
{
	char buffer[512];
	DXGetErrorDescriptionA(hr, buffer, sizeof(buffer));
	return buffer;
}