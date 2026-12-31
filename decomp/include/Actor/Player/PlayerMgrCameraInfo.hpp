#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerWallInfo;

// What the camera needs to know about the player, collected once a frame by PlayerMgr.
// 0x30 bytes, as far as is known
class PlayerCameraInfo
{
public:
    u8 mKind; // 0
    u8 unk1[0x3];
    sead::Vector3f* mPosition; // 4
    f32 mSpeed; // 8
    s32 mAngle; // C
    sead::Vector3f mCarryMove; // 10
    u16 mFlags; // 1C
    u16 mRoom; // 1E
    PlayerWallInfo* mWallInfo; // 20
    s32 mWallAngle; // 24
    f32 mFloorHeight; // 28
    bool mIsPreWallIn; // 2C
    u8 unk2D[0x3];
};
