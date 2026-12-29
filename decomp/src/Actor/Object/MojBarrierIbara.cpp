#include "Actor/Object/MojBarrierIbara.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/MakeMatrixY.hpp"
#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojBarrierIbara::calc()
{
    if (!mModel) return;
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
}

MojBarrierIbara::MojBarrierIbara(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = NULL;
    Animator* p = new Animator(1, sEmptyString, 1);
    ActorModel* model = mModel;
    mAnimator = p;
    if (!model || !p) {
        mIsDead = true;
    } else {
        mAnimator->loadResource(0, "BarrierIbara", mProfile->mModelResources[0]);
        mAnimator->bind(0, mModel);
        mAnimator->createBuffers(-1, -1, NULL);
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNumMax = 3;
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        makeMatrixY(&model2->mMatrix, mAngle, &mPosition);
        ActorModel* model3 = mModel;
        model3->setPriority(0x24);
        mFlags |= 2;
    }
}

MojBarrierIbara::~MojBarrierIbara()
{

}
