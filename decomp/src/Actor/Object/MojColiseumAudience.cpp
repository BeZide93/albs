#include "Actor/Object/MojColiseumAudience.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MojColiseumAudience::enterWait()
{
    mAnimator->mTracks->mSpeed = 1.5f;
}

void MojColiseumAudience::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
}

void MojColiseumAudience::executeKill()
{

}

void MojColiseumAudience::executeWait()
{
    s32 isOver = 1;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** it = sActorMgr2->findNextActor(cActorId_TagHolocaustChecker, sActorMgr2->mTable.mActors);
    if (sActorMgr->mTable.mEnd != it) {
        do {
            ActorBase* checker = *it;
            checker = sead::DynamicCast<TagHolocaustChecker>(checker);
            if (checker) {
                s32 enemiesLeft = field<s32>(checker, 0x328) - field<s16>(checker, 0x7B8);
                if (!mHasSeenEnemies) {
                    if (enemiesLeft > 0) mHasSeenEnemies = true;
                } else if (enemiesLeft <= 0) {
                    goto L39;
                }
                isOver = 0;
            }
        L39:;
            it = sActorMgr->findNextActor(cActorId_TagHolocaustChecker, &it[1]);
        } while (sActorMgr->mTable.mEnd != it);
        if (isOver == 0) return;
    }
    mStateMachine.change(cState_Kill);
}

MojColiseumAudience::MojColiseumAudience(ActorParam* param)
    : Actor(param)
{
    s32 b10bc[3];
    s32 animRequest[23];
    sead::Matrix34f matrix;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mHasSeenEnemies = false;
    ModelResource* p = sModelResourceMgr->find("Actor/ColiseumAudience.bch", -1);
    s32 modelNum = p->mModels.mPtrNum;
    if (modelNum != 0) p = *p->mModels.ptrs();
    new (((AnimRequest*)animRequest)) sead::SafeString((const char*)data_006C57E0);
    ((AnimRequest*)animRequest)->mTracks = (AnimRequestTrack*)data_006F5988;
    if (modelNum == 0) p = NULL;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mAnim = (s32)data_006C57E0;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame = flt((s32)p);
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mSpeed = 0.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mLoops = 1;
    field<u8>(((AnimRequest*)animRequest), 0x1C) = 0;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mAnim = 0;
    field<u8>(((AnimRequest*)animRequest), 0x1D) = 0;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mWeight = 0.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mSpeed = 0.0f;
    field<u8>(((AnimRequest*)animRequest), 0x39) = 0xC4;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mEndFrame = 0.0f;
    field<s32>(((AnimRequest*)animRequest), 0x20) = 0;
    ((AnimRequest*)animRequest)->mTrackBuffer[1].mStartFrame = 0.0f;
    (s32&)((AnimRequest*)animRequest)->mTrackBuffer[0].mEndFrame = 1;
    mModel = createActorModel((ModelCreateArg*)((AnimRequest*)animRequest));
    copy<3>(b10bc, &param->mAngleX);
    makeMatrixXYZ(&matrix, (s32*)b10bc, &mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, &matrix);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    ModelResource* modelResource = sModelResourceMgr->find("Actor/ColiseumAudience.bch", -1);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "ColiseumAudience", modelResource);
    mAnimator->createBuffers(-1, -1, mModel);
    ((AnimRequest*)animRequest)->mTracks = &((AnimRequest*)animRequest)->mTrackBuffer[0];
    ((AnimRequest*)animRequest)->mTrackNumMax = 3;
    ((AnimRequest*)animRequest)->mBlendFrames = 0xA;
    ((AnimRequest*)animRequest)->mKeepsPrevMoving = false;
    ((AnimRequest*)animRequest)->mTrackNum = 1;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mAnim = 0;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame = 0.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mSpeed = 1.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mEndFrame = -1.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mWeight = 1.0f;
    ((AnimRequest*)animRequest)->mTrackBuffer[0].mLoops = -1;
    mAnimator->play(((AnimRequest*)animRequest));
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojColiseumAudience::enterWait, &MojColiseumAudience::executeWait, NULL);
    mStateMachine.registerState(cState_Kill, "cState_Kill", &MojColiseumAudience::enterKill, &MojColiseumAudience::executeKill, NULL);
    mStateMachine.change(cState_Wait);
    Animator* animator7 = mAnimator;
    if (animator7) {
        animator7->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    mFlags |= 2;
}

MojColiseumAudience::~MojColiseumAudience()
{

}
