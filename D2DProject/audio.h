#pragma once

#include <xaudio2redist.h>
#include <wrl.h>

class Audio
{
	friend class Window;
public:
	Audio();
	~Audio();
private:
	Microsoft::WRL::ComPtr<IXAudio2> p_xaudio;
	IXAudio2MasteringVoice* p_mastervoice;
	HRESULT hr;
};
