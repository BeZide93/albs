#include "Actor/Object/ObjPot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotFloor.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjPotState.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern f32 data_006A2754;
extern f32 data_006A2758;
extern f32 data_006A275C;
extern f32 data_006A2760;

void SndObj::stopAfter(s32 delay, s32 fadeFrames)
{
    if (delay > 0) {
        if (0xFFFFFF <= delay) delay = 0xFFFFFE;
        mStopDelay = delay;
        mStopFadeFrames = fadeFrames;
        return;
    }
    if (mIsWaiting) mIsWaiting = false;
    mStopFadeFrames = 0;
    mStopDelay = 0xFFFFFF;
    mHandle->stop(fadeFrames);
}

void SndObj::setStartDelay(s32 frames)
{
    if (!mIsStarted) mStartDelay = (u32)frames < 0x1000000 ? frames + mBaseStartDelay : 0;
}

void SoundHandle::stopAfter(s32 delay, s32 fadeFrames)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->stopAfter(delay, fadeFrames);
}

void SoundHandle::setStartDelay(s32 frames)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setStartDelay(frames);
}

void ObjPot::createEventPlayer()
{
    Actor::createEventPlayer();
    if ((u16)mArgs[1] == 0xF) {
        mEventPlayer.setVariation(1);
        return;
    }
    mEventPlayer.setVariation(0);
}

void EventPlayer::setVariation(s32 variation)
{
    EventPlayer* self = this;
    xlink::UserInstanceELink* effects = self->mEffects;
    if (effects) {
        effects->mConditions[1] = variation;
        self = (EventPlayer*)self->mSounds;
        if (self) self->mEffects = (xlink::UserInstanceELink*)variation;
    }
}

void ObjPot::changeState(ObjPotState state)
{
    s32 b1c[2];
    if (state == cObjPotState_Wait) {
        mHeightScale = 1.0f;
        mShadow->setVisible(false);
    } else if (state == cObjPotState_Carried) {
        mShadow->setVisible(false);
        sSoundMgr->playLiftSound(true);
    } else if (state == cObjPotState_Thrown) {
        mShadow->setVisible(true);
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        mThrowTimer.mDuration = 0x13;
        mThrowTimer.mRate = 0.05263158f;
        mThrowTimer.mTime = 0;
        mBaseHeight = playerPosition->y;
        field<s32>(b1c, 0x0) = mId;
        initCollider(&mCollider, mShape, mHitAttr, (s32*)b1c, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
        mGravity = 0.027f;
        sSoundMgr->playThrowSound(this, true);
    } else if (state == cObjPotState_Fall) {
        mShadow->setVisible(false);
        mFallMotion.startFall();
    }
    mState = state;
}

void ObjPot::updateModel()
{
    f32 x;
    f32 y;
    f32 z;
    ActorModel* potModel = mPotModel;
    potModel->mFlags |= 0x40000000;
    makeMatrixY(&potModel->mMatrix, mAngle, &mPosition);
    ActorModel* potModel2 = mPotModel;
    f32 scale = mScale.y * mHeightScale;
    potModel2->mFlags |= 0x40000000;
    potModel2->mScale.x = scale;
    potModel2->mScale.y = scale;
    potModel2->mScale.z = scale;
    mPotModel->updateMatrix();
    y = mPosition.y;
    f32 shapeHeightMax = mShapeHeightMax;
    CollisionShape* shape = mShape;
    f32 x10 = mPosition.x;
    z = mPosition.z;
    if (y > shapeHeightMax) y = shapeHeightMax;
    f32 shapeOffsetY = mShapeOffsetY;
    shape->mPosition.x = x10;
    shape->mPosition.y = y + shapeOffsetY;
    shape->mPosition.z = z;
    mShape->update();
    mShadow->setPosition(&mShadowPosition);
}

void ObjPot::updateThrown()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 sound[24];
    sead::Vector3f correction;
    sead::Vector3f offset;
    sead::Vector3f vector;
    f32 nextGravity;
    f32 fallSpeed;
    s32 v10;
    u32 time = mThrowTimer.mTime;
    u32 v = mThrowTimer.mDuration;
    if (time < v) mThrowTimer.mTime = (s32)time + 1;
    f32 y = mVelocity.y;
    f32 gravity = mGravity;
    s32 isThrowDone = time < v ? 0 : 1;
    f32 x = (-0.8f - y) * 0.25f;
    if (!(x > 0.0f)) x = -x;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > gravity) {
        x = gravity;
    }
    if (!(y < -0.8f)) {
        if (!(y > -0.8f)) goto L37;
        fallSpeed = y - x;
        if (!(fallSpeed <= -0.8f) && !(fallSpeed > y)) goto L36;
    } else {
        fallSpeed = y + x;
        if (!(-0.8f <= fallSpeed) && !(y > fallSpeed)) goto L36;
    }
    mVelocity.y = -0.8f;
    goto L37;
L36:;
    mVelocity.y = fallSpeed;
L37:;
    mPosition.setAdd(mPosition, mVelocity);
    f32 x7 = 1.0f;
    f32 x8 = 0.25f * (mPosition.y - mBaseHeight - 0.0f) / 2.0f + x7;
    if (x8 > 1.0f) x7 = x8;
    mHeightScale = x8;
    mHeightScale = x7;
    if (isThrowDone != 0) {
        if (!mIsThrowOver) {
            mIsThrowOver = true;
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind == cFloorKind_Valley || (floorKind == cFloorKind_None && mFloorState == cObjPotFloor_Unknown)) {
                changeState(cObjPotState_Fall);
                return;
            }
        } else {
            f32 gravity2 = mGravity;
            f32 x13 = (0.1f - gravity2) * 0.5f;
            if (!(x13 > 0.0f)) x13 = -x13;
            if (x13 < 0.0f) {
                x13 = 0.0f;
            } else if (x13 > 0.0025f) {
                x13 = 0.0025f;
            }
            if (!(gravity2 < 0.1f)) {
                if (!(gravity2 > 0.1f)) goto L8E;
                nextGravity = gravity2 - x13;
                if (!(nextGravity <= 0.1f) && !(nextGravity > gravity2)) goto L8D;
            } else {
                nextGravity = gravity2 + x13;
                if (!(0.1f <= nextGravity) && !(gravity2 > nextGravity)) goto L8D;
            }
            mGravity = 0.1f;
            goto L8E;
        L8D:;
            mGravity = nextGravity;
        L8E:;
            f32 x15 = mVelocity.z * 0.975f;
            mVelocity.x *= 0.975f;
            mVelocity.z = x15;
        }
    }
    f32 y2 = mPosition.y;
    f32 shapeHeightMax = mShapeHeightMax;
    offset.x = 0.0f;
    f32 x16 = 0.5f;
    if (y2 - shapeHeightMax > 0.0f) x16 = x16 - (y2 - shapeHeightMax);
    offset.y = x16;
    offset.z = 0.0f;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    s32 v5 = moveAndCollide(&correction, &offset, 0xDDF, 0.5f);
    if (v5 == 0) {
        bool v7 = isInWater();
        if (!v7 && !mTouchesQuicksand) {
            bool v8 = touchesValley();
            if (!v8) {
                ObjPotFloor floorState = mFloorState;
                if (floorState == cObjPotFloor_Unknown) {
                    s32 v9 = func_00521054();
                    if (v9 == 0) goto L1F0;
                    f32 y3 = mStartPosition.y;
                    f32 x21 = mPosition.y - 0.2f;
                    if (!(y3 < x21)) y3 = x21;
                    mFloorHeight = y3;
                    FloorKind floorKind7 = getFloorKind(&mPosition, true, &mFloorHeight, false);
                    if (floorKind7 != cFloorKind_Valley && floorKind7 != cFloorKind_None) {
                        if (floorKind7 == cFloorKind_Water) goto L1EE;
                        v10 = 3;
                        goto L1EF;
                    }
                } else {
                    if (floorState == cObjPotFloor_Hole) {
                        if (isThrowDone == 0) goto L1F0;
                        goto L1D5;
                    }
                    if (floorState == cObjPotFloor_Water) {
                        f32 floorHeight = mFloorHeight;
                        if (!(mPosition.y <= floorHeight)) goto L1F0;
                        mPosition.y = floorHeight;
                        mIsDead = true;
                        ((EventPlayerHost&)*this).playWaterFall();
                        goto L1F0;
                    }
                    if (floorState != cObjPotFloor_Ground) goto L1F0;
                    if (mPosition.y <= mFloorHeight) {
                        mIsDead = true;
                        goto L1F0;
                    }
                    FloorKind floorKind13 = getFloorKind(&mPosition, true, &mFloorHeight, false);
                    if (floorKind13 != cFloorKind_Valley) {
                        if (floorKind13 == cFloorKind_Water) goto L1EE;
                        goto L1F0;
                    }
                }
                mFloorState = cObjPotFloor_Hole;
                goto L1F0;
            L1EE:;
                v10 = 2;
            L1EF:;
                mFloorState = (ObjPotFloor)v10;
                goto L1F0;
            }
        L1D5:;
            changeState(cObjPotState_Fall);
        } else if (!mIsBroken) {
            bool v15 = isInWater();
            if (v15) {
                new (((SoundHandle*)sound)) SoundHandle();
                s32 actorId = getActorId();
                if (actorId != cActorId_ObjPotSkull) {
                    playSE(sead::SafeString("SE_Pot_BREAK"), ((SoundHandle*)sound));
                } else {
                    playSE(sead::SafeString("SE_Skull_BREAK"), ((SoundHandle*)sound));
                }
                bool v20 = ((SoundHandle*)sound)->isAttached();
                if (v20) {
                    ((SoundHandle*)sound)->setLowPassFilterFrequency(0, -0.3f);
                    ((SoundHandle*)sound)->stopAfter(0x23, 0);
                }
                playSE(sead::SafeString("SE_OBJ_FALL_WATER"), ((SoundHandle*)sound));
                ((SoundHandle*)sound)->setStartDelay(5);
                ((SoundHandle*)sound)->SoundHandle::~SoundHandle();
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsBroken = true;
            vector.setAdd(mPosition, sead::Vector3f::ey);
            dropItem(&vector, mAngle, (s8)(u16)mArgs[1]);
        }
    L1F0:;
        bool v35 = isFallenOut();
        if (v35) mIsDead = true;
        field<s32>(((SoundHandle*)sound), 0x18) = 0;
        ((SoundHandle*)sound)->mStartInfo.mStartOffset = 0;
        ((SoundHandle*)sound)->mStartInfo.mPlayerId = 0;
        ((SoundHandle*)sound)->mStartInfo.mSequenceSoundInfo.mSequenceFile = (void*)0xFF;
        ((SoundHandle*)sound)->mStartInfo.mPlayerPriority = 0;
        field<s16>(((SoundHandle*)sound), 0x28) = -1;
        ((SoundHandle*)sound)->mStartInfo.mSequenceSoundInfo.mStartLabel = NULL;
        ((SoundHandle*)sound)->mStartInfo.mSequenceSoundInfo.mBankIds[0] = 0;
        field<u8>(((SoundHandle*)sound), 0x38) = 0;
        ((SoundHandle*)sound)->mStartInfo.mPlayerPriority = mId;
        ((SoundHandle*)sound)->mStartInfo.mSequenceSoundInfo.mBankIds[0] = (s32)mShape;
        bool v37 = sCollisionMgr->checkHitInRoom((HitQuery*)&((SoundHandle*)sound)->mStartInfo.mStartOffsetType, 0x24);
        if (v37 && !mIsBroken) {
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_ObjPotSkull) {
                playSE(sead::SafeString("SE_Pot_BREAK"), NULL);
            } else {
                playSE(sead::SafeString("SE_Skull_BREAK"), NULL);
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsBroken = true;
            vector3.setAdd(mPosition, sead::Vector3f::ey);
            dropItem(&vector3, mAngle, (s8)(u16)mArgs[1]);
        }
    } else {
        mPosition.setAdd(mPosition, correction);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mGravity = 0.0f;
        bool v47 = touchesValley();
        if (!v47) {
            if (!mIsBroken) {
                SoundHandle sound2;
                s32 actorId3 = getActorId();
                if (actorId3 != cActorId_ObjPotSkull) {
                    playSE(sead::SafeString("SE_Pot_BREAK"), &sound2);
                } else {
                    playSE(sead::SafeString("SE_Skull_BREAK"), &sound2);
                }
                bool v52 = isInWater();
                if (!v52) {
                    bool v53 = touchesWater();
                    if (v53) {
                        bool v54 = sound2.isAttached();
                        if (v54) {
                            sound2.setLowPassFilterFrequency(0, -0.3f);
                            sound2.stopAfter(0xF, 0);
                        }
                        playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &sound2);
                        sound2.setStartDelay(5);
                    }
                } else {
                    bool v63 = sound2.isAttached();
                    if (v63) {
                        sound2.setLowPassFilterFrequency(0, -0.3f);
                        sound2.stopAfter(0x23, 0);
                    }
                    playSE(sead::SafeString("SE_OBJ_FALL_WATER"), &sound2);
                    sound2.setStartDelay(5);
                }
                ((EventPlayerHost&)*this).playBreak();
                mIsBroken = true;
                vector2.setAdd(mPosition, sead::Vector3f::ey);
                dropItem(&vector2, mAngle, (s8)(u16)mArgs[1]);
            }
        } else {
            changeState(cObjPotState_Fall);
        }
    }
}

bool ObjPot::onMoveContact(ContactInfo* contact)
{
    s32 isAccepted;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x7E0) == 0xC0 && (attribute & 0x1F) == 7) {
        mTouchesQuicksand = true;
        isAccepted = 0;
    } else if (onContact(contact) && (lsl(1, contact->mAttribute & 0x1F) & 0x60) == 0) {
        isAccepted = 1;
    } else {
        isAccepted = 0;
    }
    return isAccepted;
}

void ObjPot::calc()
{
    sead::Vector3f vector;
    HitQuery query;
    sead::Vector3f itemPosition;
    f32 y;
    f32 x;
    if (mIsBroken) {
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    }
    ObjPotState state = mState;
    if (state == cObjPotState_Wait) {
        query.mCorrection = NULL;
        query.mContactDelegate = NULL;
        query.mFilterDelegate = NULL;
        query.mCodeMask = 0xFF;
        query.mOwnerId = 0;
        query.mRoom = -1;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        query.mOwnerId = mId;
        query.mShape = mShape;
        if (sCollisionMgr->checkHitInRoom(&query, 0x1200) && !mIsBroken) {
            s32 actorId = getActorId();
            if (actorId != cActorId_ObjPotSkull) {
                playSE(sead::SafeString("SE_Pot_BREAK"), NULL);
            } else {
                playSE(sead::SafeString("SE_Skull_BREAK"), NULL);
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsBroken = true;
            vector.x = 0.0f;
            vector.y = 0.5f;
            vector.z = 0.0f;
            itemPosition.setAdd(mPosition, vector);
            dropItem(&itemPosition, mAngle, (s8)(u16)mArgs[1]);
        }
    } else if (state == cObjPotState_Carried) {
        sPlayerMgr->getHandsPosition(&mPosition);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        mAngle = *sPlayerMgr2->mPlayerAngle;
        y = sPlayerMgr2->mPlayerPosition->y;
        mBaseHeight = y;
        f32 heightScale = 1.0f;
        f32 x26 = 0.25f * (mPosition.y - y - 0.0f) / 2.0f + heightScale;
        if (x26 > 1.0f) heightScale = x26;
        mHeightScale = x26;
        mHeightScale = heightScale;
    } else if (state == cObjPotState_Thrown) {
        updateThrown();
    } else if (state == cObjPotState_Fall) {
        mPosition.setAdd(mPosition, mVelocity);
        if (mFallMotion.updateFall()) mIsBroken = true;
    }
    updateModel();
}

bool ObjPot::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    f32 x;
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        f32 x5 = velocity->x;
        f32 z = velocity->z;
        if (x5 * x5 + z * z > 0.01f) mVelocity.y = 0.22f;
        mShapeHeightMax = mPosition.y + -0.28f;
        changeState(cObjPotState_Thrown);
        isThrown = true;
    }
    return isThrown;
}

bool ObjPot::onHit(ContactInfo* contact)
{
    sead::Vector3f itemPosition;
    s32 otherId = contact->mOtherId;
    if (otherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if ((actorId == cActorId_MassPotLight || actorId == cActorId_MassPotSkull || actorId == cActorId_MassRockSDark) && !mIsBroken) {
                ((EventPlayerHost&)*this).playBreak();
                mIsBroken = true;
                itemPosition.setAdd(mPosition, sead::Vector3f::ey);
                dropItem(&itemPosition, mAngle, (s8)(u16)mArgs[1]);
            }
        }
    }
    return true;
}

bool ObjPot::onLift(s32 carrierId)
{
    bool isLifted = CarryObject::onLift(carrierId);
    if (isLifted) {
        changeState(cObjPotState_Carried);
        isLifted = true;
    }
    return isLifted;
}

ObjPot::ObjPot(ActorParam* param)
    : CarryObject(param, true), mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0)))
{
    AnimRequest animRequest;
    f32 x;
    mPotModel = NULL;
    mState = cObjPotState_Wait;
    mShadow = createShadow(0);
    mIsBroken = false;
    mIsThrowOver = false;
    mFloorState = cObjPotFloor_Unknown;
    mTouchesQuicksand = false;
    mBaseHeight = 0.0f;
    mHeightScale = 1.0f;
    mShapeOffsetY = 0.5f - getShapeHalfSize(0, 1);
    mThrowTimer.mDuration = 0xFFFF;
    mThrowTimer.mRate = 0.000015259022f;
    mThrowTimer.mTime = 0;
    mScale = param->mScale;
    mFallMotion.mActor = this;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mScale = &mScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    f32 x9 = data_006A2754;
    f32 x10 = data_006A2758;
    mMoveDelegate.mOwner = this;
    (f32&)mMoveDelegate.mFunction[0] = x9;
    (f32&)mMoveDelegate.mFunction[1] = x10;
    f32 x11 = data_006A275C;
    f32 x12 = data_006A2760;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x11;
    (f32&)mHitDelegate.mFunction[1] = x12;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mPotModel = actorModel;
    mModel = actorModel;
    mColorAnimator = new Animator(1, sEmptyString, 1);
    mColorAnimator->loadResource(0, "color", mProfile->mModelResources[0]);
    mColorAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mColorAnimator->play(&animRequest);
    f32 x33 = 0.0f;
    Animator* colorAnimator = mColorAnimator;
    if ((u16)mArgs[1] == 0xF) x33 = 1.0f;
    AnimTrack* tracks = colorAnimator->mTracks;
    if (tracks->mFrame != x33) {
        tracks->mFrame = x33;
        tracks->mIsFrameSet = true;
    }
    mColorAnimator->mTracks->mSpeed = 0.0f;
    mColorAnimator->apply(mPotModel, 0);
    mThrowFrames = 0x13;
    mThrowStartRate = 1.2f;
    mThrowEndRate = 0.3f;
    mShadow->setVisible(false);
    updateModel();
    f32 x42 = mPosition.y + mShapeOffsetY;
    sead::Vector3f* vector3f = &mShape->mPosition;
    f32 z = mPosition.z;
    vector3f->x = mPosition.x;
    vector3f->y = x42;
    vector3f->z = z;
    mShape->update();
}

ObjPot::~ObjPot()
{

}
