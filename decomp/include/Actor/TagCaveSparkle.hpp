#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
struct S_TagCaveSparkle_40C;
class TagCaveSparkle;

// 0x4 bytes, as far as is known
struct S_TagCaveSparkle_40C
{
    u8 unk0[0x4];
};

// 0x470 bytes
class TagCaveSparkle : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Sparkle = 1,
    };

    SEAD_RTTI_OVERRIDE(TagCaveSparkle, Actor);
    TagCaveSparkle(ActorParam* param); // 00299574
    ~TagCaveSparkle(); // 0029993C
    virtual void calc(); // 00299458 v1C
    void executeWait(); // 002994D0
    void executeSparkle(); // 00299454

    StateMachine<TagCaveSparkle> mStateMachine; // 40C
    sead::Vector3f unk430; // 430
    sead::Matrix34f mEffectMatrix; // 43C
    bool mHasSparkled; // 46C
    u8 unk46D[0x3];
};
