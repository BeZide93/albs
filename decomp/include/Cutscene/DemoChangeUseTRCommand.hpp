#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoChangeUseTRCommand;
class DemoMgr;
struct S_0055DA5C;

// 0x1418 bytes, as far as is known
struct S_0055DA5C
{
    u8 unk0[0x1418];
};

// Says whether an actor follows the node that its animation moves, at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoChangeUseTRCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055DA5C v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    bool mFollowsTransNode; // 10
    u8 unk11[0x3];
};
