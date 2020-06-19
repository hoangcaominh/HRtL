#pragma once

#include "exception.h"
#include <wrl.h>
#include <d2d1.h>
#include <dwrite.h>

#define GFX_THROW_FAILED(hrval) if (FAILED(hr = (hrval))) throw Graphics::HResultException(__LINE__, __FILE__, hr);
#define GFX_DEVICE_REMOVED_EXCEPT(hr) Graphics::DeviceRemovedException(__LINE__, __FILE__, hr);

class Graphics
{
public:
	Graphics(HWND hWnd);
	~Graphics() = default;
	Graphics(const Graphics& graphics) = delete;
	Graphics& operator= (const Graphics& graphics) = delete;

	class GraphicsException : public Exception
	{
		using Exception::Exception;
	};
	class HResultException : public GraphicsException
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
	class DeviceRemovedException : public HResultException
	{
		using HResultException::HResultException;
	public:
		const char* GetType() const noexcept override;
	};

	Microsoft::WRL::ComPtr<ID2D1RenderTarget> GetRenderTarget()
	{
		return p_rendertarget;
	}
	void BeginDraw()
	{
		p_rendertarget->BeginDraw();
	}
	void EndDraw()
	{
		p_rendertarget->EndDraw();
	}
	void ClearScreen(float r, float g, float b)
	{
		p_rendertarget->Clear(D2D1::ColorF(r, g, b));
	}
private:
	Microsoft::WRL::ComPtr<ID2D1Factory> p_factory;
	Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> p_rendertarget;
	HRESULT hr;
};
