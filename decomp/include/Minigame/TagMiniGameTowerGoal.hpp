#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
struct S_0038FC20;
struct S_TagMiniGameTowerGoal_40C;
struct S_TagMiniGameTowerGoal_430;
class TagMiniGameTowerGoal;

// 0x4 bytes, as far as is known
struct S_TagMiniGameTowerGoal_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_TagMiniGameTowerGoal_430
{
    u8 unk0[0x4];
};

// 0x2a bytes, as far as is known
struct S_0038FC20
{
    u8 unk0[0x28];
    s16 unk28; // 28
};

// Ends the tower minigame when its flag is set and lets rupees rain down on the player.
// 0x438 bytes
class TagMiniGameTowerGoal : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Finish = 1,
        cState_Rupee = 2,
    };

    SEAD_RTTI_OVERRIDE(TagMiniGameTowerGoal, Actor);
    TagMiniGameTowerGoal(ActorParam* param); // 0038FC20
    ~TagMiniGameTowerGoal(); // 00390094
    virtual void calc(); // 0038FB0C v1C
    void enterWait(); // 0038FADC
    void executeWait(); // 0038FB94
    void enterFinish(); // 0038FAF4
    void executeFinish(); // 0038F978
    void enterRupee(); // 0038FAE8
    void executeRupee(); // 0038F6DC

    StateMachine<TagMiniGameTowerGoal> mStateMachine; // 40C
    s32 mFrames; // 430
    s32 mRupeesLeft; // 434
};
