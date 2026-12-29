#pragma once

#include "Types.hpp"

class DarkLightFollower;
class LightFollower;
class LightSet;
class LightSlot;
class ModelResource;
namespace sead { class Color4f; }
namespace sead { class Heap; }

// The table of LightTransition, and with it that one's destructor.
// 0x38 bytes, as far as is known
class LightTransition
{
public:
    virtual ~LightTransition(); // 001B7980 v00
    void calc(); // 001B74C0
    void start(s32 frameNum, LightSlot** previousSlots); // 001B7380
    void start(s32 frameNum, LightTransition* previous); // 001B6F24
    void setLightSet(s32 slotIndex, LightSet* lightSet, sead::Color4f* color, sead::Heap* heap); // 001B7660
    void setSlot(s32 slotIndex, LightSet* lightSet, sead::Color4f* color); // 001B78E0
    void setDarkLights(ModelResource* resource, sead::Heap* heap); // 001B7070

    s16 mIndex; // 4
    s16 mEnvIndex; // 6
    LightSlot* mSlots[6]; // 8
    DarkLightFollower* mDarkLights; // 20
    LightFollower* mPlayerLights; // 24
    s32 mFrame; // 28
    s32 mFrameNum; // 2C
    f32 mRate; // 30
    bool mIsActive; // 34
    u8 unk35[0x3];
};
