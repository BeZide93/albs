#pragma once

#include "Gfx/DepthRange.hpp"
#include "Types.hpp"

class LightCommands;
class RenderDefaults;
class RenderEnvironmentArg;
class RenderEnvironmentCamera;
class RenderFog;
class RenderLightSet;

// What the graphics library needs of the scene: cameras, sets of lights and fogs, each by number.
// 0x68 bytes, as far as is known
class RenderEnvironment
{
public:
    void initialize(void* buffer, RenderEnvironmentArg* arg); // 003F9B70

    RenderLightSet* mLightSets; // 0
    s32 mLightSetNum; // 4
    RenderFog* mFogs; // 8
    s32 mFogNum; // C
    u8 unk10[0x30];
    RenderEnvironmentCamera* mCameras; // 40
    s32 mCameraNum; // 44
    u8 unk48[0x8];
    DepthRange mDepthRange; // 50
    RenderDefaults* mDefaults; // 60
    LightCommands* mLightCommands; // 64
};
