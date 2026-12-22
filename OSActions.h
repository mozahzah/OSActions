// SPDX-License-Identifier: GPL-2.0-only
// Copyright © Interactive Echoes. All rights reserved.
// Author: mozahzah

#pragma once

#include <algorithm>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <string>

class Action_Volume
{
public:
    virtual ~Action_Volume() = default;
    virtual float GetVolume() const = 0;
    virtual void SetVolume(float Volume) = 0;

public:
    [[nodiscard]] uint32_t RegisterVolumeChangeCallback(const std::function<void(float, void*)>& Callback, void* UserData);
    void UnregisterVolumeChangeCallback(uint32_t CallbackID);

protected:
    std::map<uint32_t, std::pair<std::function<void(float, void*)>, void*>> m_VolumeChangeCallbacks;
};

class Action_Mute
{
public:
    virtual ~Action_Mute() = default;
    virtual bool GetMute() const = 0;
    virtual void SetMute(bool bMute) = 0;

public:
    [[nodiscard]] uint32_t RegisterMuteChangeCallback(const std::function<void(bool, void*)>& Callback, void* UserData);
    void UnregisterMuteChangeCallback(uint32_t CallbackID);

protected:
    std::map<uint32_t, std::pair<std::function<void(bool, void*)>, void*>> m_MuteChangeCallbacks;
};

class Action_ConsoleCommand
{
public:
    virtual ~Action_ConsoleCommand() = default;
    virtual void ExecuteConsoleCommand(const std::string& ConsoleCommand, float CommandParameterValue = 0.0f) = 0;
};

class Action_OpenFile
{
public:
    virtual ~Action_OpenFile() = default;
    virtual void OpenFile(const std::filesystem::path& FilePath) = 0;
};

namespace OSActions
{
    std::unique_ptr<Action_Volume> GetVolumeAction();
    std::unique_ptr<Action_Mute> GetMuteAction();
    std::unique_ptr<Action_ConsoleCommand> GetConsoleCommandAction();
    std::unique_ptr<Action_OpenFile> GetOpenFileAction();
}