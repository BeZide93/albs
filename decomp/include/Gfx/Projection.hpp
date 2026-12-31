#pragma once

#include "Gfx/DevicePosture.hpp"
#include "Gfx/Matrix44f.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_006F4F20_0;
namespace sead { class Projection; }

// 0x1c bytes, as far as is known
struct S_C_006F4F20_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x94 bytes, as far as is known
class sead::Projection
{
public:
    SEAD_RTTI_BASE(sead::Projection);
    virtual void vf08() {} // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 getProjectionType() = 0; // v10
    virtual void doUpdateMatrix(sead::Matrix44f* matrix) = 0; // v14
    virtual void doUpdateDeviceMatrix(sead::Matrix44f* deviceMatrix, sead::Matrix44f* matrix, s32 posture); // 0057D3E0 v18
    sead::Matrix44f* getProjectionMatrix(); // 0057D258
    sead::Matrix44f* getDeviceProjectionMatrix(); // 0057D5C4

    bool mIsDirty; // 4
    bool mIsDeviceDirty; // 5
    u8 unk6[0x2];
    sead::Matrix44f mMatrix; // 8
    sead::Matrix44f mDeviceMatrix; // 48
    DevicePosture mDevicePosture; // 88
    u8 unk89[0x3];
    f32 mDeviceZScale; // 8C
    f32 mDeviceZOffset; // 90
};
