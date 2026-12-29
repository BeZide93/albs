#pragma once

#include "Actor/Player/PlayerCollidersDelegate.hpp"
#include "Actor/Player/PlayerTarget.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ColliderAttr;
class ContactInfo;
class HitAttr;
class PlayerObject;

// What of the player can be hit and what they push away: the body, the shield, and the space in front of them.
// 0x5d4 bytes
class PlayerColliders : public sead::IDisposer
{
public:
    PlayerColliders(PlayerObject* player); // 003623F8
    ~PlayerColliders(); // 00362808
    bool onBodyContact(ContactInfo* contact); // 00361B04
    bool onShieldContact(ContactInfo* contact); // 00361BEC
    bool onTargetContact(ContactInfo* contact); // 00361FA4
    bool filterShieldContact(ContactInfo* contact); // 00362198
    bool onMoveContact(ContactInfo* contact); // 003623E8
    void prepareCourse(); // 003619F4
    void update(); // 00361C34
    bool checkShieldHit(); // 00361910
    bool checkBodyHit(bool checksGroundBody, bool checksModelBody); // 003617B0
    bool findTargets(); // 00361A20
    bool checkMoveContact(); // 00362104

    PlayerObject* mPlayer; // 10
    sead::Vector3f* mPosition; // 14
    s32* mAngle; // 18
    CollisionShapeSphere mBodyShape; // 1C
    CollisionShapeSphere mBodyCheckShape; // 78
    CollisionShapeSphere mTargetShape; // D4
    CollisionShapeSphere mMoveCheckShape; // 130
    CollisionShapeCylinder mShieldShape; // 18C
    CollisionShapeCylinder mMoveShape; // 1F8
    Collider mBodyCollider; // 264
    Collider mMoveCollider; // 2C8
    PlayerCollidersDelegate mBodyDelegate; // 32C
    u8 unk33C[0x3];
    bool mIsHit; // 33F
    sead::Vector3f mHitPosition; // 340
    s32 mAttackerId; // 34C
    ColliderAttr* mHitAttr; // 350
    sead::Vector3f mHitCorrection; // 354
    sead::Vector3f mAttackDirection; // 360
    u16 mHitAttribute; // 36C
    u8 unk36E[0x2];
    s32 mHitCodes; // 370
    PlayerCollidersDelegate mTargetDelegate; // 374
    PlayerCollidersDelegate mMoveDelegate; // 384
    sead::PtrArray<PlayerTarget> mTargets; // 394
    PlayerTarget* mFreeTarget; // 3A0
    PlayerTarget* mTargetBufferStart; // 3A4
    PlayerTarget mTargetBuffer[32]; // 3A8
    void* mTargetPtrs[32]; // 528
    PlayerCollidersDelegate mShieldDelegate; // 5A8
    PlayerCollidersDelegate mShieldFilterDelegate; // 5B8
    HitAttr* mShieldHitAttr; // 5C8
    HitAttr* mBodyHitAttr; // 5CC
    bool mIsGroundBody; // 5D0
    bool mHasHardHit; // 5D1
    bool mHasMoveContact; // 5D2
    u8 unk5D3[0x1];
};
