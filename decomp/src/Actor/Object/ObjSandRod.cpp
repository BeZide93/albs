#include "Actor/Object/ObjSandRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A2A14;
extern s32 data_006A2A18;
extern s32 data_006A2A1C;
extern s32 data_006A2A20;
extern s32 data_006A2A24;
extern s32 data_006A2A28;
extern s32 data_006A2A6C;
extern s32 data_006A2A70;

bool ObjSandRod::onPathContact(ContactInfo* contact)
{
    s32 angleDiff;
    s32 contactAngle;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_ObjSandPillar) {
            s32 material = (u32)(contact->mAttribute & 0x7E0) >> 5;
            if (material != 0x11 && material != 0x12 && material != 0x13) {
                f32 z = contact->mNormal.z;
                f32 x = contact->mNormal.x;
                if (z == 0.0f && x == 0.0f) {
                    contactAngle = 0;
                } else if (!(z >= 0.0f)) {
                    if (!(x >= 0.0f)) {
                        if (!(z <= x)) {
                            contactAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                        } else {
                            contactAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-z >= x)) {
                        contactAngle = atanTable(-z / x) + 0x40000000;
                    } else {
                        contactAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
                    }
                } else if (!(x >= 0.0f)) {
                    if (!(z >= -x)) {
                        contactAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
                    } else {
                        contactAngle = -atanTable(-x / z);
                    }
                } else if (!(z >= x)) {
                    contactAngle = 0x40000000 - atanTable(z / x);
                } else {
                    contactAngle = atanTable(x / z);
                }
                angleDiff = mAngle - contactAngle;
                if ((u32)absAngle(&angleDiff) > 0x40B60B60) {
                    mHasContact = true;
                    sCollisionMgr->mIsCheckStopped = true;
                    actor = (Actor*)1;
                    return (s32)actor;
                }
            }
        }
        return false;
    }
    return (s32)actor;
}

bool ObjSandRod::onGroundContact(ContactInfo* contact)
{
    s32 result;
    u16 attribute = contact->mAttribute;
    if ((lsl(1, attribute & 0x1F) & 0xD80) != 0 && (s32)((u32)(attribute & 0x7E0) >> 5) != 6) {
        result = 0;
    } else {
        mHasContact = true;
        f32 height = contact->mPosition.y;
        s32 materialBits = contact->mAttribute & 0x7E0;
        mContactHeight = height;
        f32 x = mGroundHeight;
        s32 isSand = materialBits == 0xC0 ? 1 : 0;
        if (x < height) {
            mIsSand = isSand;
            if (isSand != 0) mGroundHeight = height;
        }
        f32 minHeight = mMinHeight;
        result = 1;
        f32 maxHeight = mMaxHeight;
        if (minHeight > height) minHeight = height;
        mMinHeight = minHeight;
        if (maxHeight > height) height = maxHeight;
        mMaxHeight = height;
    }
    return result;
}

bool ObjSandRod::filterGround(ContactInfo* contact)
{
    s32 result;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjRockL || actorId == cActorId_ObjRockLDark || actorId == cActorId_MassRockL || actorId == cActorId_MassRockLDark) mIsSand = false;
        if (actorId == cActorId_ObjSandPillar) {
            s32 ownerId = mOwnerId;
            s32 standingId = 0;
            if (ownerId == 0) {
                standingId = sPlayerMgr->getGroundActorId();
            } else {
                Actor* shadowBase = sActorMgr->mTable.findById(ownerId);
                EnemyShadowLink* shadow = sead::DynamicCast<EnemyShadowLink>(shadowBase);
                if (!shadow) {
                    result = 0;
                    return result;
                }
            }
            if (standingId != 0 && standingId == contact->mOtherId) mIsSand = false;
        }
    }
    result = 1;
    return result;
}

void ObjSandRod::calc()
{
    s32* framesToCount;
    for (s32 i = 0; mOldPillarNum > i; i++) {
        s32* frames = &mOldPillarFrames[safeIndex(i, 16)];
        if (*frames <= 0) {
            Actor* actor = sActorMgr->mTable.findById(mOldPillarIds[safeIndex(i, 16)]);
            if (actor) goto L28;
            framesToCount = &mOldPillarFrames[0];
            if ((u32)i >= 16) goto L25;
        } else {
            framesToCount = &mOldPillarFrames[0];
            if ((u32)i >= 16) goto L25;
        }
        framesToCount = &mOldPillarFrames[i];
    L25:;
        (*framesToCount)++;
    L28:;
    }
    mStateMachine.execute();
}

ObjSandRod::ObjSandRod(ActorParam* param)
    : Actor(param)
{
    s32 v = data_006A2A14;
    s32 v2 = data_006A2A18;
    mGroundDelegate.mOwner = this;
    mGroundDelegate.mFunction[0] = v;
    mGroundDelegate.mFunction[1] = v2;
    s32 v3 = data_006A2A1C;
    s32 v4 = data_006A2A20;
    mGroundFilter.mOwner = this;
    mGroundFilter.mFunction[0] = v3;
    mGroundFilter.mFunction[1] = v4;
    s32 v5 = data_006A2A24;
    s32 v6 = data_006A2A28;
    mPathDelegate.mOwner = this;
    mPathDelegate.mFunction[0] = v5;
    mPathDelegate.mFunction[1] = v6;
    mStateMachine.mOwner = NULL;
    unk460.mOwner = NULL;
    s32 v7 = data_006A2A6C;
    s32 v8 = data_006A2A70;
    unk460.mFunction[0] = v7;
    unk460.mFunction[1] = v8;
    mGroundHeight = 0.0f;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mPillarNum = -1;
    mIsLastHalf = false;
    mIsSand = false;
    mIsDestroyRequested = false;
    mNeedleNum = 0;
    mOwnerId = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPillarIds, (void*)&constructActorHandle, 4, 16);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mOldPillarIds, (void*)&constructActorHandle, 4, 16);
    mOldPillarNum = 0;
    mIsLong = param->mFloatArg != 0.0f ? 1 : 0;
    mOwnerId = param->mParentId;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjSandRod::enterWait, &ObjSandRod::executeWait, NULL);
    mStateMachine.registerState(cState_Pillar, "cState_Pillar", &ObjSandRod::enterPillar, &ObjSandRod::executePillar, NULL);
    mStateMachine.registerState(cState_Destroy, "cState_Destroy", &ObjSandRod::enterDestroy, &ObjSandRod::executeDestroy, NULL);
    mStateMachine.change(cState_Wait);
}

ObjSandRod::~ObjSandRod()
{

}
