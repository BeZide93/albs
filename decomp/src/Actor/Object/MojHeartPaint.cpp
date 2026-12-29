#include "Actor/Object/MojHeartPaint.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069D198;
extern s32 data_0069D19C;
extern u8 data_0069D1A8[];

void MojHeartPaint::executeAppear()
{

}

void MojHeartPaint::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x4000, NULL, NULL);
    updateModel();
}

void MojHeartPaint::updateModel()
{
    sead::Vector3f center;
    sead::Matrix33f rotation;
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    ActorModel* visibleModel = mModel;
    if ((u8)mStateMachine.mState != cState_Appear) {
        visibleModel->setVisible(false);
        return;
    }
    visibleModel->setVisible(true);
    f32 halfHeight = field<f32>(mShape, 0x58) * 0.5f;
    center.x = 0.0f;
    center.y = halfHeight;
    center.z = 0.0f;
    makeRotationXY(&rotation, mStartAngleX, mAngle);
    transformVector(&center, &rotation, &center);
    center.setAdd(center, mPosition);
    CollisionShape* shape = mShape;
    shape->mPosition = center;
    mShape->update();
}

void MojHeartPaint::executeDisappear()
{

}

void MojHeartPaint::enterAppear()
{

}

void MojHeartPaint::enterDisappear()
{

}

bool MojHeartPaint::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Body) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_PlayerObject && sPlayerMgr->isPlayerScaled()) {
                sPlayerMgr->addLife(4, 1);
                sSoundMgr->playSystemSE("SE_PL_HEART_GET", NULL);
                ((ActorParam*)&mParamProfile)->markRemoved();
                mIsDead = true;
                return true;
            }
        }
    }
    return false;
}

MojHeartPaint::MojHeartPaint(ActorParam* param)
    : Actor(param)
{
    AnimRequest animRequest;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = NULL;
    mMaterialAnimator = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D1A8);
    mModel = createModel(0, 0, 0, true, 0, 0);
    Animator* p = new Animator(1, sEmptyString, 1);
    mMaterialAnimator = p;
    (p)->loadResource(0, sMojHeartPaintMaterialAnimNames[0], mProfile->mModelResources[0]);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&animRequest);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojHeartPaint::enterAppear, &MojHeartPaint::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojHeartPaint::enterDisappear, &MojHeartPaint::executeDisappear, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojHeartPaint>::Exit* exit = mStateMachine.mExit;
        s32 v9 = field<s32>(exit, state * 8);
        if (v9 == 0) {
            s32 v10 = field<s32>(exit, state * 8 + 0x4);
            if ((v10 & 1) == 0 || v10 == 0) goto L110;
        }
        s32 v11 = field<s32>(exit, state * 8 + 0x4);
        s32 v12 = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
        if ((v11 & 1) != 0) v9 = field<s32>(v9, field<s32>(v12, 0x0));
        ((void (*)(s32, s32))v9)(v12, 0);
    }
L110:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v15 = field<s32>(this, 0x418);
        vcall<void>(v15, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v15, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojHeartPaint>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state3 * 8) == 0) {
        s32 v20 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v20 & 1) == 0 || v20 == 0) goto L14F;
    }
    (mStateMachine.mOwner->*enter[state3])();
L14F:;
    CollisionShape* collisionShape = createShape(0);
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(collisionShape);
    mShape = collisionShapeSphere;
    collisionShapeSphere->mAttribute = 0x240;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    s32 v26 = data_0069D198;
    s32 v27 = data_0069D19C;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v26;
    mHitDelegate.mFunction[1] = v27;
    updateModel();
}

MojHeartPaint::~MojHeartPaint()
{

}
