#include "Actor/Object/MojLiftIce.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_0069D3E8[];
extern u8 data_0069D3F0[];
extern u8 data_00725E18[];
extern u8 data_00726340[];

void MojLiftIce::enterWait()
{

}

bool MojLiftIce::onHit(ContactInfo* contact)
{
    mHit->add(NULL, contact);
    return false;
}

void MojLiftIce::onTouch(s32* actorId, bool isTouching)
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
    s32 id = *actorId;
    if (id != 0) {
        Actor* actor = sActorMgr->mTable.findById(id);
        if (actor) {
            Actor* firePillar = (Actor*)actor->checkDerivedRuntimeTypeInfo(ObjFirePillar::getRuntimeTypeInfoStatic());
            if (firePillar) firePillar = actor;
            if (firePillar) mIsHitByFire = true;
            Actor* fireBall = (Actor*)actor->checkDerivedRuntimeTypeInfo(ObjFireBall::getRuntimeTypeInfoStatic());
            if (fireBall) fireBall = actor;
            if (fireBall) {
                ((ObjFireBall*)fireBall)->breakApart();
                mIsHitByFire = true;
            }
            ObjIcicle* objIcicle = sead::DynamicCast<ObjIcicle>(actor);
            if (objIcicle) mIsHitByIce = true;
        }
    }
}

void MojLiftIce::calc()
{
    s32 b58[11];
    f32 x;
    f32 newRadius;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    u32 time = mGrowTimer.mTime;
    if (time < mGrowTimer.mDuration) mGrowTimer.mTime = (s32)time + 1;
    u32 duration = mMeltTimer.mDuration;
    u32 time2 = mMeltTimer.mTime;
    if (time2 < duration) mMeltTimer.mTime = (s32)time2 + 1;
    if (!mIsHitByFire) {
        if (!mIsHitByIce) {
            if (mMeltTimer.mTime >= duration) mIsMelting = false;
        } else {
            if (!mRevivalEffect.isAlive()) {
                if (!mEventPlayer.mEffects) {
                    mRevivalEffect.mEvent = NULL;
                    mRevivalEffect.mId = 0;
                } else {
                    xlink::EventELink* event = mRevivalEffect.mEvent;
                    if (event && event->mId == mRevivalEffect.mId) event->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&b58[4], mEventPlayer.mEffects, "Revival");
                    copy<2>(&mRevivalEffect, &b58[4]);
                }
                playSE(sead::SafeString("SE_LiftIce_REVIVAL"), NULL);
            }
            mTargetRadius = 3.0f;
            mIsMelting = false;
        }
        if (mGrowTimer.mTime >= mGrowTimer.mDuration) mTargetRadius += 0.002f;
    } else {
        if (!mMeltEffect.isAlive()) {
            if (!mEventPlayer.mEffects) {
                mMeltEffect.mEvent = NULL;
                mMeltEffect.mId = 0;
            } else {
                xlink::EventELink* meltEvent = mMeltEffect.mEvent;
                if (meltEvent && meltEvent->mId == mMeltEffect.mId) meltEvent->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&b58[4], mEventPlayer.mEffects, "Melt");
                copy<2>(&mMeltEffect, &b58[4]);
            }
        }
        mGrowTimer.mDuration = 0xB4;
        mGrowTimer.mRate = 0.0055555557f;
        mGrowTimer.mTime = 0;
        if (!mIsMelting) {
            mTargetRadius -= 1.0f;
            mMeltTimer.mDuration = 0x5A;
            mMeltTimer.mRate = 0.011111111f;
            mMeltTimer.mTime = 0;
            mIsMelting = true;
        }
    }
    f32 targetRadius = mTargetRadius;
    if (targetRadius < 0.5f) {
        targetRadius = 0.5f;
    } else if (targetRadius > 3.0f) {
        targetRadius = 3.0f;
    }
    f32 radius = mRadius;
    mTargetRadius = targetRadius;
    if (radius < targetRadius) {
        b58[1] = (s32)"SE_LiftIce_GROW";
        playSE2(sead::SafeString("SE_LiftIce_GROW"), NULL);
    }
    f32 targetRadius2 = mTargetRadius;
    f32 radius2 = mRadius;
    if (!(radius2 < targetRadius2)) {
        if (!(radius2 > targetRadius2)) goto LC8;
        newRadius = radius2 - 0.05f;
        if (!(newRadius <= targetRadius2) && !(newRadius > radius2)) goto LC7;
    } else {
        newRadius = radius2 + 0.05f;
        if (!(targetRadius2 <= newRadius) && !(radius2 > newRadius)) goto LC7;
    }
    mRadius = targetRadius2;
    goto LC8;
LC7:;
    mRadius = newRadius;
LC8:;
    mIsHitByFire = false;
    mIsHitByIce = false;
    if (!mWaitEffect.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mWaitEffect.mEvent = NULL;
            mWaitEffect.mId = 0;
        } else {
            xlink::EventELink* event3 = mWaitEffect.mEvent;
            if (event3 && event3->mId == mWaitEffect.mId) event3->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&b58[4], mEventPlayer.mEffects, "Wait");
            copy<2>(&mWaitEffect, &b58[4]);
        }
    }
    xlink::EventELink* waitEvent = mWaitEffect.mEvent;
    f32 waitEffectScale = mRadius * 2.0f;
    if (waitEvent && waitEvent->mId == mWaitEffect.mId) waitEvent->setPositionAndScale(&mPosition, waitEffectScale);
    if (mMeltEffect.isAlive()) {
        xlink::EventELink* meltEvent2 = mMeltEffect.mEvent;
        f32 meltEffectScale = mRadius * 0.33333334f;
        if (meltEvent2 && meltEvent2->mId == mMeltEffect.mId) meltEvent2->setPositionAndScale(&mPosition, meltEffectScale);
    }
    RailMover* railMover = mRailMover;
    if (railMover && railMover->mFirstPoint) {
        railMover->update();
        mRailMover->getPosition(&mPosition);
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
            f32 shapeOffsetY = field<f32>(shape, 0x5C) * -0.5f;
            (f32&)b58[7] = 0.0f;
            (f32&)b58[8] = shapeOffsetY;
            (f32&)b58[9] = 0.0f;
            f32 radius3 = mRadius;
            CollisionShape* shape2 = mShape;
            f32 diameter = radius3 * 2.0f;
            field<f32>(shape2, 0x64) = radius3;
            field<f32>(shape2, 0x60) = diameter;
            field<f32>(shape2, 0x58) = diameter;
            CollisionShape* shape3 = mShape;
            ((sead::Vector3f*)&b58[4])->setAdd(mPosition, *(sead::Vector3f*)&b58[7]);
            copy<3>(&shape3->mPosition, &b58[4]);
            mShape->update();
        }
        ActorModel* model3 = mModel;
        if (model3) {
            f32 modelScale = mRadius * 0.6666667f;
            model3->mFlags |= 0x40000000;
            model3->mScale.x = modelScale;
            model3->mScale.y = modelScale;
            model3->mScale.z = modelScale;
        }
    }
    if (mHit->mKindMask != 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            getMove((sead::Vector3f*)&b58[4], sPlayerMgr2->mPlayerPosition);
            b58[0] = 0;
            getTurn((s32*)b58);
            sPlayerMgr->addCarryMove((sead::Vector3f*)&b58[4], (s32*)b58);
        }
    }
    mHit->reset();
    if (mIsMelting) playSE2(sead::SafeString("SE_LiftIce_MELT"), NULL);
}

void MojLiftIce::executeWait()
{

}

MojLiftIce::MojLiftIce(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector4;
    s32 b1058;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    unk40C = 0;
    mStateMachine.mOwner = NULL;
    vector2.y = 0.0f;
    mModel = createModel(0, 0, 0, true, bits(vector2.y), 0);
    mRailMover = NULL;
    mCollisionBody = new CollisionBody();
    mShape = createShape(0);
    mHit = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D3E8);
    mHitDelegate.mOwner = this;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069D3F0);
    mTouchDelegate.mOwner = this;
    mGrowTimer.mTime = 0;
    mGrowTimer.mDuration = 0;
    mGrowTimer.mRate = 1.0f;
    mMeltTimer.mTime = 0;
    mMeltTimer.mDuration = 0;
    mMeltTimer.mRate = 1.0f;
    mRadius = 3.0f;
    mTargetRadius = 3.0f;
    mWaitEffect.mEvent = NULL;
    mMeltEffect.mEvent = NULL;
    mRevivalEffect.mEvent = NULL;
    mIsHitByFire = false;
    mIsMelting = false;
    mIsHitByIce = false;
    RailMover* p3 = new RailMover(param);
    mRailMover = p3;
    if (p3 && field<s32>(p3, 0x0) != 0) {
        (p3)->getPosition(&mPosition);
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
            f32 x29 = field<f32>(shape, 0x5C);
            vector2.x = 0.0f;
            vector2.y = x29 * -0.5f;
            vector2.z = 0.0f;
            f32 radius = mRadius;
            CollisionShape* shape2 = mShape;
            f32 x30 = radius * 2.0f;
            field<f32>(shape2, 0x64) = radius;
            field<f32>(shape2, 0x60) = x30;
            field<f32>(shape2, 0x58) = x30;
            CollisionShape* shape3 = mShape;
            vector.setAdd(mPosition, vector2);
            shape3->mPosition = vector;
            mShape->update();
        }
        ActorModel* model3 = mModel;
        if (model3) {
            f32 x39 = mRadius * 0.6666667f;
            model3->mFlags |= 0x40000000;
            model3->mScale.x = x39;
            model3->mScale.y = x39;
            model3->mScale.z = x39;
        }
    }
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    makeMatrixY(&model4->mMatrix, mAngle, &mPosition);
    ActorModel* model5 = mModel;
    model5->setPriority(0x6F);
    if (mCollisionBody) {
        CollisionShape* shape4 = mShape;
        field<u16>(&vector2, 0x4) = 0x121;
        shape4->mAttribute = 0x121;
        mCollisionBody->mShape = mShape;
        b1058 = mId;
        mCollisionBody->setOwner(&b1058);
        mCollisionBody->mRoom = -1;
        sCollisionMgr->addBody(mCollisionBody, 3);
        mCollisionBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    }
    mFlags |= 1;
    CollisionShape* shape5 = mShape;
    if (shape5) {
        f32 x48 = field<f32>(shape5, 0x5C);
        vector4.x = 0.0f;
        vector4.y = x48 * -0.5f;
        vector4.z = 0.0f;
        f32 radius2 = mRadius;
        CollisionShape* shape6 = mShape;
        f32 x49 = radius2 * 2.0f;
        field<f32>(shape6, 0x64) = radius2;
        field<f32>(shape6, 0x60) = x49;
        field<f32>(shape6, 0x58) = x49;
        CollisionShape* shape7 = mShape;
        vector3.setAdd(mPosition, vector4);
        shape7->mPosition = vector3;
        mShape->update();
    }
    ActorModel* model6 = mModel;
    if (model6) {
        f32 x58 = mRadius * 0.6666667f;
        model6->mFlags |= 0x40000000;
        model6->mScale.x = x58;
        model6->mScale.y = x58;
        model6->mScale.z = x58;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojLiftIce::enterWait, &MojLiftIce::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojLiftIce>::Exit* exit = mStateMachine.mExit;
        if (field<s32>(exit, state * 8) == 0) {
            s32 v22 = field<s32>(exit, state * 8 + 0x4);
            if ((v22 & 1) == 0 || v22 == 0) goto L189;
        }
        (mStateMachine.mOwner->*exit[state])(0);
    }
L189:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v25 = field<s32>(this, 0x41C);
        vcall<void>(v25, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v25, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojLiftIce>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state3 * 8) == 0) {
        s32 v30 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v30 & 1) == 0 || v30 == 0) return;
    }
    (mStateMachine.mOwner->*enter[state3])();
}

MojLiftIce::~MojLiftIce()
{

}
