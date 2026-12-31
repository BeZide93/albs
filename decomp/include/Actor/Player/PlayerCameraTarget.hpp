#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class PlayerCameraInfo;
class PlayerObject;
class PlayerStateMgr;

// The point the camera follows. It stays where it is for mHoldFrames frames.
// 0x34 bytes
class PlayerCameraTarget : public sead::IDisposer
{
public:
    PlayerCameraTarget(PlayerObject* player, PlayerStateMgr* stateMgr); // 002D1348
    ~PlayerCameraTarget(); // 002D13A0
    void reset(); // 002D12B4
    void update(); // 002D12F8
    void getCameraInfo(PlayerCameraInfo* outInfo); // 00546244

    PlayerStateMgr* mStateMgr; // 10
    sead::Vector3f mPosition; // 14
    sead::Vector3f mPrevPosition; // 20
    u8 mKind; // 2C
    u8 mPrevKind; // 2D
    u8 unk2E[0x2];
    s32 mHoldFrames; // 30
};
