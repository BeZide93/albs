#include "Actor/Object/ObjIceBlock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A1794;
extern s32 data_006A1798;
extern s32 data_006A179C;
extern s32 data_006A17A0;
extern u8 data_006F4560[];

bool ObjIceBlock::onWallContact(ContactInfo* contact)
{
    return onContact(contact);
}

void ObjIceBlock::updateModel()
{
    f32 x;
    f32 z;
    ActorModel* blockModel = mBlockModel;
    blockModel->mFlags |= 0x40000000;
    makeMatrixY(&blockModel->mMatrix, mAngle, &mPosition);
    ActorModel* blockModel2 = mBlockModel;
    f32 scale = mScale.y * mScaleRate;
    blockModel2->mFlags |= 0x40000000;
    blockModel2->mScale.x = scale;
    blockModel2->mScale.y = scale;
    blockModel2->mScale.z = scale;
    mBlockModel->updateMatrix();
    CollisionShape* shape = mShape;
    f32 shapeY = mPosition.y + mShapeOffsetY;
    z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = shapeY;
    shape->mPosition.z = z;
    mShape->update();
    mShadow->setPosition(&mShadowPosition);
}

void ObjIceBlock::enterWait()
{
    mScaleRate = 1.0f;
    mShadow->setVisible(false);
}

void ObjIceBlock::enterBreak()
{
    playSE(sead::SafeString("SE_IceBlock_BREAK"), &mBreakSound);
    ((EventPlayerHost&)*this).playBreak();
}

void ObjIceBlock::enterSlide()
{
    mSlideTimer.mDuration = 0x258;
    mSlideTimer.mRate = 0.0016666667f;
    mSlideTimer.mTime = 0;
}

void ObjIceBlock::executeWaterDrop()
{
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.updateWaterDrop()) mIsDone = true;
}

void ObjIceBlock::enterLifted()
{
    mShadow->setVisible(true);
    sSoundMgr->playLiftSound(true);
}

void ObjIceBlock::enterThrown()
{
    s32 bc;
    mSlideTimer.mDuration = 0x258;
    mSlideTimer.mRate = 0.0016666667f;
    mSlideTimer.mTime = 0;
    mThrowTimer.mDuration = 0xD;
    mThrowTimer.mRate = 0.07692308f;
    mThrowTimer.mTime = 0;
    mThrowerY = sPlayerMgr->mPlayerPosition->y;
    bc = mId;
    initCollider(&mCollider, mShape, mHitAttr, &bc, mRoom, &mBreakDelegate, 0xFFFF);
    sSoundMgr->playThrowSound(this, true);
}

void ObjIceBlock::calc()
{
    if (mIsDone) {
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    }
    mStateMachine.execute();
    updateModel();
}

bool ObjIceBlock::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    bool v = CarryObject::onThrow(throwerId, velocity);
    if (v) {
        mStateMachine.change(cState_Thrown);
        v = true;
    }
    return v;
}

bool ObjIceBlock::onBreakContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MassTileIce || actorId == cActorId_MojIcePillar || actorId == cActorId_MojIceCube || actorId == cActorId_MojLiftIce) return false;
    }
    mStateMachine.change(cState_Break);
    return true;
}

bool ObjIceBlock::onLift(s32 carrierId)
{
    bool v = CarryObject::onLift(carrierId);
    if (v) {
        mStateMachine.change(cState_Lifted);
        v = true;
    }
    return v;
}

void ObjIceBlock::executeFall()
{
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.updateFall()) mIsDone = true;
}

void ObjIceBlock::executeMelt()
{
    s32 framesLeft = 0x3C - mStateMachine.mTimer;
    s32 v2 = framesLeft;
    f32 x = (f32)(framesLeft > 1 ? framesLeft : 1);
    if (framesLeft <= 1) {
        v2 = 1;
        framesLeft = 1;
    }
    f32 x2 = mScale.x;
    mScale.x = x2 + (0.1f - x2) * (1.0f / x);
    f32 y = mScale.y;
    mScale.y = y + (0.1f - y) * (1.0f / (f32)v2);
    f32 z = mScale.z;
    mScale.z = z + (0.1f - z) * (1.0f / (f32)framesLeft);
    if ((s32)mStateMachine.mTimer == 0x3C) mIsDone = true;
}

void ObjIceBlock::executeWait()
{
    HitQuery hitQuery;
    sead::Vector3f vector;
    f32 x;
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
    if (sCollisionMgr->checkHitInRoom(&hitQuery, 0x1200)) {
        mStateMachine.change(cState_Break);
        vector.x = 0.0f;
        vector.y = 0.5f;
        vector.z = 0.0f;
        dropItemAt(&vector, mAngle);
    }
}

ObjIceBlock::ObjIceBlock(ActorParam* param)
    : CarryObject(param, false), mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0))), mShadow(createShadow(0)), mShapeOffsetY(0.5f - getShapeHalfSize(0, 1))
{
    f32 x;
    mBlockModel = NULL;
    mStateMachine.mOwner = NULL;
    mIsDone = false;
    mHasCheckedFloor = false;
    mThrowerY = 0.0f;
    mScaleRate = 1.0f;
    mStartRoom = -1;
    mThrowTimer.mDuration = (u32)-1 >> 16;
    mThrowTimer.mRate = 0.000015259022f;
    mThrowTimer.mTime = 0;
    mSlideTimer.mDuration = (u32)-1 >> 16;
    mSlideTimer.mRate = 0.000015259022f;
    mSlideTimer.mTime = 0;
    mScale = param->mScale;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    s32 v3 = data_006A1794;
    s32 v4 = data_006A1798;
    mWallDelegate.mOwner = this;
    mWallDelegate.mFunction[0] = v3;
    mWallDelegate.mFunction[1] = v4;
    field<s32>(this, 0x5D4) = (s32)data_006F4560;
    s32 v6 = data_006A179C;
    s32 v5 = data_006A17A0;
    field<s32>(this, 0x5E4) = (s32)data_006F4560;
    mBreakDelegate.mOwner = this;
    mBreakDelegate.mFunction[0] = v6;
    mBreakDelegate.mFunction[1] = v5;
    mContactDelegate = &mWallDelegate;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mBlockModel = actorModel;
    mModel = actorModel;
    mShadow->setVisible(false);
    updateModel();
    CollisionShape* shape = mShape;
    f32 x17 = mPosition.y + mShapeOffsetY;
    f32 z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = x17;
    shape->mPosition.z = z;
    mShape->update();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjIceBlock::enterWait, &ObjIceBlock::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjIceBlock::enterLifted, &ObjIceBlock::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjIceBlock::enterThrown, &ObjIceBlock::executeThrown, NULL);
    mStateMachine.registerState(cState_Slide, "cState_Slide", &ObjIceBlock::enterSlide, &ObjIceBlock::executeSlide, NULL);
    mStateMachine.registerState(cState_Melt, "cState_Melt", &ObjIceBlock::enterMelt, &ObjIceBlock::executeMelt, NULL);
    mStateMachine.registerState(cState_Break, "cState_Break", &ObjIceBlock::enterBreak, &ObjIceBlock::executeBreak, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjIceBlock::enterFall, &ObjIceBlock::executeFall, NULL);
    mStateMachine.registerState(cState_WaterDrop, "cState_WaterDrop", &ObjIceBlock::enterWaterDrop, &ObjIceBlock::executeWaterDrop, NULL);
    s16 args = param->mArgs[3];
    if (args == 2) {
        mStateMachine.change(cState_Melt);
    } else if (args == 1) {
        mStateMachine.change(cState_Break);
    } else {
        mStateMachine.change(cState_Wait);
    }
    mStartRoom = sMapMgr->getCurrentRoom();
}

ObjIceBlock::~ObjIceBlock()
{

}

f32 ObjIceBlock::getCarrySpeedRate()
{
    return 1.0f;
}
