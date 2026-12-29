#include "Actor/Object/MojJewelRockCandle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks2.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Math/Matrix34.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays1.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojJewelRockCandle::postCalc(s32 result)
{
    Actor::postCalc(result);
    s8 state = mStateMachine.mState;
    if (state != 2 && (state != 3 || mFadeOutKind != 2)) return;
    sLightMgr->addLitNum(2, mRoom);
}

void MojJewelRockCandle::executeFadeOut()
{
    Animator* ignitionAnimator = mIgnitionAnimator;
    AnimTrack* tracks = ignitionAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L3D;
        } else if (frame != tracks->mEndFrame) {
            goto L3D;
        }
        AnimTrack* tracks2 = mMaterialAnimator->mTracks;
        if (!tracks2->mIsLoop) {
            if (!(tracks2->mSpeed >= 0.0f)) {
                if (!(tracks2->mFrame <= 0.0f)) goto L34;
            } else if (tracks2->mFrame != tracks2->mEndFrame) {
                goto L34;
            }
            if (mFadeOutKind != 2) mStateMachine.change(cState_Hide);
        }
    L34:;
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
        goto L43;
    }
L3D:;
    ignitionAnimator->update();
    mIgnitionAnimator->apply(mModel, 0);
L43:;
    mFireAnimator->update();
    mFireAnimator->apply(mModel, 0);
}

void MojJewelRockCandle::exitHide(s32 next)
{
    mModel->setVisible(true);
    mIgnitionAnimator->mTracks->mSpeed = 1.0f;
}

void MojJewelRockCandle::executeIgnition()
{
    AnimTrack* tracks = mIgnitionAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L1C;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L1C;
        }
        mStateMachine.change(cState_Fire);
    }
L1C:;
    mIgnitionAnimator->update();
    mIgnitionAnimator->apply(mModel, 0);
}

void MojJewelRockCandle::enterFire()
{
    mFireAnimator->mTracks->mSpeed = 1.0f;
}

void MojJewelRockCandle::enterHide()
{
    mModel->setVisible(false);
    AnimRequest request(0, 0xA, false);
    mIgnitionAnimator->play(&request);
    mIgnitionAnimator->mTracks->mSpeed = 0.0f;
}

void fadeOutCandles(u8 kind)
{
    sActorMgr->mTable.forEach((void*)&fadeOutCandle, (void*)kind);
}

bool isAnyCandleLit()
{
    sIsCandleLit = false;
    sActorMgr->mTable.forEach((void*)&checkCandleLit, NULL);
    return sIsCandleLit;
}

void igniteCandles()
{
    sActorMgr->mTable.forEach((void*)&igniteCandle, NULL);
}

void MojJewelRockCandle::enterFadeOut()
{
    mModel->setVisible(true);
    mIgnitionAnimator->mTracks->mSpeed = 1.0f;
    mFireAnimator->mTracks->mSpeed = 1.0f;
    AnimRequest request(mFadeOutKind, 0xA, false);
    mMaterialAnimator->play(&request);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

void MojJewelRockCandle::enterIgnition()
{
    AnimRequest request(0, 0xA, false);
    mIgnitionAnimator->play(&request);
    playSE(sead::SafeString("SE_JewelRockCandle_FIRE"), NULL);
}

void MojJewelRockCandle::calc()
{
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

void MojJewelRockCandle::executeFire()
{
    mFireAnimator->update();
    mFireAnimator->apply(mModel, 0);
}

void MojJewelRockCandle::executeHide()
{
    mIgnitionAnimator->update();
    mIgnitionAnimator->apply(mModel, 0);
}

MojJewelRockCandle::MojJewelRockCandle(ActorParam* param)
    : Actor(param)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mIgnitionAnimator = NULL;
    mFireAnimator = NULL;
    mMaterialAnimator = NULL;
    mFadeOutKind = 0;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mIgnitionAnimator = new Animator(1, sEmptyString, 1);
    mIgnitionAnimator->loadResource(0, "ignition", mProfile->mModelResources[0]);
    mIgnitionAnimator->bind(0, mModel);
    mIgnitionAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mIgnitionAnimator->play(&request);
    mFireAnimator = new Animator(1, sEmptyString, 1);
    mFireAnimator->loadResource(0, "JewelRockCandle", mProfile->mModelResources[0]);
    mFireAnimator->bind(0, mModel);
    mFireAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0xA, false);
    mFireAnimator->play(&request2);
    mFireAnimator->mTracks->mSpeed = 0.0f;
    mMaterialAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; (u32)i < 3; i++) {
        mMaterialAnimator->loadResource(i, sMojJewelRockCandleMaterialAnimNames[i], mProfile->mModelResources[0]);
        mMaterialAnimator->bind(i, mModel);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request3(0, 0xA, false);
    mMaterialAnimator->play(&request3);
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojJewelRockCandle::enterHide, &MojJewelRockCandle::executeHide, &MojJewelRockCandle::exitHide);
    mStateMachine.registerState(cState_Ignition, "cState_Ignition", &MojJewelRockCandle::enterIgnition, &MojJewelRockCandle::executeIgnition, NULL);
    mStateMachine.registerState(cState_Fire, "cState_Fire", &MojJewelRockCandle::enterFire, &MojJewelRockCandle::executeFire, NULL);
    mStateMachine.registerState(cState_FadeOut, "cState_FadeOut", &MojJewelRockCandle::enterFadeOut, &MojJewelRockCandle::executeFadeOut, NULL);
    mStateMachine.change(cState_Hide);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

MojJewelRockCandle::~MojJewelRockCandle()
{

}
