#include "Actor/Boss/ObjMediumGanonTridentContact.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool ObjMediumGanonTrident::onSwordContact(ContactInfo* contact)
{
    sead::Vector3f recoilCenter;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Sword) {
        if ((u8)mStateMachine.mState == cState_Parent) {
            Actor* actor = sActorMgr->mTable.findById(mParentId);
            if (actor) {
                f32 centerX = actor->mPosition.x;
                f32 centerY = actor->mPosition.y;
                recoilCenter.z = actor->mPosition.z;
                recoilCenter.x = centerX;
                recoilCenter.y = centerY;
                sPlayerMgr->startSwordRecoil(&recoilCenter, false, 1.0f);
            }
            mRecoilTimer.mDuration = 0xA;
            mRecoilTimer.mRate = 0.1f;
            mRecoilTimer.mTime = 0;
        } else {
            sPlayerMgr->startSwordRecoil(&contact->mPosition, false, 1.0f);
        }
    }
    return true;
}

bool ObjMediumGanonTrident::filterAttack(ContactInfo* contact)
{
    s32 isAccepted;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Sword) {
        Actor* actor = sActorMgr->mTable.findById(mParentId);
        if ((u32)field<s32>(actor, 0xB30) < (u32)field<s32>(actor, 0xB34)) {
            isAccepted = 0;
            return isAccepted;
        }
    }
    isAccepted = 1;
    return isAccepted;
}

void ObjMediumGanonTrident::executeParent()
{
    if (!sActorMgr->mTable.findById(mParentId)) mStateMachine.change(cState_Hide);
}
