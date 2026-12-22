// SPDX-License-Identifier: GPL-2.0-only
// Copyright © Interactive Echoes. All rights reserved.
// Author: mozahzah

#pragma once

#include "OSActions.h"

#if defined (__linux__)
#include "IEAudio4Linux.h"

class Action_Volume_Impl_Linux : public Action_Volume
{
public:
    Action_Volume_Impl_Linux();
    ~Action_Volume_Impl_Linux();

public:
    float GetVolume() const override;
    void SetVolume(float Volume) override;

private:
    static void MixerEventCallback(const IEMixerElement& MixerElement, IEMixerElementCallbackType CallbackMask, void* UserData);

private:
    IEMixerElement& m_IEMixerElement;
    const uint32_t m_MixerEventCallbackID;
};

class Action_Mute_Impl_Linux : public Action_Mute
{
public:
    Action_Mute_Impl_Linux();
    ~Action_Mute_Impl_Linux();

public:
    bool GetMute() const override;
    void SetMute(bool bMute) override;

private:
    static void MixerEventCallback(const IEMixerElement& MixerElement, IEMixerElementCallbackType CallbackType, void* UserData);

private:
    IEMixerElement& m_IEMixerElement;
    uint32_t m_MixerEventCallbackID = 0;
};

class Action_ConsoleCommand_Impl_Linux : public Action_ConsoleCommand
{
public:
    void ExecuteConsoleCommand(const std::string& ConsoleCommand, float CommandParameterValue = 0.0f) override;
};

class Action_OpenFile_Impl_Linux : public Action_OpenFile
{
public:
    void OpenFile(const std::filesystem::path& FilePath) override;
};
#endif