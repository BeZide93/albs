#pragma once

#include "Actor/Enemy/EnemyPart.hpp"
#include "Types.hpp"

class ActorModel;
class Collider;
struct S_004FD348;
class Shadow;

// Further models, shadows and shapes of an enemy that has more than one body.
// 0xac bytes, as far as is known
class EnemyParts
{
public:
    EnemyParts() : mModelNum(0), mShadowNum(0), mAttackNum(0), mBodyNum(0) { for (s32 i = 0; i < 7; i++) clear(&mAttacks[i]); for (s32 i = 0; i < 7; i++) clear(&mBodies[i]); }
    bool addModel(ActorModel* model, u8* flags, f32 alpha); // 004FC798
    bool addShadow(Shadow* shadow); // 004FC8D8
    bool addBody(Collider* body); // 004FCF20
    void showModels(bool isShown); // 004FCD5C
    void showShadows(bool isShown); // 004FCDF4
    void enableAttacks(u8 isEnabled); // 004FD038
    void setTiltBackRate(f32 rate); // 004FCEDC
    void clearIceColor(); // 004FD068
    void clearColor(s32 isPulse); // 004FD130
    void setColor(S_004FD348* color, s32 isPulse); // 004FD348
    u8* getColor(s32 index); // 0058ADE0
    static void clear(Collider** collider); // 004FC988
    bool addAttack(Collider* collider); // 004FCE34
    bool removeModel(ActorModel* model); // 004FC994
    void enableBodies(u8 isEnabled); // 004FD238
    bool removeShadow(Shadow* shadow); // 004FCC24

    EnemyPart mModels[7]; // 0
    Shadow* mShadows[7]; // 54
    Collider* mAttacks[7]; // 70
    Collider* mBodies[7]; // 8C
    u8 mModelNum; // A8
    u8 mShadowNum; // A9
    u8 mAttackNum; // AA
    u8 mBodyNum; // AB
};
