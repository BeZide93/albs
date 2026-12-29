#pragma once

#include "Types.hpp"

class ActorParam;
class DungeonMapClip;
class MassRemovedFlags;
struct S_002DFFC0;
struct S_002DFFF4_8;
class StageMassFlags;

// A part of a dungeon's floor that the map shows once the player has been there.
// 0x4 bytes, as far as is known
class DungeonMapClip
{
public:
    DungeonMapClip(); // 002DFF6C

    s16 mFloor; // 0
    s16 mIndex; // 2
};

// 0x2c4 bytes, as far as is known
struct S_002DFFC0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x20];
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x270];
    s32 unk2C0; // 2C0
};

// Which units of the mass actors are gone, for each stage or floor of the course.
// 0xc bytes, as far as is known
class MassRemovedFlags
{
public:
    MassRemovedFlags* construct(); // 002E011C
    void setRemoved(s32 index); // 002DFFF4
    bool isRemoved(s32 index); // 00547B6C
    void initStage(ActorParam* param); // 002E0064

    s32 mStage; // 0
    s32 mStageNum; // 4
    StageMassFlags* mStageFlags; // 8
};

// 0x4 bytes, as far as is known
struct S_002DFFF4_8
{
    s32 unk0; // 0
};

s32 getStageOfFloor(s32 floor); // 002E0024
