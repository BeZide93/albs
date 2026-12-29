#include "Actor/Actor.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/S_00725B50.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern ActorMgr* data_00727028;
extern S_00725B50* data_0072702C;

void ObjMediumGanonMagicDark::startAttack()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (!sActorMgr2) return;
    Actor* actor = sActorMgr2->mTable.findById(sActorMgr2->mStageWork->mMagicDarkId);
    ActorMgr* actorMgr = data_00727028;
    ObjMediumGanonMagicDark* manager = sead::DynamicCast<ObjMediumGanonMagicDark>(actor);
    if (manager) {
        actorMgr = (ActorMgr*)manager->mIsAttacking;
        if (!actorMgr) {
            actorMgr = NULL;
            manager->mSpawnedNum = (s32)actorMgr;
            manager->mIsAttacking = 1;
            manager->mActiveNum = (s32)actorMgr;
            manager->mTimer = (s32)actorMgr;
        }
    }
}

void ObjMediumGanonMagicDark::executeAttack()
{
    ActorMgr* isEnabled;
    f32 x;
    s32 timer = mTimer + 1;
    mTimer = timer;
    if (timer == 0x23) {
        mCollider->mIsEnabled = true;
        sCameraMgr->shake(3);
    } else if ((u32)timer > 0x23) {
        f32 maxRadius = mMaxRadius;
        CollisionShapeCylinder* shape = mShape;
        f32 startRadius = maxRadius * 0.1f;
        f32 radius = startRadius + (maxRadius - startRadius) * ((u32)timer >= 0x41 ? 1.0f : ((f32)(u32)timer - 35.0f) / 30.0f);
        shape->mRadius = radius;
        f32 diameter = radius * 2.0f;
        shape->mSize.z = diameter;
        shape->mSize.x = diameter;
        if ((u32)mTimer >= 0x41) {
            isEnabled = sActorMgr;
            if (isEnabled) {
                Actor* parent = isEnabled->mTable.findById(mParentId);
                isEnabled = data_00727028;
                if (((s32)isEnabled & 1) == 0) {
                    isEnabled = (ActorMgr*)__cxa_guard_acquire((s32*)&data_00727028);
                    if (isEnabled) {
                        data_0072702C = (S_00725B50*)data_006F5D5C;
                        isEnabled = (ActorMgr*)&data_00727028;
                    }
                }
                if (parent) {
                    isEnabled = (ActorMgr*)parent->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072702C);
                    if (isEnabled) goto L51;
                }
                parent = NULL;
            L51:;
                if (parent) {
                    isEnabled = (ActorMgr*)(field<s32>(parent, 0x458) - 1);
                    field<s32>(parent, 0x458) = (s32)isEnabled;
                }
            }
            mIsDead = true;
            return;
        }
    }
    isEnabled = (ActorMgr*)mCollider->mIsEnabled;
    if (isEnabled) mShape->update();
}
