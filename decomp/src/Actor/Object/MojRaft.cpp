#include "Actor/Object/MojRaft.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RaftReturnStep.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069D6FC;
extern s32 data_0069D700;
extern s32 data_0069D704;
extern s32 data_0069D708;
extern u8 data_0069D70C[];
extern u8 data_0069D714[];
extern s32 data_0070C168;
extern sead::Vector3f sRaftOtherShorePosition;

bool PlayerMgr::pullRaft()
{
    return mStateMgr->pullRaft();
}

bool MojRaft::onMoveContact(ContactInfo* contact)
{
    s32 result;
    if ((contact->mAttribute & 0x7E0) != 0x180) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_ObjIceFloor) {
                result = 0;
                return result;
            }
        }
        return onContact(contact);
    }
    recordContact(&mContactFlags, contact);
    result = 1;
    return result;
}

void MojRaft::updateEffects()
{
    s32 bc0[37];
    f32 x;
    if (!mIsPulled) {
        if (mMoveEffect.isAlive() && mIsMoveEffectOn == 1) {
            xlink::EventELink* event = mMoveEffect.mEvent;
            if (event && event->mId == mMoveEffect.mId) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
            }
            mIsMoveEffectOn = false;
        }
        bool isShown = mIsPlayerOn;
        s32 wanted = 1;
        if (isShown == wanted) {
            isShown = mIsSinkAnimPlaying;
            wanted = 0;
        }
        if (isShown == wanted) {
            if (!mWaitEffect.isAlive()) {
                if (mEventPlayer.mEffects) {
                    xlink::EventELink* event2 = mWaitEffect.mEvent;
                    if (event2 && event2->mId == mWaitEffect.mId) event2->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)bc0 + 8), mEventPlayer.mEffects, "Wait");
                    copy<2>(&mWaitEffect, (void*)((s32)bc0 + 8));
                    return;
                }
                mWaitEffect.mEvent = NULL;
                mWaitEffect.mId = 0;
            }
        } else if (mWaitEffect.isAlive()) {
            xlink::EventELink* event3 = mWaitEffect.mEvent;
            if (event3 && event3->mId == mWaitEffect.mId) {
                nw::eft::EmitterSet* emitterSet2 = event3->mEffect.mEmitterSet;
                if (emitterSet2 && event3->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                event3->mFlags = event3->mFlags & ~4 | 8;
            }
        }
    } else {
        if (mWaitEffect.isAlive()) {
            xlink::EventELink* event4 = mWaitEffect.mEvent;
            if (event4 && event4->mId == mWaitEffect.mId) {
                nw::eft::EmitterSet* emitterSet3 = event4->mEffect.mEmitterSet;
                if (emitterSet3 && event4->mEffect.mCreateId == emitterSet3->mCreateId && emitterSet3->mEmitterNum > 0) emitterSet3->mIsFading = 1;
                event4->mFlags = event4->mFlags & ~4 | 8;
            }
        }
        if (!mIsMoveEffectOn) {
            if (!mEventPlayer.mEffects) {
                mMoveEffect.mEvent = NULL;
                mMoveEffect.mId = 0;
            } else {
                xlink::EventELink* event5 = mMoveEffect.mEvent;
                if (event5 && event5->mId == mMoveEffect.mId) event5->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)bc0, mEventPlayer.mEffects, "Move");
                copy<2>(&mMoveEffect, bc0);
            }
            mIsMoveEffectOn = true;
        }
        ((sead::Vector3f*)bc0)->setSub(mPosition, mPrevPosition);
        s32 v13 = field<s32>(bc0, 0x8);
        field<s32>(bc0, 0x20) = field<s32>(bc0, 0x0);
        field<s32>(bc0, 0x28) = v13;
        field<f32>(bc0, 0x24) = 0.0f;
        ((sead::Vector3f*)((s32)bc0 + 32))->normalize();
        f32 x17 = field<f32>(bc0, 0x20);
        if (x17 == 0.0f && field<f32>(bc0, 0x28) == 0.0f) {
            xlink::EventELink* event6 = mMoveEffect.mEvent;
            if (event6) {
                if (event6->mId == mMoveEffect.mId) event6->setPosition(&mPosition);
            }
        } else {
            xlink::EventELink* event7 = mMoveEffect.mEvent;
            if (event7 && event7->mId == mMoveEffect.mId) {
                field<f32>(bc0, 0x10) = 0.0f;
                field<f32>(bc0, 0x14) = 1.0f;
                field<f32>(bc0, 0x18) = 0.0f;
                f32 x22 = x17 * 0.0f + field<f32>(bc0, 0x24) * 1.0f + field<f32>(bc0, 0x28) * 0.0f;
                if (!(x22 > 0.0f)) x22 = -x22;
                if (x22 > 0.999f) {
                    field<f32>(bc0, 0x10) = 1.0f;
                    field<f32>(bc0, 0x14) = 0.0f;
                }
                crossProduct((sead::Vector3f*)((s32)bc0 + 0x78), (sead::Vector3f*)((s32)bc0 + 16), (sead::Vector3f*)((s32)bc0 + 32));
                copy<3>((void*)((s32)bc0 + 0x60), (void*)((s32)bc0 + 0x78));
                ((sead::Vector3f*)((s32)bc0 + 0x60))->normalize();
                crossProduct((sead::Vector3f*)((s32)bc0 + 0x78), (sead::Vector3f*)((s32)bc0 + 32), (sead::Vector3f*)((s32)bc0 + 0x60));
                copy<3>((void*)((s32)bc0 + 0x6C), (void*)((s32)bc0 + 0x78));
                ((sead::Vector3f*)((s32)bc0 + 0x6C))->normalize();
                field<s32>(bc0, 0x30) = field<s32>(bc0, 0x60);
                field<s32>(bc0, 0x40) = field<s32>(bc0, 0x64);
                field<s32>(bc0, 0x50) = field<s32>(bc0, 0x68);
                field<s32>(bc0, 0x34) = field<s32>(bc0, 0x6C);
                field<s32>(bc0, 0x44) = field<s32>(bc0, 0x70);
                field<s32>(bc0, 0x54) = field<s32>(bc0, 0x74);
                field<s32>(bc0, 0x38) = field<s32>(bc0, 0x20);
                field<s32>(bc0, 0x48) = field<s32>(bc0, 0x24);
                field<s32>(bc0, 0x58) = field<s32>(bc0, 0x28);
                field<s32>(bc0, 0x3C) = bits(mPosition.x);
                field<s32>(bc0, 0x4C) = bits(mPosition.y);
                field<s32>(bc0, 0x5C) = bits(mPosition.z);
                mMoveEffect.mEvent->setMatrix((sead::Matrix34f*)((s32)bc0 + 0x30), 1.0f);
            }
            playSE2(sead::SafeString("SE_Raft_MOVE"), NULL);
        }
    }
}

void MojRaft::updateAnim()
{
    AnimRequest request;
    AnimTrack* track = mAnimator->mTracks;
    if (!track->mIsLoop) {
        f32 frame = track->mFrame;
        if (!(track->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L30;
        } else if (frame != track->mEndFrame) {
            goto L30;
        }
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mIsSinkAnimPlaying = false;
    }
L30:;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void MojRaft::postCalc(s32 result)
{
    if (sPlayerMgr->hasFallenIntoLava()) mIsReturnWanted = true;
    if (result == 0 && sEventMgr->mCurrent) {
        placeOnWater();
        mBody->mModel->setPosition(&mPosition);
        mBody->update();
        mModel->updateMatrix();
    }
    Actor::postCalc(result);
}

void MojRaft::updatePull()
{
    sead::Vector3f raftMove;
    sead::Vector3f correction;
    MojRaft* isPlayerOn;
    f32 x;
    if (!mIsPulled) {
        isPlayerOn = (MojRaft*)mIsPlayerOn;
        if ((u32)(s32)isPlayerOn != (u32)1) return;
        isPlayerOn = (MojRaft*)sPlayerMgr->isPlayerState(0x4E);
        if (!isPlayerOn) return;
    }
    mIsPulled = false;
    isPlayerOn = (MojRaft*)sPlayerMgr->pullRaft();
    if (isPlayerOn) {
        mIsPulled = true;
        sPlayerMgr->getMove(&raftMove);
        raftMove.y = 0.0f;
        mPosition.setAdd(mPosition, raftMove);
        f32 radius = 1.0f;
        correction = *&sead::Vector3f::zero;
        s32 actorId = getActorId();
        if (actorId == cActorId_MojLargeRaft) radius = 1.5f;
        if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, radius) != 0) {
            correction.y = 0.0f;
            mPosition.setAdd(mPosition, correction);
        }
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        mBody->mModel->setPosition(&mPosition);
        mBody->update();
        f32 reach = 1.3f;
        s32 actorId2 = getActorId();
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (actorId2 == cActorId_MojLargeRaft) reach = 1.8f;
        sead::Vector3f* prevPosition = sPlayerMgr2->getPrevPosition();
        isPlayerOn = this;
        f32 playerX = prevPosition->x - mPosition.x;
        if (!(playerX > reach)) {
            f32 minusReach = -reach;
            if (!(playerX < minusReach)) {
                sead::Vector3f* prevPosition2 = sPlayerMgr->getPrevPosition();
                isPlayerOn = this;
                f32 playerZ = prevPosition2->z - mPosition.z;
                if (!(playerZ > reach) && !(playerZ < minusReach)) return;
            }
        }
        isPlayerOn->mIsPulled = false;
    }
}

void MojRaft::updateReturn()
{
    f32 height;
    F3 q1;
    F3 q2;
    F3 q3;
    if (mReturnStep == cRaftReturnStep_None && (mIsPlayerOn == 1 || mIsPulled == 1)) return;
    s32 actorId = getActorId();
    if (actorId == cActorId_MojLargeRaft) {
        RaftReturnStep returnStep = mReturnStep;
        if (returnStep == cRaftReturnStep_Sink) {
            u8 sinkFrames = mReturnFrames;
            if (sinkFrames >= 0x3C) {
                mReturnStep = cRaftReturnStep_Rise;
                mReturnFrames = 0;
                q1 = getReturnPosition();
                f32 returnPosition3 = q1.v[0];
                f32 returnPosition4 = q1.v[1];
                f32 returnPosition5 = q1.v[2];
                mPosition.x = returnPosition3;
                mPosition.y = returnPosition4 - 0.59999996f;
                mPosition.z = returnPosition5;
                goto L4D;
            }
            mReturnFrames = sinkFrames + 1;
            height = mPosition.y - 0.01f;
        } else {
            if (returnStep != cRaftReturnStep_Rise) {
                q3 = getReturnPosition();
                f32 returnPosition15 = q3.v[0];
                f32 returnPosition17 = q3.v[2];
                if (returnPosition15 == mPosition.x && returnPosition17 == mPosition.z) {
                    mIsReturnWanted = false;
                    return;
                }
                if (mIsReturnWanted != 1) return;
                mIsReturnWanted = false;
                mReturnStep = cRaftReturnStep_Sink;
                mReturnFrames = 0;
                return;
            }
            u8 riseFrames = mReturnFrames;
            if (riseFrames >= 0x3C) {
                mReturnStep = cRaftReturnStep_None;
                q2 = getReturnPosition();
                f32 returnPosition9 = q2.v[0];
                f32 returnPosition10 = q2.v[1];
                f32 returnPosition11 = q2.v[2];
                mPosition.x = returnPosition9;
                mPosition.y = returnPosition10;
                mPosition.z = returnPosition11;
                goto L4D;
            }
            mReturnFrames = riseFrames + 1;
            height = mPosition.y + 0.01f;
        }
        mPosition.y = height;
    L4D:;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        mBody->mModel->setPosition(&mPosition);
        mBody->update();
    }
}

void MojRaft::placeOnWater()
{
    s32 end[3];
    s32 correction[3];
    s32 query[11];
    sead::Vector3f start;
    s32 x;
    start = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    start.y += 10.0f;
    field<f32>(end, 0x4) = flt(y) - 10.0f;
    x = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    field<s32>(correction, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(correction, 0x0) = x;
    field<s32>(correction, 0x4) = y2;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 128;
    field<s32>(query, 0x0) = (s32)correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) mPosition.y = field<f32>(end, 0x4) + field<f32>(correction, 0x4) + 0.01f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
}

// The shore where the player is: where the raft started, or the other one.
F3 MojRaft::getReturnPosition()
{
    f32 shoreX;
    f32 shoreY;
    f32 shoreZ;
    f32 x;
    if ((data_0070C168 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070C168) != 0) {
        sRaftOtherShorePosition.x = 8.0f;
        sRaftOtherShorePosition.y = 39.5f;
        sRaftOtherShorePosition.z = -50.0f;
    }
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 playerZ = playerPosition->z;
    if (playerPosition->x < 11.0f && playerZ < -42.0f) {
        shoreX = sRaftOtherShorePosition.x;
        shoreY = sRaftOtherShorePosition.y;
        shoreZ = sRaftOtherShorePosition.z;
    } else {
        shoreX = mStartPosition.x;
        shoreY = mStartPosition.y;
        shoreZ = mStartPosition.z;
    }
    return pack(shoreX, shoreY, shoreZ);
}

void MojRaft::createBody(ActorParam* param)
{
    sead::Matrix33f rotation;
    s32 path[19];
    s32 b24[2];
    f32 x;
    s32 isSameRotation;
    const char* pathFormat;
    s32 v2;
    s32 v3;
    s32 newFlags;
    s32 isSameScale;
    s32 scaleFlags;
    mBody = new CollisionBody();
    s32 actorId = getActorId();
    if (actorId != cActorId_MojLargeRaft) {
        pathFormat = "Actor/Raft.kcl";
        v2 = (s32)path + 0xC;
        v3 = 64;
        field<s32>(path, 0x4) = v2;
        field<s32>(path, 0x8) = v3;
    } else {
        pathFormat = "Actor/RaftL.kcl";
        v2 = (s32)path + 0xC;
        v3 = 64;
        field<s32>(path, 0x4) = v2;
        field<s32>(path, 0x8) = v3;
    }
    field<u8>(v3, v2 - 0x1) = 0;
    field<u8>(path, 0xC) = 0;
    field<s32>(path, 0x0) = (s32)data_006F6FE8;
    ((sead::BufferedSafeString*)path)->formatV(pathFormat, args_at(b24));
    mBody->loadModel(*(sead::SafeString*)path);
    makeRotationXYZ(&rotation, 0, param->mAngleY, 0);
    CollisionModel* model = mBody->mModel;
    f32 x17 = rotation.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x17 && x17 <= 1.1920929e-7f) {
        f32 x18 = rotation.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x18 && x18 <= 1.1920929e-7f) {
            f32 x19 = rotation.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x19 && x19 <= 1.1920929e-7f) {
                f32 x20 = rotation.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x20 && x20 <= 1.1920929e-7f) {
                    f32 x21 = rotation.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x21 && x21 <= 1.1920929e-7f) {
                        f32 x22 = rotation.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x22 && x22 <= 1.1920929e-7f) {
                            f32 x23 = rotation.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x23 && x23 <= 1.1920929e-7f) {
                                f32 x24 = rotation.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x24 && x24 <= 1.1920929e-7f) {
                                    f32 x25 = rotation.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x25 && x25 <= 1.1920929e-7f) {
                                        isSameRotation = 1;
                                        goto L82;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSameRotation = 0;
L82:;
    if ((isSameRotation ^ 1) != 0) {
        s32 flags = model->mFlags | 8;
        model->mFlags = flags;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            newFlags = flags & ~4;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model->mRotation, &rotation);
            newFlags = model->mFlags | 4;
        }
        model->mFlags = newFlags;
    }
    CollisionModel* model2 = mBody->mModel;
    f32 x30 = param->mScale.x - model2->mScale.x;
    if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
        f32 x31 = param->mScale.y - model2->mScale.y;
        if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
            f32 x32 = param->mScale.z - model2->mScale.z;
            if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                isSameScale = 1;
                goto LD1;
            }
        }
    }
    isSameScale = 0;
LD1:;
    if ((isSameScale ^ 1) != 0) {
        model2->mFlags |= 8;
        f32 x33 = param->mScale.x;
        f32 x34 = x33 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x34 && x34 <= 1.1920929e-7f) {
            f32 x35 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x35 && x35 <= 1.1920929e-7f) {
                f32 x36 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x36 && x36 <= 1.1920929e-7f) {
                    model2->mScale.x = sead::Vector3f::ones.x;
                    model2->mScale.y = flt((s32)data_007A9258);
                    model2->mScale.z = flt((s32)data_007A925C);
                    scaleFlags = model2->mFlags & ~2;
                    goto L11B;
                }
            }
        }
        model2->mScale.x = x33;
        model2->mScale.y = param->mScale.y;
        model2->mScale.z = param->mScale.z;
        scaleFlags = model2->mFlags | 2;
    L11B:;
        model2->mFlags = scaleFlags;
    }
    mBody->mModel->setPosition(&mPosition);
    mBody->update();
    field<s32>(b24, 0x0) = mId;
    mBody->setOwner((s32*)b24);
    mBody->mRoom = (u16)mRoom;
    s32 v21 = data_0069D704;
    s32 v22 = data_0069D708;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v21;
    mTouchDelegate.mFunction[1] = v22;
    mBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    sCollisionMgr->addBody(mBody, 3);
}

void MojRaft::onTouch(s32* actorId, bool isTouching)
{
    if (isPlayerId(actorId) && !Actor::isPlayerScaled()) mIsPlayerOn = true;
}

void MojRaft::calc()
{
    AnimRequest request;
    bool isPlayerOn = mIsPlayerOn;
    if (isPlayerOn != mWasPlayerOn) {
        mWasPlayerOn = isPlayerOn;
        if (isPlayerOn == 1 && !sPlayerMgr->isPlayerState(0x4E)) {
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mKeepsPrevMoving = false;
            request.mBlendFrames = 0xA;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mAnim = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mAnimator->play(&request);
            playSE(sead::SafeString("SE_Raft_PLAYER_ON"), NULL);
            mIsSinkAnimPlaying = true;
        }
    }
    updatePull();
    updateReturn();
    updateAnim();
    mModel->updateMatrix();
    updateEffects();
    mIsPlayerOn = false;
}

void MojRaft::createAnimator()
{
    AnimRequest request;
    mAnimator = Actor::createAnimator(2, true);
    ModelResource* animResource = mProfile->mModelResources[0];
    for (s32 i = 0; i < 2; i++) {
        mAnimator->loadResource_00169688(i, sMojRaftAnimNames[i], animResource);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
}

MojRaft::MojRaft(ActorParam* param)
    : Actor(param)
{
    mWaitEffect.mEvent = NULL;
    mMoveEffect.mEvent = NULL;
    mMoveDelegate.mOwner = NULL;
    copy<2>((void*)mMoveDelegate.mFunction, (void*)data_0069D70C);
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069D714);
    mModel = NULL;
    mAnimator = NULL;
    mBody = NULL;
    mReturnStep = cRaftReturnStep_None;
    mReturnFrames = 0;
    mIsPlayerOn = false;
    mWasPlayerOn = false;
    mIsPulled = false;
    mIsSinkAnimPlaying = false;
    mIsMoveEffectOn = false;
    mIsReturnWanted = false;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = param->mScale;
    placeOnWater();
    createAnimator();
    createBody(param);
    s32 v10 = data_0069D6FC;
    s32 v11 = data_0069D700;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v10;
    mMoveDelegate.mFunction[1] = v11;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mModel->updateMatrix();
}

MojRaft::~MojRaft()
{

}

void MojRaft::onRoomLeave(s32 kind, s32 roomParity)
{
    ActorBase::onRoomLeave(kind, roomParity);
}

bool PlayerMgr::hasFallenIntoLava()
{
    return mStateMgr->mHasFallenIntoLava;
}

bool PlayerMgr::isPlayerState(s32 state)
{
    return mStateMgr->mState == state ? 1 : 0;
}

sead::Vector3f* PlayerMgr::getPrevPosition()
{
    return &mPlayer->mPrevPosition;
}
