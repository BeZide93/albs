#include "Actor/Object/ObjTurtleTurn.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTurtleTurnFlowDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjTurtleTurn::postCalc(s32 result)
{
    CarryObject::postCalc(result);
    if (result != 0 || (u8)mStateMachine.mState != cState_ParentChase) return;
    executeParentChase();
}

void ObjTurtleTurn::enterHide()
{
    mTurtleModel->setVisible(false);
    mShadow->setVisible(false);
}

void ObjTurtleTurn::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTurtleModel->setVisible(true);
    mShadow->setVisible(true);
}

void ObjTurtleTurn::executeFallWater()
{
    f32 modelScale = mModelScale;
    mModelScale = modelScale + (0.8f - modelScale) * 0.1f;
    mPosition.setAdd(mPosition, mVelocity);
    if ((s32)mStateMachine.mTimer > 0x14) mStateMachine.change(cState_StartEvent);
}

void ObjTurtleTurn::executeGoUpWater()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        AnimRequest animRequest(4, 6, false);
        mAnimator->play(&animRequest);
        mIsFlowEventDone = true;
    }
}

void ObjTurtleTurn::enterLifted()
{
    mTurtleModel->setVisible(true);
    mShadow->setVisible(true);
    sSoundMgr->playLiftSound(true);
}

void ObjTurtleTurn::enterThrown()
{
    sead::Vector3f toTarget;
    f32 x;
    mTurtleModel->setVisible(true);
    mShadow->setVisible(true);
    toTarget.setSub(mThrowTarget, mPosition);
    f32 x5 = toTarget.x;
    f32 y = toTarget.y;
    f32 z = toTarget.z;
    mVelocity.x = x5;
    mVelocity.y = y;
    mVelocity.z = z;
    f32 distance = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if (distance > 0.0f) {
        f32 speedRate = 0.18f / distance;
        mVelocity.x = x5 * speedRate;
        mVelocity.y = y * speedRate;
        mVelocity.z = z * speedRate;
    }
    mVelocity.y = 0.2f;
    mTurtleModel->setVisible(true);
    mShadow->setVisible(true);
    mBaseY = sPlayerMgr->mPlayerPosition->y;
    sSoundMgr->playLargeThrowSound(this, true);
}

void ObjTurtleTurn::executeStartEvent()
{

}

void ObjTurtleTurn::executeGoDownWater()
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

void ObjTurtleTurn::executeParentChase()
{
    if ((s32)mStateMachine.mTimer == 1) mModelScale = 1.0f;
    if (!mMother) {
        if (findTurtleMother(&mMother)) {
            NpcTurtleMother* mother = mMother;
            if (mother) mother->getChildPosition(&mRidePosition, &mRideAngle, 2);
            mAngle = mRideAngle;
            mPosition = mRidePosition;
        }
        if (!mMother) return;
    }
    s32 anim = mAnimator->mTracks->mAnim;
    if (mMother->mIsDocking != 1) {
        if (anim != 1) {
            AnimRequest animRequest(1, 0xA, false);
            mAnimator->play(&animRequest);
        }
    } else if (anim != 2) {
        AnimRequest animRequest2(2, 0xA, false);
        mAnimator->play(&animRequest2);
    }
    NpcTurtleMother* mother2 = mMother;
    if (mother2->mIsDocking == 1) mBody.mIsEnabled = false;
    if (mother2) mother2->getChildPosition(&mRidePosition, &mRideAngle, 2);
    mAngle = mRideAngle;
    mPosition = mRidePosition;
}

void ObjTurtleTurn::updateModel()
{
    f32 x;
    ActorModel* turtleModel = mTurtleModel;
    turtleModel->mFlags |= 0x40000000;
    makeMatrix(&turtleModel->mMatrix, mAngleX, mAngle, &mPosition);
    ActorModel* turtleModel2 = mTurtleModel;
    f32 modelScale = mModelScale;
    u32 flags = turtleModel2->mFlags;
    turtleModel2->mScale.x = modelScale;
    turtleModel2->mFlags = flags | 0x40000000;
    turtleModel2->mScale.y = modelScale;
    turtleModel2->mScale.z = modelScale;
    mTurtleModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    mShadow->updateScale();
}

void ObjTurtleTurn::onEventCalc(Event* event)
{
    s32 isRequested;
    if ((u8)mStateMachine.mState == cState_StartEvent && (s32)mStateMachine.mTimer > 1) {
        if (!mIsMessageRequested && mMessageEvent.MessageEvent::requestFlow("FieldDark_35_SmallKameC", false)) {
            isRequested = 1;
        } else {
            isRequested = 0;
        }
        if (isRequested != 0) mIsMessageRequested = true;
    }
}

void ObjTurtleTurn::enterFallWater()
{
    mShadow->setVisible(false);
    mModelScale = 1.0f;
    mVelocity.setMul(mVelocity, 0.3f);
    mVelocity.y = -0.2f;
    mWaterPosition = mPosition;
    playSE(sead::SafeString("SE_TurtleTurn_WATER"), NULL);
}

void ObjTurtleTurn::enterGoUpWater()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 angle;
    AnimRequest animRequest(3, 0, false);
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

void ObjTurtleTurn::enterStartEvent()
{

}

void ObjTurtleTurn::enterGoDownWater()
{
    AnimRequest animRequest(5, 6, false);
    mAnimator->play(&animRequest);
}

void ObjTurtleTurn::enterParentChase()
{
    mBody.mIsEnabled = true;
    mAngleX = 0;
    ActorModel* turtleModel = mTurtleModel;
    turtleModel->setPriority(0x24);
    mShadow->setVisible(false);
    removeInteractCollider();
}

bool ObjTurtleTurn::onMoveContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_MapFloatRoom) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_MapFloatFloor) {
                s32 actorId3 = actor->getActorId();
                if (actorId3 != cActorId_MapPartsMove) {
                    s32 actorId4 = actor->getActorId();
                    if (actorId4 != cActorId_MojLargeRaft) goto L27;
                }
            }
        }
        actor->getMove(&mGroundMove, &mPosition);
    }
L27:;
    mContactNormal.setAdd(mContactNormal, contact->mNormal);
    return onContact(contact);
}

void ObjTurtleTurn::calc()
{
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    mAnimator->apply(mTurtleModel, 0);
    updateModel();
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(mInteractShape);
    if (!collisionShapeSphere) return;
    f32 radius = collisionShapeSphere->mRadius;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    collisionShapeSphere->mPosition.x = mPosition.x;
    collisionShapeSphere->mPosition.y = y + radius;
    collisionShapeSphere->mPosition.z = z;
    collisionShapeSphere->update();
    func_00520FA4();
}

bool ObjTurtleTurn::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        mStateMachine.change(cState_Thrown);
        isThrown = true;
    }
    return isThrown;
}

bool ObjTurtleTurn::onLift(s32 carrierId)
{
    bool isLifted = CarryObject::onLift(carrierId);
    if (isLifted) {
        mStateMachine.change(cState_Lifted);
        isLifted = true;
    }
    return isLifted;
}

void ObjTurtleTurn::executeHide()
{

}

void ObjTurtleTurn::executeWait()
{
    sead::Vector3f offset;
    f32 x;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    mPosition.setAdd(mPosition, mGroundMove);
    f32 radius = mShape->mRadius;
    offset.x = 0.0f;
    offset.y = radius;
    offset.z = 0.0f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mGroundMove.x = 0.0f;
    mGroundMove.y = 0.0f;
    mGroundMove.z = 0.0f;
    if (moveAndCollide(&offset, 0xD9F, radius) != 0) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
}

static Rail* railOf(s32 index)
{
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

ObjTurtleTurn::ObjTurtleTurn(ActorParam* param)
    : CarryObject(param, true),
      mTurtleModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      unk524(0),
      mContactNormal(sead::Vector3f::zero),
      mGroundMove(sead::Vector3f::zero),
      mThrowTarget(sead::Vector3f::zero),
      mBaseY(param->mPosition.y),
      mModelScale(1.0f),
      mShape(NULL),
      mMoveDelegate(this, &ObjTurtleTurn::onMoveContact),
      unk568(0),
      mAngleX(0),
      mMother(NULL),
      mRidePosition(sead::Vector3f::zero),
      mRideAngle(0),
      mMessageEvent("\203\126\203\130\203\145\203\200\203\201\203\142\203\132\201\133\203\127\203\103\203\170\203\223\203\147" /* システムメッセージイベント */, 0, 0, true),
      mWaterPosition(mPosition),
      mIsFlowEventDone(false),
      mFlowDelegate(NULL, NULL),
      mStartDelegate(this, &ObjTurtleTurn::onFlowStart),
      mIsMessageRequested(false)
{
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;

    mTurtleModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(6, true);
    for (s32 i = 0; i < 6; i++) {
        mAnimator->loadResource_00169688(i, sObjTurtleTurnAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mModel = mTurtleModel;
    mShadow->setVisible(true);

    createInteractShape(0);
    mShape = (CollisionShapeSphere*)mInteractShape;
    mShape->mAttribute = 0xE4;
    mBody.mShape = mShape;
    s32 ownerId = mId;
    mBody.setOwner(&ownerId);
    mBody.mRoom = mRoom;
    sCollisionMgr->addBody(&mBody, 0);
    registerInteractCollider();

    mStateMachine.initialize(this, 9);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTurtleTurn::enterWait, &ObjTurtleTurn::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjTurtleTurn::enterLifted, &ObjTurtleTurn::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjTurtleTurn::enterThrown, &ObjTurtleTurn::executeThrown, NULL);
    mStateMachine.registerState(cState_ParentChase, "cState_ParentChase", &ObjTurtleTurn::enterParentChase, &ObjTurtleTurn::executeParentChase, NULL);
    mStateMachine.registerState(cState_FallWater, "cState_FallWater", &ObjTurtleTurn::enterFallWater, &ObjTurtleTurn::executeFallWater, NULL);
    mStateMachine.registerState(cState_StartEvent, "cState_StartEvent", &ObjTurtleTurn::enterStartEvent, &ObjTurtleTurn::executeStartEvent, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjTurtleTurn::enterHide, &ObjTurtleTurn::executeHide, NULL);
    mStateMachine.registerState(cState_GoUpWater, "cState_GoUpWater", &ObjTurtleTurn::enterGoUpWater, &ObjTurtleTurn::executeGoUpWater, NULL);
    mStateMachine.registerState(cState_GoDownWater, "cState_GoDownWater", &ObjTurtleTurn::enterGoDownWater, &ObjTurtleTurn::executeGoDownWater, NULL);

    mAngleX = param->mAngleX;
    mStateMachine.change(cState_Wait);
    if (param->mRails[0] >= 0 && param->mRails[1] >= 0) {
        const Rail* rail = railOf(param->mRails[0]);
        for (s32 i = 0; i < rail->mPoints.mPtrNum; i++) {
            mThrowTarget = rail->mPoints.unsafeAt(i)->mPosition;
        }
    }
    if (mFlagNums[0] != 0 && isFlagOn(0)) mStateMachine.change(cState_ParentChase);

    mFlowDelegate = ObjTurtleTurnFlowDelegate(this, &ObjTurtleTurn::onFlowEvent);
    mMessageEvent.mFlowPlayer.mEventHandler = &mFlowDelegate;
    mMessageEvent.mStartCallback = (EventCallback*)&mStartDelegate;
    mViewDistanceSq = -1.0f;
    updateModel();
    mFlags |= 2;
    registerEventReceiver();
}

ObjTurtleTurn::~ObjTurtleTurn()
{

}

void ObjTurtleTurn::onFlowStart()
{
    mMessageEvent.mFlowPlayer.startCamera(&mWaterPosition, 0, &mMessageEvent.mFlowPlayer.mCameraRequest);
}

void func_00520FA4()
{

}

s32 ObjTurtleTurn::getAction(ActionInfo* info)
{
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    info->mPosition.z = mPosition.z;
    info->mPosition.x = x;
    info->mPosition.y = y;
    return 6;
}
