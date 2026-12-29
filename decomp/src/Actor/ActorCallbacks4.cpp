#include "Actor/ActorCallbacks4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks2.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjApple.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraShake.hpp"
#include "Camera/CameraShakeWave.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

extern u16 data_0069BC52[];

u16 getEventFlagIndex(u16 flag)
{
    return data_0069BC52[flag];
}

// The user itself is left out: it may be a Shadow Link.
void hitEnemyWithDalian(ActorBase* actor, s32 frames)
{
    EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
    if (enemyBase) {
        Actor* sAttackItemUser2 = sAttackItemUser;
        if (!sAttackItemUser2) {
            enemyBase->takeDalian(NULL, (f32)(u32)frames);
            return;
        }
        if (sAttackItemUser2 != enemyBase) enemyBase->takeDalian(&sAttackItemUser2->mPosition, (f32)(u32)frames);
    }
}

void hitEnemyWithPotion(ActorBase* actor, s32 frames)
{
    EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
    if (enemyBase) {
        Actor* sAttackItemUser2 = sAttackItemUser;
        if (!sAttackItemUser2) {
            enemyBase->takePotion(sPotionDamage, NULL, (f32)(u32)frames);
            return;
        }
        if (sAttackItemUser2 != enemyBase) enemyBase->takePotion(sPotionDamage, &sAttackItemUser2->mPosition, (f32)(u32)frames);
    }
}

// A TagHolocaustChecker that waits for this enemy sets its flag when no other is left.
void checkEnemiesGone(ActorBase* actor, s32 placementId)
{
    if (actor) {
        s32 actorId = ((Actor*)actor)->getActorId();
        if (actorId != cActorId_TagHolocaustChecker) {
            if (sStageMgr->mLocation.mCourse == cCourse_DungeonHagure) {
                s32 actorId2 = ((Actor*)actor)->getActorId();
                if (actorId2 == cActorId_AreaEventTalk) actor->mFlags |= 2;
            }
        } else {
            u8 linkCount = actor->mLinkCount;
            for (s32 i = 0; i < linkCount; i++) {
                s16 links = actor->mLinks[i * 3];
                if (links > 0 && links == placementId) {
                    TagHolocaustChecker* tagHolocaustChecker = sead::DynamicCast<TagHolocaustChecker>(actor);
                    TagHolocaustChecker* tagHolocaustChecker2 = tagHolocaustChecker ? tagHolocaustChecker : tagHolocaustChecker;
                    if (tagHolocaustChecker2 && tagHolocaustChecker2->mWaitFrames <= 0) sMapMgr->setFlag(actor->mFlagNums[0], actor->mFlagKinds[0], true);
                }
            }
        }
    }
}

void startMedium(EnemyMedium* actor)
{
    s32 sEnemyMediumTypeInfoGuard2 = sEnemyMediumTypeInfoGuard;
    EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actor);
    if (enemyMedium) {
        f32 animFrame = sMediumAnimFrame;
        s32 v = (u8)(u16)enemyMedium->mArgs[1];
        s32 illusion = (u32)v < 4 && (u32)v >= 2 ? v - 2 : -1;
        if ((illusion >> 0x1F) + 1 == 0) {
            enemyMedium->mStartAnimFrame = animFrame;
            enemyMedium->mStateMachine.changeTo(2);
        } else {
            enemyMedium->mStateMachine.changeTo(0x16);
        }
        sEnemyMediumTypeInfoGuard2 = 1;
        sIsMediumFound = sEnemyMediumTypeInfoGuard2;
    }
}

void dropApple(ObjApple* actor, s32 a1)
{
    if (!actor) return;
    s32 actorId = actor->getActorId();
    if (actorId == cActorId_ObjAppleRed || actorId == cActorId_ObjAppleGreen) {
        if (a1 == 0) {
            if ((u8)actor->mStateMachine.mState != 2) return;
        } else if (a1 != 1 || (u8)actor->mStateMachine.mState != 2) {
            return;
        }
        actor->mStateMachine.change(ObjApple::cState_DropAroundTree);
    }
}

bool CameraBase::moveTo(CameraRequest* request, sead::Vector3f* target, CameraParam* param, s32 frames, s32 blendKind, sead::Vector3f* limit)
{
    sead::Vector3f cameraPosition2;
    sead::Vector3f cameraPosition;
    sead::Vector3f limitedPosition;
    sead::Vector3f limitedTarget;
    s32 b4c[2];
    f32* p;
    StereoCameraParam* stereoCameraParam;
    f32 z4;
    f32 x20;
    f32 y;
    bool isStarted;
    f32 x;
    f32 z;
    s32 addAngleX = 0;
    f32 addDistance = 0.0f;
    Event* current = sEventMgr->mCurrent;
    if (current) {
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_Next) {
            CameraMgr* sCameraMgr2 = sCameraMgr;
            addAngleX = sCameraMgr2->mAddAngleX;
            addDistance = sCameraMgr2->mAddDistance;
        }
    }
    f32 distance = mDistance;
    if (!sCameraMgr->mIsNextFocusWaiting) {
        f32 distance4 = mStack->getDistance();
        if (distance4 >= 0.0f) distance = distance4;
    }
    s32 isOverX = 0;
    s32 isOverZ = isOverX;
    if (!(limit->x >= 0.0f) && !(limit->z >= 0.0f)) {
        p = (f32*)b4c;
        field<s32>(b4c, 0x0) = bits(mStereoParam.mLevelDistance);
        stereoCameraParam = &mTargetStereoParam;
        if ((isOverX | isOverZ) != 0) goto L73;
    } else {
        makeVector(&cameraPosition, param->mAngleX, param->mAngleY, param->mDistance);
        cameraPosition.setAdd(cameraPosition, *target);
        limitedPosition = cameraPosition;
        s32 v6 = sMapMgr->limitCamera(&limitedPosition, &cameraPosition2, &cameraPosition2);
        if (v6 == 0) {
            p = (f32*)b4c;
            field<s32>(b4c, 0x0) = bits(mStereoParam.mLevelDistance);
            stereoCameraParam = &mTargetStereoParam;
            if ((isOverX | isOverZ) != 0) goto L73;
        } else {
            f32 x13 = limitedPosition.x - cameraPosition2.x;
            f32 x14 = limit->x;
            if (!(x13 > 0.0f)) x13 = -x13;
            z = limitedPosition.z;
            f32 z2 = cameraPosition2.z;
            if (x13 > x14) isOverX = 1;
            f32 x15 = z - z2;
            f32 z3 = limit->z;
            if (!(x15 > 0.0f)) x15 = -x15;
            if (x15 > z3) {
                isOverZ = 1;
                p = (f32*)b4c;
                field<s32>(b4c, 0x0) = bits(mStereoParam.mLevelDistance);
                stereoCameraParam = &mTargetStereoParam;
                if ((isOverX | isOverZ) != 0) goto L73;
            } else {
                p = (f32*)b4c;
                field<s32>(b4c, 0x0) = bits(mStereoParam.mLevelDistance);
                stereoCameraParam = &mTargetStereoParam;
                if ((isOverX | isOverZ) != 0) goto L73;
            }
        }
    }
    isStarted = mStack->push(request, &mTargetView, target, distance, addDistance, param, stereoCameraParam, p, addAngleX);
    goto L9D;
L73:;
    x20 = target->x;
    y = target->y;
    z4 = target->z;
    limitedTarget.x = x20;
    limitedTarget.y = y;
    limitedTarget.z = z4;
    if (isOverX != 0) limitedTarget.x = limitedPosition.x - cameraPosition2.x + x20;
    if (isOverZ != 0) limitedTarget.z = limitedPosition.z - cameraPosition2.z + z4;
    isStarted = mStack->push(request, &mTargetView, &limitedTarget, distance, addDistance, param, stereoCameraParam, p, addAngleX);
L9D:;
    if (isStarted) {
        mBlendFrames = frames;
        mBlendDuration = frames;
        mBlendKind = blendKind;
        mStartStereoParam = mTargetStereoParam;
        f32 factor = param->mStereoParam.mFactor;
        s32 v10 = field<s32>(param, 0x18);
        mTargetStereoParam.mLevelDistance = param->mStereoParam.mLevelDistance;
        mTargetStereoParam.mFactor = factor;
        field<s32>(this, 0x1D4) = v10;
        if (v10 != 0) {
            field<s32>(this, 0x1D4) = 0;
            mTargetStereoParam.mLevelDistance = field<f32>(b4c, 0x0);
        }
        if (blendKind == 1) {
            mStartView.mAt = mAt;
            mStartView.mPosition = mPosition;
            mStartView.mFovy = mFovy;
        }
        isStarted = true;
    }
    return isStarted;
}

// Gives back what moveTo took; the camera only blends if this request was the last one.
bool CameraBase::release(CameraRequest* request, s32 frames, s32 blendKind)
{
    s32 wasLast[1];
    StereoCameraParam stereoParam;
    CameraView view;
    s32 v = mStack->getPrevView(&view, &stereoParam);
    field<u8>(wasLast, 0x0) = 0;
    bool isRemoved = mStack->remove((bool*)wasLast, request);
    if (isRemoved) {
        if (field<u8>(wasLast, 0x0) != 0) {
            mBlendFrames = frames;
            mBlendDuration = frames;
            mBlendKind = blendKind;
            mTargetStereoParam = stereoParam;
            if (frames == 0 && v != 0) {
                CameraMgr* sCameraMgr2 = sCameraMgr;
                if (field<u8>(sCameraMgr2, 0xE2) == 0) {
                    mTargetView.mPosition = view.mPosition;
                    mTargetView.mAt = view.mAt;
                    mTargetView.mFovy = view.mFovy;
                } else {
                    field<u8>(sCameraMgr2, 0xE2) = 0;
                    mTargetView.mPosition = sCameraMgr2->mView.mPosition;
                    mTargetView.mAt = sCameraMgr2->mView.mAt;
                    mTargetView.mFovy = sCameraMgr2->mView.mFovy;
                }
                sCameraMgr->mIsNextFocusWaiting = false;
                skipBlend();
                mShakenPosition = mPosition;
                mShakenAt = mAt;
            }
            CameraMgr* sCameraMgr3 = sCameraMgr;
            if (sCameraMgr3->mIsNextFocusWaiting && field<u8>(sCameraMgr3, 0xE2) == 0) {
                field<u8>(sCameraMgr3, 0xE2) = 1;
                sCameraMgr3->mView.mPosition = view.mPosition;
                sCameraMgr3->mView.mAt = view.mAt;
                sCameraMgr3->mView.mFovy = view.mFovy;
            }
            if (blendKind == 1) {
                mStartView.mAt = mAt;
                mStartView.mPosition = mPosition;
                mStartView.mFovy = mFovy;
            }
            mBlendsAfterFade = false;
        }
        mShake->stop();
        isRemoved = true;
    }
    return isRemoved;
}
