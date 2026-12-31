#include "Actor/Enemy/EnemySoldierHit.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

// Fire, a bomb or a strong enough hammer makes the soldier lose the shield.
bool EnemySoldier::onHit(ContactInfo* contact)
{
    s32 param[177];
    sead::Vector3f toHit;
    f32 x;
    s32 angle;
    bool isAccepted;
    f32 m;
    bool hasHitShield = checkShieldHit();
    if (!hasHitShield) {
        if (!mIsShieldHit) {
            if (mHasShield) {
                ColliderAttr* otherAttr = contact->mOtherAttr;
                if (otherAttr) {
                    HitKind hitKind = otherAttr->mHitKind;
                    if (hitKind != cHitKind_Hammer || mLife > otherAttr->mDamage) {
                        if (hitKind == cHitKind_Sword) {
                            s32 swordLevel = sPlayerMgr->getSwordLevel();
                            if (swordLevel != 3) return EnemyBase::onHit(contact);
                        } else if (hitKind >= cHitKind_Sword) {
                            if (hitKind != cHitKind_Hammer && hitKind != cHitKind_Bomb) return EnemyBase::onHit(contact);
                        } else if (hitKind != cHitKind_Fire && hitKind != cHitKind_Rod) {
                            return EnemyBase::onHit(contact);
                        }
                        ColliderAttr* otherAttr2 = contact->mOtherAttr;
                        if (otherAttr2->mHitKind != cHitKind_Rod || otherAttr2->mElement != 2) {
                            mHasShield = false;
                            ActorModel* model = mShield->mModel;
                            ((ActorParam*)param)->mAngleY = 0;
                            ((ActorParam*)param)->mAngleZ = 0;
                            ((ActorParam*)param)->mAngleX = 0;
                            ((ActorParam*)param)->mPlacementType = 0;
                            ((ActorParam*)param)->mParentId = 0;
                            field<s32>(((ActorParam*)param), 0x2C0) = 0;
                            ((ActorParam*)param)->reset();
                            ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMoriblinShield);
                            ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
                            HitKind hitKind2 = contact->mOtherAttr->mHitKind;
                            if (hitKind2 == cHitKind_Fire) {
                                angle = mAngle;
                            } else {
                                if (hitKind2 != cHitKind_Hammer && hitKind2 != cHitKind_Bomb) {
                                    ((ActorParam*)param)->mAngleY = getAngleToPlayer();
                                    goto L58;
                                }
                                toHit = contact->mPosition;
                                toHit.setSub(toHit, mPosition);
                                angle = angleOf(toHit);
                            }
                            ((ActorParam*)param)->mAngleY = angle;
                        L58:;
                            ((ActorParam*)param)->mPosition.x = model->mMatrix.m[0][3];
                            ((ActorParam*)param)->mPosition.y = model->mMatrix.m[1][3];
                            m = model->mMatrix.m[2][3];
                            ((ActorParam*)param)->mArgs[1] = 0;
                            ((ActorParam*)param)->mPosition.z = m;
                            s32 actorId = getActorId();
                            ((ActorParam*)param)->mArgs[2] = actorId == cActorId_EnemySoldierGreat ? 1 : 0;
                            ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
                            if (actorBase) copyMatrix((sead::Matrix34f*)((u8*)actorBase + 0x438), &model->mMatrix);
                            mShield->hide();
                        }
                    }
                }
            }
            return EnemyBase::onHit(contact);
        }
        isAccepted = false;
    } else {
        mHasGuarded = true;
        isAccepted = startReaction(cRT_SmallKnockBack);
        if (isAccepted) isAccepted = true;
    }
    return isAccepted;
}
