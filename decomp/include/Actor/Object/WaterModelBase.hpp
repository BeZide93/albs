#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x40 bytes, as far as is known
struct S_00242ED4
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    sead::Matrix34f unk10; // 10
};

extern s32 cActorId_MojWaterModel1;
extern s32 cActorId_MojWaterModel2;
extern s32 cActorId_MojWaterModel3;
extern s32 cActorId_MojWaterModel4;
extern s32 cActorId_MojWaterModel6;
extern s32 cActorId_MojWaterModel7;
extern s32 cActorId_MojWaterModel8;
extern sead::Vector3f sMojWaterModel1SplashOffset;
extern sead::Vector3f sMojWaterModel2SplashOffset;
extern sead::Vector3f sMojWaterModel3SplashOffset;
extern sead::Vector3f sMojWaterModel4SplashOffset;
extern sead::Vector3f sMojWaterModel8SplashOffset;
