#include "Actor/Boss/EnemyDegTailSegment.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/EnemyDegTail.hpp"
#include "Actor/Boss/EnemyDegTailBossEvent.hpp"
#include "Actor/Boss/EnemyDegTailDelegate.hpp"
#include "Actor/Boss/EnemyDegTailStates.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays11.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

s64 func_004FC244(void*, void*, s32, s32, s32);
extern s32 data_00695CE0;
extern s32 data_00695CE4;
extern u8 data_00695CE8[];
extern s32 data_00695CF0;
extern s32 data_00695CF4;
extern s32 data_00695D70;
extern s32 data_00695D74;
extern s32 data_00695D78;
extern s32 data_00695D7C;
extern s32 data_00695D80;
extern s32 data_00695D84;
extern u8 data_00695D90[];
extern s32 data_00695D94;
extern f32 sEnemyDegTailBodySpacings[3];
extern f32 sEnemyDegTailTailSpacings[3];

void EnemyDegTail::createSegments()
{
    s32 b1110;
    AnimRequest animRequest2;
    AnimRequest animRequest;
    s32 r10;
    s32 r9;
    s32 v12;
    s32 v26;
    sead::Heap* heap2;
    f32 y;
    s32 v9;
    f32 z;
    mSegmentHitAttr = getHitAttr(2);
    s32 i = 0;
    mTailHitAttr = getHitAttr(1);
    f32 x = 1.0f;
    getActorId();
    mModelHeap.create(false);
    mAnimHeap.create(false);
    mMaterialAnimHeap.create(false);
    sead::Heap* heap = mModelHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    while (i != 4) {
        EnemyDegTailSegment* enemyDegTailSegment = &mSegments[i];
        y = mPosition.y;
        f32 x14 = mPosition.x;
        enemyDegTailSegment->mPosition.z = mPosition.z;
        enemyDegTailSegment->mPosition.y = y;
        enemyDegTailSegment->mPosition.x = x14;
        enemyDegTailSegment->mAngle = mAngle;
        enemyDegTailSegment->mShakeSize = 0.0f;
        enemyDegTailSegment->mShakeFrames = 0;
        enemyDegTailSegment->mIsExploding = false;
        enemyDegTailSegment->mHasExploded = false;
        if (i != 3) {
            enemyDegTailSegment->mScale.x = x;
            enemyDegTailSegment->mScale.y = x;
            enemyDegTailSegment->mScale.z = x;
            enemyDegTailSegment->mShakeScale = x;
            v9 = findModelIndex(0, sEnemyDegTailModelNames[1]);
        } else {
            enemyDegTailSegment->mScale.x = 1.0f;
            enemyDegTailSegment->mScale.y = 1.0f;
            enemyDegTailSegment->mScale.z = 1.0f;
            enemyDegTailSegment->mShakeScale = 1.0f;
            v9 = findModelIndex(0, sEnemyDegTailModelNames[2]);
        }
        f32 x23 = enemyDegTailSegment->mScale.x;
        f32 y2 = enemyDegTailSegment->mScale.y;
        z = enemyDegTailSegment->mScale.z;
        ActorModel* actorModel = createActorModel(mProfile, sEnemyDegTailParam.mModelFlags, sEnemyDegTailParam.mModelIndex, v9, 0, 0);
        enemyDegTailSegment->mModel = actorModel;
        actorModel->mFlags |= 0x40000000;
        actorModel->mScale.x = x23;
        actorModel->mScale.y = y2;
        actorModel->mScale.z = z;
        sead::Heap* heap3 = mAnimHeap.mHeap;
        if (!heap3) {
            v12 = 1;
        } else {
            v12 = (s32)sHeapMgr->setCurrentHeap(heap3);
        }
        sead::Heap* heap4 = (sead::Heap*)v12;
        enemyDegTailSegment->mAnimator = new Animator(7, sEmptyString, 1);
        for (s32 j = 0; j < 7; j++) {
            ModelResource* modelResources = mProfile->mModelResources[0];
            Animator* animator7 = enemyDegTailSegment->mAnimator;
            if (i != 3) {
                animator7->loadResource_00169688(j, sEnemyDegTailBody2AnimNames[j], modelResources);
            } else {
                animator7->loadResource_00169688(j, sEnemyDegTailBody3AnimNames[j], modelResources);
            }
            enemyDegTailSegment->mAnimator->bind(j, enemyDegTailSegment->mModel);
        }
        enemyDegTailSegment->mAnimator->createBuffers(-1, -1, NULL);
        animRequest.mTrackNumMax = 3;
        animRequest.mBlendFrames = 0xA;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mTrackNum = 0;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        r10 |= 0xFF;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest, 0x20) = r10;
        enemyDegTailSegment->mAnimator->play(&animRequest);
        AnimTrack* tracks = enemyDegTailSegment->mAnimator->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        if ((u32)(s32)heap4 != (u32)1) sHeapMgr->setCurrentHeap(heap4);
        sead::Heap* heap6 = mMaterialAnimHeap.mHeap;
        if (!heap6) {
            v26 = 1;
        } else {
            v26 = (s32)sHeapMgr->setCurrentHeap(heap6);
        }
        sead::Heap* heap7 = (sead::Heap*)v26;
        enemyDegTailSegment->mMaterialAnimator = new Animator(2, sEmptyString, 1);
        for (s32 k = 0; k < 2; k++) {
            ModelResource* modelResources2 = mProfile->mModelResources[0];
            Animator* materialAnimator = enemyDegTailSegment->mMaterialAnimator;
            if (i != 3) {
                materialAnimator->loadResource(k, sEnemyDegTailBody2MaterialAnimNames[k], modelResources2);
            } else {
                materialAnimator->loadResource(k, sEnemyDegTailBody3MaterialAnimNames[k], modelResources2);
            }
            enemyDegTailSegment->mMaterialAnimator->bind(k, enemyDegTailSegment->mModel);
        }
        if ((u32)(s32)heap7 != (u32)1) sHeapMgr->setCurrentHeap(heap7);
        enemyDegTailSegment->mMaterialAnimator->createBuffers(-1, -1, NULL);
        animRequest2.mTracks = &animRequest2.mTrackBuffer[0];
        animRequest2.mBlendFrames = 0xA;
        animRequest2.mTrackNumMax = 3;
        animRequest2.mKeepsPrevMoving = false;
        animRequest2.mTrackBuffer[0].mAnim = 0;
        animRequest2.mTrackNum = 1;
        animRequest2.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest2.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest2.mTrackBuffer[0].mEndFrame = -1.0f;
        r9 |= 0xFF;
        animRequest2.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest2, 0x20) = r9;
        enemyDegTailSegment->mMaterialAnimator->play(&animRequest2);
        AnimTrack* tracks2 = enemyDegTailSegment->mMaterialAnimator->mTracks;
        if (tracks2->mFrame != 0.0f) {
            tracks2->mFrame = 0.0f;
            tracks2->mIsFrameSet = true;
        }
        x *= 0.7f;
        enemyDegTailSegment->mMaterialAnimator->mTracks->mSpeed = 0.0f;
        enemyDegTailSegment->mCollider = new Collider();
        void* p4 = operator new(16);
        if (p4) {
            field<s32>(p4, 0x4) = 0;
            copy<2>((u8*)p4 + 0x8, (void*)data_00695D90);
            field<f32>(p4, 0x0) = 1.0218728e-38f;
        }
        enemyDegTailSegment->mCollideDelegate = (EnemyDegTailDelegate*)p4;
        void* p5 = operator new(16);
        if (p5) {
            field<s32>(p5, 0x4) = 0;
            s32 v43 = data_00695D94;
            field<s32>(p5, 0x8) = (s32&)data_00695D90;
            field<s32>(p5, 0xC) = v43;
            field<f32>(p5, 0x0) = 1.0218728e-38f;
        }
        enemyDegTailSegment->mHitDelegate = (EnemyDegTailDelegate*)p5;
        CollisionShape* collisionShape = createShape(0);
        enemyDegTailSegment->mHitShape = collisionShape;
        enemyDegTailSegment->mShape = collisionShape;
        if (collisionShape) collisionShape->mFlags |= 0x140000;
        enemyDegTailSegment->mShape->update();
        enemyDegTailSegment->mHitShape->update();
        EnemyDegTailDelegate* collideDelegate = enemyDegTailSegment->mCollideDelegate;
        s32 v49 = data_00695D70;
        s32 v50 = data_00695D74;
        collideDelegate->mOwner = this;
        collideDelegate->mFunction[0] = v49;
        collideDelegate->mFunction[1] = v50;
        b1110 = mId;
        s16 room = mRoom;
        EnemyDegTailDelegate* enemyDegTailDelegate = enemyDegTailSegment->mCollideDelegate;
        if (i != 3) {
            initCollider(enemyDegTailSegment->mCollider, enemyDegTailSegment->mShape, mSegmentHitAttr, &b1110, room, (ContactDelegate*)enemyDegTailDelegate, 0xFFFF);
            CollisionShape* shape = enemyDegTailSegment->mShape;
            shape->mFlags |= 8;
            enemyDegTailSegment->mHitShape->mAttribute = 0xE0;
            EnemyDegTailDelegate* hitDelegate = enemyDegTailSegment->mHitDelegate;
            s32 v53 = data_00695D80;
            s32 v54 = data_00695D84;
            hitDelegate->mOwner = this;
            hitDelegate->mFunction[0] = v53;
            hitDelegate->mFunction[1] = v54;
        } else {
            initCollider(enemyDegTailSegment->mCollider, enemyDegTailSegment->mShape, mTailHitAttr, &b1110, room, (ContactDelegate*)enemyDegTailDelegate, 0xFFFF);
            CollisionShape* shape2 = enemyDegTailSegment->mShape;
            shape2->mFlags |= 8;
            EnemyDegTailDelegate* hitDelegate2 = enemyDegTailSegment->mHitDelegate;
            s32 v57 = data_00695D78;
            s32 v58 = data_00695D7C;
            hitDelegate2->mOwner = this;
            hitDelegate2->mFunction[0] = v57;
            hitDelegate2->mFunction[1] = v58;
        }
        addModel(enemyDegTailSegment->mModel, 0xB, -1.0f);
        mParts.addAttack(enemyDegTailSegment->mCollider);
        i++;
    }
    sead::Heap* heap9 = heap2;
    if ((u32)(s32)heap9 != (u32)1) sHeapMgr->setCurrentHeap(heap9);
    s32 m = 0;
    do {
        f32 y3 = mPosition.y;
        f32 z2 = mPosition.z;
        EnemyDegTailTrailPoint* enemyDegTailTrailPoint = &mTrail[m];
        m++;
        enemyDegTailTrailPoint->mPosition.x = mPosition.x;
        enemyDegTailTrailPoint->mPosition.y = y3;
        enemyDegTailTrailPoint->mPosition.z = z2;
        enemyDegTailTrailPoint->mAngle = mAngle;
    } while (m != 0x64);
}

bool EnemyDegTail::onSegmentHit(ContactInfo* contact)
{
    bool v = mHit->add(mSegmentHitAttr, contact);
    if (v) v = true;
    return v;
}

void EnemyDegTail::checkSegmentHits()
{
    HitQuery hitQuery;
    s64 q1;
    s64 q2;
    s8 state = mStateMachine.mState;
    if (state != 3 && state != 4 && state != 6 && mHit->mKindMask == 0 && (mEnemyFlags & 128) != 0) {
        s32 i = 0;
        s32 v = i;
        s32 v2 = i;
        do {
            EnemyDegTailSegment* segment = &mSegments[i];
            f32 hitShape = flt((s32)segment->mHitShape);
            f32 hitDelegate = flt((s32)segment->mHitDelegate);
            hitQuery.mCorrection = (sead::Vector3f*)v2;
            hitQuery.mContactDelegate = (ContactDelegate*)v2;
            hitQuery.mFilterDelegate = (ContactDelegate*)v2;
            hitQuery.mRoom = -1;
            hitQuery.mOwnerId = v2;
            hitQuery.mCodeMask = 0xFF;
            hitQuery.mHitAttr = (HitAttr*)v2;
            hitQuery.mShape = (CollisionShape*)v2;
            hitQuery.unk20 = v2;
            s32 id = mId;
            if (i == 3) v = 1;
            hitQuery.mOwnerId = id;
            (f32&)hitQuery.mContactDelegate = hitDelegate;
            (f32&)hitQuery.mShape = hitShape;
            hitQuery.mRoom = (u16)mRoom;
            hitQuery.mHitAttr = v == 0 ? mSegmentHitAttr : mTailHitAttr;
            sCollisionMgr->checkHitInRoom(&hitQuery, mBodyMask);
            HitInfo* r1 = mHit;
            if (r1->mKindMask != 0) {
                HitKind kind = r1->mKind;
                if (kind != cHitKind_HookShot && kind != cHitKind_Boomerang) {
                    if (i == 3) {
                        if (mHitCooldown != 0) goto L10E;
                        u16 damage = r1->mDamage;
                        if (damage == 0) goto L10E;
                        f32 damageRate3 = getDamageRate(r1);
                        setLife(mLife - (u16)toUInt(damageRate3 * (f32)(u32)damage));
                        mBodyShape->mAttribute = v2;
                        showHit(mHit, 8, 1, 1);
                        mHitCooldown = 8;
                        mBodyShape->mAttribute = 0xE0;
                        mStateMachine.change(cState_Reaction);
                        if (mLife > 0) {
                            playSE(sead::SafeString("SE_DegTail_V_DAMAGE"), NULL);
                        } else {
                            playSE(sead::SafeString("SE_DegTail_V_DIE"), NULL);
                        }
                        stopReflectSounds();
                        goto L10E;
                    }
                    if (kind == cHitKind_Sword) {
                        if (segment->mShakeSize != 0.0f) goto L10E;
                        segment->mShakeSize = 0.12f;
                        segment->mShakeFrames = 0xA;
                        sPlayerMgr->startSwordRecoil(&segment->mPosition, false, 0.7f);
                        ::playReflectSound(mHit->mKind, this, &segment->mPosition, 0);
                        q1 = func_004FC244(this, mHit, 8, 1, 1);
                        r1 = (HitInfo*)(s32)(q1 >> 32);
                        goto L10E;
                    }
                    if (kind != cHitKind_ShockWave) {
                        if (kind == cHitKind_Net) {
                            if (segment->mShakeSize != 0.0f) goto L10E;
                            segment->mShakeSize = 0.12f;
                            segment->mShakeFrames = 0xA;
                            sPlayerMgr->startNetRecoil(&segment->mPosition, 0.7f);
                            ::playReflectSound(mHit->mKind, this, &segment->mPosition, 0);
                            q2 = func_004FC244(this, mHit, 8, 1, 1);
                            r1 = (HitInfo*)(s32)(q2 >> 32);
                            goto L10E;
                        }
                        if (kind != cHitKind_Bomb) {
                            if (segment->mShakeSize != 0.0f) goto L10E;
                            goto L60;
                        }
                    }
                    if (mHitCooldown != 0 || (u8)mStateMachine.mState != cState_Move) goto L10E;
                    segment->mShakeSize = 0.12f;
                    segment->mShakeFrames = 0xA;
                    mIsShortStun = true;
                    playSE(sead::SafeString("SE_DegTail_DRIVE_UP_S"), NULL);
                    mStateMachine.change(cState_Stun);
                    goto L10E;
                }
                if (segment->mShakeSize != 0.0f) goto L10E;
            L60:;
                segment->mShakeSize = 0.12f;
                segment->mShakeFrames = 0xA;
            }
        L10E:;
            i++;
        } while (i != 4);
    }
}

void EnemyDegTail::executeEventEnd()
{
    if (mBossEvent.updateEntry()) {
        if (mHasEventFlag && !isFlagOn(0)) setFlag(0, true);
        mStateMachine.change(cState_Move);
    }
}

void EnemyDegTail::enterMove()
{
    mVelocity.y = 0.0f;
    if (mSpeedLevel == 0) {
        playPartAnims(0);
        return;
    }
    playPartAnims(1);
}

void EnemyDegTail::enterRoll()
{
    mHasLanded = false;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void EnemyDegTail::enterStun()
{
    if (!mIsShortStun) {
        mStunStateTimer.mDuration = 0xC8;
        mStunStateTimer.mRate = 0.005f;
        mStunStateTimer.mTime = 0;
        mVelocity.y = 0.8f;
    } else {
        mStunStateTimer.mDuration = 0x41;
        mStunStateTimer.mRate = 0.015384615f;
        mStunStateTimer.mTime = 0;
        mVelocity.y = 0.4f;
        s32 i = 0;
        do {
            s32 v = i * 9;
            i++;
            field<f32>(field<s32>(field<s32>(this, v * 8 + 0xA20), 0x14), 0x10) = 0.0f;
        } while (i != 4);
    }
    s32 j = 0;
    disableAttack();
    while (j != 4) {
        s32 v4 = j * 9;
        j++;
        s32 v5 = (s32)((u8*)this + v4 * 8 + 0xA10);
        field<u16>(field<s32>(v5, 0x34), 0x30) = 0;
        field<u8>(field<s32>(v5, 0x34), 0x22) = -1;
    }
    mSpacingRate = 0.73f;
    mHasLanded = false;
    mShakeSize = 0.0f;
    mShakeTimer.mDuration = 0;
    mShakeTimer.mRate = 0.0f;
    mShakeTimer.mTime = 0;
    mSavedTrailIndex = mTrailIndex;
    mLandingSegment = -1;
}

void EnemyDegTail::executeReaction()
{
    mIgnoresCode6 = true;
    if ((u8)mReaction->mStateMachine.mState == cState_Event) {
        if (mLife > 0) {
            mStateMachine.change(cState_Roll);
            return;
        }
        AnimTrack* tracks = mAnim->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            setBright(true);
            mStateMachine.change(cState_Die);
        }
    }
}

void EnemyDegTail::init()
{
    EnemyBase::init();
    updateSegments();
}

void EnemyDegTail::updateSegments()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    s32 effect[3];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 spacing;
    f32 z;
    f32 x;
    f32 y;
    s32 i = 0;
    s32 trailIndex = mTrailIndex;
    mModelOffset.y = 0.1f;
    if (mPartAnim != 3 && mLife > 0) {
        EnemyDegTailTrailPoint* enemyDegTailTrailPoint = &mTrail[0];
        if ((s32)mStunStateTimer.mTime == 0) {
            x = mPosition.x;
            y = mPosition.y;
            z = mPosition.z;
            if ((u32)trailIndex < 0x64) enemyDegTailTrailPoint = &enemyDegTailTrailPoint[trailIndex];
            enemyDegTailTrailPoint->mPosition.x = x;
            enemyDegTailTrailPoint->mPosition.y = y;
            enemyDegTailTrailPoint->mPosition.z = z;
            mTrail[safeIndex(trailIndex, 0x64)].mAngle = mAngle;
        } else {
            f32 y2 = mPosition.y;
            if ((u32)trailIndex < 0x64) enemyDegTailTrailPoint = &enemyDegTailTrailPoint[trailIndex];
            enemyDegTailTrailPoint->mPosition.y = y2;
        }
        f32* p = &mTrail[safeIndex(trailIndex, 0x64)].mPosition.y;
        *p += mModelOffset.y;
    }
    if ((s32)mStunStateTimer.mTime != 0) {
        spacing = 14.0f;
    } else {
        spacing = 28.0f - (mSpeed - 0.09f) * sEnemyDegTailBodySpacings[mSpeedLevel];
        if (mSpacingRate == 0.0f) spacing *= 0.99f;
    }
    s32 trailIndex2 = mTrailIndex;
    s32 j = 0;
    s32 index = trailIndex2 + (((u32)(s32)(((s64)((u64)(u32)0x51EB851F * (u32)trailIndex2)) >> 32) >> 5) * (-0x19) << 2);
    vector2 = *&sead::Vector3f::zero;
    while (i != 4) {
        if (i == 3) {
            spacing = 12.0f - (mSpeed - 0.09f) * sEnemyDegTailTailSpacings[mSpeedLevel];
            if (mSpacingRate == 0.0f) spacing *= 0.5f;
        }
        s32 steps = toInt(spacing);
        for (s32 step = 0; step < steps; step++) {
            index--;
            if (index < 0) index = 0x63;
        }
        spacing = mSpacingRate * spacing;
        EnemyDegTailSegment* segment = &mSegments[i];
        u8 partAnim = mPartAnim;
        EnemyDegTailTrailPoint* point = &mTrail[safeIndex(index, 0x64)];
        if (partAnim != 3 && mLife > 0) {
            if ((s32)mStunStateTimer.mTime != 0) {
                segment->mPosition.y = point->mPosition.y;
            } else {
                segment->mPosition = point->mPosition;
                segment->mAngle = point->mAngle;
            }
            mSegmentPositions[j] = segment->mPosition;
        }
        segment->mAnimator->update();
        segment->mAnimator->apply(segment->mModel, 0);
        segment->mMaterialAnimator->update();
        segment->mMaterialAnimator->apply(segment->mModel, 0);
        ActorModel* model = segment->mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, segment->mAngle, &segment->mPosition);
        f32 shakeSize = segment->mShakeSize;
        if (shakeSize != 0.0f) {
            s32 v13 = segment->mShakeFrames * 0x238E38C0;
            f32* p2 = &sSinCosTable[((u32)v13 >> 0x18) * 4];
            f32 p22 = p2[1];
            f32 p23 = *p2;
            f32 shakeScale = segment->mShakeScale;
            segment->mShakeSize = shakeSize * 0.99f;
            s32 v14 = (u8)(segment->mShakeFrames - 1);
            segment->mShakeFrames = v14;
            f32 x23 = shakeScale + (p23 + p22 * ((f32)(u32)(v13 & 0xFFFFFF) * 5.9604645e-8f)) * shakeSize;
            if (v14 == 0) {
                x23 = segment->mScale.x;
                segment->mShakeSize = 0.0f;
            }
            ActorModel* model2 = segment->mModel;
            f32 y3 = segment->mScale.y;
            model2->mFlags |= 0x40000000;
            model2->mScale.x = x23;
            model2->mScale.y = y3;
            model2->mScale.z = x23;
        }
        if ((u8)mStateMachine.mState == cState_Die) {
            updateDeathExplosions();
            if (segment->mIsExploding) {
                f32 explodeScale = segment->mModel->mScale.x;
                if (!segment->mHasExploded) {
                    explodeScale = 0.01f;
                    xlink::EventELink* event = mDeathEffect.mEvent;
                    if (event && event->mId == mDeathEffect.mId) {
                        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                        event->mFlags = event->mFlags & ~4 | 8;
                    }
                    segment->mHasExploded = true;
                    if (!mEventPlayer.mEffects) {
                        mDeathEndEffect.mEvent = NULL;
                        mDeathEndEffect.mId = 0;
                    } else {
                        xlink::EventELink* event2 = mDeathEndEffect.mEvent;
                        if (event2 && event2->mId == mDeathEndEffect.mId) event2->fade();
                        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "DeathBombEnd");
                        mDeathEndEffect = (*(xlink::HandleELink*)effect);
                    }
                    xlink::EventELink* event3 = mDeathEndEffect.mEvent;
                    if (event3 && event3->mId == mDeathEndEffect.mId) event3->setPosition(&segment->mPosition);
                    mParts.removeModel(segment->mModel);
                    segment->mModel->setVisible(false);
                    playSEAt("SE_EN_BOSS_DIE_EXPLODE", &segment->mPosition, NULL);
                }
                ActorModel* model3 = segment->mModel;
                f32 y4 = segment->mScale.y;
                model3->mFlags |= 0x40000000;
                model3->mScale.x = explodeScale;
                model3->mScale.y = y4;
                model3->mScale.z = explodeScale;
            }
        }
        segment->mModel->updateMatrix();
        sead::Vector3f* vector3f = &segment->mModel->mScale;
        if (segment->mShape || segment->mHitShape) {
            vector4 = segment->mPosition;
            if (i != 3) {
                vector.setMul(mBodySize, 0.9f);
                copy<3>(((xlink::HandleELink*)effect), &vector);
                multiplyComponents(&vector5, vector3f, (sead::Vector3f*)((xlink::HandleELink*)effect));
            } else {
                vector3.setMul(mBodySize, 0.7f);
                copy<3>(((xlink::HandleELink*)effect), &vector3);
                multiplyComponents(&vector5, vector3f, (sead::Vector3f*)((xlink::HandleELink*)effect));
            }
            CollisionShape* shape = segment->mShape;
            if (shape) shape->setTransform(&vector5, (sead::Matrix34f*)((u8*)vector3f + 0xC), &vector4);
            CollisionShape* hitShape = segment->mHitShape;
            if (hitShape && hitShape != segment->mShape) hitShape->setTransform(&vector5, (sead::Matrix34f*)((u8*)vector3f + 0xC), &vector4);
        }
        i++;
        j++;
    }
    mMaterialAnim->update();
    mMaterialAnim->apply(mModel, 0);
    mEyeAnimator->update();
    mEyeAnimator->apply(mModel, 0);
}

void EnemyDegTail::enterEvent()
{
    if (!mWaitsForFlag) {
        mEventPosition.setAdd(mPosition, sEnemyDegTailEventOffset);
        mBossEvent.mCameraMode = cBossCameraMode_Target;
        mBossEvent.mCameraTarget = &mEventPosition;
        mBossEvent.startEntry(-1, -1);
        mTimer.mDuration = 3;
        mTimer.mRate = 0.33333334f;
        mTimer.mTime = 0;
    }
}

f32 EnemyDegTail::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    return kind != cHitKind_Hammer && kind != cHitKind_Bomb && kind != cHitKind_Rod ? 1.0f : 0.7f;
}

void EnemyDegTail::updateDeathExplosions()
{
    s32 b70[14];
    s32 string[3];
    s32 v11;
    s32 v2;
    s32 segmentIndex = 0;
    field<s32>(b70, 0x24) = (s32)&mTrail[76].mAngle;
    s32 v = segmentIndex;
    field<s32>(b70, 0x34) = (s32)data_006F5988;
    do {
        s8 explodingSegment = mExplodingSegment;
        EnemyDegTailSegment* enemyDegTailSegment = &mSegments[segmentIndex];
        if (explodingSegment >= 0 && explodingSegment == v) {
            u32 time = mExplosionTimer.mTime;
            if (mExplosionTimer.mDuration <= time) {
                xlink::EventELink* event = mDeathEffect.mEvent;
                if (event && event->mId == mDeathEffect.mId) {
                    s32 flags = event->mFlags;
                    if ((flags & 4) != 0 || (flags & 64) != 0) {
                        v2 = 1;
                        goto L43;
                    }
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId) {
                        if (emitterSet->mEmitterNum > 0) goto L45;
                        goto L48;
                    }
                }
                v2 = 0;
            L43:;
                if (v2 == 0) goto L48;
            L45:;
                enemyDegTailSegment->mIsExploding = true;
                goto LA2;
            L48:;
                s32 nextSegment = (s8)(explodingSegment - 1);
                field<u8>(field<s32>(b70, 0x24), 0x21F) = nextSegment;
                if (nextSegment >= 0) {
                    field<s32>(b70, 0x30) = (s32)&mEventPlayer;
                    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                    field<s32>(b70, 0x2C) = (s32)"DeathBomb";
                    if (!effects) {
                        mDeathEffect.mEvent = NULL;
                        mDeathEffect.mId = 0;
                    } else {
                        xlink::EventELink* event2 = mDeathEffect.mEvent;
                        if (event2 && event2->mId == mDeathEffect.mId) event2->fade();
                        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b70, (xlink::UserInstanceELink*)field<s32>(field<s32>(b70, 0x30), 0x20), (const char*)field<s32>(b70, 0x2C));
                        copy<2>(&mDeathEffect, b70);
                    }
                    s8 explodingSegment2 = mExplodingSegment;
                    xlink::EventELink* event3 = mDeathEffect.mEvent;
                    if (event3 && event3->mId == mDeathEffect.mId) event3->setPosition(&mSegmentPositions[explodingSegment2]);
                    mExplosionTimer.mDuration = 0xBE;
                    mExplosionTimer.mRate = 0.005263158f;
                    mExplosionTimer.mTime = 0;
                    field<s32>(((sead::SafeString*)string), 0x0) = field<s32>(b70, 0x34);
                    ((sead::SafeString*)string)->mStringTop = "SE_EN_BOSS_DIE_EXPLODE";
                    s8 explodingSegment3 = mExplodingSegment;
                    playSEAt((*(sead::SafeString*)string), &mSegmentPositions[explodingSegment3], NULL);
                }
            } else {
                mExplosionTimer.mTime = (s32)time + 1;
                xlink::EventELink* event4 = mDeathEffect.mEvent;
                if (event4 && event4->mId == mDeathEffect.mId) {
                    s32 flags2 = event4->mFlags;
                    if ((flags2 & 4) != 0 || (flags2 & 64) != 0) {
                        v11 = 1;
                        goto L95;
                    }
                    nw::eft::EmitterSet* emitterSet2 = event4->mEffect.mEmitterSet;
                    if (emitterSet2 && event4->mEffect.mCreateId == emitterSet2->mCreateId) {
                        if (emitterSet2->mEmitterNum <= 0) goto LA2;
                        goto L97;
                    }
                }
                v11 = 0;
            L95:;
                if (v11 == 0) goto LA2;
            L97:;
                if (event4 && event4->mId == mDeathEffect.mId) event4->setPosition(&mSegmentPositions[explodingSegment]);
            }
        }
    LA2:;
        segmentIndex++;
        v++;
    } while (segmentIndex != 4);
}

bool EnemyDegTail::onTailHit(ContactInfo* contact)
{
    bool v = mHit->add(mTailHitAttr, contact);
    if (v) v = true;
    return v;
}

void EnemyDegTail::enterReaction()
{
    if ((s32)mStunStateTimer.mTime != 0) {
        s32 savedTrailIndex = mSavedTrailIndex;
        mStunStateTimer.mTime = 0;
        mIsShortStun = false;
        mTrailIndex = savedTrailIndex;
    }
    s32 i = 0;
    disableAttack();
    while (i != 4) {
        s32 v3 = i * 9;
        i++;
        s32 v4 = (s32)((u8*)this + v3 * 8 + 0xA10);
        field<u16>(field<s32>(v4, 0x34), 0x30) = 0;
        field<u8>(field<s32>(v4, 0x34), 0x22) = -1;
    }
    field<s32>(this, 0x11BC) = 0xE38E38E;
    updateSpeed();
    mSpacingRate = 0.73f;
    mHasLanded = false;
    mShakeSize = 0.0f;
    mShakeTimer.mDuration = 0;
    mShakeTimer.mRate = 0.0f;
    mShakeTimer.mTime = 0;
    sActorMgr->mStageWork->mDegTailLife = mLife;
    playPartAnims(3);
}

void EnemyDegTail::setBright(bool isBright)
{
    s32 colors[3];
    mIsBright = isBright;
    field<u8>(colors, 0x0) = 0xFF;
    field<u8>(colors, 0x4) = 0xFF;
    field<u8>(colors, 0x1) = 0xFF;
    field<u8>(colors, 0x5) = 0xFF;
    field<u8>(colors, 0x2) = 0xFF;
    field<u8>(colors, 0x6) = 0xFF;
    field<u8>(colors, 0x3) = 0xFF;
    field<u8>(colors, 0x7) = 0xA0;
    ActorModel* model = mModel;
    u32* color = isBright ? (u32*)colors : (u32*)((s32)colors + 4);
    if (model) {
        for (s32 i = 0; model->mMaterialStates->mNum > i; i++) {
            model->setConstantColor(i, 2, color);
        }
    }
    for (s32 j = 0; j != 4; j++) {
        ActorModel* model2 = mSegments[j].mModel;
        for (s32 k = 0; model2->mMaterialStates->mNum > k; k++) {
            model2->setConstantColor(k, 2, color);
        }
    }
}

// Called by the boss event once its camera is on the enemy.
void EnemyDegTail::startDie()
{
    mStateMachine.change(cState_Die);
}

EnemyDegTailSegment::EnemyDegTailSegment()
{
    mAngle = 0;
}

static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

void EnemyDegTail::calc()
{
    if (mPartAnim != 3 && mLife > 0) {
        mTrailIndex++;
        if ((u32)mTrailIndex >= 100) mTrailIndex = 0;
    }
    if (updateDamage()) {
        if (mReaction->mStateMachine.mState != 0) {
            mStateMachine.change(cState_Reaction);
        } else if (mHit->mKindMask != 0) {
            bool isDamaged = false;
            switch ((s32)mHit->mKind) {
            case cHitKind_Sword:
                if (mShakeSize == 0.0f) {
                    sPlayerMgr->startSwordRecoil(&mPosition, false, 0.7f);
                    if (!isPlayingSE("SE_EN_DAMAGE")) {
                        playReflectSound(mHit->mKind, 0);
                        showHit(mHit, 8, 1, 1);
                    }
                }
                break;
            case cHitKind_Net:
                if (mHitCooldown == 0 && mShakeSize == 0.0f) {
                    sPlayerMgr->startNetRecoil(&mPosition, 0.7f);
                    if (!isPlayingSE("SE_EN_DAMAGE")) {
                        playReflectSound(mHit->mKind, 0);
                        showHit(mHit, 8, 1, 1);
                    }
                }
                break;
            case cHitKind_Hammer:
            case 18:
                if (mHitCooldown == 0 && mStateMachine.mState == cState_Move) {
                    mIsShortStun = false;
                    playSE("SE_DegTail_DRIVE_UP", NULL);
                    mStateMachine.change(cState_Stun);
                }
                break;
            case cHitKind_ShockWave:
            case cHitKind_Bomb:
                if (mHitCooldown == 0 && mStateMachine.mState == cState_Move) {
                    mIsShortStun = true;
                    playSE("SE_DegTail_DRIVE_UP_S", NULL);
                    mStateMachine.change(cState_Stun);
                }
                break;
            case 16:
                playSE(mLife > 0 ? "SE_DegTail_V_DAMAGE" : "SE_Togegoma_V_DIE", NULL);
                createReactCutEffect_002B1510(&mSegmentPositions[3], 0.0f);
                stopReflectSounds();
                mStateMachine.change(cState_Reaction);
                isDamaged = true;
                break;
            }
            if (!isDamaged) {
                if (mShakeSize == 0.0f) {
                    mShakeSize = 0.12f;
                    mShakeTimer.start(10);
                }
                if (mHitCooldown == 0) mHitCooldown = 8;
            }
        }

        checkSegmentHits();
        if (mHitCooldown != 0) {
            mHitCooldown--;
            mHit->mDamage = 0;
        }
        mStateMachine.execute();
        if (mIgnoresCode6 && !mTouchesCode6) mIgnoresCode6 = false;
        move();
        mWallAngleSum = 0;
        mWallContactNum = 0;
        mTouchesCode6 = false;
        updateCollision();
        updateModel(NULL, 0);

        if (mShakeSize != 0.0f) {
            f32 scale = 1.3f + sinOf(mShakeTimer.mTime * 0x238E38C0) * mShakeSize;
            getActorId();
            mShakeSize *= 0.99f;
            if (mShakeTimer.mTime < mShakeTimer.mDuration) mShakeTimer.mTime++;
            if (mShakeTimer.mTime >= mShakeTimer.mDuration) mShakeSize = 0.0f;
            mModel->mFlags |= 0x40000000;
            mModel->mScale.x = scale;
            mModel->mScale.y = scale;
            mModel->mScale.z = scale;
            mModel->updateMatrix();
        }
        if (!mIsShortStun && mStunStateTimer.mTime > 150) {
            // The end of the stun is near: it shakes from side to side.
            sead::Vector3f offset;
            offset.x = sinOf(mStunStateTimer.mTime * 0x238E38C0) * 0.1f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            rotateY(&offset, mAngle);
            sead::Vector3f position;
            position.setAdd(mPosition, offset);
            mModel->mFlags |= 0x40000000;
            makeMatrixY(&mModel->mMatrix, mAngle, &position);
            mModel->updateMatrix();
        }
    }
    updateSegments();
}

void EnemyDegTail::playPartAnims(u8 anim)
{
    AnimRequest animRequest3;
    AnimRequest animRequest2;
    AnimRequest animRequest;
    s32 r6;
    s32 r8;
    if (anim >= 7) return;
    mPartAnim = anim;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mBlendFrames = 0xA;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = anim;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnim->play(&animRequest);
    AnimTrack* tracks = mAnim->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnim->mTracks->mSpeed = 1.0f;
    if (mPartAnim == 6) {
        playMaterialAnim(1, 0);
        setMaterialAnimSpeed(1.0f);
        setMaterialAnimFrame(0.0f);
        mSpeedLevel = 2;
        AnimTrack* tracks2 = mMaterialAnim->mTracks;
        if (tracks2->mFrame != 2.0f) {
            tracks2->mFrame = 2.0f;
            tracks2->mIsFrameSet = true;
        }
        mMaterialAnim->update();
        mMaterialAnim->apply(mModel, 0);
    } else {
        f32 x18 = (f32)(u32)mSpeedLevel;
        AnimTrack* tracks3 = mMaterialAnim->mTracks;
        if (tracks3->mFrame != x18) {
            tracks3->mFrame = x18;
            tracks3->mIsFrameSet = true;
        }
    }
    for (s32 segmentIndex = 0; segmentIndex != 4; segmentIndex++) {
        animRequest3.mTrackNum = 0;
        animRequest3.mTrackNumMax = 3;
        EnemyDegTailSegment* enemyDegTailSegment = &mSegments[segmentIndex];
        animRequest3.mTracks = &animRequest3.mTrackBuffer[0];
        animRequest3.mBlendFrames = 0xA;
        animRequest3.mKeepsPrevMoving = false;
        animRequest3.mTrackBuffer[0].mAnim = anim;
        animRequest3.mTrackNum = 1;
        r6 |= 0xFF;
        animRequest3.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest3.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest3.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest3.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest3, 0x20) = r6;
        enemyDegTailSegment->mAnimator->play(&animRequest3);
        AnimTrack* tracks4 = enemyDegTailSegment->mAnimator->mTracks;
        if (tracks4->mFrame != 0.0f) {
            tracks4->mFrame = 0.0f;
            tracks4->mIsFrameSet = true;
        }
        enemyDegTailSegment->mAnimator->mTracks->mSpeed = 1.0f;
        if (mPartAnim == 6) {
            animRequest2.mTracks = &animRequest2.mTrackBuffer[0];
            animRequest2.mTrackNumMax = 3;
            animRequest2.mBlendFrames = 0xA;
            animRequest2.mKeepsPrevMoving = false;
            animRequest2.mTrackNum = 1;
            animRequest2.mTrackBuffer[0].mAnim = 1;
            animRequest2.mTrackBuffer[0].mStartFrame = 0.0f;
            animRequest2.mTrackBuffer[0].mSpeed = 1.0f;
            animRequest2.mTrackBuffer[0].mEndFrame = -1.0f;
            r8 |= 0xFF;
            animRequest2.mTrackBuffer[0].mWeight = 1.0f;
            field<s32>(&animRequest2, 0x20) = r8;
            enemyDegTailSegment->mMaterialAnimator->play(&animRequest2);
            f32 x27 = (f32)(u32)mSpeedLevel;
            AnimTrack* tracks5 = enemyDegTailSegment->mMaterialAnimator->mTracks;
            if (tracks5->mFrame != x27) {
                tracks5->mFrame = x27;
                tracks5->mIsFrameSet = true;
            }
            enemyDegTailSegment->mMaterialAnimator->mTracks->mSpeed = 1.0f;
        } else {
            f32 x28 = (f32)(u32)mSpeedLevel;
            AnimTrack* tracks6 = enemyDegTailSegment->mMaterialAnimator->mTracks;
            if (tracks6->mFrame != x28) {
                tracks6->mFrame = x28;
                tracks6->mIsFrameSet = true;
            }
        }
    }
}

void EnemyDegTail::executeDie()
{
    s32 newFlags;
    if (!mHasDeathEvent) {
        if (mExplodingSegment >= 0) return;
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
            return;
        }
        newFlags = mEnemyFlags | 0x1000;
    } else {
        mBossEvent.updateDie();
        if (mBossEvent.mExplosionTimer.mTime >= mBossEvent.mExplosionTimer.mDuration) mEnemyFlags &= ~1;
        if (mBossEvent.mDieStep != cBossDieStep_Done) return;
        newFlags = mEnemyFlags | 0x2000;
    }
    mEnemyFlags = newFlags;
    return;
}

// Three speeds: the less life is left, the faster.
void EnemyDegTail::updateSpeed()
{
    mSpeed = 0.09f;
    mSpeedLevel = 0;
    mEventPlayer.setVariation(0);
    s32 lifeMax = (s16)mHitAttr->mLife;
    s16 lifeLeft = mLife;
    if ((u16)toUInt((f32)lifeMax * 0.2857143f) >= lifeLeft) {
        mSpeed = 0.18f;
        mSpeedLevel = 2;
        mEventPlayer.setVariation(2);
        return;
    }
    if ((u16)toUInt((f32)lifeMax * 0.5714286f) < lifeLeft) return;
    mSpeed = 0.14f;
    mSpeedLevel = 1;
    mEventPlayer.setVariation(1);
}

bool EnemyDegTail::onCollide(ContactInfo* contact)
{
    s32 b18;
    s32 v = contact->mAttribute & 0x1F;
    s32 code = v;
    if (code == 6) {
        v = 1;
        mTouchesCode6 = v;
    }
    bool ignoresCode6 = mIgnoresCode6;
    if (code != 6) v = 0;
    if (ignoresCode6 && v != 0) return false;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        s32 wallAngle = angleOf(contact->mNormal);
        b18 = wallAngle - (mAngle + (s32)(s32)0x80000000);
        if (absAngle(&b18) < 0x60000000) {
            mWallAngleSum = mWallAngleSum + ((u32)wallAngle >> 16);
            mWallContactNum++;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyDegTail::executeMove()
{
    s32 b48;
    s32 b44;
    s32 b40;
    s32 newTurnSpeed;
    f32 x;
    u32 time = mTurnTimer.mTime;
    if (time < mTurnTimer.mDuration) mTurnTimer.mTime = (s32)time + 1;
    mTargetAngle = mTurnSpeed + mTargetAngle;
    if (mWallContactNum == 0) {
        if (mTurnTimer.mTime < mTurnTimer.mDuration) goto L91;
        s32 turnFrames = toUInt(30.0f + getRandom()->getF32() * 1.0f * 140.0f);
        mTurnTimer.mDuration = turnFrames;
        if (turnFrames == 0) {
            mTurnTimer.mRate = 0.0f;
        } else {
            mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames;
        }
        mTurnTimer.mTime = 0;
        x = (f32)mTurnSpeed * -1.0f;
        newTurnSpeed = toInt(x);
        if ((f32)newTurnSpeed == x || 0.0f <= x) goto L67;
    } else {
        s32 turnFrames2 = toUInt(30.0f + getRandom()->getF32() * 1.0f * 140.0f);
        mTurnTimer.mDuration = turnFrames2;
        if (turnFrames2 == 0) {
            mTurnTimer.mRate = 0.0f;
        } else {
            mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames2;
        }
        mTurnTimer.mTime = 0;
        s32 wallAngle = mWallAngleSum / mWallContactNum << 16;
        bool turnsAside = checkChance(0x32);
        if (!turnsAside) {
            mTargetAngle = wallAngle;
        } else {
            s32 turnAside = (s32)getRandom()->getU32(0xAAAAAAA) + 0x55555555;
            s32 targetAngle = mTargetAngle;
            b44 = wallAngle - (targetAngle + turnAside);
            s32 leftError = absAngle(&b44);
            b40 = wallAngle - (targetAngle - turnAside);
            s32 rightError = absAngle(&b40);
            s32 targetAngle2 = mTargetAngle;
            mTargetAngle = (u32)leftError < (u32)rightError ? targetAngle2 + turnAside : targetAngle2 - turnAside;
        }
        bool isReversed = checkChance(0x32);
        if (!isReversed) goto L91;
        f32 x2 = (f32)mTurnSpeed * -1.0f;
        newTurnSpeed = toInt(x2);
        if ((f32)newTurnSpeed == x2 || 0.0f <= x2) goto L67;
    }
    newTurnSpeed--;
L67:;
    mTurnSpeed = newTurnSpeed;
L91:;
    chaseRate(&mAngle, mTargetAngle, 0x2D82D82, 0x38E38E38, 0.7f);
    b48 = mAngle - mTargetAngle;
    s32 angleError = absAngle(&b48);
    if (0x2222222 >= (u32)angleError) {
        s32 angle = mAngle;
        f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 speed = mSpeed;
        mPosition.x = mPosition.x + (*p + p[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        mPosition.z = mPosition.z + (p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    }
    s32 speed2 = bits(mSpeed);
    if (speed2 != 0x3DB851EC) {
        if (speed2 == 0x3E0F5C29) {
            playSE2(sead::SafeString("SE_DegTail_MOVE_HIGH"), NULL);
            return;
        }
        if (speed2 == 0x3E3851EC) playSE2(sead::SafeString("SE_DegTail_MOVE_HYPHA"), NULL);
    } else {
        playSE2(sead::SafeString("SE_DegTail_MOVE_LOW"), NULL);
    }
}

void EnemyDegTail::executeRoll()
{
    s32 b4c[2];
    sead::Vector3f toFirstSegment;
    sead::Vector3f toPlayer;
    f32 y;
    f32 x;
    if (!mHasLanded && (mVelocity.y != 0.0f || mPosition.y > mStartPosition.y)) {
        bool v = isOnGround();
        if (!v) {
            x = mVelocity.y - 0.05f;
            if (x < -0.5f) x = -0.5f;
            mVelocity.y = x;
        } else {
            mHasLanded = true;
            mVelocity.y = 0.0f;
            mPosition.y = mStartPosition.y;
            mLandingSegment = 0;
            playSE(sead::SafeString("SE_DegTail_LAND"), NULL);
        }
    }
    if ((s32)mStateMachine.mTimer >= 0x14) {
        setBright(true);
    } else {
        s32 isBright = (sSceneMgr->mFrame & 3) == 0 ? (!mIsBright ? 1 : 0) : 1;
        if (mIsBright != isBright) setBright(isBright);
    }
    if (mPartAnim == 3) {
        bool v9 = isAnimEnd();
        if (v9) playPartAnims(4);
    } else {
        playSE2(sead::SafeString("SE_DegTail_ROLL"), NULL);
        toFirstSegment.setSub(mPosition, mSegmentPositions[0]);
        f32 spacingRate = mSpacingRate;
        if (spacingRate > 0.0f) {
            f32 newSpacingRate = spacingRate * 0.7f;
            mSpacingRate = newSpacingRate;
            if (newSpacingRate < 0.1f) mSpacingRate = 0.0f;
        }
        if (mSpacingRate == 0.0f) {
            f32 x21 = toFirstSegment.x;
            f32 z = toFirstSegment.z;
            if (x21 * x21 + z * z <= 1.0f) {
                s32 newAngle = mAngle + 0x38E38E3;
                mAngle = newAngle;
                mTargetAngle = newAngle;
                u32 time = mTimer.mTime;
                if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
                if (mTimer.mTime >= mTimer.mDuration) {
                    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
                    s32 angleToPlayer = angleOf(toPlayer);
                    field<s32>(b4c, 0x0) = mAngle - angleToPlayer;
                    s32 angleError = absAngle((s32*)b4c);
                    if ((u32)sEnemyDegTailRollEndAngle >= (u32)angleError) {
                        mTargetAngle = mAngle;
                        setBright(true);
                        mHitCooldown = 0x32;
                        s32 i = 0;
                        do {
                            EnemyDegTailTrailPoint* enemyDegTailTrailPoint = &mTrail[i];
                            y = mPosition.y;
                            f32 z2 = mPosition.z;
                            i++;
                            enemyDegTailTrailPoint->mPosition.x = mPosition.x;
                            enemyDegTailTrailPoint->mPosition.y = y;
                            enemyDegTailTrailPoint->mPosition.z = z2;
                            enemyDegTailTrailPoint->mAngle = mAngle;
                        } while (i != 0x64);
                        mSpacingRate = 0.73f;
                        s32 j = 0;
                        enableAttack();
                        while (j != 4) {
                            EnemyDegTailSegment* enemyDegTailSegment = &mSegments[j];
                            j++;
                            enemyDegTailSegment->mCollider->mAttr.mDamage = mAttack->mAttr.mDamage;
                            enemyDegTailSegment->mCollider->mAttr.mDamageKind = 2;
                        }
                        mStateMachine.change(cState_Move);
                    }
                }
            }
        }
    }
}

void EnemyDegTail::executeStun()
{
    s32 i = 0;
    if (!isOnGround()) {
        if (!mHasLanded) {
            f32 x = mVelocity.y - 0.05f;
            if (x < -0.5f) x = -0.5f;
            mVelocity.y = x;
        }
    } else if (mVelocity.y < 0.0f) {
        mVelocity.y = 0.0f;
        if (!mIsShortStun) {
            playPartAnims(5);
            playSE(sead::SafeString("SE_DegTail_FAINT"), NULL);
            playSE(sead::SafeString("SE_DegTail_LAND"), NULL);
        } else {
            playSE(sead::SafeString("SE_DegTail_LAND_S"), NULL);
        }
        mHasLanded = true;
        mLandingSegment = i;
    }
    u32 time = mStunStateTimer.mTime;
    if (time < mStunStateTimer.mDuration) mStunStateTimer.mTime = (s32)time + 1;
    if (mStunStateTimer.mDuration <= mStunStateTimer.mTime && mHasLanded) {
        s32 savedTrailIndex = mSavedTrailIndex;
        mHitCooldown = 8;
        mTrailIndex = savedTrailIndex;
        mStunStateTimer.mTime = i;
        mIsShortStun = i;
        enableAttack();
        while (i != 4) {
            EnemyDegTailSegment* enemyDegTailSegment = &mSegments[i];
            i++;
            enemyDegTailSegment->mCollider->mAttr.mDamage = mAttack->mAttr.mDamage;
            enemyDegTailSegment->mCollider->mAttr.mDamageKind = 2;
        }
        mVelocity.y = 0.0f;
        mStateMachine.change(cState_Move);
    }
    s32 landingSegment = mLandingSegment;
    if (landingSegment >= 0) {
        if ((u32)landingSegment > 4) landingSegment = 4;
        EnemyDegTailSegment* segment = &mSegments[landingSegment];
        if (segment->mPosition.y == mPosition.y) {
            SoundHandle sound4;
            if (!mIsShortStun) {
                playSEAt("SE_DegTail_LAND_PARTS", &segment->mPosition, &sound4);
            } else {
                playSEAt("SE_DegTail_LAND_PARTS_S", &segment->mPosition, &sound4);
            }
            if (sound4.isAttached()) {
                f32 volume = 1.0f - (f32)mLandingSegment * 0.15f;
                if (volume < 0.5f) volume = 0.5f;
                sound4.setVolume(0, volume);
            }
            s32 landingSegment2 = mLandingSegment;
            if (landingSegment2 == 3) {
                mLandingSegment = -1;
            } else {
                mLandingSegment = landingSegment2 + 1;
            }
        }
    }
}

EnemyDegTail::EnemyDegTail(ActorParam* param)
    : EnemyBase(param, &sEnemyDegTailParam), mBossEvent(this, true)
{
    AnimRequest animRequest;
    s32 b78[9];
    f32 x;
    mModelHeap.mHeap = NULL;
    mAnimHeap.mHeap = NULL;
    mMaterialAnimHeap.mHeap = NULL;
    s32 v = data_00695CE0;
    s32 v2 = data_00695CE4;
    mBossEvent.mDieFunction[0] = v;
    mBossEvent.mDieFunction[1] = v2;
    mStateMachine.mOwner = NULL;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_00695CE8);
    mCollideDelegate.mOwner = this;
    mIgnoresCode6 = false;
    mTouchesCode6 = false;
    mEyeAnimator = NULL;
    mLandingSegment = -1;
    mWallAngleSum = 0;
    f32 x13 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mTrailIndex = 0;
    mSavedTrailIndex = 0;
    mEventPosition.x = x13;
    mEventPosition.y = y;
    mEventPosition.z = z;
    field<s32>(this, 0x11BC) = 0;
    mTurnSpeed = 0xB60B60;
    field<s32>(this, (0x11C0 | 0x11C0 >> 0xA)) = mAngle;
    field<s32>(this, 0x11CC) = 0xFFFF;
    field<f32>(this, 0x11D0) = 0.000015259022f;
    mSpeedLevel = 0;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mTurnTimer.mDuration = 0xFFFF;
    mTurnTimer.mRate = 0.000015259022f;
    mTurnTimer.mTime = 0;
    mStunStateTimer.mDuration = 0xFFFF;
    mStunStateTimer.mRate = 0.000015259022f;
    mStunStateTimer.mTime = 0;
    mShakeTimer.mDuration = 0xFFFF;
    mShakeTimer.mRate = 0.000015259022f;
    mShakeTimer.mTime = 0;
    mExplosionTimer.mDuration = 0xFFFF;
    mExplosionTimer.mRate = 0.000015259022f;
    mExplosionTimer.mTime = 0;
    mSpacingRate = 0.73f;
    mShakeSize = 0.0f;
    mSpeed = 0.09f;
    mWallContactNum = 0;
    mHitCooldown = 0;
    mPartAnim = 0;
    mExplodingSegment = 0;
    mIsBright = false;
    mIsShortStun = false;
    mHasLanded = false;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mHasEventFlag = flagNums;
    s32 flagNums2 = param->mFlagNums[1];
    if (flagNums2 != 0) flagNums2 = 1;
    mHasDeathFlag = flagNums2;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mWaitsForFlag = args;
    mHasDeathEvent = true;
    mSegmentHitAttr = NULL;
    mTailHitAttr = NULL;
    mDeathEffect.mEvent = NULL;
    mDeathEndEffect.mEvent = NULL;
    mBossEvent.mCameraMode = cBossCameraMode_Models;
    sPlayerMgr->setFightStance(true);
    mModelScale.x = 1.3f;
    mModelScale.y = 1.3f;
    mModelScale.z = 1.3f;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyDegTail2) {
        mModelScale.x = 1.3f;
        mModelScale.y = 1.3f;
        mModelScale.z = 1.3f;
    }
    s32 v7 = data_00695CF0;
    s32 v8 = data_00695CF4;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v7;
    mCollideDelegate.mFunction[1] = v8;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(7);
    for (s32 i = 0; i < 7; i++) {
        addAnim(i, sEnemyDegTailBody1AnimNames[i]);
    }
    startAnim();
    createMaterialAnim(2);
    for (s32 j = 0; j < 2; j++) {
        addMaterialAnim(j, sEnemyDegTailBody1MaterialAnimNames[j]);
    }
    startMaterialAnim();
    AnimTrack* tracks = mMaterialAnim->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mMaterialAnim->mTracks->mSpeed = 0.0f;
    mEyeAnimator = new Animator(1, sEmptyString, 1);
    mEyeAnimator->loadResource(0, "eye01", mResource);
    mEyeAnimator->bind(0, mModel);
    mEyeAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mEyeAnimator->play(&animRequest);
    AnimTrack* tracks2 = mEyeAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mEyeAnimator->mTracks->mSpeed = 1.0f;
    mTimer.mTime = 0;
    s32 v30 = toUInt(30.0f + getRandom()->getF32() * 1.0f * 140.0f);
    mTurnTimer.mDuration = v30;
    if (v30 == 0) {
        mTurnTimer.mRate = 0.0f;
    } else {
        mTurnTimer.mRate = 1.0f / (f32)(u32)v30;
    }
    mTurnTimer.mTime = 0;
    mStunStateTimer.mTime = 0;
    mShakeTimer.mTime = 0;
    mExplosionTimer.mTime = 0;
    mEnemyFlags &= ~0x2000800;
    mIceReaction = 5;
    setFreezeFrames(-1, -1);
    createSegments();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Event, "cState_Event", &EnemyDegTail::enterEvent, &EnemyDegTail::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &EnemyDegTail::enterEventEnd, &EnemyDegTail::executeEventEnd, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyDegTail::enterMove, &EnemyDegTail::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyDegTail::enterReaction, &EnemyDegTail::executeReaction, NULL);
    mStateMachine.registerState(cState_Roll, "cState_Roll", &EnemyDegTail::enterRoll, &EnemyDegTail::executeRoll, NULL);
    mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemyDegTail::enterStun, &EnemyDegTail::executeStun, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyDegTail::enterDie, &EnemyDegTail::executeDie, NULL);
    new (b78) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(b78, 0x18) = 0;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b78, this);
    mSegmentPositions[0] = mPosition;
    mSegmentPositions[1] = mPosition;
    mSegmentPositions[2] = mPosition;
    f32 x62 = mPosition.x;
    f32 y2 = mPosition.y;
    mSegmentPositions[3].z = mPosition.z;
    mSegmentPositions[3].x = x62;
    mSegmentPositions[3].y = y2;
    mIsBoss = true;
    mEnemyFlags &= ~0x80020;
    setLife(sActorMgr->mStageWork->mDegTailLife);
    if (mLife > 0) {
        updateSpeed();
    } else {
        setLife((s16)mHitAttr->mLife);
    }
    mBodyShape->mAttribute = 0xE0;
    if (mHasEventFlag && !isFlagOn(0)) {
        mStateMachine.change(cState_Event);
    } else {
        mStateMachine.change(cState_Move);
    }
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->mFlags |= 0x140000;
}

EnemyDegTail::~EnemyDegTail()
{

}

void EnemyDegTail::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
}

void EnemyDegTail::stopReflectSounds()
{
    stopSE(sead::SafeString("SE_EN_REFLECT_SWORD"), 0);
    stopSE(sead::SafeString("SE_EN_REFLECT_HAMMER"), 0);
    stopSE(sead::SafeString("SE_EN_REFLECT_NET"), 0);
}

bool EnemyParts::addAttack(Collider* collider)
{
    if (collider) {
        u8 attackNum = mAttackNum;
        if (attackNum < 7) {
            if (attackNum != 0) {
                s32 v = attackNum & 1;
                for (s32 i = 0; (u32)v > (u32)i; i++) {
                    if (mAttacks[i] == collider) return true;
                }
                if ((u32)v < attackNum) {
                    do {
                        if (mAttacks[v] == collider || mAttacks[v + 1] == collider) return true;
                        v += 2;
                    } while (attackNum > (u32)v);
                }
            }
            mAttacks[attackNum] = collider;
            mAttackNum++;
            return true;
        }
    }
    return false;
}
