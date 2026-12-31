#include "Actor/Object/MojJumpStandBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/BombJump.hpp"
#include "Actor/Object/JumpStandDownStep.hpp"
#include "Actor/Object/JumpStandRise.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjBombBase.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerCollidersParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/S_00725B50.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069D2E8[];
extern s32 data_0069D2F0;
extern s32 data_0069D2F4;
extern s32 data_0069D2F8;
extern s32 data_0069D2FC;
extern s32 data_0069D300;
extern f32 data_0069D304;
extern s32 data_00726958;
extern S_00725B50* data_0072695C;

bool ObjBombBase::startBigJump(s32 angle)
{
    if (mIsJumpRequested || (u8)mStateMachine.mState == cState_JumpThrown) return false;
    mIsJumpRequested = true;
    mAngle = angle;
    mJumpKind = cBombJump_Big;
    return true;
}

bool ObjBombBase::startJump(s32 angle)
{
    if (mIsJumpRequested || (u8)mStateMachine.mState == cState_JumpThrown) return false;
    mAngle = angle;
    mIsJumpRequested = true;
    mJumpKind = cBombJump_Small;
    return true;
}

bool PlayerMgr::startBigHammerJump(s32 angle)
{
    return mStateMgr->startHammerJump(1, angle);
}

bool PlayerStateMgr::startHammerJump(u8 isBig, s32 angle)
{
    if ((sPlayerStateInfos[mState].mFlags & 4) != 0 && mMover->isMovingIntoLedge(-1.0f) && !mPlayer->isDead() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
        s32* p = mCurrentState->changeState((PlayerStateId)(isBig != 0 ? 5 : 4));
        if (p) {
            field<u8>(p, 0x0) = isBig;
            p[1] = angle;
            return true;
        }
    }
    return false;
}

bool MojJumpStandBase::onHit(ContactInfo* contact)
{
    mHit->add(NULL, contact);
    return false;
}

bool MojJumpStandBase::onModelBodyHit(ContactInfo* contact)
{
    mModelBodyHit->add(NULL, contact);
    return false;
}

void MojJumpStandBase::executeGoDown()
{
    sead::Vector3f offset2;
    sead::Vector3f center2;
    sead::Vector3f offset;
    sead::Vector3f center;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    f32 newHeight = 0.1f + mHeightMax * (1.0f - ((s32)duration == 0 || (s32)time == 0 ? 0.0f : (duration <= time ? 1.0f : (f32)(u32)time * mMoveTimer.mRate)));
    mHeight = newHeight;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    CollisionShape* shape = mShape;
    if (shape) {
        field<f32>(shape, 0x5C) = newHeight;
        offset.x = 0.0f;
        offset.y = newHeight * 0.5f;
        offset.z = 0.0f;
        CollisionShape* shape2 = mShape;
        center.setAdd(mPosition, offset);
        shape2->mPosition = center;
        mShape->update();
    }
    CollisionShape* hitShape = mHitShape;
    if (hitShape) {
        f32 height = mHeight;
        field<f32>(hitShape, 0x5C) = height;
        offset2.x = 0.0f;
        offset2.y = height * 0.7f;
        offset2.z = 0.0f;
        CollisionShape* hitShape2 = mHitShape;
        center2.setAdd(mPosition, offset2);
        hitShape2->mPosition = center2;
        mHitShape->update();
    }
    CollisionBody* modelBody = mModelBody;
    if (modelBody) {
        modelBody->mModel->setPosition(&mPosition);
        mModelBody->update();
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Down);
    }
}

// Bit 17 of the hit kinds stands for the player's feet.
void MojJumpStandBase::onTouch(s32* actorId, bool isTouching)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (*actorId == playerId) {
            HitInfo* hit = mHit;
            hit->mKindMask |= 0x20000;
            return;
        }
    }
    if (mIsPushing) {
        Actor* actor = sActorMgr->mTable.findById(*actorId);
        if (actor) {
            ObjBombS* objBombS = sead::DynamicCast<ObjBombS>(actor);
            if (objBombS) {
                s32 angle = mAngle;
                if (!mIsBig) {
                    objBombS->startJump(angle);
                    return;
                }
                objBombS->startBigJump(angle);
            }
        }
    }
}

void MojJumpStandBase::onModelBodyTouch(s32* otherId)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (*otherId == playerId) {
            HitInfo* modelBodyHit = mModelBodyHit;
            modelBodyHit->mKindMask |= 0x20000;
        }
    }
}

void MojJumpStandBase::executePushing()
{
    sead::Vector3f offset2;
    sead::Vector3f center2;
    sead::Vector3f offset;
    sead::Vector3f center;
    f32 progress;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    if (mMoveTimer.mTime >= duration) {
        mIsPushing = false;
    } else {
        mIsPushing = true;
        mBody->mIsEnabled = true;
        u32 duration2 = mMoveTimer.mDuration;
        if ((s32)duration2 != 0) {
            u32 time2 = mMoveTimer.mTime;
            if ((s32)time2 != 0) {
                progress = duration2 <= time2 ? 1.0f : (f32)(u32)time2 * mMoveTimer.mRate;
                goto L23;
            }
        }
        progress = 0.0f;
    L23:;
        f32 newHeight = progress * mHeightMax;
        mHeight = newHeight;
        CollisionShape* shape = mShape;
        if (shape) {
            field<f32>(shape, 0x5C) = newHeight;
            offset.x = 0.0f;
            offset.y = newHeight * 0.5f;
            offset.z = 0.0f;
            CollisionShape* shape2 = mShape;
            center.setAdd(mPosition, offset);
            shape2->mPosition = center;
            mShape->update();
        }
        CollisionShape* hitShape = mHitShape;
        if (hitShape) {
            f32 height = mHeight;
            field<f32>(hitShape, 0x5C) = height;
            offset2.x = 0.0f;
            offset2.y = height * 0.7f;
            offset2.z = 0.0f;
            CollisionShape* hitShape2 = mHitShape;
            center2.setAdd(mPosition, offset2);
            hitShape2->mPosition = center2;
            mHitShape->update();
        }
        CollisionBody* modelBody = mModelBody;
        if (modelBody) {
            modelBody->mModel->setPosition(&mPosition);
            mModelBody->update();
        }
        if (mHit->mKindMask != 0) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (!mIsBig) {
                if (sPlayerMgr2) sPlayerMgr2->startHammerJump(mAngle);
            } else if (sPlayerMgr2) {
                sPlayerMgr2->startBigHammerJump(mAngle);
            }
        }
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mIsPushing = false;
        mStateMachine.change(cState_Wait);
    }
}

void MojJumpStandBase::enterDown()
{
    mBody->mIsEnabled = false;
    mDownStep = cJumpStandDownStep_Wait;
    mPlayerFrames = 0;
}

void MojJumpStandBase::enterWait()
{
    mBody->mIsEnabled = true;
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    AnimRequest request2(0, 0xA, false);
    mMaterialAnimator->play(&request2);
    AnimTrack* tracks2 = mMaterialAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

void MojJumpStandBase::enterGoDown()
{
    mBody->mIsEnabled = true;
    AnimRequest request(1, 0xA, false);
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    AnimRequest request2(1, 0xA, false);
    mMaterialAnimator->play(&request2);
    AnimTrack* tracks2 = mMaterialAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    s32 frames = toUInt(mAnimator->mTracks->mEndFrame);
    mMoveTimer.mDuration = frames;
    if (frames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mMoveTimer.mTime = 0;
    if (mIsBig == 1) {
        playSE(sead::SafeString("SE_JumpStandL_DOWN"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_JumpStandS_DOWN"), NULL);
}

void MojJumpStandBase::enterPushing()
{
    mBody->mIsEnabled = false;
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    AnimRequest request2(1, 0xA, false);
    mMaterialAnimator->play(&request2);
    AnimTrack* tracks2 = mMaterialAnimator->mTracks;
    f32 endFrame = tracks2->mEndFrame;
    if (tracks2->mFrame != endFrame) {
        tracks2->mFrame = endFrame;
        tracks2->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = -1.0f;
    mMoveTimer.mDuration = 7;
    mMoveTimer.mRate = 0.14285715f;
    mMoveTimer.mTime = 0;
    if (mIsBig == 1) {
        playSE(sead::SafeString("SE_JumpStandL_UP"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_JumpStandS_UP"), NULL);
}

void MojJumpStandBase::calc()
{
    s32 b80[19];
    CollisionBody* collisionBody;
    f32 x;
    ActorBase* actorBase;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    u8 v6 = mLinkCount;
    field<s32>(b80, 0x14) = (s32)&mModelBody;
    if (v6 != 0) {
        s32 i = 0;
        if (v6 <= 0) goto L110;
        field<s32>(b80, 0x8) = (s32)data_006F5D5C;
        for (;;) {
            actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
            if (actorBase) {
                if ((data_00726958 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726958) != 0) data_0072695C = (S_00725B50*)field<s32>(b80, 0x8);
                if (!actorBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072695C)) actorBase = NULL;
                if (actorBase) break;
            }
            i++;
            if (mLinkCount <= i) goto L110;
        }
        ((sead::Vector3f*)b80)->setAdd(*(sead::Vector3f*)((u8*)actorBase + 0x3D0), mLinkOffset);
        copy<3>(&mPosition, b80);
        ActorModel* model = mModel;
        if (model) {
            model->mFlags |= 0x40000000;
            makeRotationZXY(&model->mMatrix, 0, mAngle, 0);
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            model2->mMatrix.m[0][3] = mPosition.x;
            model2->mMatrix.m[1][3] = mPosition.y;
            model2->mMatrix.m[2][3] = mPosition.z;
            mModel->updateMatrix();
        }
        CollisionShape* shape = mShape;
        if (shape) {
            f32 height = mHeight;
            field<f32>(shape, 0x5C) = height;
            field<f32>(b80, 0x18) = 0.0f;
            field<f32>(b80, 0x1C) = height * 0.5f;
            field<f32>(b80, 0x20) = 0.0f;
            CollisionShape* shape2 = mShape;
            ((sead::Vector3f*)((s32)b80 + 0x38))->setAdd(mPosition, *(sead::Vector3f*)((s32)b80 + 0x18));
            copy<3>(&shape2->mPosition, (void*)((s32)b80 + 0x38));
            mShape->update();
        }
        CollisionShape* hitShape = mHitShape;
        if (hitShape) {
            f32 height2 = mHeight;
            field<f32>(hitShape, 0x5C) = height2;
            field<f32>(b80, 0x24) = 0.0f;
            field<f32>(b80, 0x28) = height2 * 0.7f;
            field<f32>(b80, 0x2C) = 0.0f;
            CollisionShape* hitShape2 = mHitShape;
            ((sead::Vector3f*)((s32)b80 + 0x34))->setAdd(mPosition, *(sead::Vector3f*)((s32)b80 + 0x24));
            copy<3>(&hitShape2->mPosition, (void*)((s32)b80 + 0x34));
            mHitShape->update();
        }
        CollisionBody* modelBody = mModelBody;
        if (!modelBody) goto L110;
        modelBody->mModel->setPosition(&mPosition);
        collisionBody = (CollisionBody*)field<s32>(field<s32>(b80, 0x14), 0x0);
    } else {
        RailMover* railMover = mRailMover;
        if (!railMover || !railMover->mFirstPoint || (mWaitsForFlag && !isFlagOn(0))) goto L110;
        mRailMover->update();
        mRailMover->getPosition(&mPosition);
        ActorModel* model3 = mModel;
        if (model3) {
            model3->mFlags |= 0x40000000;
            makeRotationZXY(&model3->mMatrix, 0, mAngle, 0);
            ActorModel* model4 = mModel;
            model4->mFlags |= 0x40000000;
            model4->mMatrix.m[0][3] = mPosition.x;
            model4->mMatrix.m[1][3] = mPosition.y;
            model4->mMatrix.m[2][3] = mPosition.z;
            mModel->updateMatrix();
        }
        CollisionShape* shape3 = mShape;
        if (shape3) {
            f32 height3 = mHeight;
            field<f32>(shape3, 0x5C) = height3;
            field<f32>(b80, 0x34) = 0.0f;
            field<f32>(b80, 0x38) = height3 * 0.5f;
            field<f32>(b80, 0x3C) = 0.0f;
            CollisionShape* shape4 = mShape;
            ((sead::Vector3f*)((s32)b80 + 64))->setAdd(mPosition, *(sead::Vector3f*)((s32)b80 + 0x34));
            copy<3>(&shape4->mPosition, (void*)((s32)b80 + 64));
            mShape->update();
        }
        CollisionShape* hitShape3 = mHitShape;
        if (hitShape3) {
            f32 height4 = mHeight;
            field<f32>(hitShape3, 0x5C) = height4;
            field<f32>(b80, 0x30) = 0.0f;
            field<f32>(b80, 0x34) = height4 * 0.7f;
            field<f32>(b80, 0x38) = 0.0f;
            CollisionShape* hitShape4 = mHitShape;
            ((sead::Vector3f*)((s32)b80 + 0x3C))->setAdd(mPosition, *(sead::Vector3f*)((s32)b80 + 0x30));
            copy<3>(&hitShape4->mPosition, (void*)((s32)b80 + 0x3C));
            mHitShape->update();
        }
        CollisionBody* modelBody2 = mModelBody;
        s32 v30 = field<s32>(b80, 0x14);
        if (!modelBody2) goto L110;
        modelBody2->mModel->setPosition(&mPosition);
        collisionBody = (CollisionBody*)field<s32>(v30, 0x0);
    }
    collisionBody->update();
L110:;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    if (mHit->mKindMask != 0 || mModelBodyHit->mKindMask != 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            getMove((sead::Vector3f*)b80, sPlayerMgr2->mPlayerPosition);
            field<s32>(b80, 0xC) = 0;
            getTurn((s32*)((s32)b80 + 0xC));
            sPlayerMgr->addCarryMove((sead::Vector3f*)b80, (s32*)((s32)b80 + 0xC));
        }
    }
    if ((u8)mStateMachine.mState != cState_Wait && getPlayerDistanceSq_00521238() < 9.0f) {
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        if (sPlayerMgr3) sPlayerMgr3->disableSafePoint();
    }
    mHit->reset();
    mModelBodyHit->reset();
}

void MojJumpStandBase::executeDown()
{
    JumpStandDownStep downStep = mDownStep;
    JumpStandDownStep* timer = &mDownStep;
    if (downStep == cJumpStandDownStep_Wait) {
        JumpStandRise rise = mRise;
        if (rise == cJumpStandRise_Time) {
            if (mStateMachine.mTimer < 0x5A) return;
        } else {
            if (rise != cJumpStandRise_Player) return;
            if (mHit->mKindMask == 0) {
                mPlayerFrames = 0;
                return;
            }
            s32 playerFrames = mPlayerFrames + 1;
            mPlayerFrames = playerFrames;
            if ((u32)playerFrames < 0xF) return;
        }
        *timer = cJumpStandDownStep_PlayAnim;
        return;
    }
    if (downStep == cJumpStandDownStep_PlayAnim) {
        *timer = cJumpStandDownStep_WaitPush;
        AnimRequest request(2, 0xA, false);
        mAnimator->play(&request);
        AnimTrack* tracks = mAnimator->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        mStateMachine.mTimer = 0;
        return;
    }
    if (downStep == cJumpStandDownStep_WaitPush) {
        timer = (JumpStandDownStep*)mStateMachine.mTimer;
        if ((u32)(s32)timer >= (u32)0x1E) mStateMachine.change(cState_Pushing);
    }
}

void MojJumpStandBase::executeWait()
{
    s32 layers = 0x400;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        CollisionShape* shape = mShape;
        if ((shape->mMax.y - shape->mMin.y) * 0.5f + mPosition.y > sPlayerMgr2->mPlayerPosition->y) layers = 0x600;
    }
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, layers, NULL, NULL);
    HitKind kind = mHit->mKind;
    if (kind == cHitKind_Sword) {
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        if (sPlayerMgr3 && sPlayerMgr3->startSwordRecoil(&mPosition, false, 0.25f)) sSoundMgr->playSystemSE("SE_JumpStand_REFLECT_SWORD", NULL);
    } else if (kind == cHitKind_Hammer) {
        mStateMachine.change(cState_GoDown);
    }
}

MojJumpStandBase::MojJumpStandBase(ActorParam* param)
    : Actor(param)
{
    s32 string2[19];
    f32 x;
    u8 linkCount;
    CollisionBody* modelBody;
    sead::FormatFixedSafeString<64>* formatFixedSafeString;
    s32 isSameRotation;
    s32 v43;
    s32 isSameScale;
    s32 v47;
    mDownStep = cJumpStandDownStep_Wait;
    mStateMachine.mOwner = NULL;
    ((sead::FormatFixedSafeString<64>*)string2)->mStringTop = NULL;
    field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x0) = 1;
    ((sead::FormatFixedSafeString<64>*)string2)->mBufferSize = 0;
    mModel = createModel(1, 0, 0, field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x0), (s32)((sead::FormatFixedSafeString<64>*)string2)->mStringTop, ((sead::FormatFixedSafeString<64>*)string2)->mBufferSize);
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mRailMover = NULL;
    mBody = new CollisionBody();
    mModelBody = NULL;
    mShape = createShape(0);
    mHitShape = createShape(0);
    mHit = new HitInfo();
    mModelBodyHit = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D2E8);
    mHitDelegate.mOwner = this;
    s32 v8 = data_0069D2F0;
    s32 v7 = data_0069D2F4;
    mModelBodyHitDelegate.mOwner = this;
    mModelBodyHitDelegate.mFunction[0] = v8;
    mModelBodyHitDelegate.mFunction[1] = v7;
    s32 v9 = data_0069D2F8;
    field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x10) = (s32)&mTouchDelegate;
    s32 v10 = data_0069D2FC;
    mTouchDelegate.mFunction[0] = v9;
    mTouchDelegate.mFunction[1] = v10;
    mTouchDelegate.mOwner = this;
    s32 v11 = data_0069D300;
    f32 x25 = data_0069D304;
    mModelBodyTouchDelegate.mOwner = this;
    mModelBodyTouchDelegate.mFunction[0] = v11;
    (f32&)mModelBodyTouchDelegate.mFunction[1] = x25;
    mLinkOffset.x = 0.0f;
    mLinkOffset.y = 0.0f;
    mLinkOffset.z = 0.0f;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mWaitsForFlag = flagNums;
    mMoveTimer.mDuration = 0xFFFF;
    mMoveTimer.mRate = 0.000015259022f;
    mMoveTimer.mTime = 0;
    mIsPushing = false;
    s32 actorId = getActorId();
    s32 v12 = actorId;
    s32 v13 = cActorId_MojJumpStandS;
    if (v12 == v13) mIsBig = false;
    if (v12 != v13) mIsBig = true;
    s32 actorId2 = getActorId();
    if (actorId2 != cActorId_MojLiftJumpStandL) {
        s32 actorId3 = getActorId();
        if (actorId3 != cActorId_MojLiftJumpStandCave) goto LCA;
    }
    linkCount = param->mLinkCount;
    if (linkCount != 0) {
        s32 i = 0;
        if (linkCount > 0) {
            field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0xC) = (s32)data_006F5D5C;
            do {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
                if (actorBase) {
                    if ((data_00726958 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726958) != 0) data_0072695C = (S_00725B50*)field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0xC);
                    if (!actorBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072695C)) actorBase = NULL;
                    if (actorBase) {
                        ((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[16])->setSub(mPosition, *(sead::Vector3f*)((u8*)actorBase + 0x3D0));
                        copy<3>(&mLinkOffset, (void*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[16]);
                    }
                }
                i++;
            } while (param->mLinkCount > i);
        }
    } else {
        mRailMover = new RailMover(param);
    }
    mModelBody = new CollisionBody();
LCA:;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mAnimator = new Animator(3, sEmptyString, 1);
    for (s32 j = 0; j < 3; j++) {
        mAnimator->loadResource_00169688(j, sMojJumpStandAnimNames[j], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    mMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 k = 0; k < 2; k++) {
        mMaterialAnimator->loadResource(k, sMojJumpStandMaterialAnimNames[k], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    if (mBody) {
        CollisionShape* shape = mShape;
        f32 x78 = field<f32>(shape, 0x5C);
        mHeight = x78;
        mHeightMax = x78;
        field<u16>(((sead::FormatFixedSafeString<64>*)string2), 0x4) = 0x2A4;
        shape->mAttribute = 0x2A4;
        CollisionShape* hitShape = mHitShape;
        field<u16>(((sead::FormatFixedSafeString<64>*)string2), 0x4) = 0x2A4;
        hitShape->mAttribute = 0x2A4;
        CollisionShape* shape2 = mShape;
        shape2->mFlags |= 2;
        CollisionShape* hitShape2 = mHitShape;
        hitShape2->mFlags |= 2;
        mBody->mShape = mShape;
        ((sead::FormatFixedSafeString<64>*)string2)->mBufferSize = mId;
        mBody->setOwner(&((sead::FormatFixedSafeString<64>*)string2)->mBufferSize);
        mBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mBody, 2);
        mBody->mTouchDelegate = (TouchDelegate*)field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x10);
    }
    if (mModelBody) {
        s32 actorId4 = getActorId();
        if (actorId4 != cActorId_MojLiftJumpStandCave) {
            sead::FormatFixedSafeString<64> string("Actor/JumpStandMove.kcl");
            modelBody = mModelBody;
            formatFixedSafeString = &string;
        } else {
            new (((sead::FormatFixedSafeString<64>*)string2)) sead::FormatFixedSafeString<64>("Actor/JumpStandMoveCave.kcl");
            modelBody = mModelBody;
            formatFixedSafeString = ((sead::FormatFixedSafeString<64>*)string2);
        }
        modelBody->loadModel(*formatFixedSafeString);
        makeRotationXYZ((sead::Matrix33f*)((sead::FormatFixedSafeString<64>*)string2), param->mAngleX, param->mAngleY, param->mAngleZ);
        CollisionModel* model3 = mModelBody->mModel;
        f32 x87 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x0) - model3->mRotation.m[0][0];
        if (-1.1920929e-7f <= x87 && x87 <= 1.1920929e-7f) {
            f32 x88 = flt((s32)((sead::FormatFixedSafeString<64>*)string2)->mStringTop) - model3->mRotation.m[0][1];
            if (-1.1920929e-7f <= x88 && x88 <= 1.1920929e-7f) {
                f32 x89 = flt(((sead::FormatFixedSafeString<64>*)string2)->mBufferSize) - model3->mRotation.m[0][2];
                if (-1.1920929e-7f <= x89 && x89 <= 1.1920929e-7f) {
                    f32 x90 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0xC) - model3->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x90 && x90 <= 1.1920929e-7f) {
                        f32 x91 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x10) - model3->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x91 && x91 <= 1.1920929e-7f) {
                            f32 x92 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x14) - model3->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x92 && x92 <= 1.1920929e-7f) {
                                f32 x93 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x18) - model3->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x93 && x93 <= 1.1920929e-7f) {
                                    f32 x94 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x1C) - model3->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x94 && x94 <= 1.1920929e-7f) {
                                        f32 x95 = field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x20) - model3->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x95 && x95 <= 1.1920929e-7f) {
                                            isSameRotation = 1;
                                            goto L1E0;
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
    L1E0:;
        if ((isSameRotation ^ 1) != 0) {
            s32 v42 = model3->mFlags | 8;
            model3->mFlags = v42;
            if (field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x0) == 0x3F800000 && flt((s32)((sead::FormatFixedSafeString<64>*)string2)->mStringTop) == 0.0f && flt(((sead::FormatFixedSafeString<64>*)string2)->mBufferSize) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0xC) == 0.0f && field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x10) == 0x3F800000 && field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x14) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x18) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x1C) == 0.0f && field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x20) == 0x3F800000) {
                model3->mRotation.m[0][0] = 1.0f;
                model3->mRotation.m[0][1] = 0.0f;
                model3->mRotation.m[0][2] = 0.0f;
                model3->mRotation.m[1][0] = 0.0f;
                model3->mRotation.m[1][1] = 1.0f;
                model3->mRotation.m[1][2] = 0.0f;
                model3->mRotation.m[2][0] = 0.0f;
                model3->mRotation.m[2][1] = 0.0f;
                model3->mRotation.m[2][2] = 1.0f;
                v43 = v42 & ~4;
            } else {
                copyMatrix(&model3->mRotation, (sead::Matrix33f*)((sead::FormatFixedSafeString<64>*)string2));
                v43 = model3->mFlags | 4;
            }
            model3->mFlags = v43;
        }
        mModelBody->mModel->setPosition(&mPosition);
        CollisionModel* model4 = mModelBody->mModel;
        f32 x100 = param->mScale.x - model4->mScale.x;
        if (-1.1920929e-7f <= x100 && x100 <= 1.1920929e-7f) {
            f32 x101 = param->mScale.y - model4->mScale.y;
            if (-1.1920929e-7f <= x101 && x101 <= 1.1920929e-7f) {
                f32 x102 = param->mScale.z - model4->mScale.z;
                if (-1.1920929e-7f <= x102 && x102 <= 1.1920929e-7f) {
                    isSameScale = 1;
                    goto L229;
                }
            }
        }
        isSameScale = 0;
    L229:;
        if ((isSameScale ^ 1) != 0) {
            model4->mFlags |= 8;
            f32 x103 = param->mScale.x;
            f32 x104 = x103 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x104 && x104 <= 1.1920929e-7f) {
                f32 x105 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x105 && x105 <= 1.1920929e-7f) {
                    f32 x106 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x106 && x106 <= 1.1920929e-7f) {
                        model4->mScale.x = sead::Vector3f::ones.x;
                        model4->mScale.y = flt((s32)data_007A9258);
                        model4->mScale.z = flt((s32)data_007A925C);
                        v47 = model4->mFlags & ~2;
                        goto L26D;
                    }
                }
            }
            model4->mScale.x = x103;
            model4->mScale.y = param->mScale.y;
            model4->mScale.z = param->mScale.z;
            v47 = model4->mFlags | 2;
        L26D:;
            model4->mFlags = v47;
        }
        field<s32>(((sead::FormatFixedSafeString<64>*)string2), 0x0) = mId;
        mModelBody->setOwner((s32*)((sead::FormatFixedSafeString<64>*)string2));
        mModelBody->mRoom = -1;
        sCollisionMgr->addBody(mModelBody, 3);
        mModelBody->update();
        mModelBody->mTouchDelegate = (TouchDelegate*)&mModelBodyTouchDelegate;
    }
    mFlags |= 1;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    CollisionShape* shape3 = mShape;
    if (shape3) {
        f32 height = mHeight;
        field<f32>(shape3, 0x5C) = height;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x1C) = 0.0f;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x20) = height * 0.5f;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x24) = 0.0f;
        CollisionShape* shape4 = mShape;
        ((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[4])->setAdd(mPosition, *(sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[16]);
        copy<3>(&shape4->mPosition, (void*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[4]);
        mShape->update();
    }
    CollisionShape* hitShape3 = mHitShape;
    if (hitShape3) {
        f32 height2 = mHeight;
        field<f32>(hitShape3, 0x5C) = height2;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0xC) = 0.0f;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x10) = height2 * 0.7f;
        field<f32>(((sead::FormatFixedSafeString<64>*)string2), 0x14) = 0.0f;
        CollisionShape* hitShape4 = mHitShape;
        ((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[12])->setAdd(mPosition, *(sead::Vector3f*)((sead::FormatFixedSafeString<64>*)string2)->mBuffer);
        copy<3>(&hitShape4->mPosition, (void*)&((sead::FormatFixedSafeString<64>*)string2)->mBuffer[12]);
        mHitShape->update();
    }
    CollisionBody* modelBody2 = mModelBody;
    if (modelBody2) {
        modelBody2->mModel->setPosition(&mPosition);
        mModelBody->update();
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojJumpStandBase::enterWait, &MojJumpStandBase::executeWait, NULL);
    mStateMachine.registerState(cState_GoDown, "cState_GoDown", &MojJumpStandBase::enterGoDown, &MojJumpStandBase::executeGoDown, NULL);
    mStateMachine.registerState(cState_Down, "cState_Down", &MojJumpStandBase::enterDown, &MojJumpStandBase::executeDown, NULL);
    mStateMachine.registerState(cState_Pushing, "cState_Pushing", &MojJumpStandBase::enterPushing, &MojJumpStandBase::executePushing, NULL);
    mStateMachine.change(cState_Wait);
    s32 rise = (u8)(u16)param->mArgs[0];
    mRise = (JumpStandRise)rise;
    if ((u32)rise >= 3) mRise = cJumpStandRise_Time;
}

void PlayerMgr::disableSafePoint()
{
    mStateMgr->mCanSetSafePoint = false;
}

bool PlayerMgr::startHammerJump(s32 angle)
{
    return mStateMgr->startHammerJump(0, angle);
}
