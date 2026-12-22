// SPDX-License-Identifier: GPL-2.0-only
// Copyright © Interactive Echoes. All rights reserved.
// Author: mozahzah

#pragma once

#include "OSActions.h"

#if defined (__APPLE__)
#include <AudioToolbox/AudioToolbox.h>
#include <CoreAudio/CoreAudio.h>

class Action_Volume_Impl_Apple : public Action_Volume
{
public:
    Action_Volume_Impl_Apple();

public:
    float GetVolume() const override;
    void SetVolume(float Volume) override;

private:
    AudioDeviceID GetAudioDeviceID();
    static OSStatus VolumeChangeCallback(AudioObjectID ObjectID, uint32_t NumberAddresses, const AudioObjectPropertyAddress* PropertyAddresses, void* UserData);

private:
    AudioDeviceID m_AudioDeviceID;
};

class Action_Mute_Impl_Apple : public Action_Mute
{
public:
    Action_Mute_Impl_Apple();

public:
    bool GetMute() const override;
    void SetMute(bool bMute) override;
   
private:
    AudioDeviceID GetAudioDeviceID();
    static OSStatus MuteChangeCallback(AudioObjectID ObjectID, uint32_t NumberAddresses, const AudioObjectPropertyAddress* PropertyAddresses, void* UserData);

private:
    AudioDeviceID m_AudioDeviceID;
};

class Action_ConsoleCommand_Impl_Apple : public Action_ConsoleCommand
{
public:
    void ExecuteConsoleCommand(const std::string& ConsoleCommand, float CommandParameterValue = 0.0f) override;
};

class Action_OpenFile_Impl_Apple : public Action_OpenFile
{
public:
    void OpenFile(const std::filesystem::path& FilePath) override;
};
#endif