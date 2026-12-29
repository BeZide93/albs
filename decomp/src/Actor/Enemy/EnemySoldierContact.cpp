#include "Actor/Enemy/EnemySoldierContact.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// The shield does not stop the best sword, nor a boomerang that comes from behind.
bool EnemySoldier::filterShieldContact(ContactInfo* contact)
{
    sead::Vector3f move;
    s32 b14[2];
    if ((u8)mStateMachine.mState != 4 || getAnim() == 0xE || getAnim() == 0xD) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind == cHitKind_Sword) {
                if (sPlayerMgr->getSwordLevel() == 3) return false;
            } else if (hitKind == cHitKind_Boomerang) {
                Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
                Actor* actor2 = sead::DynamicCast<Actor>(actor);
                if (actor2) {
                    move = actor2->mPosition;
                    move.setSub(move, actor2->mPrevPosition);
                    s32 moveAngle = angleOf(move);
                    field<s32>(b14, 0x0) = moveAngle - mAngle;
                    if ((u32)absAngle((s32*)b14) < 0x40000000) return false;
                }
            }
        }
        return true;
    }
    return false;
}

void EnemySoldier::executeAvoidWall()
{
    sead::Vector3f toPlayer;
    s32 b1c;
    s32 b18[2];
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    chaseRate(&mAngle, angleOf(toPlayer), 0xB60B60, 0x2222222, 1.0f);
    s32 angle = mAngle;
    mTargetAngle = angle;
    b1c = angle - mWallAngle;
    if ((u32)absAngle(&b1c) >= 0x40000000 && !walk()) {
        s32 sight = checkPlayer(NULL);
        if (sight == 1) {
            searchPlayer();
            return;
        }
        if (sight == 2) {
            mStateMachine.change(2);
            return;
        }
        if ((mContactFlags.mFlags & 0x78) == 0) {
            mLostFrames = 0;
        } else {
            s32 wallAngle = angleOf(mHitWallNormal);
            field<s32>(b18, 0x0) = angleOf(mVelocity) - wallAngle;
            if ((u32)absAngle((s32*)b18) > 0x78E38E38) mStateMachine.change(cState_AvoidWall);
        }
    } else {
        mStateMachine.change(cState_Charge);
    }
}

bool EnemySoldier::onWeaponContact(ContactInfo* contact)
{
    s32 v3;
    if ((u8)mStateMachine.mState != 6 && onGuardContact(contact) && checkReaction(0, NULL)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}
