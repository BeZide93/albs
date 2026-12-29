#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class EventPlayerArg;
class EventPlayerHost;
class GetItemParam;
class PlayerModelResources;
struct S_001E1EA8;
struct S_001E1EA8_0;

// 0x2c bytes, as far as is known
struct S_001E1EA8_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// What an event player is made from: the name of its events and where the effects and sounds play.
// 0x24 bytes, as far as is known
class EventPlayerArg
{
public:
    EventPlayerArg(const char* name, EventPlayerHost* host); // 003529A0

    const char* mName; // 0
    EventPlayerHost* mHost; // 4
    sead::Matrix34f* mMatrix; // 8
    sead::Vector3f* mPosition; // C
    sead::Vector3f* mScale; // 10
    s32 mActionSlotNum; // 14
    s32 mVariation; // 18
    s32 mMaterial; // 1C
    sead::IDisposer* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001E1EA8
{
    S_001E1EA8_0* unk0; // 0
};

GetItemParam* createGetItemParams(GetItemParam* params, PlayerModelResources* resources, u8* byaml); // 003A56A8
