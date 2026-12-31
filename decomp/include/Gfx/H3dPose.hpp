#pragma once

#include "Types.hpp"

class H3dBuildResult;
class H3dMaterialStates;
class H3dModel;
class H3dModelBufferSizes;
class H3dSkeletonState;
struct S_00566A28;

// 0x28 bytes, as far as is known
struct S_00566A28
{
    s32 unk0; // 0
    u8 unk4[0x18];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

void resetPose(H3dModel* model, H3dSkeletonState* skeleton); // 00566750
void initMaterialStates(H3dBuildResult* out, H3dModel* model, H3dMaterialStates* materials, s32 buffer, s32 commandBuffer, H3dModelBufferSizes* sizes); // 00566A28
