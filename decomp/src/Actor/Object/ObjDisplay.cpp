#include "Actor/Object/ObjDisplay.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Types.hpp"

void ObjDisplay::calc()
{
    ObjRentalItem::calc();
    mModel->updateMatrix();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

ObjDisplay::ObjDisplay(ActorParam* param)
    : ObjRentalItem(param)
{
    AnimRequest animRequest;
    mAnimator = NULL;
    s32 actorId = getActorId();
    s32 v = actorId != cActorId_ObjDisplayBee ? 1 : 0;
    Animator* animator = createAnimator(1, false);
    mAnimator = animator;
    animator->loadResource_00169688(0, sObjRentalItemAnimNames[v], mModelResource);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNum = 1;
    animRequest.mBlendFrames = 0;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

ObjDisplay::~ObjDisplay()
{

}
