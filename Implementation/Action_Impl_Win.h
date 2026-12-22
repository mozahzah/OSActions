// SPDX-License-Identifier: GPL-2.0-only
// Copyright © Interactive Echoes. All rights reserved.
// Author: mozahzah

#pragma once

#include "OSActions.h"

#if defined (_WIN32)
#include <atlbase.h>
#include <commctrl.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>

class AudioEndpointVolumeCallback : public IAudioEndpointVolumeCallback
{
public:
    AudioEndpointVolumeCallback();
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject) override;
    ULONG STDMETHODCALLTYPE AddRef(void) override;
    ULONG STDMETHODCALLTYPE Release(void) override;

private:
    IAudioEndpointVolume* GetMainAudioEndpointVolume();
    
protected:
    CComPtr<IAudioEndpointVolume> m_AudioEndpointVolume;

private:
    LONG m_RefCount;
};

class Action_Volume_Impl_Win : public Action_Volume, public AudioEndpointVolumeCallback
{
public:
    ~Action_Volume_Impl_Win() override = default;
    float GetVolume() const override;
    void SetVolume(float Volume) override;

public:
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override;
};

class Action_Mute_Impl_Win : public Action_Mute, public AudioEndpointVolumeCallback
{
public:
    ~Action_Mute_Impl_Win() override = default;
    bool GetMute() const override;
    void SetMute(bool bMute) override;

public:
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override;
};

class Action_ConsoleCommand_Impl_Win : public Action_ConsoleCommand
{
public:
    void ExecuteConsoleCommand(const std::string& ConsoleCommand, float CommandParameterValue = 0.0f) override;
};

class Action_OpenFile_Impl_Win : public Action_OpenFile
{
public:
    void OpenFile(const std::filesystem::path& FilePath) override;
};
#endif