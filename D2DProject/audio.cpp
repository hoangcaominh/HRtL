#include "pch.h"
#include "audio.h"

Audio::Audio()
{
    if (FAILED(hr = XAudio2Create(&p_xaudio, 0, XAUDIO2_DEFAULT_PROCESSOR)))
    {
        throw std::runtime_error("Failed to create audio");
    }

    if (FAILED(hr = p_xaudio->CreateMasteringVoice(&p_mastervoice)))
    {
        throw std::runtime_error("Failed to create master voice");
    }
}

Audio::~Audio()
{
    if (p_mastervoice != nullptr)
    {
        delete p_mastervoice;
        p_mastervoice = nullptr;
    }
}
