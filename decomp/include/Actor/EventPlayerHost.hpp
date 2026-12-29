#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorModel;
class Animator;
class EventPlayerArg;
class EventPlayerHost;
struct S_00543FE4;
struct S_00543FE4_24;

// 0x168 bytes, as far as is known
struct S_00543FE4
{
    u8 unk0[0x24];
    S_00543FE4_24* unk24; // 24
    u8 unk28[0x13c];
    s32 unk164; // 164
};

// 0x18 bytes, as far as is known
struct S_00543FE4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// What an event player asks of the actor that it belongs to, and the one-shot events (effect and sound) that many actors play.
// 0x4 bytes, as far as is known
class EventPlayerHost
{
public:
    virtual f32* getJointMatrix(const char* name); // 00544010 v00
    virtual s32 sf04() { return 0; } // never called: not in the game, v04
    virtual s32 sf08() { return 0; } // never called: not in the game, v08
    virtual s32 sf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 sf10() { return 0; } // never called: not in the game, v10
    virtual s32 sf14() { return 0; } // never called: not in the game, v14
    virtual s32 sf18() { return 0; } // never called: not in the game, v18
    virtual s32 sf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 sf20() { return 0; } // never called: not in the game, v20
    virtual sead::SafeString* getEventPlayerName(); // 00544004 v24
    virtual f32* getMatrix(); // 00544088 v28
    virtual sead::Vector3f* getScale(); // 00543FE4 v2C
    virtual void playBreak(); // 002C42D0 v30
    virtual s32 playValley(); // 002C42E0 v34
    virtual void playWaterFall(); // 002C4338 v38
    virtual void playLavaFall(); // 002C4308 v3C
    virtual s32 playIceBreak(); // 002C42F8 v40
    virtual s32 playHammerBreak(); // 002C4368 v44
    virtual void playOnSw0(); // 002C4318 v48
    virtual void playOnSw1(); // 002C4328 v4C
    virtual void playOffSw0(); // 002C4348 v50
    virtual void playOffSw1(); // 002C4358 v54
    virtual s32 sf58(s32 a1); // 002C42F0 v58
    void createEventPlayer(Actor* actor); // 002C40E4
    void changeModel(ActorModel* model, Animator* animator, StateMachineBase* stateMachine); // 002C425C
    void createEventPlayerFromArg(EventPlayerArg* arg, Actor* actor); // 002C41BC
    void setEffectClipped(bool isClipped); // 002C424C

};

extern sead::SafeString sEmptyString;
