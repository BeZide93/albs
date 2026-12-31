#pragma once

#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Types.hpp"

class ActorBase;
class BlackShueyesBallGroup;
class BlackShueyesFirePillarFilter;
struct S_C_006E36C8_4;

// 0xcc bytes, as far as is known
struct S_C_006E36C8_4
{
    u8 unk0[0x34];
    BlackShueyesBallFormation unk34; // 34
    u8 unkA4[0x24];
    s32 unkC8; // C8
};

// Finds the fire pillars that stand in the triangle between the three balls, or touch it.
// 0x8 bytes, as far as is known
class BlackShueyesFirePillarFilter
{
public:
    virtual bool isMatch(ActorBase* actor); // 00358FB8 v00

    BlackShueyesBallGroup* mBallGroup; // 4
};
