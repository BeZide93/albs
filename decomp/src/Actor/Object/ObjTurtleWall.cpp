#include "Actor/Object/ObjTurtleWall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTurtleWall_40C.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageEvent.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006A2F68;
extern s32 data_006A2F6C;
extern s32 data_006A2F70;
extern s32 data_006A2F74;
extern s32 data_006A2F78;
extern s32 data_006A2F7C;
extern s32 data_006A3028;
extern s32 data_006A302C;
extern s32 data_006A3030;
extern s32 data_006A3034;
extern u8 data_006A3040[];
extern u8 data_006A3048[];

void ObjTurtleWall::postCalc(s32 result)
{
    Actor::postCalc(result);
    if (result != 0 || (u8)mStateMachine.mState != cState_ParentChase) return;
    executeParentChase();
}

void ObjTurtleWall::updateModel()
{
    sead::Vector3f position;
    f32 x;
    touchesWater();
    ActorModel* model = mModel;
    if (model) {
        f32 y = mPosition.y;
        f32 z = mPosition.z;
        position.x = mPosition.x;
        position.z = z;
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, mAngleX, mAngle, 0);
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][3] = position.x;
        model->mMatrix.m[1][3] = y;
        model->mMatrix.m[2][3] = position.z;
        f32 modelScale = mModelScale;
        u32 flags = model->mFlags;
        model->mScale.x = modelScale;
        model->mFlags = flags | 0x40000000;
        model->mScale.y = modelScale;
        model->mScale.z = modelScale;
        model->updateMatrix();
        Shadow* shadow = mShadow;
        if (shadow) {
            position.y = y + -0.4f;
            f32 modelScale2 = mModelScale;
            shadow->mScale.x = modelScale2;
            shadow->mScale.y = modelScale2;
            shadow->mScale.z = modelScale2;
            shadow->updateScale2();
            shadow->setPosition(&position);
        }
    }
}

void ObjTurtleWall::executeGoDownWater()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        u16 flagNums = mFlagNums[0];
        mIsFlowEventDone = true;
        if (flagNums != 0) setFlag(0, true);
    }
}

void ObjTurtleWall::executeParentChase()
{
    if ((s32)mStateMachine.mTimer == 1) mModelScale = 1.0f;
    if (!mMother) {
        if (findTurtleMother(&mMother)) {
            NpcTurtleMother* mother = mMother;
            if (mother) mother->getChildPosition(&mRidePosition, &mRideAngle, 1);
            mAngle = mRideAngle;
            mPosition = mRidePosition;
        }
        if (!mMother) return;
    }
    s32 anim = mAnimator->mTracks->mAnim;
    if (mMother->mIsDocking != 1) {
        if (anim != 2) {
            AnimRequest animRequest(2, 0xA, false);
            mAnimator->play(&animRequest);
        }
    } else if (anim != 3) {
        AnimRequest animRequest2(3, 0xA, false);
        mAnimator->play(&animRequest2);
    }
    NpcTurtleMother* mother2 = mMother;
    if (mother2->mIsDocking == 1) mBody.mIsEnabled = false;
    if (mother2) mother2->getChildPosition(&mRidePosition, &mRideAngle, 1);
    mAngle = mRideAngle;
    mPosition = mRidePosition;
}

void ObjTurtleWall::enterBrokeOut()
{
    mShadow->setVisible(true);
    mModel->setVisible(true);
    makeVector(&mVelocity, mAngleX + (s32)(s32)0xC0000000, mAngle, 0.16f);
    mVelocity.y = 0.25f;
    EaseOutAngle* turnEase = mTurnEase;
    turnEase->mStartAngle = mAngleX;
    turnEase->mEndAngle = (s32)(s32)0x80000000;
    turnEase->mFrom = 0.0f;
    turnEase->mTo = 1.0f;
    turnEase->mStep = 0.05f;
    turnEase->mValue = 0.0f;
    turnEase->mProgress = 0.0f;
    AnimRequest animRequest(1, 6, false);
    mAnimator->play(&animRequest);
    playSE(sead::SafeString("SE_TurtleWall_FALL"), NULL);
}

void ObjTurtleWall::onEventCalc(Event* event)
{
    s32 isRequested;
    if ((u8)mStateMachine.mState == cState_StartEvent && (s32)mStateMachine.mTimer > 1) {
        if (!mIsMessageRequested && mMessageEvent.MessageEvent::requestFlow("FieldDark_35_SmallKameB", false)) {
            isRequested = 1;
        } else {
            isRequested = 0;
        }
        if (isRequested != 0) mIsMessageRequested = true;
    }
}

void ObjTurtleWall::enterFallWater()
{
    f32 x;
    mModelScale = 1.0f;
    playSE(sead::SafeString("SE_TurtleWall_WATER"), NULL);
    mWaterPosition.x = mPosition.x;
    mWaterPosition.y = mPosition.y;
    f32 z = mPosition.z;
    mWaterPosition.z = z;
    mWaterPosition.z = z + 2.0f;
}

void ObjTurtleWall::enterGoUpWater()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 angle;
    AnimRequest animRequest(4, 0, false);
    mAnimator->play(&animRequest);
    mPosition = mWaterPosition;
    mModelScale = 1.0f;
    mAngleX = 0;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    f32 toPlayerZ = toPlayer.z;
    f32 toPlayerX = toPlayer.x;
    if (toPlayerZ == 0.0f && toPlayerX == 0.0f) {
        angle = 0;
    } else if (!(toPlayerZ >= 0.0f)) {
        if (!(toPlayerX >= 0.0f)) {
            if (!(toPlayerZ <= toPlayerX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(toPlayerZ / toPlayerX);
            } else {
                angle = atanTable(toPlayerX / toPlayerZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-toPlayerZ >= toPlayerX)) {
            angle = atanTable(-toPlayerZ / toPlayerX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(toPlayerX / -toPlayerZ);
        }
    } else if (!(toPlayerX >= 0.0f)) {
        if (!(toPlayerZ >= -toPlayerX)) {
            angle = atanTable(toPlayerZ / -toPlayerX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-toPlayerX / toPlayerZ);
        }
    } else if (!(toPlayerZ >= toPlayerX)) {
        angle = 0x40000000 - atanTable(toPlayerZ / toPlayerX);
    } else {
        angle = atanTable(toPlayerX / toPlayerZ);
    }
    mAngle = angle;
}

void ObjTurtleWall::enterStartEvent()
{

}

void ObjTurtleWall::enterGoDownWater()
{
    AnimRequest animRequest(6, 6, false);
    mAnimator->play(&animRequest);
}

void ObjTurtleWall::enterParentChase()
{
    mBody.mIsEnabled = true;
    mAngleX = 0;
    ActorModel* model = mModel;
    model->setPriority(0x24);
    mShadow->setVisible(false);
}

bool ObjTurtleWall::onMoveContact(ContactInfo* contact)
{
    s32 isSolid;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    s32 attributeKind = (u32)(contact->mAttribute & 0x7E0) >> 5;
    if (attributeKind == 0x13 || attributeKind == 0x14 || attributeKind == 0x12) {
        isSolid = 0;
    } else {
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_MapFloatRoom) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_MapFloatFloor) {
                    s32 actorId3 = actor->getActorId();
                    if (actorId3 != cActorId_MapPartsMove) {
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 != cActorId_MojLiftJumpStandL) {
                            s32 actorId5 = actor->getActorId();
                            if (actorId5 != cActorId_MojLiftJumpStandCave) goto L37;
                        }
                    }
                }
            }
            actor->getMove(&mGroundMove, &mPosition);
        }
    L37:;
        mContactNormal.setAdd(mContactNormal, contact->mNormal);
        mLastNormal = contact->mNormal;
        onContact(contact);
        isSolid = 1;
    }
    return isSolid;
}

void ObjTurtleWall::calc()
{
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateModel();
    f32 x18 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    sead::Vector3f* vector3f = &mShape->mPosition;
    vector3f->x = x18;
    vector3f->y = y;
    vector3f->z = z;
    mShape->update();
    sead::Vector3f* vector3f2 = &mBodyShape->mPosition;
    vector3f2->x = x18;
    vector3f2->y = y;
    vector3f2->z = z;
    mBodyShape->update();
}

bool ObjTurtleWall::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || otherAttr->mHitKind != cHitKind_Body) return false;
    mIsPlayerBehind = true;
    return true;
}

void ObjTurtleWall::executeFall()
{
    if (!(mPosition.y <= mStartPosition.y) || !touchesValley()) {
        if (touchesWater()) {
            isInWater();
            mStateMachine.change(cState_Stop);
        }
    } else {
        mStateMachine.change(cState_Erase);
    }
}

void ObjTurtleWall::executeStop()
{
    if (!sPlayerMgr->isPlayerScaled() && mIsPlayerBehind) mStateMachine.change(cState_BrokeOut);
    mIsPlayerBehind = false;
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x4000, NULL, NULL);
}

void ObjTurtleWall::executeWait()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x100, NULL, NULL);
}

ObjTurtleWall::ObjTurtleWall(ActorParam* param)
    : Actor(param), mMessageEvent("\203\126\203\130\203\145\203\200\203\201\203\142\203\132\201\133\203\127\203\103\203\170\203\223\203\147" /* システムメッセージイベント */, 0, 0, true)
{
    s32 b20b0;
    s32 bb0[1];
    f32 y;
    s32 v2 = data_006A2F68;
    s32 v = data_006A2F6C;
    mListenerDelegate.mListener = &((ObjTurtleWall_40C&)*this);
    mListenerDelegate.mFunction[0] = v2;
    mListenerDelegate.mFunction[1] = v;
    mStateMachine.mOwner = NULL;
    mAnimator = NULL;
    unk448 = 0;
    unk44C.mDuration = 0xFFFF;
    unk44C.mRate = 0.000015259022f;
    unk44C.mTime = 0;
    mAngleX = param->mAngleX;
    mShape = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A3040);
    s32 v3 = data_006A2F70;
    s32 v4 = data_006A2F74;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v3;
    mMoveDelegate.mFunction[1] = v4;
    mIsPlayerBehind = false;
    mTurnEase = NULL;
    mModel = NULL;
    mShadow = NULL;
    mContactNormal = *&sead::Vector3f::zero;
    mGroundMove = *&sead::Vector3f::zero;
    mLastNormal = *&sead::Vector3f::zero;
    mModelScale = 1.0f;
    mBaseY = mPosition.y;
    mMother = NULL;
    f32 x = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mRidePosition.z = sead::Vector3f::zero.z;
    mRidePosition.x = x;
    mRidePosition.y = y;
    mRideAngle = 0;
    mBodyShape = NULL;
    mWaterPosition = mPosition;
    mIsFlowEventDone = false;
    mFlowDelegate.mOwner = NULL;
    copy<2>((void*)mFlowDelegate.mFunction, (void*)data_006A3048);
    s32 v5 = data_006A2F78;
    mStartDelegate.mFunction[1] = data_006A2F7C;
    mStartDelegate.mFunction[0] = v5;
    mStartDelegate.mOwner = this;
    mIsMessageRequested = false;
    Shadow* shadow = createShadow(0);
    mShadow = shadow;
    shadow->setVisible(false);
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    field<s32>(bb0, 0x0) = 1;
    mModel = createModel(0, 0, 0, field<s32>(bb0, 0x0), 0, 0);
    mAnimator = createAnimator(7, true);
    for (s32 i = 0; i < 7; i++) {
        mAnimator->loadResource_00169688(i, sObjTurtleWallAnimNames[i], mProfile->mModelResources[0]);
        mAnimator->bind(i, mModel);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjTurtleWall::enterFall, &ObjTurtleWall::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjTurtleWall::enterStop, &ObjTurtleWall::executeStop, NULL);
    mStateMachine.registerState(cState_BrokeOut, "cState_BrokeOut", &ObjTurtleWall::enterBrokeOut, &ObjTurtleWall::executeBrokeOut, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTurtleWall::enterWait, &ObjTurtleWall::executeWait, NULL);
    mStateMachine.registerState(cState_FallWater, "cState_FallWater", &ObjTurtleWall::enterFallWater, &ObjTurtleWall::executeFallWater, NULL);
    mStateMachine.registerState(cState_ParentChase, "cState_ParentChase", &ObjTurtleWall::enterParentChase, &ObjTurtleWall::executeParentChase, NULL);
    mStateMachine.registerState(cState_StartEvent, "cState_StartEvent", &ObjTurtleWall::enterStartEvent, &ObjTurtleWall::executeStartEvent, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjTurtleWall::enterErase, &ObjTurtleWall::executeErase, NULL);
    mStateMachine.registerState(cState_GoUpWater, "cState_GoUpWater", &ObjTurtleWall::enterGoUpWater, &ObjTurtleWall::executeGoUpWater, NULL);
    mStateMachine.registerState(cState_GoDownWater, "cState_GoDownWater", &ObjTurtleWall::enterGoDownWater, &ObjTurtleWall::executeGoDownWater, NULL);
    mStateMachine.change(cState_Stop);
    CollisionShape* collisionShape = createShape(0);
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(collisionShape);
    mShape = collisionShapeSphere;
    field<u16>(bb0, 0x0) = 0x244;
    collisionShapeSphere->mAttribute = 0x244;
    CollisionShapeSphere* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    s32 v26 = data_006A3028;
    s32 v27 = data_006A302C;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v26;
    mHitDelegate.mFunction[1] = v27;
    mBodyShape = createShape(0);
    mBodyShape->mAttribute = 0xE4;
    mBodyShape->update();
    mBody.mShape = mBodyShape;
    b20b0 = mId;
    mBody.setOwner(&b20b0);
    mBody.mRoom = (u16)mRoom;
    mBody.mIsEnabled = false;
    sCollisionMgr->addBody(&mBody, 0);
    void* turnEase = operator new(0x1C);
    if (turnEase) {
        field<f32>(turnEase, 0x0) = 0.0f;
        field<f32>(turnEase, 0x4) = 1.0f;
        field<f32>(turnEase, 0x8) = 0.05f;
        field<f32>(turnEase, 0xC) = 0.0f;
        field<f32>(turnEase, 0x10) = 0.0f;
        field<s32>(turnEase, 0x14) = 0;
        field<s32>(turnEase, 0x18) = 0;
    }
    u16 flagNums = mFlagNums[0];
    mTurnEase = (EaseOutAngle*)turnEase;
    if (flagNums != 0 && isFlagOn(0)) mStateMachine.change(cState_ParentChase);
    s32 v39 = data_006A3030;
    s32 v40 = data_006A3034;
    mFlowDelegate.mOwner = this;
    mFlowDelegate.mFunction[0] = v39;
    mFlowDelegate.mFunction[1] = v40;
    mMessageEvent.mFlowPlayer.mEventHandler = &mFlowDelegate;
    mMessageEvent.mStartCallback = (EventCallback*)&mStartDelegate;
    mFlags |= 2;
    mViewDistanceSq = -1.0f;
    registerEventReceiver();
    updateModel();
}

ObjTurtleWall::~ObjTurtleWall()
{

}
