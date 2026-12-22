// SPDX-License-Identifier: GPL-2.0-only
// Copyright © mozahzah. All rights reserved.
// Author: mozahzah

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>

#include "OSActions.h"

void OnVolumeChange(float Volume, void* UserData)
{
    std::cout << "Master audio output volume equals " << std::fixed << std::setprecision(2) << Volume << " \n";
}

void OnMuteChange(bool bMute, void* UserData)
{
    if (bMute)
    {
        std::cout << "Muted your master audio output. \n";
    }
    else
    {
        std::cout << "Un-muted your master audio output. \n";
    }
}

int main()
{
    float Volume = 0.0f;
    std::cout << "Set system volume (0.0 to 1.0): \n";
    std::cin >> Volume;
    OSActions::GetVolumeAction().SetVolume(Volume);

    int bMute = 0;
    std::cout << "Set system mute (0 for unmute, 1 for mute): \n";
    std::cin >> bMute;
    OSActions::GetMuteAction().SetMute(bMute ? true : false);

    std::cout << "Test callbacks by changing your system volume and mute value on your desktop or press Enter to end the demo....\n";
    const uint32_t VolumeCallbackID = OSActions::GetVolumeAction().RegisterVolumeChangeCallback(&OnVolumeChange, nullptr);
    const uint32_t MuteCallbackID = OSActions::GetMuteAction().RegisterMuteChangeCallback(&OnMuteChange, nullptr);
    std::cin.ignore();
    std::cin.get();

    std::cout << "IEActions Example finished. View the GitHub Wiki for more." << std::endl;

    OSActions::GetVolumeAction().UnregisterVolumeChangeCallback(VolumeCallbackID);
    OSActions::GetMuteAction().UnregisterMuteChangeCallback(MuteCallbackID);
    
    return 0;
}