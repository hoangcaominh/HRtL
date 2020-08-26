#include "pch.h"
#include "graphics.h"
#include "dxerr.h"

using namespace D2D1;

Graphics::Graphics(HWND hWnd)
{
	GFX_THROW_FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, p_factory.ReleaseAndGetAddressOf()));

	RECT rect;
	GetClientRect(hWnd, &rect);
	GFX_THROW_FAILED(p_factory->CreateHwndRenderTarget(
		RenderTargetProperties(), 
		HwndRenderTargetProperties(hWnd, SizeU(rect.right - rect.left, rect.bottom - rect.top)), 
		&p_rendertarget
	));
}
/*
Graphics::Graphics(const Graphics& graphics)
	:
	p_factory(graphics.p_factory),
	p_rendertarget(graphics.p_rendertarget),
	hr(graphics.hr)
{
}

Graphics& Graphics::operator=(const Graphics& graphics)
{
	if (this != &graphics)
	{
		p_factory = graphics.p_factory;
		p_rendertarget = graphics.p_rendertarget;
		hr = graphics.hr;
	}
	return *this;
}
*/
Graphics::HResultException::HResultException(int line, const char* file, HRESULT hr) noexcept : GraphicsException(line, file), hr(hr)
{

}

const char* Graphics::HResultException::what() const noexcept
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

const char* Graphics::HResultException::GetType() const noexcept
{
	return "Graphics Exception";
}

HRESULT Graphics::HResultException::GetErrorCode() const noexcept
{
	return hr;
}

std::string Graphics::HResultException::GetErrorString() const noexcept
{
	return DXGetErrorStringA(hr);
}

std::string Graphics::HResultException::GetErrorDescription() const noexcept
{
	char buffer[512];
	DXGetErrorDescriptionA(hr, buffer, sizeof(buffer));
	return buffer;
}

const char* Graphics::DeviceRemovedException::GetType() const noexcept
{
	return "Graphics Exception (Device Removed) [DXGI_ERROR_DEVICE_REMOVED]";
}

Microsoft::WRL::ComPtr<ID2D1RenderTarget> Graphics::GetRenderTarget()
{
	return p_rendertarget;
}

void Graphics::BeginDraw()
{
	p_rendertarget->BeginDraw();
}

void Graphics::EndDraw()
{
	p_rendertarget->EndDraw();
}

void Graphics::ClearScreen(float r, float g, float b)
{
	p_rendertarget->Clear(D2D1::ColorF(r, g, b));
}

