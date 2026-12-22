// SPDX-License-Identifier: GPL-2.0-only
// Copyright © Interactive Echoes. All rights reserved.
// Author: mozahzah

#include "OSActions.h"

#include "Implementation/Action_Impl_Win.h"
#include "Implementation/Action_Impl_Apple.h"
#include "Implementation/Action_Impl_Linux.h"

namespace OSActions
{
    Action_Volume& GetVolumeAction()
    {
        static const std::unique_ptr<Action_Volume> Instance =
            []()
            {
#if defined(_WIN32)
                return std::make_unique<Action_Volume_Impl_Win>();
#elif defined(__APPLE__)
                return std::make_unique<Action_Volume_Impl_Apple>();
#elif defined(__linux__)
                return std::make_unique<Action_Volume_Impl_Linux>();
#endif
            }();
        return *Instance;
    }

    Action_Mute& GetMuteAction()
    {
        static const std::unique_ptr<Action_Mute> Instance =
            []()
            {
#if defined(_WIN32)
                return std::make_unique<Action_Mute_Impl_Win>();
#elif defined(__APPLE__)
                return std::make_unique<Action_Mute_Impl_Apple>();
#elif defined(__linux__)
                return std::make_unique<Action_Mute_Impl_Linux>();
#endif
            }();
        return *Instance;
    }

    Action_ConsoleCommand& GetConsoleCommandAction()
    {
        static const std::unique_ptr<Action_ConsoleCommand> Instance =
            []()
            {
#if defined(_WIN32)
                return std::make_unique<Action_ConsoleCommand_Impl_Win>();
#elif defined(__APPLE__)
                return std::make_unique<Action_ConsoleCommand_Impl_Apple>();
#elif defined(__linux__)
                return std::make_unique<Action_ConsoleCommand_Impl_Linux>();
#endif
            }();
        return *Instance;
    }

    Action_OpenFile& GetOpenFileAction()
    {
        static const std::unique_ptr<Action_OpenFile> Instance =
            []()
            {
#if defined(_WIN32)
                return std::make_unique<Action_OpenFile_Impl_Win>();
#elif defined(__APPLE__)
                return std::make_unique<Action_OpenFile_Impl_Apple>();
#elif defined(__linux__)
                return std::make_unique<Action_OpenFile_Impl_Linux>();
#endif
            }();
        return *Instance;
    }
}

uint32_t Action_Volume::RegisterVolumeChangeCallback(const std::function<void(float, void*)>& Callback, void* UserData)
{
    const uint32_t CallbackID = std::rand();
    m_VolumeChangeCallbacks.emplace(CallbackID, std::make_pair(Callback, UserData));
    return CallbackID;
}

void Action_Volume::UnregisterVolumeChangeCallback(uint32_t CallbackID)
{
    m_VolumeChangeCallbacks.erase(CallbackID);
}

uint32_t Action_Mute::RegisterMuteChangeCallback(const std::function<void(bool, void*)>& Callback, void* UserData)
{
    const uint32_t CallbackID = std::rand();
    m_MuteChangeCallbacks.emplace(CallbackID, std::make_pair(Callback, UserData));
    return CallbackID;
}

void Action_Mute::UnregisterMuteChangeCallback(uint32_t CallbackID)
{
    m_MuteChangeCallbacks.erase(CallbackID);
}
