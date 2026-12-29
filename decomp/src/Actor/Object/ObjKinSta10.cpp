#include "Actor/Object/ObjKinSta10.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/ObjKinSta10_40C.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays15.hpp"
#include "Types.hpp"

extern s32 data_006A1B14;
extern s32 data_006A1B18;

void ObjKinSta10::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateModel();
}

void ObjKinSta10::updateModel()
{
    ActorModel* model = mModel;
    if (!model) return;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = x;
    model->mMatrix.m[1][3] = y;
    model->mMatrix.m[2][3] = z;
    model->updateMatrix();
}

void ObjKinSta10::create(sead::Vector3f* position, s32 ownerId)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKinSta10);
    ((ActorParam*)param)->mParentId = ownerId;
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjKinSta10::executeWait()
{

}

ObjKinSta10::ObjKinSta10(ActorParam* param)
    : Actor(param)
{
    AnimRequest animRequest;
    s32 v26;
    s32 v27;
    s32 v2 = data_006A1B14;
    s32 v = data_006A1B18;
    mListenerDelegate.mListener = &((ObjKinSta10_40C&)*this);
    mListenerDelegate.mFunction[0] = v2;
    mListenerDelegate.mFunction[1] = v;
    mStateMachine.mOwner = NULL;
    mAnimator = NULL;
    unk448 = 0;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mModel = NULL;
    mModel = createModel(1, 0, 0, true, 0, 0);
    Animator* animator = createAnimator(1, true);
    mAnimator = animator;
    animator->loadResource_00169688(0, sObjKinSta10AnimNames[0], mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjKinSta10::enterWait, &ObjKinSta10::executeWait, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjKinSta10::enterErase, &ObjKinSta10::executeErase, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjKinSta10>::Exit* exit = mStateMachine.mExit;
        s32 v13 = field<s32>(exit, state * 8);
        if (v13 == 0) {
            s32 v14 = field<s32>(exit, state * 8 + 0x4);
            if ((v14 & 1) == 0 || v14 == 0) goto L133;
        }
        s32 v15 = field<s32>(exit, state * 8 + 0x4);
        s32 v16 = (s32)((u8*)mStateMachine.mOwner + (v15 >> 1));
        if ((v15 & 1) != 0) v13 = field<s32>(v13, field<s32>(v16, 0x0));
        ((void (*)(s32, s32))v13)(v16, 0);
    }
L133:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v19 = field<s32>(this, 0x42C);
        vcall<void>(v19, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v19, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjKinSta10>::Enter* enter = mStateMachine.mEnter;
    s32 v24 = field<s32>(enter, state3 * 8);
    if (v24 == 0) {
        s32 v25 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v25 & 1) == 0 || v25 == 0) goto L15D;
    }
    v26 = field<s32>(enter, state3 * 8 + 0x4);
    v27 = (s32)((u8*)mStateMachine.mOwner + (v26 >> 1));
    if ((v26 & 1) != 0) v24 = field<s32>(v24, field<s32>(v27, 0x0));
    ((void (*)(s32))v24)(v27);
L15D:;
    updateModel();
    Actor* actor6 = sActorMgr->mTable.findById(param->mParentId);
    if (actor6 && sead::IsDerivedFrom<NpcShopManKinSta>(actor6)) mFlags |= 2;
}

ObjKinSta10::~ObjKinSta10()
{

}
