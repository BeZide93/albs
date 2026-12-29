#pragma once

#include "Types.hpp"

class ContactInfo;
struct S_00546488;
struct S_00546488_4;

// 0x8 bytes, as far as is known
struct S_00546488
{
    u8 unk0[0x4];
    S_00546488_4* unk4; // 4
};

// 0x74 bytes, as far as is known
struct S_00546488_4
{
    u8 unk0[0x74];
};

void reflectContactWeapon(ContactInfo* contact, s32 hitFlags); // 0014FF9C
