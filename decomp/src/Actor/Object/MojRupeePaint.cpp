#include "Actor/Object/MojRupeePaint.hpp"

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

extern s32 data_0069D744;
extern s32 data_0069D748;
extern u8 data_0069D754[];

void MojRupeePaint::executeAppear()
{

}

void MojRupeePaint::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x4000, NULL, NULL);
    updateModel();
}

void MojRupeePaint::updateModel()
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

void MojRupeePaint::executeDisappear()
{

}

void MojRupeePaint::enterAppear()
{

}

void MojRupeePaint::enterDisappear()
{

}

bool MojRupeePaint::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Body) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_PlayerObject && sPlayerMgr->isPlayerScaled()) {
                u8 kind = mKind;
                sPlayerMgr->addRupees(kind == 0 ? 1 : (kind == 1 ? 5 : 0x14));
                sSoundMgr->playSystemSE("SE_PL_RUPEE_GET", NULL);
                ((ActorParam*)&mParamProfile)->markRemoved();
                mIsDead = true;
                return true;
            }
        }
    }
    return false;
}

MojRupeePaint::MojRupeePaint(ActorParam* param)
    : Actor(param)
{
    s32 animRequest4[23];
    s32 ba8[1];
    s32 v22;
    s32 v23;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D754);
    mKind = 0;
    mMaterialAnimator = NULL;
    field<s32>(ba8, 0x0) = 1;
    mModel = createModel(1, 0, 0, field<s32>(ba8, 0x0), 0, 0);
    mMaterialAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; i < 3; i++) {
        mMaterialAnimator->loadResource(i, sMojRupeePaintMaterialAnimNames[i], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mMaterialAnimator->play(&animRequest);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojRupeePaint::enterAppear, &MojRupeePaint::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojRupeePaint::enterDisappear, &MojRupeePaint::executeDisappear, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojRupeePaint>::Exit* exit = mStateMachine.mExit;
        s32 v9 = field<s32>(exit, state * 8);
        if (v9 == 0) {
            s32 v10 = field<s32>(exit, state * 8 + 0x4);
            if ((v10 & 1) == 0 || v10 == 0) goto L11B;
        }
        s32 v11 = field<s32>(exit, state * 8 + 0x4);
        s32 v12 = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
        if ((v11 & 1) != 0) v9 = field<s32>(v9, field<s32>(v12, 0x0));
        ((void (*)(s32, s32))v9)(v12, 0);
    }
L11B:;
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
    StateMachine<MojRupeePaint>::Enter* enter = mStateMachine.mEnter;
    s32 v20 = field<s32>(enter, state3 * 8);
    if (v20 == 0) {
        s32 v21 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v21 & 1) == 0 || v21 == 0) goto L15A;
    }
    v22 = field<s32>(enter, state3 * 8 + 0x4);
    v23 = (s32)((u8*)mStateMachine.mOwner + (v22 >> 1));
    if ((v22 & 1) != 0) v20 = field<s32>(v20, field<s32>(v23, 0x0));
    ((void (*)(s32))v20)(v23);
L15A:;
    CollisionShape* collisionShape = createShape(0);
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(collisionShape);
    mShape = collisionShapeSphere;
    field<u16>(ba8, 0x0) = 0x240;
    collisionShapeSphere->mAttribute = 0x240;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    s32 v29 = data_0069D744;
    s32 v30 = data_0069D748;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v29;
    mHitDelegate.mFunction[1] = v30;
    s16 args = param->mArgs[0];
    if (args != 0) {
        if (args != 1) {
            if (args < 1) goto L192;
            if (args >= 2) {
                mKind = 2;
                AnimRequest animRequest2(2, 1, false);
                mMaterialAnimator->play(&animRequest2);
                goto L1BA;
            }
        }
        mKind = 1;
        AnimRequest animRequest3(1, 1, false);
        mMaterialAnimator->play(&animRequest3);
        goto L1BA;
    }
L192:;
    mKind = 0;
    new (((AnimRequest*)animRequest4)) AnimRequest(0, 1, false);
    mMaterialAnimator->play(((AnimRequest*)animRequest4));
L1BA:;
    updateModel();
}

MojRupeePaint::~MojRupeePaint()
{

}
