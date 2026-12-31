#pragma once

#include "Actor/Enemy/SandDiverDelegate.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactDelegate;
class ContactInfo;
class EnemyBase;

// Lets an enemy dive into the sand and come up again, and holds it while a sand pillar comes up below it.
// 0x78 bytes, as far as is known
class SandDiver
{
public:
    SandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius); // 003C30DC
    virtual void onSandPillarStart() = 0; // v00
    virtual void onSandPillarEnd() = 0; // v04
    virtual void onSandPillarHold(); // 003C2804 v08
    bool onHiddenContact(ContactInfo* contact); // 003C26D0
    bool onContact(ContactInfo* contact); // 003C2828
    void rise(s32 duration); // 003C23B8
    void dive(s32 duration); // 003C240C
    void dive(s32 duration, f32 depth); // 003C2464
    void hide(); // 003C2630
    void onRiseEnd(); // 003C24B8
    void onDiveStart(); // 003C2554
    void useNormalContacts(); // 003C2680
    void useHiddenContacts(); // 003C26B8
    void update(); // 003C29D8
    bool collide(sead::Vector3f* velocity); // 003C2D00
    void startInSand(); // 003C2808

    EnemyBase* mOwner; // 4
    sead::Vector3f* mPosition; // 8
    sead::Vector3f mHeldPosition; // C
    SandDiverDelegate mOwnContactDelegate; // 18
    ContactDelegate* mContactDelegate; // 28
    s32 mSandPillarId; // 2C
    SandDiverState mState; // 30
    s32 mLiftDuration; // 34
    s32 mIgnoredActorId; // 38
    Timer mTimer; // 3C
    Timer mLiftTimer; // 48
    f32 mMaxDepth; // 54
    f32 mDepth; // 58
    f32 mRadius; // 5C
    sead::Vector3f mWallOffset; // 60
    f32 mWallRadius; // 6C
    bool mTouchesSandPillar; // 70
    bool mTouchesSand; // 71
    u8 unk72; // 72
    u8 unk73[0x1];
    bool mIsOwnerEnemy; // 74
    u8 unk75; // 75
    bool mIsLiftedOnSandPillar; // 76
    bool mBreaksSandPillars; // 77
};
