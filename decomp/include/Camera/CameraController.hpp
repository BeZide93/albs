#pragma once

#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraController;
class CameraView;
class PlayerCameraInfo;
struct S_00261574;
struct S_C_006D70D8_0;
class TagTowerCamera;

// 0x18 bytes, as far as is known
struct S_C_006D70D8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00261574
{
    PlayerCameraInfo* unk0; // 0
};

// Base of the cameras on the camera stack: calc fills in the view, and it can turn it into a blend from the view before.
// 0x20 bytes, as far as is known
class CameraController
{
public:
    SEAD_RTTI_BASE(CameraController);
    CameraController(s32* id); // 00261574
    virtual void end(); // 002615B8 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void calc(CameraView* view, PlayerCameraInfo* player); // 00261564 v10
    virtual void resume(); // 00261560 v14
    virtual void hold(); // 00261544 v18
    virtual void release(); // 00261548 v1C
    virtual void startRoomScroll(sead::Vector3f* outAt, s32* outAngleY) = 0; // v20
    virtual f32 getDistance(); // 0053A1D8 v24
    virtual void setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView); // 00261550 v28
    virtual void setGanonPosition(sead::Vector3f* position); // 00261558 v2C
    virtual void setVsGanonAddDistance(f32 distance); // 00261554 v30
    virtual void setTowerCamera(TagTowerCamera* towerCamera); // 0026154C v34

    s32 mId; // 4
    s32 mAngleX; // 8
    s32 mAngleY; // C
    sead::Vector3f mBlendAt; // 10
    f32 mBlendRate; // 1C
};
