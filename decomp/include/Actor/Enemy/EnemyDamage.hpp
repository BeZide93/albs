#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class HitInfo;

// A hit that an enemy has taken, ready for its reaction.
// 0x44 bytes, as far as is known
class EnemyDamage
{
public:
    EnemyDamage(); // 004F5520
    void clear(); // 004F5494
    sead::Vector3f* getPosition(); // 0058A378
    void set(HitInfo* hit, sead::Vector3f* direction, s32 damage, f32 effectHeight, s32 angle); // 004F5390
    bool isFromBehind(s32 degrees); // 0058A204
    bool isFire(); // 0058A3E0

    sead::Vector3f mPosition; // 0
    sead::Vector3f mDirection; // C
    sead::Vector3f mAttackDirection; // 18
    s8 mKind; // 24
    u8 mElement; // 25
    u8 unk26; // 26
    u8 mDamage; // 27
    u8 mSwordKind; // 28
    u8 mSwordLevel; // 29
    u8 unk2A; // 2A
    u8 unk2B[0x1];
    f32 mEffectHeight; // 2C
    s32 mAttackerId; // 30
    s32 mAngle; // 34
    sead::Vector3f mAttackerPosition; // 38
};
