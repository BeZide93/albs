#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00438078_94;
struct S_00438078_94_0;
struct S_00438078_98;
struct S_00438078_98_0;

// 0x64 bytes, as far as is known
struct S_00438078_94_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x64 bytes, as far as is known
struct S_00438078_98_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_00438078_94
{
    S_00438078_94_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00438078_98
{
    S_00438078_98_0* unk0; // 0
};

void formatCollectNameLabel(sead::BufferedSafeString* label, s32 icon); // 004267DC
void formatCollectInstructionLabel(sead::BufferedSafeString* label, s32 icon); // 00426EFC

extern sead::SafeString sCollectTutorialLayoutName;
extern sead::SafeString sCollectTutorialNamePaneName;
extern sead::SafeString sCollectTutorialInstructionPaneName;
