#pragma once

#include "Types.hpp"

class CourseInfo;

// 0x76a8 bytes, as far as is known
struct S_005822A0
{
    u8 unk0[0x40];
    CourseInfo* unk40; // 40
    u8 unk44[0x7660];
    s32 unk76A4; // 76A4
};
