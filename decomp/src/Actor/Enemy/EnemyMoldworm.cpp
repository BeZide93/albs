#include "Actor/Enemy/EnemyMoldworm.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyMoldwormDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays6.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 sEnemyMoldwormSegmentModels[4];

void EnemyMoldworm::postCalc(s32 result)
{
    sead::Vector3f above;
    f32 z;
    f32 y;
    f32 x;
    if (isModelVisible() && (u8)mStateMachine.mState == cState_Wait) {
        s32 railNumber = mRailNumber;
        if (railNumber >= 0) {
            if (!mIsRailPointChosen) {
                MapMgr* sMapMgr2 = sMapMgr;
                if ((sMapMgr2->hasRails() ^ 1) == 0) {
                    sead::PtrArrayImpl* rails = sMapMgr2->getRails();
                    if ((u32)rails->mPtrNum > (u32)railNumber) {
                        void* rail = rails->mPtrs[railNumber];
                        if (rail) {
                            s32 points = field<s32>(rail, 0x28);
                            s32 railPoint = mRailPoint;
                            if (points != 0 && (u32)field<s32>(rail, 0x20) > (u32)railPoint) {
                                s32 point = field<s32>(points, railPoint * 4);
                                if (point != 0) {
                                    copy<3>(&mPrevPosition, (void*)(point + 0x18));
                                    x = field<f32>(point, 0x18);
                                    f32 x2 = field<f32>(point, 0x1C);
                                    f32 x3 = field<f32>(point, 0x20);
                                    mPosition.z = x3;
                                    mPosition.x = x;
                                    mPosition.y = x2;
                                    f32 x4 = mPosition.x;
                                    y = mPosition.y;
                                    mWhirlpoolPosition.z = x3;
                                    mWhirlpoolPosition.x = x4;
                                    mWhirlpoolPosition.y = y;
                                    mWhirlpoolPosition.y = mStartPosition.y;
                                    mIsRailPointChosen = true;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (!mIsWhirlpoolPlaced) {
                f32 y2 = mPosition.y;
                z = mPosition.z;
                above.x = mPosition.x;
                above.y = y2;
                above.z = z;
                above.y = y2 + 5.0f;
                if (isWithoutGround(&above)) {
                    f32 startDistanceSqXZ = getStartDistanceSqXZ();
                    f32 range = mRange;
                    if (!(startDistanceSqXZ > range * range)) goto L2F;
                }
                mPrevPosition = mStartPosition;
                mPosition = mStartPosition;
            L2F:;
                mIsWhirlpoolPlaced = true;
            }
            mWhirlpoolPosition = mPosition;
            mWhirlpoolPosition.y = mStartPosition.y;
        }
    }
    EnemyBase::postCalc(result);
}

void EnemyMoldworm::enterDie()
{
    die(-1);
}

void EnemyMoldworm::createSegments()
{
    AnimRequest animRequest;
    AnimRequest materialAnimRequest;
    s32 r10;
    s32 r8;
    f32 y;
    f32 z;
    f32 x = mModelScale.x;
    Shadow* p = new Shadow(this, 0);
    mHeadShadow = p;
    field<f32>(p, 0x10) = x;
    field<f32>(p, 0x14) = 6.0f;
    field<f32>(p, 0x18) = x;
    (p)->updateScale2();
    Shadow* headShadow = mHeadShadow;
    f32 shadowScale = x * 0.8f;
    headShadow->mOffset.x = 0.0f;
    headShadow->mOffset.y = 0.1f;
    headShadow->mOffset.z = 0.0f;
    mParts.addShadow(mHeadShadow);
    s32 i = 0;
    s32 v6 = i;
    s32 v7 = i;
    do {
        y = mPosition.y;
        z = mPosition.z;
        EnemyMoldwormSegment* segment = &mSegments[i];
        segment->mPosition.x = mPosition.x;
        segment->mPosition.y = y;
        segment->mPosition.z = z;
        segment->mAngle = mAngle;
        segment->unk20 = v7;
        f32 x11 = mModelScale.x;
        f32 y2 = mModelScale.y;
        segment->mScale.z = mModelScale.z;
        segment->mScale.x = x11;
        segment->mScale.y = y2;
        segment->mModel = createActorModel(mProfile, sEnemyMoldwormParam.mModelFlags, sEnemyMoldwormParam.mModelIndex, findModelIndex(0, sEnemyMoldwormModelNames[sEnemyMoldwormSegmentModels[v6]]), v7, v7);
        Animator* p2 = new Animator(4, sEmptyString, 1);
        segment->mAnim = p2;
        (p2)->loadResource_00169688(0, sEnemyMoldwormDamageAnimNames[0], mProfile->mModelResources[0]);
        segment->mAnim->bind(0, segment->mModel);
        segment->mAnim->createBuffers(-1, -1, NULL);
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mTrackNumMax = 3;
        animRequest.mKeepsPrevMoving = v7;
        animRequest.mTrackBuffer[0].mAnim = v7;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        r8 |= 0xFF;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest, 0x20) = r8;
        segment->mAnim->play(&animRequest);
        AnimTrack* tracks = segment->mAnim->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        Animator* anim = segment->mAnim;
        (anim->mTrackNum != 0 ? anim->mTracks : anim->mTracks)->mSpeed = 0.0f;
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyFireMoldworm) {
            segment->mMaterialAnim = new Animator(1, sEmptyString, 1);
            segment->mMaterialAnim->loadResource(0, "Moldworm1", mProfile->mModelResources[0]);
            segment->mMaterialAnim->bind(0, segment->mModel);
            segment->mMaterialAnim->createBuffers(-1, -1, NULL);
            materialAnimRequest.mTracks = &materialAnimRequest.mTrackBuffer[0];
            materialAnimRequest.mTrackNumMax = 3;
            materialAnimRequest.mBlendFrames = 0xA;
            materialAnimRequest.mKeepsPrevMoving = v7;
            materialAnimRequest.mTrackBuffer[0].mAnim = v7;
            materialAnimRequest.mTrackNum = 1;
            r10 |= 0xFF;
            materialAnimRequest.mTrackBuffer[0].mStartFrame = 0.0f;
            materialAnimRequest.mTrackBuffer[0].mSpeed = 1.0f;
            materialAnimRequest.mTrackBuffer[0].mEndFrame = -1.0f;
            materialAnimRequest.mTrackBuffer[0].mWeight = 1.0f;
            field<s32>(&materialAnimRequest, 0x20) = r10;
            segment->mMaterialAnim->play(&materialAnimRequest);
            AnimTrack* tracks2 = segment->mMaterialAnim->mTracks;
            if (tracks2->mFrame != 0.0f) {
                tracks2->mFrame = 0.0f;
                tracks2->mIsFrameSet = true;
            }
            segment->mMaterialAnim->mTracks->mSpeed = 1.0f;
        }
        void* p4 = operator new(32);
        void* p5 = NULL;
        if (p4) {
            new (p4) Shadow(this, (s32)p5);
            p5 = p4;
        }
        segment->mShadow = (Shadow*)p5;
        field<f32>(p5, 0x10) = shadowScale;
        field<f32>(p5, 0x14) = 6.0f;
        field<f32>(p5, 0x18) = shadowScale;
        ((Shadow*)p5)->updateScale2();
        sead::Vector3f* vector3f = &segment->mShadow->mOffset;
        vector3f->x = 0.0f;
        vector3f->y = 0.1f;
        vector3f->z = 0.0f;
        addModel(segment->mModel, 0xB, -1.0f);
        mParts.addShadow(segment->mShadow);
        i++;
        v6++;
    } while (i != 4);
    s32 j = 0;
    do {
        EnemyMoldwormTrailPoint* point = &mTrail[j];
        j++;
        point->mPosition = mPosition;
        s32 angle = mAngle;
        point->mRoll = v7;
        point->mAngle = angle;
        point->mAnimFrame = 0.0f;
    } while (j != 0x64);
}

void EnemyMoldworm::updateSpeed()
{
    f32 speedY;
    f32 y;
    u8 jumpKind = mJumpKind;
    f32 targetSpeed = 0.05f;
    if (jumpKind == 1) {
        f32 height = mAppearHeight - mPosition.y;
        if (!(height > 0.0f)) height = -height;
        if (height < 1.8f) {
            targetSpeed = 0.035f;
            goto L2B;
        }
    } else if (jumpKind == 2) {
        f32 highHeight = mAppearHeight - mPosition.y;
        if (!(highHeight > 0.0f)) highHeight = -highHeight;
        if (highHeight < 4.3f) {
            targetSpeed = 0.025f;
            goto L2B;
        }
    }
    speedY = mVelocity.y - 0.005f;
    if (speedY < -0.5f) speedY = -0.5f;
    mVelocity.y = speedY;
L2B:;
    f32 speed = mSpeed;
    y = mVelocity.y;
    f32 newSpeed = speed + (targetSpeed - speed) * 0.25f;
    mSpeed = newSpeed;
    setVelocity(mAngle, newSpeed);
    mVelocity.y = y;
}

void EnemyMoldworm::enterWait()
{
    f32 x;
    f32 whirlpoolRate;
    s32 v4;
    mSegmentInterval = 11.0f;
    mRoll = 0;
    mWavePhase = 0;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags = mEnemyFlags & ~0x23 | 64;
    disableAttack();
    mEnemyFlags &= ~128;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireMoldworm) {
        s32 duration = toUInt(sGlobalRandom->getF32() * 50.0f + 100.0f);
        mTimer.mDuration = duration;
        if (duration == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mTimer.mTime = 0;
        v4 = 0;
        whirlpoolRate = 0.0125f;
        mWhirlpoolTimer.mDuration = 0x50;
    } else {
        s32 fireDuration = toUInt(sGlobalRandom->getF32() * 30.0f + 60.0f);
        mTimer.mDuration = fireDuration;
        if (fireDuration == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)fireDuration;
        }
        mTimer.mTime = 0;
        whirlpoolRate = 0.033333335f;
        v4 = 0;
        mWhirlpoolTimer.mDuration = 0x1E;
    }
    mWhirlpoolTimer.mRate = whirlpoolRate;
    mWhirlpoolTimer.mTime = v4;
    mIsWhirlpoolPlaced = false;
    changeAnim(0, -1, 0);
}

void EnemyMoldworm::executeReaction()
{
    f32 x;
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    if (mLife <= 0) {
        mStateMachine.change(cState_Die);
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mSegmentInterval = 11.0f;
    mSpeed = 0.0f;
    mDamagePhase = 0;
    mStateMachine.change(cState_AttackMove);
    mMovePhase = 2;
}

void EnemyMoldworm::init()
{
    EnemyBase::init();
    updateSegments();
}

void EnemyMoldworm::updateSegments()
{
    sead::Vector3f offset2;
    f32 bc8;
    sead::Vector3f offset;
    f32 bb4;
    sead::Vector3f joint;
    sead::Matrix34f matrix;
    s32 rotation[3];
    f32 x;
    f32 distance;
    s32 angle;
    f32 z;
    s32 i = 0;
    s32 trailIndex = mTrailIndex;
    f32 segmentInterval = mSegmentInterval;
    s32 pointIndex = trailIndex + (((u32)(s32)(((s64)((u64)(u32)0x51EB851F * (u32)trailIndex)) >> 32) >> 5) * (-0x19) << 2);
    mHeadShadow->followActor();
    EnemyMoldwormTrailPoint* enemyMoldwormTrailPoint = &mTrail[0];
    EnemyMoldwormTrailPoint* trail = enemyMoldwormTrailPoint;
    if ((u32)trailIndex < 0x64) enemyMoldwormTrailPoint = &enemyMoldwormTrailPoint[trailIndex];
    enemyMoldwormTrailPoint->mPosition = mPosition;
    trail[safeIndex(trailIndex, 0x64)].mAngle = mAngle;
    trail[safeIndex(trailIndex, 0x64)].mRoll = mRoll;
    s32 anim = getAnim();
    if (anim == 1) {
        trail[safeIndex(trailIndex, 0x64)].mAnimFrame = mAnim->mTracks->mFrame;
    } else {
        trail[safeIndex(trailIndex, 0x64)].mAnimFrame = 0.0f;
    }
    f32 speed = mSpeed;
    s32 j = 0;
    if (speed < 0.1f) speed = 0.1f;
    while (i != 4) {
        s32 steps = toInt(segmentInterval);
        for (s32 k = 0; k < steps; k++) {
            pointIndex--;
            if (pointIndex < 0) pointIndex = 0x63;
        }
        EnemyMoldwormSegment* segment = &mSegments[i];
        EnemyMoldwormTrailPoint* point = &trail[safeIndex(pointIndex, 0x64)];
        u8 damagePhase = mDamagePhase;
        if (damagePhase == 0) {
            segmentInterval *= 0.87f;
            segment->mPosition = point->mPosition;
            if ((u8)mStateMachine.mState == cState_Reaction) segment->mPosition.y = mPosition.y + -0.3f;
            segment->mAngle = point->mAngle;
        } else if (damagePhase == 1) {
            segmentInterval *= 0.87f;
            if (j == 0) {
                offset.setSub(segment->mPosition, mPosition);
                z = segment->mPosition.z;
                f32 z2 = mPosition.z;
                f32 x9 = segment->mPosition.x - mPosition.x;
                joint.x = 0.0f;
                joint.y = 0.0f;
                joint.z = 0.2f;
                distance = __builtin_sqrtf(x9 * x9 + (z - z2) * (z - z2));
                rotateY(&joint, mAngle);
                joint.setAdd(joint, mPosition);
            } else {
                s32 v7 = j - 1;
                if ((u32)v7 > 4) v7 = 4;
                EnemyMoldwormSegment* previous = &mSegments[v7];
                offset.setSub(segment->mPosition, previous->mPosition);
                f32 x23 = segment->mPosition.x;
                f32 z3 = segment->mPosition.z;
                f32 x24 = previous->mPosition.x;
                f32 z4 = previous->mPosition.z;
                joint.x = 0.0f;
                joint.y = 0.0f;
                joint.z = 0.2f;
                distance = __builtin_sqrtf((x23 - x24) * (x23 - x24) + (z3 - z4) * (z3 - z4));
                rotateY(&joint, mAngle);
                joint.setAdd(joint, previous->mPosition);
            }
            f32 z5 = offset.z;
            f32 x33 = offset.x;
            if (z5 == 0.0f && x33 == 0.0f) {
                angle = 0;
            } else if (!(z5 >= 0.0f)) {
                if (!(x33 >= 0.0f)) {
                    if (!(z5 <= x33)) {
                        angle = (s32)(s32)0xC0000000 - atanTable(z5 / x33);
                    } else {
                        angle = atanTable(x33 / z5) + (s32)(s32)0x80000000;
                    }
                } else if (!(-z5 >= x33)) {
                    angle = atanTable(-z5 / x33) + 0x40000000;
                } else {
                    angle = (s32)(s32)0x80000000 - atanTable(x33 / -z5);
                }
            } else if (!(x33 >= 0.0f)) {
                if (!(z5 >= -x33)) {
                    angle = atanTable(z5 / -x33) + (s32)(s32)0xC0000000;
                } else {
                    angle = -atanTable(-x33 / z5);
                }
            } else if (!(z5 >= x33)) {
                angle = 0x40000000 - atanTable(z5 / x33);
            } else {
                angle = atanTable(x33 / z5);
            }
            sinCos(&bb4, &bc8, angle);
            f32 x62 = bb4;
            if (distance > 0.2f) distance = 0.2f;
            f32 x63 = distance * bc8;
            offset2.x = distance * x62;
            offset2.y = 0.0f;
            offset2.z = x63;
            offset2.setAdd(offset2, joint);
            chaseRate(&segment->mPosition, offset2, speed, 0.3f, 0.5f);
            segment->mPosition.y = point->mPosition.y;
        } else if (damagePhase == 2) {
            chaseRate(&segment->mPosition, mPosition, 1.0f, 0.3f, 0.5f);
            segment->mPosition.y = mPosition.y + -0.3f;
        }
        f32 animFrame = point->mAnimFrame;
        AnimTrack* tracks = segment->mAnim->mTracks;
        if (tracks->mFrame != animFrame) {
            tracks->mFrame = animFrame;
            tracks->mIsFrameSet = true;
        }
        segment->mAnim->apply(segment->mModel, 0);
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyFireMoldworm) {
            segment->mMaterialAnim->update();
            segment->mMaterialAnim->apply(segment->mModel, 0);
        }
        mTailAnimFrame = point->mAnimFrame;
        mTailPosition = segment->mPosition;
        ActorModel* model = segment->mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, segment->mAngle, &segment->mPosition);
        f32 roll = flt(mRoll);
        rotation[0] = 0;
        rotation[1] = 0;
        (f32&)rotation[2] = roll;
        makeMatrixZXY(&matrix, (s32*)rotation, (sead::Vector3f*)&sead::Vector3f::zero);
        ActorModel* model2 = segment->mModel;
        model2->mFlags |= 0x40000000;
        multiplyMatrix(&model2->mMatrix, &model2->mMatrix, &matrix);
        segment->mModel->updateMatrix();
        segment->mShadow->setPosition(&segment->mPosition);
        i++;
        j++;
    }
}

void EnemyMoldworm::startMove()
{
    mRoll = 0;
    mWavePhase = 0;
    mEnemyFlags = (mEnemyFlags | 0x33) & ~64;
    enableAttack();
    mEnemyFlags |= 128;
    mVelocity.y = 0.1f;
    mPitch = (s32)(s32)0xD5555540;
    xlink::EventELink* event = mWhirlpoolEffect.mEvent;
    if (event && event->mId == mWhirlpoolEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) goto L3D;
        }
        nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
        if (emitterSet2 && event->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
L3D:;
    mHasPlayedAppear = false;
    mAppearHeight = mPosition.y;
    changeAnim(0, -1, 0);
}

bool EnemyMoldworm::updateWhirlpool()
{
    s32 handle[2];
    u32 v = mWhirlpoolTimer.mTime;
    if ((s32)v == 0) {
        s32 id = 0;
        xlink::EventELink* event = mWhirlpoolEffect.mEvent;
        if (event && event->mId == mWhirlpoolEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) != 0 || (flags & 64) != 0) goto L3A;
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L3A;
        }
        xlink::UserInstanceELink* userInstanceELink = mEventPlayer.mEffects;
        if (!userInstanceELink) {
            mWhirlpoolEffect.mEvent = (xlink::EventELink*)id;
        } else {
            if (event && event->mId == mWhirlpoolEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Whirlpool");
            id = ((xlink::HandleELink*)handle)->mId;
            mWhirlpoolEffect.mEvent = ((xlink::HandleELink*)handle)->mEvent;
        }
        mWhirlpoolEffect.mId = id;
        xlink::EventELink* newEvent = mWhirlpoolEffect.mEvent;
        if (newEvent && newEvent->mId == mWhirlpoolEffect.mId) newEvent->setPosition(&mWhirlpoolPosition);
    }
L3A:;
    u32 time = mWhirlpoolTimer.mTime;
    u32 v7 = mWhirlpoolTimer.mDuration;
    if (time < v7) mWhirlpoolTimer.mTime = (s32)time + 1;
    return time < v7 ? 0 : 1;
}

void EnemyMoldworm::executeAttackMove()
{
    sead::Vector3f offset3;
    sead::Vector3f offset2;
    sead::Vector3f offset;
    f32 x;
    s32 wavePhase;
    offset = *&sead::Vector3f::zero;
    u8 movePhase = mMovePhase;
    if (movePhase == 0) {
        updateSpeed();
        playAppear();
        if (0.0f < mVelocity.y) goto LBA;
        if (mRailNumber >= 0) {
            mTimer.mDuration = 0xC8;
            mTimer.mRate = 0.005f;
            mTimer.mTime = 0;
        } else {
            s32 duration = toUInt(sGlobalRandom->getF32() * 80.0f + 80.0f);
            mTimer.mDuration = duration;
            if (duration == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)duration;
            }
            mTimer.mTime = 0;
        }
        u32 v6 = sGlobalRandom->getU32(2);
        mRollsBackward = (s32)(v6 & 1) != 0 ? 1 : 0;
        mMovePhase = 1;
    } else if (movePhase != 1) {
        if (movePhase != 2) goto LBA;
        goto L98;
    }
    wavePhase = mWavePhase;
    mWavePhase = !mRollsBackward ? wavePhase + 0xB60B60 : wavePhase + (s32)(s32)0xFF49F4A0;
    offset2.x = 0.0f;
    offset2.y = 0.0f;
    offset2.z = 0.0f;
    if (mRailNumber < 0) {
        s32 wave = mWavePhase << 2;
        f32* p = &sSinCosTable[((u32)wave >> 0x18) * 4];
        offset2.x = (*p + p[1] * ((f32)(u32)(wave & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        rotateY(&offset2, mAngle);
    }
    mPosition.setAdd(mPosition, offset2);
    mVelocity.y = 0.0f;
    if (mRailNumber >= 0) {
        offset3.setSub(mTargetPosition, mPosition);
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
            bool touchesWall = isOnWall();
            if (!touchesWall) {
                f32 offsetX = offset3.x;
                f32 offsetZ = offset3.z;
                if (offsetX * offsetX + offsetZ * offsetZ > 0.25f) goto LBA;
            }
        }
        mIsRailPointChosen = false;
    } else {
        u32 time2 = mTimer.mTime;
        if (time2 < mTimer.mDuration) {
            mTimer.mTime = (s32)time2 + 1;
            bool touchesWall2 = isOnWall();
            if (!touchesWall2) goto LBA;
        }
    }
    mMovePhase = 2;
L98:;
    updateSpeed();
    checkDisappear();
    if (mVelocity.y < 0.0f) {
        s32 roll = mRoll;
        s32 sEnemyMoldwormRollStep2 = sEnemyMoldwormRollStep;
        mRoll = !mRollsBackward ? sEnemyMoldwormRollStep2 + roll : roll - sEnemyMoldwormRollStep2;
    }
    if (0.0f > mVelocity.y && mPosition.y < mStartPosition.y - 6.0f) mStateMachine.change(cState_Wait);
LBA:;
    mPitch = toInt(mVelocity.y * -5368709120.0f);
}

void EnemyMoldworm::enterDamage()
{
    sead::Vector3f toPlayer;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mSpeed = 0.4f;
    mAngle = angleOf(toPlayer);
    mVelocity.y = 0.05f;
    playAnim(1, -1, 0);
    f32 speedY = mVelocity.y;
    setVelocity(mAngle + (s32)(s32)0x80000000, mSpeed);
    mVelocity.y = speedY;
    mTimer.mDuration = 2;
    mTimer.mRate = 0.5f;
    mTimer.mTime = 0;
    mPitch = 0;
    mTailAnimFrame = 0.0f;
}

void EnemyMoldworm::executeNormalMove()
{
    playAppear();
    updateSpeed();
    checkDisappear();
    if (mVelocity.y < 0.0f) {
        s32 sEnemyMoldwormRollStep2 = sEnemyMoldwormRollStep;
        s32 roll = mRoll;
        mRoll = !mRollsBackward ? sEnemyMoldwormRollStep2 + roll : roll - sEnemyMoldwormRollStep2;
    }
    if (0.0f > mVelocity.y && mPosition.y < mStartPosition.y - 6.0f) mStateMachine.change(cState_Wait);
    mPitch = toInt(mVelocity.y * -5368709120.0f);
}

void EnemyMoldworm::enterReaction()
{
    mSegmentInterval = 5.5f;
    mRoll = 0;
    mWavePhase = 0;
    mEnemyFlags &= ~32;
}

void EnemyMoldworm::checkDisappear()
{
    s32 handle[2];
    f32 height;
    if ((mEnemyFlags & 0x30) != 0) {
        s32 actorId = getActorId();
        s32 status = mStatus;
        if (actorId != cActorId_EnemyFireMoldworm) {
            if ((status & 0x4000) != 0) goto L26;
        } else if ((status & 32) != 0) {
            goto L26;
        }
        if (!(mVelocity.y < 0.0f) || !isOnGround()) return;
        height = mStartPosition.y - mPosition.y;
        if (!(height > 0.0f)) height = -height;
        if (height >= 1.0f) return;
    L26:;
        mEnemyFlags &= ~0x30;
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, "Disappear");
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyFireMoldworm) {
            playSE(sead::SafeString("SE_Moldworm_DISAPPEAR"), NULL);
        } else {
            playSE(sead::SafeString("SE_FireMoldworm_DISAPPEAR"), NULL);
        }
        disableAttack();
        mEnemyFlags &= ~128;
    }
}

void EnemyMoldworm::enterAttackMove()
{
    sead::Vector3f toTarget;
    f32 x;
    sead::Random* random;
    u32 newPoint;
    sead::Vector3f* target;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    startMove();
    s32 railNumber = mRailNumber;
    if (railNumber >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        if ((sMapMgr2->hasRails() ^ 1) != 0) goto L46;
        sead::PtrArrayImpl* rails = sMapMgr2->getRails();
        if ((u32)rails->mPtrNum <= (u32)railNumber) goto L46;
        void* rail = rails->mPtrs[railNumber];
        if (!rail) goto L46;
        s32 tries = 0;
        for (;;) {
            random = getRandom();
            newPoint = random->getU32(mRailPointNum);
            if (mRailPoint == (s32)newPoint) {
                tries++;
                if (tries < 0x64) continue;
                break;
            }
            if (tries >= 0x64) break;
        L34:;
            mRailPoint = newPoint;
            s32 points = field<s32>(rail, 0x28);
            if (points == 0 || (u32)field<s32>(rail, 0x20) <= newPoint) goto L46;
            s32 point = field<s32>(points, newPoint * 4);
            if (point == 0) goto L46;
            f32 x5 = field<f32>(point, 0x18);
            f32 x6 = field<f32>(point, 0x1C);
            target = &mTargetPosition;
            target->z = field<f32>(point, 0x20);
            target->x = x5;
            target->y = x6;
            vector3f2 = &toTarget;
            vector3f3 = &mPosition;
            goto L45;
        }
        newPoint = (s32)newPoint + 1;
        if ((s32)newPoint < mRailPointNum) goto L34;
        newPoint = 0;
        goto L34;
    }
    target = Actor::getPlayerPosition();
    vector3f3 = &mPosition;
    vector3f2 = &toTarget;
L45:;
    vector3f2->setSub(*target, *vector3f3);
L46:;
    mAngle = angleOf(toTarget);
    mMovePhase = 0;
}

void EnemyMoldworm::enterNormalMove()
{
    startMove();
    mAngle = toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f);
    s32 v3 = sGlobalRandom->getU32(2) & 1;
    if (v3 != 0) v3 = 1;
    mRollsBackward = v3;
}

void EnemyMoldworm::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        mSegmentInterval = 5.5f;
        mRoll = 0;
        mWavePhase = 0;
    }
}

EnemyReactionKind EnemyMoldworm::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 actorId2;
    if (reaction != cRT_AttackBack) {
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyFireMoldworm) {
            s8 kind = damage->mKind;
            if (kind == 5 || kind == 8 || kind == 0xE || kind == 0xD) {
                s32 attackAngle = angleOf(damage->mAttackDirection);
                sPlayerMgr->damageWithFire(false, attackAngle, -mAttack->mAttr.mDamage, 0.3f);
                if (kind == 8) goto L3D;
                return cRT_None;
            }
            if (kind == 9 || kind == 0xA || kind == 3 || kind == 1 || reaction == cRT_DalianFaint) return cRT_None;
        }
        actorId2 = getActorId();
        if (((actorId2 == cActorId_EnemyFireMoldworm && reaction != cRT_IceKnockBack) || (reaction != cRT_IceKnockBack && reaction != cRT_HammerShockFreeze && reaction != cRT_BoomerangHookshotFreeze && reaction != cRT_DalianFaint && reaction != cRT_TornadoFreeze && reaction != cRT_Comeback && reaction != cRT_Launch ? 0 : 1) == 0) && mDamagePhase == 0) {
            showHit(mHit, 0xC, 1, 1);
            mDamagePhase = 1;
            mStateMachine.change(cState_Damage);
            return cRT_None;
        }
    L3D:;
        mStatus |= 128;
        return reaction;
    }
    return cRT_None;
}

EnemyMoldwormSegment::EnemyMoldwormSegment()
{
    mAngle = 0;
    unk20 = 0;
}

void EnemyMoldworm::calc()
{
    s32 rotation[4];
    sead::Matrix34f rollMatrix;
    f32 x;
    s32 trailIndex = mTrailIndex + 1;
    mTrailIndex = trailIndex;
    if ((u32)trailIndex >= 0x64) mTrailIndex = 0;
    if (updateDamage()) {
        if (mDamagePhase == 0) {
            s8 state = mStateMachine.mState;
            if (state != 3 && state != 5 && checkReaction(0, NULL)) {
                mPitch = 0;
                mStateMachine.change(cState_Reaction);
            }
        }
        mStateMachine.execute();
        move();
        if ((u8)mStateMachine.mState != cState_Wait) updateCollision();
        updateModel(NULL, 0);
        updateMaterialAnim(0);
        updateSegments();
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyFireMoldworm) {
            f32 x38 = sead::Vector3f::zero.x;
            f32 z = sead::Vector3f::zero.z;
            mBodyOffset.x = x38;
            mBodyOffset.y = 0.0f;
            mBodyOffset.z = z;
            mAttackOffset.x = x38;
            mAttackOffset.y = 0.0f;
            mAttackOffset.z = z;
        }
        f32 roll = flt(mRoll);
        rotation[0] = 0;
        rotation[1] = 0;
        (f32&)rotation[2] = roll;
        makeMatrixZXY(&rollMatrix, (s32*)rotation, (sead::Vector3f*)&sead::Vector3f::zero);
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        multiplyMatrix(&model->mMatrix, &mModel->mMatrix, &rollMatrix);
        mModel->updateMatrix();
    }
}

void EnemyMoldworm::executeDie()
{
    mWavePhase = 0;
    mRoll = 0;
    mEnemyFlags |= 0x1000;
}

void EnemyMoldworm::executeWait()
{
    f32 playerDistanceSq2 = getPlayerDistanceSq();
    f32 playerRange = mPlayerRange;
    mPosition.y = mStartPosition.y;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    s32 isPlayerNear = playerDistanceSq2 < playerRange * playerRange ? 1 : 0;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    if (isPlayerNear != 0) {
        u32 time2 = mTimer.mTime;
        if (mTimer.mDuration > time2) mTimer.mTime = (s32)time2 + 1;
    }
    if (mTimer.mDuration <= mTimer.mTime && updateWhirlpool()) mStateMachine.change(mRailNumber < 0 && isPlayerNear == 0 ? 1 : 2);
}

EnemyMoldworm::EnemyMoldworm(ActorParam* param)
    : EnemyBase(param, &sEnemyMoldwormParam)
{
    f32 x;
    void* rail;
    sead::Random* random;
    u32 newPoint;
    f32 y;
    s32 i = 0;
    mStateMachine.mOwner = (EnemyMoldworm*)i;
    mStateMachine.mEnter = (StateMachine<EnemyMoldworm>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<EnemyMoldworm>::Execute*)i;
    mStateMachine.mExit = (StateMachine<EnemyMoldworm>::Exit*)i;
    mHeadShadow = (Shadow*)i;
    mTailPosition = mPosition;
    mTargetPosition = mPosition;
    mSegmentInterval = 11.0f;
    mSpeed = 0.0f;
    mRange = 0.0f;
    mPlayerRange = 0.0f;
    mTailAnimFrame = 0.0f;
    mAppearHeight = 0.0f;
    mRailNumber = -1;
    mRailPointNum = i;
    mRailPoint = -1;
    mTrailIndex = i;
    mRoll = i;
    mWhirlpoolTimer.mTime = i;
    mWhirlpoolTimer.mDuration = i;
    mWhirlpoolTimer.mRate = 1.0f;
    mTimer.mTime = i;
    mTimer.mDuration = i;
    mTimer.mRate = 1.0f;
    mWavePhase = i;
    mJumpKind = i;
    mHasPlayedAppear = i;
    mIsRailPointChosen = i;
    mRollsBackward = i;
    mIsWhirlpoolPlaced = i;
    mMovePhase = i;
    mDamagePhase = i;
    mWhirlpoolEffect.mEvent = (xlink::EventELink*)i;
    createAnim(4);
    do {
        addAnim(i, sEnemyMoldwormAnimNames[i]);
        i++;
    } while (i < 4);
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyMoldworm::enterWait, &EnemyMoldworm::executeWait, NULL);
    mStateMachine.registerState(cState_NormalMove, "cState_NormalMove", &EnemyMoldworm::enterNormalMove, &EnemyMoldworm::executeNormalMove, NULL);
    mStateMachine.registerState(cState_AttackMove, "cState_AttackMove", &EnemyMoldworm::enterAttackMove, &EnemyMoldworm::executeAttackMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyMoldworm::enterReaction, &EnemyMoldworm::executeReaction, NULL);
    mStateMachine.registerState(cState_Damage, "cState_Damage", &EnemyMoldworm::enterDamage, &EnemyMoldworm::executeDamage, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyMoldworm::enterDie, &EnemyMoldworm::executeDie, NULL);
    mWhirlpoolPosition = mStartPosition;
    f32 range = (f32)param->mArgs[1] * 0.5f;
    mRange = range;
    if (range == 0.0f) mRange = 4.0f;
    f32 playerRange = (f32)param->mArgs[2] * 0.5f;
    mPlayerRange = playerRange;
    if (playerRange == 0.0f) mPlayerRange = 3.0f;
    f32 jumpKind = (f32)param->mArgs[3];
    if (jumpKind < 0.0f) {
        jumpKind = 0.0f;
    } else if (jumpKind > 2.0f) {
        jumpKind = 2.0f;
    }
    mJumpKind = toUInt(jumpKind);
    mStunAnim = 3;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mEnemyFlags |= 0x800;
    setMoveKind(1);
    createSegments();
    mAttackOffset.x = 0.0f;
    mAttackOffset.y = -1.0f;
    mAttackOffset.z = 0.0f;
    mBodyOffset.x = 0.0f;
    mBodyOffset.y = -1.0f;
    mBodyOffset.z = 0.0f;
    s32 railNumber = param->mRails[0];
    mRailNumber = railNumber;
    if (railNumber >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        if ((sMapMgr2->hasRails() ^ 1) == 0) {
            sead::PtrArrayImpl* railArray = sMapMgr2->getRails();
            if ((u32)railArray->mPtrNum > (u32)railNumber) {
                rail = railArray->mPtrs[railNumber];
                if (!rail) goto L19D;
                mRailPointNum = field<s32>(rail, 0x20);
                goto L19D;
            }
        }
        rail = NULL;
    L19D:;
        s32 tries = 0;
        for (;;) {
            random = getRandom();
            newPoint = random->getU32(mRailPointNum);
            if (mRailPoint == (s32)newPoint) {
                tries++;
                if (tries < 0x64) continue;
                break;
            }
            if (tries >= 0x64) break;
        L1B4:;
            mRailPoint = newPoint;
            s32 points = field<s32>(rail, 0x28);
            if (points == 0 || (u32)field<s32>(rail, 0x20) <= newPoint) goto L1CE;
            s32 point = field<s32>(points, newPoint * 4);
            if (point == 0) goto L1CE;
            copy<3>(&mPrevPosition, (void*)(point + 0x18));
            f32 x32 = field<f32>(point, 0x18);
            f32 x33 = field<f32>(point, 0x1C);
            f32 x34 = field<f32>(point, 0x20);
            mPosition.z = x34;
            mPosition.x = x32;
            mPosition.y = x33;
            f32 x35 = mPosition.x;
            y = mPosition.y;
            mWhirlpoolPosition.z = x34;
            mWhirlpoolPosition.x = x35;
            mWhirlpoolPosition.y = y;
            mWhirlpoolPosition.y = mStartPosition.y;
            mIsRailPointChosen = true;
            goto L1CE;
        }
        newPoint = (s32)newPoint + 1;
        if ((s32)newPoint < mRailPointNum) goto L1B4;
        newPoint = 0;
        goto L1B4;
    }
L1CE:;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireMoldworm) {
        mBodyShape->mAttribute = 0xA0;
        createMaterialAnim(1);
        addMaterialAnim(0, "Moldworm1");
        startMaterialAnim();
        playMaterialAnim(0, 0);
        setMaterialAnimFrame(0.0f);
        setMaterialAnimSpeed(1.0f);
        updateMaterialAnim(0);
    }
    mStateMachine.change(cState_Wait);
}

EnemyMoldworm::~EnemyMoldworm()
{

}

f32 Actor::getStartDistanceSqXZ()
{
    f32 x = mStartPosition.x - mPosition.x;
    f32 x2 = mStartPosition.z - mPosition.z;
    return x * x + x2 * x2;
}
