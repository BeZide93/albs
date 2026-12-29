#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;
struct S_00151328_1C;
class Shadow;
class ShadowVolume;
namespace sead { class Matrix33f; }

// Round or square shadow that lies on the ground under an actor.
// 0x20 bytes, as far as is known
class Shadow
{
public:
    Shadow(Actor* actor, s32 kind); // 0015137C
    void setVisible(bool isVisible); // 00151148
    void setPosition(sead::Vector3f* position); // 001512B4
    void followActor(); // 001512E8
    void setListKind(s8 kind); // 002C3524
    void setScale(sead::Vector3f* scale); // 00151150
    bool isVisible(); // 00521380
    void updateScale(); // 001511F0
    sead::Matrix33f* editRotation(); // 00151328
    void setRotation(sead::Matrix33f* rotation); // 0015133C
    void updateScale2(); // 00151358

    Actor* mActor; // 0
    sead::Vector3f mOffset; // 4
    sead::Vector3f mScale; // 10
    ShadowVolume* mVolume; // 1C
};

// 0xa4 bytes, as far as is known
struct S_00151328_1C
{
    u8 unk0[0xa0];
    u8 unkA0; // A0
    u8 unkA1[0x3];
};
