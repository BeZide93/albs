#include "Actor/Object/ObjRock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjIceBlock.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjRockState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006A27A4[];
extern f32 data_006A27AC;
extern f32 data_006A27B0;
extern s32 data_006A6C90;
extern s32 data_006A6C94;
extern u8 data_006F4C44[];
extern u8 data_006F4D80[];

void CarryObject::setLiftAction(u8 action)
{
    if (action == 4 || action == 5) mLiftAction = action;
}

bool FallMotion::updateFall()
{
    s32 isDone;
    s32 framesLeft = mFramesLeft;
    if (framesLeft == 0) {
        isDone = 1;
    } else {
        if (framesLeft <= 1) framesLeft = 1;
        sead::Vector3f* scale = mScale;
        f32 oldScale = scale->x;
        f32 newScale = oldScale + (0.1f - oldScale) * (1.0f / (f32)framesLeft);
        scale->x = newScale;
        mScale->z = newScale;
        mScale->y = newScale;
        sead::Vector3f* velocity = mVelocity;
        f32 speedY = velocity->y - 0.005f;
        if (speedY < -0.1f) speedY = -0.1f;
        velocity->y = speedY;
        sead::Vector3f* velocity2 = mVelocity;
        velocity2->x *= 0.5f;
        sead::Vector3f* velocity3 = mVelocity;
        velocity3->z *= 0.5f;
        s32 newFramesLeft = (u8)(mFramesLeft - 1);
        mFramesLeft = newFramesLeft;
        if (newFramesLeft == 0 && mPlaysValley) {
            Actor* actor = mActor;
            ((EventPlayerHost&)*actor).playValley();
        }
        isDone = 0;
    }
    return isDone;
}

void ObjIceBlock::enterWaterDrop()
{
    mShadow->setVisible(false);
    mFallMotion.startWaterDrop();
}

void FallMotion::startWaterDrop()
{
    if (mActor && mHasSound) {
        if (!mIsLarge) {
            mActor->playSE(sead::SafeString("SE_OBJ_FALL_WATER"), NULL);
        } else {
            mActor->playSE(sead::SafeString("SE_OBJ_FALL_WATER_L"), NULL);
        }
    }
    mFramesLeft = 0;
    mVelocity->y = 0.0f;
}

void FallMotion::startSinkSand()
{
    mFramesLeft = 0xB4;
    mVelocity->y = -0.02f;
}

bool FallMotion::updateWaterDrop()
{
    s32 isDone;
    s32 framesLeft = mFramesLeft;
    if (framesLeft == 0) {
        isDone = 1;
    } else {
        if (framesLeft <= 1) framesLeft = 1;
        sead::Vector3f* scale = mScale;
        f32 oldScale = scale->x;
        f32 newScale = oldScale + (0.1f - oldScale) * (1.0f / (f32)framesLeft);
        scale->x = newScale;
        mScale->z = newScale;
        mScale->y = newScale;
        sead::Vector3f* velocity = mVelocity;
        f32 x3 = velocity->y - 0.005f;
        if (x3 < -0.1f) x3 = -0.1f;
        velocity->y = x3;
        sead::Vector3f* velocity2 = mVelocity;
        velocity2->x *= 0.5f;
        sead::Vector3f* velocity3 = mVelocity;
        velocity3->z *= 0.5f;
        mFramesLeft--;
        isDone = 0;
    }
    return isDone;
}

bool FallMotion::updateSinkSand()
{
    s32 isDone;
    if (mFramesLeft == 0) {
        isDone = 1;
    } else {
        sead::Vector3f* scale = mScale;
        f32 scaleX = scale->x;
        scale->z = scaleX;
        mScale->y = scaleX;
        sead::Vector3f* velocity = mVelocity;
        f32 x2 = velocity->y * 0.5f;
        velocity->y = x2;
        mVelocity->y = x2 - 0.002f;
        sead::Vector3f* velocity2 = mVelocity;
        velocity2->x *= 0.75f;
        sead::Vector3f* velocity3 = mVelocity;
        velocity3->z *= 0.75f;
        mFramesLeft--;
        isDone = 0;
    }
    return isDone;
}

FloorKind getFloorKind(sead::Vector3f* position, bool isNear, f32* floorY, bool isValleyOnly)
{
    s32 query2[11];
    s32 lineEnd[3];
    sead::Vector3f lineStart;
    s32 query[11];
    s32 contact[9];
    f32 resultY;
    s32 v = (s32)data_006F4D80;
    f32 startOffset = 0.5f;
    lineStart = *position;
    f32 y = position->y;
    f32 z = position->z;
    s32 kind = 5;
    s32 v3 = v + 8;
    field<f32>(lineEnd, 0x0) = position->x;
    field<f32>(lineEnd, 0x4) = y;
    field<f32>(lineEnd, 0x8) = z;
    if (!isNear) {
        lineStart.y += startOffset;
        field<f32>(lineEnd, 0x4) = y - 12.5f;
        field<s32>(query, 0x0) = 0;
        field<s32>(query, 0x8) = 0;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0xC) = 0;
        field<s32>(query, 0x18) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<u8>(query, 0x29) = 1;
        field<s32>(query, 0x20) = (s32)&lineStart;
        field<s32>(query, 0x14) = 0xDDF;
        field<s32>(query, 0x1C) = (s32)lineEnd;
        s32 v4 = data_006A6C90;
        s32 v5 = data_006A6C94;
        field<s32>(contact, 0x0) = v3;
        field<s32>(contact, 0xC) = v5;
        field<s32>(contact, 0x4) = (s32)contact;
        field<s32>(contact, 0x8) = v4;
        field<f32>(contact, 0x10) = -3.40282347e38f;
        field<f32>(contact, 0x14) = -3.40282347e38f;
        field<u8>(contact, 0x1C) = isValleyOnly;
        field<u16>(contact, 0x18) = 0x1F;
        field<u8>(contact, 0x1A) = 0;
        field<u8>(contact, 0x1B) = 0;
        field<s32>(query, 0x4) = (s32)contact;
        bool wasHit = sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
        if (wasHit) {
            if (field<u8>(contact, 0x1A) == 1) {
                kind = 0;
            } else {
                u16 attribute = field<u16>(contact, 0x18);
                kind = (attribute & 0x7E0) == 0x180 && (attribute & 0x1F) == 7 ? 1 : ((attribute & 0x7E0) == 0x160 ? 2 : ((attribute & 0x7E0) == 0xC0 && (attribute & 0x1F) == 7 ? 3 : 4));
            }
        }
        if (!floorY) return (FloorKind)kind;
        if (kind != 0) goto L60;
    } else {
        f32 startY = lineStart.y + startOffset;
        lineStart.y = startY;
        field<f32>(lineEnd, 0x4) = startY - 2.5f;
        for (;;) {
            field<s32>(query2, 0x0) = 0;
            field<s16>(query2, 0x10) = -1;
            field<s32>(query2, 0x8) = 0;
            field<s32>(query2, 0xC) = 0;
            field<s32>(query2, 0x18) = 0;
            field<f32>(query2, 0x24) = 0.0f;
            field<u8>(query2, 0x28) = 0;
            field<u8>(query2, 0x29) = 1;
            field<s32>(query2, 0x20) = (s32)&lineStart;
            field<s32>(query2, 0x1C) = (s32)lineEnd;
            field<s32>(query2, 0x14) = 0xDDF;
            f32 x7 = (f32&)data_006A6C90;
            f32 x8 = (f32&)data_006A6C94;
            field<s32>(contact, 0x4) = (s32)contact;
            field<f32>(contact, 0x8) = x7;
            field<f32>(contact, 0xC) = x8;
            field<s32>(contact, 0x0) = v3;
            field<f32>(contact, 0x10) = -3.40282347e38f;
            field<f32>(contact, 0x14) = -3.40282347e38f;
            field<u16>(contact, 0x20) = 0x1F;
            field<s32>(contact, 0x20) = 0x1F;
            u16 v9 = field<u16>(contact, 0x20);
            field<u8>(contact, 0x1C) = isValleyOnly;
            field<u16>(contact, 0x18) = v9;
            field<u8>(contact, 0x1A) = 0;
            field<u8>(contact, 0x1B) = 0;
            field<s32>(query2, 0x4) = (s32)contact;
            bool wasHit2 = sCollisionMgr->checkLine((SweepQuery*)query2, 0xF);
            if (wasHit2) break;
            startOffset -= 2.5f;
            lineStart.y -= 2.5f;
            field<f32>(lineEnd, 0x4) -= 2.5f;
            if (!(startOffset >= -12.5f)) return (FloorKind)kind;
        }
        if (field<u8>(contact, 0x1A) == 1) {
            kind = 0;
        } else {
            u16 attribute2 = field<u16>(contact, 0x18);
            kind = (attribute2 & 0x7E0) == 0x180 && (attribute2 & 0x1F) == 7 ? 1 : ((attribute2 & 0x7E0) == 0x160 ? 2 : 4);
        }
        if (!floorY) return (FloorKind)kind;
        if (kind != 0) goto L60;
    }
    resultY = field<f32>(contact, 0x10);
    goto LA5;
L60:;
    resultY = field<f32>(contact, 0x14);
LA5:;
    *floorY = resultY;
    return (FloorKind)kind;
}

void ObjIceBlock::enterFall()
{
    mShadow->setVisible(false);
    mFallMotion.startFall();
}

void FallMotion::startFall()
{
    f32 x;
    if (mActor && mHasSound && mHasFallSound) mActor->playSE(sead::SafeString("SE_OBJ_FALL"), NULL);
    mFramesLeft = 0x2D;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    mVelocity->y = 0.0f;
}

bool FloorKindContact::onContact(ContactInfo* contact)
{
    s32 isAccepted;
    f32 y = contact->mPosition.y;
    if (mIsValleyOnly) {
        u16 attribute = contact->mAttribute;
        if ((lsl(1, attribute & 0x1F) & 0xC00) == 0 && (s32)((u32)(attribute & 0x7E0) >> 5) != 16) {
            isAccepted = 0;
            return isAccepted;
        }
    }
    if (mGroundY < y) {
        s32 isGround = isGroundContact(&contact->mAttribute, &contact->mNormal, true);
        mAttribute = contact->mAttribute;
        mHighestY = y;
        if (isGround != 0) {
            mGroundY = y;
            u16 attribute2 = contact->mAttribute;
            mIsValley = (lsl(1, attribute2 & 0x1F) & 0xC00) == 0 && (s32)((u32)(attribute2 & 0x7E0) >> 5) != 16 ? 0 : 1;
        }
    }
    u16 attribute3 = contact->mAttribute;
    if ((lsl(1, attribute3 & 0x1F) & 0xC00) != 0 || (s32)((u32)(attribute3 & 0x7E0) >> 5) == 16) mTouchesValley = true;
    isAccepted = 1;
    return isAccepted;
}

void ObjRock::setState(ObjRockState state)
{
    s32 ownerId;
    Shadow* shadow;
    s32 isVisible;
    SoundMgr* sSoundMgr2;
    ContactDelegate* contactDelegate;
    s32 actorId;
    s32 ownActorId;
    s32 skullActorId;
    s16 room;
    sead::Vector3f* playerPosition;
    SoundMgr* sSoundMgr3;
    switch (state) {
    case cObjRockState_Wait:
        mHeightScale = 1.0f;
        shadow = mShadow;
        isVisible = 0;
        break;
    case cObjRockState_Lifted:
        sSoundMgr2 = sSoundMgr;
        if (!mIsLarge) {
            sSoundMgr2->playLiftSound(true);
        } else {
            sSoundMgr2->playLargeLiftSound(0x14, true);
        }
        mTimer.mDuration = 0x37;
        mTimer.mRate = 0.018181818f;
        mTimer.mTime = 0;
        shadow = mShadow;
        isVisible = 1;
        break;
    case cObjRockState_Thrown:
        mShadow->setVisible(true);
        playerPosition = sPlayerMgr->mPlayerPosition;
        mTimer.mDuration = 0x13;
        mTimer.mRate = 0.05263158f;
        mTimer.mTime = 0;
        contactDelegate = NULL;
        mGroundY = playerPosition->y;
        actorId = getActorId();
        ownActorId = actorId;
        skullActorId = cActorId_ObjRockSDark;
        ownerId = mId;
        room = mRoom;
        if (ownActorId == skullActorId) contactDelegate = &mThrownDelegate;
        initCollider(&mCollider, mShape, mHitAttr, &ownerId, room, contactDelegate, 0xFFFF);
        sSoundMgr3 = sSoundMgr;
        if (!mIsLarge) {
            sSoundMgr3->playThrowSound(this, true);
            goto L7D;
        }
        sSoundMgr3->playLargeThrowSound(this, true);
        goto L7D;
    case cObjRockState_Fall:
        mShadow->setVisible(false);
        mFallMotion.startFall();
        goto L7D;
    case cObjRockState_WaterDrop:
        mShadow->setVisible(false);
        mFallMotion.startWaterDrop();
        goto L7D;
    case cObjRockState_SinkSand:
        mShadow->setVisible(false);
        mEventPlayer.playNamed("SinkSand");
        mFallMotion.startSinkSand();
        goto L7D;
    default:
        goto L7D;
    }
    shadow->setVisible(isVisible);
L7D:;
    mState = state;
}

void ObjRock::updateModel()
{
    sead::Vector3f shadowPosition;
    sead::Vector3f* position;
    s32 angle;
    sead::Matrix34f* matrix;
    f32 x;
    f32 y;
    s32 actorId = getActorId();
    if (actorId != cActorId_ObjRockSDark) {
        ActorModel* rockModel = mRockModel;
        angle = 0;
        rockModel->mFlags |= 0x40000000;
        matrix = &rockModel->mMatrix;
        position = &mPosition;
    } else {
        ActorModel* rockModel2 = mRockModel;
        position = &mPosition;
        rockModel2->mFlags |= 0x40000000;
        angle = mAngle;
        matrix = &rockModel2->mMatrix;
    }
    makeMatrixY(matrix, angle, position);
    ActorModel* rockModel3 = mRockModel;
    f32 modelScale = mScale.y * mHeightScale;
    rockModel3->mFlags |= 0x40000000;
    rockModel3->mScale.x = modelScale;
    rockModel3->mScale.y = modelScale;
    rockModel3->mScale.z = modelScale;
    mRockModel->updateMatrix();
    y = mPosition.y;
    f32 throwStartY = mThrowStartY;
    CollisionShape* shape = mShape;
    f32 shapeX = mPosition.x;
    f32 shapeZ = mPosition.z;
    if (y > throwStartY) y = throwStartY;
    f32 shapeOffsetY = mShapeOffsetY;
    shape->mPosition.x = shapeX;
    shape->mPosition.y = y + shapeOffsetY;
    shape->mPosition.z = shapeZ;
    mShape->update();
    shadowPosition = mShadowPosition;
    mShadow->setPosition(&shadowPosition);
}

void ObjRock::updateThrown()
{
    sead::Vector3f vector;
    sead::Vector3f dropOffset2;
    HitQuery hitQuery;
    sead::Vector3f correction;
    sead::Vector3f checkOffset;
    f32 newGravity;
    f32 newSpeedY;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    f32 y = mVelocity.y;
    f32 gravity = mGravity;
    s32 isTimeUp = time < duration ? 0 : 1;
    f32 speedStep = (-0.8f - y) * 0.25f;
    if (!(speedStep > 0.0f)) speedStep = -speedStep;
    if (speedStep < 0.0f) {
        speedStep = 0.0f;
    } else if (speedStep > gravity) {
        speedStep = gravity;
    }
    if (!(y < -0.8f)) {
        if (!(y > -0.8f)) goto L37;
        newSpeedY = y - speedStep;
        if (!(newSpeedY <= -0.8f) && !(newSpeedY > y)) goto L36;
    } else {
        newSpeedY = y + speedStep;
        if (!(-0.8f <= newSpeedY) && !(y > newSpeedY)) goto L36;
    }
    mVelocity.y = -0.8f;
    goto L37;
L36:;
    mVelocity.y = newSpeedY;
L37:;
    mPosition.setAdd(mPosition, mVelocity);
    f32 newHeightScale = 1.0f;
    f32 rawHeightScale = 0.25f * (mPosition.y - mGroundY - 0.0f) / 2.0f + newHeightScale;
    if (rawHeightScale > 1.0f) newHeightScale = rawHeightScale;
    mHeightScale = rawHeightScale;
    mHeightScale = newHeightScale;
    if (isTimeUp != 0) {
        if (!mIsFloorChecked) {
            mIsFloorChecked = true;
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind == cFloorKind_Valley || (floorKind == cFloorKind_None && mFloorBelow == 0)) {
                setState(cObjRockState_Fall);
                return;
            }
        } else {
            f32 gravity2 = mGravity;
            f32 gravityStep = (0.1f - gravity2) * 0.5f;
            if (!(gravityStep > 0.0f)) gravityStep = -gravityStep;
            if (gravityStep < 0.0f) {
                gravityStep = 0.0f;
            } else if (gravityStep > 0.005f) {
                gravityStep = 0.005f;
            }
            if (!(gravity2 < 0.1f)) {
                if (!(gravity2 > 0.1f)) goto L8F;
                newGravity = gravity2 - gravityStep;
                if (!(newGravity <= 0.1f) && !(newGravity > gravity2)) goto L8E;
            } else {
                newGravity = gravity2 + gravityStep;
                if (!(0.1f <= newGravity) && !(gravity2 > newGravity)) goto L8E;
            }
            mGravity = 0.1f;
            goto L8F;
        L8E:;
            mGravity = newGravity;
        L8F:;
            f32 newSpeedZ = mVelocity.z * 0.975f;
            mVelocity.x *= 0.975f;
            mVelocity.z = newSpeedZ;
        }
    }
    f32 y2 = mPosition.y;
    f32 throwStartY = mThrowStartY;
    checkOffset.x = 0.0f;
    f32 offsetY = 0.5f;
    if (y2 - throwStartY > 0.0f) offsetY = offsetY - (y2 - throwStartY);
    checkOffset.y = offsetY;
    checkOffset.z = 0.0f;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    s32 isBlocked = moveAndCollide(&correction, &checkOffset, 0xDDF, 0.5f);
    if (isBlocked == 0) {
        bool inWater = isInWater();
        if (!inWater && !touchesLava()) {
            if (!mIsOnSand) {
                bool overValley = touchesValley();
                if (!overValley) {
                    u8 floorBelow = mFloorBelow;
                    if (floorBelow == 0) {
                        s32 v9 = func_00521054();
                        if (v9 == 0) goto L1A5;
                        f32 y3 = mStartPosition.y;
                        f32 x21 = mPosition.y - 0.2f;
                        if (!(y3 < x21)) y3 = x21;
                        mFloorY = y3;
                        FloorKind floorKind2_ = getFloorKind(&mPosition, true, &mFloorY, false);
                        if (floorKind2_ != cFloorKind_Valley && floorKind2_ != cFloorKind_None) {
                            if (floorKind2_ == cFloorKind_Water) goto L1A4;
                            mFloorBelow = 3;
                            goto L1A5;
                        }
                    } else {
                        if (floorBelow == 1) {
                            if (isTimeUp == 0) goto L1A5;
                            goto L18B;
                        }
                        if (floorBelow == 2) {
                            f32 floorY = mFloorY;
                            if (!(mPosition.y <= floorY)) goto L1A5;
                            mPosition.y = floorY;
                            setState(cObjRockState_WaterDrop);
                            ((EventPlayerHost&)*this).playWaterFall();
                            goto L1A5;
                        }
                        if (floorBelow != 3) goto L1A5;
                        if (mPosition.y <= mFloorY) {
                            mIsDead = true;
                            goto L1A5;
                        }
                        FloorKind floorKind3_ = getFloorKind(&mPosition, true, &mFloorY, false);
                        if (floorKind3_ != cFloorKind_Valley) {
                            if (floorKind3_ == cFloorKind_Water) goto L1A4;
                            goto L1A5;
                        }
                    }
                    mFloorBelow = 1;
                    goto L1A5;
                L1A4:;
                    mFloorBelow = 2;
                    goto L1A5;
                }
            L18B:;
                setState(cObjRockState_Fall);
            } else {
                setState(cObjRockState_SinkSand);
            }
        } else {
            setState(cObjRockState_WaterDrop);
        }
    L1A5:;
        bool isOut = isFallenOut();
        if (isOut) mIsDead = true;
        hitQuery.mCorrection = NULL;
        hitQuery.mContactDelegate = NULL;
        hitQuery.mFilterDelegate = NULL;
        hitQuery.mCodeMask = 0xFF;
        hitQuery.mOwnerId = 0;
        hitQuery.mRoom = -1;
        hitQuery.mHitAttr = NULL;
        hitQuery.mShape = NULL;
        hitQuery.unk20 = 0;
        hitQuery.mOwnerId = mId;
        hitQuery.mShape = mShape;
        bool wasHit = sCollisionMgr->checkHitInRoom(&hitQuery, 4);
        if (wasHit) {
            s32 actorId = getActorId();
            if (actorId != cActorId_ObjRock) {
                s32 actorId2 = getActorId();
                if (actorId2 != cActorId_ObjRockSDark) {
                    playSE(sead::SafeString("SE_RockL_BREAK"), NULL);
                } else {
                    playSE(sead::SafeString("SE_Skull_BREAK"), NULL);
                }
            } else {
                playSE(sead::SafeString("SE_Rock_BREAK"), NULL);
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsBroken = true;
            s32 actorId3 = getActorId();
            if (actorId3 == cActorId_ObjRockSDark) {
                vector.x = 0.0f;
                vector.y = 0.5f;
                vector.z = 0.0f;
                dropItemAt(&vector, mAngle);
            }
        }
    } else {
        mPosition.setAdd(mPosition, correction);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mGravity = 0.0f;
        bool overValley2 = touchesValley();
        if (!overValley2) {
            bool inWater2 = isInWater();
            if (inWater2) {
                setState(cObjRockState_WaterDrop);
                return;
            }
            SoundHandle soundHandle;
            s32 actorId4 = getActorId();
            if (actorId4 != cActorId_ObjRock) {
                s32 actorId5 = getActorId();
                if (actorId5 != cActorId_ObjRockSDark) {
                    playSE(sead::SafeString("SE_RockL_BREAK"), &soundHandle);
                } else {
                    playSE(sead::SafeString("SE_Skull_BREAK"), &soundHandle);
                }
            } else {
                playSE(sead::SafeString("SE_Rock_BREAK"), &soundHandle);
            }
            bool inShallowWater = touchesWater();
            if (inShallowWater) {
                soundHandle.setLowPassFilterFrequency(0, -0.3f);
                if (!mIsLarge) {
                    playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &soundHandle);
                } else {
                    playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT_L"), &soundHandle);
                }
                soundHandle.setStartDelay(5);
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsBroken = true;
            s32 actorId6 = getActorId();
            if (actorId6 == cActorId_ObjRockSDark) {
                dropOffset2.x = 0.0f;
                dropOffset2.y = 0.5f;
                dropOffset2.z = 0.0f;
                dropItemAt(&dropOffset2, mAngle);
            }
            return;
        }
        setState(cObjRockState_Fall);
    }
}

bool ObjRock::onGroundContact(ContactInfo* info)
{
    s32 isAccepted;
    u16 attribute = info->mAttribute;
    if ((attribute & 0x7E0) == 0xC0 && (attribute & 0x1F) == 7) {
        mIsOnSand = true;
        isAccepted = 0;
    } else if (onContact(info) && (lsl(1, info->mAttribute & 0x1F) & 0x60) == 0) {
        isAccepted = 1;
    } else {
        isAccepted = 0;
    }
    return isAccepted;
}

void ObjRock::calc()
{
    sead::Vector3f vector;
    HitQuery hitQuery;
    f32 playerY;
    f32 newHeightScale;
    f32 rawHeightScale;
    PlayerMgr* sPlayerMgr2;
    u32 time;
    u32 duration;
    f32 x;
    s32 actorId;
    s32 actorId3;
    if (mIsBroken) {
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    }
    switch (mState) {
    case cObjRockState_Wait:
        hitQuery.mCorrection = NULL;
        hitQuery.mContactDelegate = NULL;
        hitQuery.mFilterDelegate = NULL;
        hitQuery.mCodeMask = 0xFF;
        hitQuery.mOwnerId = 0;
        hitQuery.mRoom = -1;
        hitQuery.mHitAttr = NULL;
        hitQuery.mShape = NULL;
        hitQuery.unk20 = 0;
        hitQuery.mOwnerId = mId;
        hitQuery.mShape = mShape;
        if (!sCollisionMgr->checkHitInRoom(&hitQuery, 0x1200)) goto LC4;
        actorId = getActorId();
        if (actorId != cActorId_ObjRock) {
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_ObjRockSDark) {
                playSE(sead::SafeString("SE_RockL_BREAK"), NULL);
            } else {
                playSE(sead::SafeString("SE_Skull_BREAK"), NULL);
            }
        } else {
            playSE(sead::SafeString("SE_Rock_BREAK"), NULL);
        }
        ((EventPlayerHost&)*this).playBreak();
        mIsBroken = true;
        actorId3 = getActorId();
        if (actorId3 != cActorId_ObjRockSDark) goto LC4;
        vector.x = 0.0f;
        vector.y = 0.5f;
        vector.z = 0.0f;
        dropItemAt(&vector, mAngle);
        goto LC4;
    case cObjRockState_Lifted:
        sPlayerMgr->getHandsPosition(&mPosition);
        sPlayerMgr2 = sPlayerMgr;
        mAngle = *sPlayerMgr2->mPlayerAngle;
        playerY = sPlayerMgr2->mPlayerPosition->y;
        mGroundY = playerY;
        newHeightScale = 1.0f;
        rawHeightScale = 0.25f * (mPosition.y - playerY - 0.0f) / 2.0f + newHeightScale;
        if (rawHeightScale > 1.0f) newHeightScale = rawHeightScale;
        mHeightScale = rawHeightScale;
        mHeightScale = newHeightScale;
        time = mTimer.mTime;
        duration = mTimer.mDuration;
        if (time < duration) mTimer.mTime = (s32)time + 1;
        if (!mIsLarge || duration <= mTimer.mTime) goto LC4;
        mCarrierBlend = 0.0f;
        goto LC4;
    case cObjRockState_Thrown:
        updateThrown();
        goto LC4;
    case cObjRockState_Fall:
        mPosition.setAdd(mPosition, mVelocity);
        if (!mFallMotion.updateFall()) goto LC4;
        break;
    case cObjRockState_WaterDrop:
        mPosition.setAdd(mPosition, mVelocity);
        if (!mFallMotion.updateWaterDrop()) goto LC4;
        break;
    case cObjRockState_SinkSand:
        mPosition.setAdd(mPosition, mVelocity);
        if (!mFallMotion.updateSinkSand()) goto LC4;
        break;
    default:
        goto LC4;
    }
    mIsBroken = true;
LC4:;
    updateModel();
}

bool ObjRock::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    f32 x;
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        f32 speedX = velocity->x;
        f32 speedZ = velocity->z;
        if (speedX * speedX + speedZ * speedZ > 0.01f) mVelocity.y = 0.22f;
        mThrowStartY = mPosition.y + -0.28f;
        setState(cObjRockState_Thrown);
        isThrown = true;
    }
    return isThrown;
}

bool ObjRock::onThrownContact(ContactInfo* info)
{
    sead::Vector3f dropOffset;
    f32 x;
    s32 otherId = info->mOtherId;
    if (otherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MassPotLight || actorId == cActorId_MassPotSkull || actorId == cActorId_MassRockSDark) {
                ((EventPlayerHost&)*this).playBreak();
                mIsBroken = true;
                s32 actorId2 = getActorId();
                if (actorId2 == cActorId_ObjRockSDark) {
                    dropOffset.x = 0.0f;
                    dropOffset.y = 0.5f;
                    dropOffset.z = 0.0f;
                    dropItemAt(&dropOffset, mAngle);
                }
            }
        }
    }
    return true;
}

bool ObjRock::onLift(s32 carrierId)
{
    bool isLifted = CarryObject::onLift(carrierId);
    if (isLifted) {
        setState(cObjRockState_Lifted);
        isLifted = true;
    }
    return isLifted;
}

ObjRock::ObjRock(ActorParam* param)
    : CarryObject(param, true), mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0)))
{
    f32 x;
    mRockModel = NULL;
    mState = cObjRockState_Wait;
    mShadow = createShadow(0);
    mIsBroken = false;
    mIsFloorChecked = false;
    mFloorBelow = 0;
    mIsLarge = false;
    mIsOnSand = false;
    mGroundY = 0.0f;
    mHeightScale = 1.0f;
    mShapeOffsetY = 0.5f - getShapeHalfSize(0, 1);
    mGravity = 0.027f;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mScale = param->mScale;
    mFallMotion.mActor = this;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mScale = &mScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    copy<2>((void*)mGroundDelegate.mFunction, (void*)data_006A27A4);
    field<s32>(this, 0x5B4) = (s32)data_006F4C44;
    mGroundDelegate.mOwner = this;
    f32 x9 = data_006A27AC;
    f32 x10 = data_006A27B0;
    mThrownDelegate.mOwner = this;
    (f32&)mThrownDelegate.mFunction[0] = x9;
    (f32&)mThrownDelegate.mFunction[1] = x10;
    mContactDelegate = &mGroundDelegate;
    field<s32>(this, 0x5C4) = (s32)data_006F4C44;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mRockModel = actorModel;
    mModel = actorModel;
    s32 actorId = getActorId();
    if (actorId != cActorId_ObjRockL) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_ObjRockLDark) goto L87;
    }
    setLiftAction(5);
    mFallMotion.mIsLarge = true;
    mIsLarge = true;
L87:;
    mThrowFrames = 0x13;
    mThrowStartRate = 1.2f;
    mThrowEndRate = 0.3f;
    mShadow->setVisible(false);
    updateModel();
    f32 shapeY = mPosition.y + mShapeOffsetY;
    sead::Vector3f* shapePosition = &mShape->mPosition;
    f32 z = mPosition.z;
    shapePosition->x = mPosition.x;
    shapePosition->y = shapeY;
    shapePosition->z = z;
    mShape->update();
}

ObjRock::~ObjRock()
{

}

void SoundMgr::playLargeLiftSound(s32 delay, bool hasVoice)
{
    {
        SoundHandle handle;
        SndObj* sndObj = mSEPlayer->play(sead::SafeString("SE_OBJ_PL_LIFT_L"));
        if (sndObj) handle.set(sndObj);
        handle.setStartDelay(delay);
    }
    if (hasVoice) playRandomVoice("SE_PV_LIFT_L", NULL);
}

void SoundMgr::playLiftSound(bool hasVoice)
{
    ActorBase* playerActor = mPlayerActor;
    if (playerActor) ((Actor*)playerActor)->playSE(sead::SafeString("SE_OBJ_PL_LIFT"), NULL);
    if (hasVoice) playRandomVoice("SE_PV_LIFT_S", NULL);
}

bool SoundMgr::playRandomVoice(const sead::SafeString& name, SoundHandle* handle)
{
    sead::FixedSafeString<32> voiceName;
    const char* baseLabel = name.cstr();
    s32 itemId_ = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(baseLabel);
    voiceName.format("%s_1", name.cstr());
    const char* firstLabel = voiceName.cstr();
    if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(firstLabel) == -1) {
        voiceName.copy(name);
        unk6C = itemId_;
    } else {
        u32 variation = sPadMgr->mRandom.getU32(3);
        while ((s32)(itemId_ + variation) == unk6C) {
            variation = sPadMgr->mRandom.getU32(3);
        }
        unk6C = itemId_ + variation;
        voiceName.format(mPlayer->mDataMgr->getArchive()->getItemLabel(itemId_ + variation));
    }
    ActorBase* playerActor = mPlayerActor;
    if (playerActor) playerActor = (ActorBase*)((Actor*)playerActor)->playSEFollowing(voiceName, handle);
    return (s32)playerActor;
}

f32 ObjRock::getCarrySpeedRate()
{
    f32 speedRate;
    s32 actorId = getActorId();
    if (actorId != cActorId_ObjRockLDark) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_ObjRockL) {
            speedRate = 1.0f;
            return speedRate;
        }
    }
    speedRate = 0.25f;
    return speedRate;
}
