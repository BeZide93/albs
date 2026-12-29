#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class WorkBlock;
class WorkBuffer;

// 0x8 bytes, as far as is known
class WorkBlock
{
public:
    s32 mAddress; // 0
    s32 mSize; // 4
};

void takeWork(WorkBlock* out, WorkBuffer* buffer, s32 size, s32 alignment); // 003FB500
void func_003FB53C(); // 003FB53C
void makeScreenBillboard(sead::Matrix34f* out, sead::Matrix34f* bone); // 003FB540
void makeWorldViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world); // 003FB5B0
void makeYAxialViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world); // 003FB758
void makeScreenViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* bone); // 003FB904
