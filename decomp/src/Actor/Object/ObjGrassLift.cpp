#include "Actor/Object/ObjGrassLift.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGuardMan.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/GrassLiftState.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/TextureHook.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 func_001CDDC8(s32, s32);
extern s32 data_006A15E8;
extern s32 data_006A15EC;
extern u8 data_006A15F0[];
extern s32 data_006A15F8;
extern s32 data_006A15FC;

void ObjGrassLift::setState(GrassLiftState state)
{
    s32 ownerId;
    sead::Vector3f* playerPosition;
    switch (state) {
    case cGrassLiftState_Wait:
        mScaleRate = 1.0f;
        mShadow->setVisible(false);
        break;
    case cGrassLiftState_Lifted:
        mShadow->setVisible(false);
        sSoundMgr->playLiftSound(true);
        break;
    case cGrassLiftState_Thrown:
        mShadow->setVisible(true);
        playerPosition = sPlayerMgr->mPlayerPosition;
        mThrowTimer.mDuration = 0x13;
        mThrowTimer.mRate = 0.05263158f;
        mThrowTimer.mTime = 0;
        mThrowerY = playerPosition->y;
        mGravity = 0.027f;
        ownerId = mId;
        initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mBreakDelegate, 0xFFFF);
        sSoundMgr->playThrowSound(this, true);
        break;
    case cGrassLiftState_Fall:
        mShadow->setVisible(false);
        mFallMotion.startFall();
        break;
    case cGrassLiftState_WaterDrop:
        mShadow->setVisible(false);
        mFallMotion.startWaterDrop();
        break;
    default:
        break;
    }
    mState = state;
}

void ObjGrassLift::updateModel()
{
    sead::Vector3f shadowPosition;
    f32 x;
    f32 y;
    f32 z;
    ActorModel* grassModel = mGrassModel;
    grassModel->mFlags |= 0x40000000;
    makeMatrixY(&grassModel->mMatrix, 0, &mPosition);
    ActorModel* grassModel2 = mGrassModel;
    f32 scale = mScale.y * mScaleRate;
    grassModel2->mFlags |= 0x40000000;
    grassModel2->mScale.x = scale;
    grassModel2->mScale.y = scale;
    grassModel2->mScale.z = scale;
    mGrassModel->updateMatrix();
    y = mPosition.y;
    f32 shapeMaxY = mShapeMaxY;
    CollisionShape* shape = mShape;
    f32 x10 = mPosition.x;
    z = mPosition.z;
    if (y > shapeMaxY) y = shapeMaxY;
    f32 shapeOffsetY = mShapeOffsetY;
    shape->mPosition.x = x10;
    shape->mPosition.y = y + shapeOffsetY;
    shape->mPosition.z = z;
    mShape->update();
    shadowPosition = mShadowPosition;
    mShadow->setPosition(&shadowPosition);
}

void ObjGrassLift::updateThrown()
{
    HitQuery query;
    sead::Vector3f correction;
    sead::Vector3f offset;
    f32 newGravity;
    FloorKind crossedFloor;
    f32 newSpeedY;
    u32 time = mThrowTimer.mTime;
    u32 duration = mThrowTimer.mDuration;
    if (time < duration) mThrowTimer.mTime = (s32)time + 1;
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
        if (!(y > -0.8f)) goto L38;
        newSpeedY = y - speedStep;
        if (!(newSpeedY <= -0.8f) && !(newSpeedY > y)) goto L37;
    } else {
        newSpeedY = y + speedStep;
        if (!(-0.8f <= newSpeedY) && !(y > newSpeedY)) goto L37;
    }
    mVelocity.y = -0.8f;
    goto L38;
L37:;
    mVelocity.y = newSpeedY;
L38:;
    mPosition.setAdd(mPosition, mVelocity);
    f32 scaleRate = 1.0f;
    f32 scaleRateBits = 0.25f * (mPosition.y - mThrowerY - 0.0f) / 2.0f + scaleRate;
    if (scaleRateBits > 1.0f) scaleRate = scaleRateBits;
    mScaleRate = scaleRateBits;
    mScaleRate = scaleRate;
    if (isTimeUp != 0) {
        if (!mHasCheckedFloor) {
            mHasCheckedFloor = true;
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind == cFloorKind_Valley || (floorKind == cFloorKind_None && mCrossedFloor == 0)) {
                setState(cGrassLiftState_Fall);
                return;
            }
        } else {
            f32 gravity2 = mGravity;
            f32 gravityStep = (0.1f - gravity2) * 0.5f;
            if (!(gravityStep > 0.0f)) gravityStep = -gravityStep;
            if (gravityStep < 0.0f) {
                gravityStep = 0.0f;
            } else if (gravityStep > 0.0025f) {
                gravityStep = 0.0025f;
            }
            if (!(gravity2 < 0.1f)) {
                if (!(gravity2 > 0.1f)) goto L8E;
                newGravity = gravity2 - gravityStep;
                if (!(newGravity <= 0.1f) && !(newGravity > gravity2)) goto L8D;
            } else {
                newGravity = gravity2 + gravityStep;
                if (!(0.1f <= newGravity) && !(gravity2 > newGravity)) goto L8D;
            }
            mGravity = 0.1f;
            goto L8E;
        L8D:;
            mGravity = newGravity;
        L8E:;
            f32 x15 = mVelocity.z * 0.975f;
            mVelocity.x *= 0.975f;
            mVelocity.z = x15;
        }
    }
    f32 y2 = mPosition.y;
    f32 shapeMaxY = mShapeMaxY;
    offset.x = 0.0f;
    f32 offsetY = 0.5f;
    if (y2 - shapeMaxY > 0.0f) offsetY = offsetY - (y2 - shapeMaxY);
    offset.y = offsetY;
    offset.z = 0.0f;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    s32 touchedCodes = moveAndCollide(&correction, &offset, 0xDDF, 0.5f);
    if (touchedCodes == 0) {
        bool v7 = isInWater();
        if (!v7) {
            bool v8 = touchesValley();
            if (!v8) {
                crossedFloor = (FloorKind)mCrossedFloor;
                if (crossedFloor == cFloorKind_Valley) {
                    crossedFloor = (FloorKind)func_00521054();
                    if (crossedFloor == cFloorKind_Valley) goto L15C;
                    f32 searchY = mStartPosition.y;
                    f32 x21 = mPosition.y - 0.2f;
                    if (!(searchY < x21)) searchY = x21;
                    mFloorY = searchY;
                    crossedFloor = getFloorKind(&mPosition, true, &mFloorY, false);
                    if (crossedFloor != cFloorKind_Valley && crossedFloor != cFloorKind_None) {
                        if (crossedFloor == cFloorKind_Water) goto L15B;
                        crossedFloor = cFloorKind_Sand;
                        mCrossedFloor = crossedFloor;
                        goto L15C;
                    }
                } else {
                    if (crossedFloor == cFloorKind_Water) {
                        if (isTimeUp == 0) goto L15C;
                        goto L142;
                    }
                    if (crossedFloor == cFloorKind_Lava) {
                        f32 floorY = mFloorY;
                        if (!(mPosition.y <= floorY)) goto L15C;
                        mPosition.y = floorY;
                        setState(cGrassLiftState_WaterDrop);
                        crossedFloor = (FloorKind)vcall<s32>((&((EventPlayerHost&)*this)), 0x38);
                        goto L15C;
                    }
                    if (crossedFloor != cFloorKind_Sand) goto L15C;
                    if (mPosition.y <= mFloorY) {
                        mIsDead = true;
                        goto L15C;
                    }
                    crossedFloor = getFloorKind(&mPosition, true, &mFloorY, false);
                    if (crossedFloor != cFloorKind_Valley) {
                        if (crossedFloor == cFloorKind_Water) goto L15B;
                        goto L15C;
                    }
                }
                mCrossedFloor = 1;
                goto L15C;
            L15B:;
                mCrossedFloor = 2;
                goto L15C;
            }
        L142:;
            crossedFloor = (FloorKind)func_001CDDC8((s32)this, 3);
        } else {
            crossedFloor = (FloorKind)func_001CDDC8((s32)this, 4);
        }
    L15C:;
        query.mCorrection = NULL;
        query.mContactDelegate = NULL;
        query.mFilterDelegate = NULL;
        query.mRoom = -1;
        query.mOwnerId = 0;
        query.mCodeMask = 0xFF;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        query.mOwnerId = mId;
        query.mShape = mShape;
        bool isHit = sCollisionMgr->checkHitInRoom(&query, 4);
        if (isHit) {
            playSE(sead::SafeString("SE_Grass_BREAK"), NULL);
            ((EventPlayerHost&)*this).playBreak();
            mIsDone = true;
        }
    } else {
        mPosition.setAdd(mPosition, correction);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mGravity = 0.0f;
        bool v20 = touchesValley();
        if (!v20) {
            bool v21 = isInWater();
            if (v21) {
                setState(cGrassLiftState_WaterDrop);
                return;
            }
            SoundHandle breakSound2;
            playSE(sead::SafeString("SE_Grass_BREAK"), &breakSound2);
            bool v24 = touchesWater();
            if (v24) {
                breakSound2.setLowPassFilterFrequency(0, -0.3f);
                playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &breakSound2);
                breakSound2.setStartDelay(5);
            }
            ((EventPlayerHost&)*this).playBreak();
            mIsDone = true;
            return;
        }
        setState(cGrassLiftState_Fall);
    }
}

bool ObjGrassLift::onWallContact(ContactInfo* contact)
{
    s32 v2;
    if (onContact(contact) && (lsl(1, contact->mAttribute & 0x1F) & 0x60) == 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void ObjGrassLift::calc()
{
    HitQuery query;
    sead::Vector3f dropOffset;
    f32 scaleRate;
    f32 x;
    f32 throwerY;
    f32 scaleRateBits;
    PlayerMgr* sPlayerMgr2;
    if (mIsDone) {
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    }
    switch (mState) {
    case cGrassLiftState_Wait:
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
        if (!sCollisionMgr->checkHitInRoom(&query, 0x1200)) goto L89;
        playSE(sead::SafeString("SE_Grass_BREAK"), NULL);
        ((EventPlayerHost&)*this).playBreak();
        mIsDone = true;
        dropOffset.x = 0.0f;
        dropOffset.y = 0.5f;
        dropOffset.z = 0.0f;
        dropItemAt(&dropOffset, mAngle);
        goto L89;
    case cGrassLiftState_Lifted:
        sPlayerMgr->getHandsPosition(&mPosition);
        sPlayerMgr2 = sPlayerMgr;
        mAngle = *sPlayerMgr2->mPlayerAngle;
        throwerY = sPlayerMgr2->mPlayerPosition->y;
        mThrowerY = throwerY;
        scaleRate = 1.0f;
        scaleRateBits = 0.25f * (mPosition.y - throwerY - 0.0f) / 2.0f + scaleRate;
        if (scaleRateBits > 1.0f) scaleRate = scaleRateBits;
        mScaleRate = scaleRateBits;
        mScaleRate = scaleRate;
        goto L89;
    case cGrassLiftState_Thrown:
        updateThrown();
        goto L89;
    case cGrassLiftState_Fall:
        mPosition.setAdd(mPosition, mVelocity);
        if (!mFallMotion.updateFall()) goto L89;
        break;
    case cGrassLiftState_WaterDrop:
        mPosition.setAdd(mPosition, mVelocity);
        if (!mFallMotion.updateWaterDrop()) goto L89;
        break;
    default:
        goto L89;
    }
    mIsDone = true;
L89:;
    updateModel();
}

bool ObjGrassLift::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    f32 x;
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        f32 velocityX = velocity->x;
        f32 velocityZ = velocity->z;
        if (velocityX * velocityX + velocityZ * velocityZ > 0.01f) mVelocity.y = 0.22f;
        mShapeMaxY = mPosition.y + -0.28f;
        setState(cGrassLiftState_Thrown);
        isThrown = true;
    }
    return isThrown;
}

// Big pots, skulls and dark rocks break it.
bool ObjGrassLift::onBreakContact(ContactInfo* contact)
{
    sead::Vector3f dropPosition;
    s32 otherId = contact->mOtherId;
    if (otherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if ((actorId == cActorId_MassPotLight || actorId == cActorId_MassPotSkull || actorId == cActorId_MassRockSDark) && !mIsDone) {
                ((EventPlayerHost&)*this).playBreak();
                mIsDone = true;
                dropPosition.setAdd(mPosition, sead::Vector3f::ey);
                dropItemAt(&dropPosition, mAngle);
            }
        }
    }
    return true;
}

bool ObjGrassLift::onLift(s32 carrierId)
{
    bool v = CarryObject::onLift(carrierId);
    if (v) {
        setState(cGrassLiftState_Lifted);
        v = true;
    }
    return v;
}

ObjGrassLift::ObjGrassLift(ActorParam* param)
    : CarryObject(param, true), mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0)))
{
    s32 b4c[9];
    f32 x;
    mGrassModel = NULL;
    mTextureHook0 = NULL;
    mTextureHook1 = NULL;
    mState = cGrassLiftState_Wait;
    mShadow = createShadow(0);
    mIsDone = false;
    mHasCheckedFloor = false;
    mCrossedFloor = 0;
    mThrowerY = 0.0f;
    mScaleRate = 1.0f;
    mShapeOffsetY = 0.5f - getShapeHalfSize(0, 1);
    mGravity = 0.027f;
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
    copy<2>((void*)mWallDelegate.mFunction, (void*)data_006A15F0);
    mWallDelegate.mOwner = this;
    s32 v3 = data_006A15F8;
    mBreakDelegate.mFunction[1] = data_006A15FC;
    mBreakDelegate.mOwner = this;
    mBreakDelegate.mFunction[0] = v3;
    mContactDelegate = (ContactDelegate*)&mWallDelegate;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mGrassModel = actorModel;
    mModel = actorModel;
    new (b4c) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    if ((u16)mArgs[1] == 0) {
        field<s32>(b4c, 0x18) = 0;
    } else {
        field<s32>(b4c, 0x18) = 1;
    }
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b4c, NULL);
    s16 args = mArgs[1];
    void* p = operator new(0x44);
    if (p) {
        new (p) sead::IDisposer();
        field<s32>(p, 0x10) = 0;
        field<s32>(p, 0x14) = 0;
        field<s32>(p, 0x18) = (s32)p;
        field<s32>(p, 0x1C) = 0;
        s32 v9 = (s32)((u8*)p + 0x24);
        field<s32>(p, 0x20) = 0;
        field<u8>(p, 0x38) = 0;
        field<s32>(p, 0x0) = (s32)data_006E83AC;
        s32 v10 = data_006A15E8;
        s32 v11 = data_006A15EC;
        if ((s32)((u8*)p + 0x24) != 0) {
            field<s32>(v9, 0x0) = (s32)data_006F7B6C;
            field<s32>(v9, 0x4) = (s32)p;
            field<s32>(v9, 0x8) = v10;
            field<s32>(v9, 0xC) = v11;
        }
        field<s32>(p, 0x20) = v9;
        field<s32>(p, 0x0) = (s32)data_006E16C8;
        field<s32>(p, 0x3C) = 0;
        field<s32>(p, 0x40) = 0;
    }
    mTextureHook0 = (TextureHook*)p;
    void* p3 = operator new(0x44);
    if (p3) {
        new (p3) sead::IDisposer();
        field<s32>(p3, 0x10) = 0;
        field<s32>(p3, 0x14) = 0;
        field<s32>(p3, 0x18) = (s32)p3;
        field<s32>(p3, 0x1C) = 0;
        field<s32>(p3, 0x20) = 0;
        field<u8>(p3, 0x38) = 0;
        field<s32>(p3, 0x0) = (s32)data_006E83AC;
        s32 v15 = data_006A15E8;
        s32 v14 = data_006A15EC;
        s32 v16 = (s32)((u8*)p3 + 0x24);
        if ((s32)((u8*)p3 + 0x24) != 0) {
            field<s32>(v16, 0x0) = (s32)data_006F7B6C;
            field<s32>(v16, 0x4) = (s32)p3;
            field<s32>(v16, 0x8) = v15;
            field<s32>(v16, 0xC) = v14;
        }
        field<s32>(p3, 0x20) = v16;
        field<s32>(p3, 0x0) = (s32)data_006E16C8;
        field<s32>(p3, 0x3C) = 0;
        field<s32>(p3, 0x40) = 0;
    }
    mTextureHook1 = (TextureHook*)p3;
    ActorModel* grassModel = mGrassModel;
    H3dTexture** p5 = &mTextureHook0->mTexture;
    H3dResource* h3dResource = grassModel->mModelData->mH3dResource;
    *p5 = h3dResource->mContents->mTextures[args];
    p5[1] = NULL;
    H3dTexture** p6 = &mTextureHook1->mTexture;
    *p6 = h3dResource->mContents->mTextures[args];
    p6[1] = NULL;
    attachMaterialHook(grassModel, 0, (MaterialHook*)mTextureHook0);
    attachMaterialHook(grassModel, 1, (MaterialHook*)mTextureHook1);
    grassModel->setPriority((u8)(args + 0xC4));
    mThrowFrames = 0x13;
    mThrowStartRate = 1.2f;
    mThrowEndRate = 0.3f;
    mGrassModel->setMeshVisible(false, 0);
    mGrassModel->setMeshVisible(true, 1);
    mShadow->setVisible(false);
    updateModel();
    f32 x41 = mPosition.y + mShapeOffsetY;
    sead::Vector3f* vector3f = &mShape->mPosition;
    f32 z = mPosition.z;
    vector3f->x = mPosition.x;
    vector3f->y = x41;
    vector3f->z = z;
    mShape->update();
}

ObjGrassLift::~ObjGrassLift()
{

}

f32 ObjGrassLift::getCarrySpeedRate()
{
    return 1.0f;
}
