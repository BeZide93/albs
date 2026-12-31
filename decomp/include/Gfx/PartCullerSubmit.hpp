#pragma once

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

class ActorModel;

// One model of which each part is looked at by itself.
// 0x70 bytes, as far as is known
class PartCullingEntry
{
public:
    PartCullingEntry(); // 001B80C0
    ~PartCullingEntry(); // 001B8100

    ModelVisibleRuns mVisibleRuns; // 0
    ModelBounds mBounds; // 8
    s32 mPartNum; // 10
    s32 mPartNumMax; // 14
    bool* mIsPartHidden; // 18
    sead::Matrix34f mMatrix; // 1C
    ActorModel* mModel; // 4C
    sead::CriticalSection mLock; // 50
    u8 unk64[0x8];
    bool mIsUsed; // 6C
    bool mIsReleased; // 6D
    u8 unk6E[0x2];
};
