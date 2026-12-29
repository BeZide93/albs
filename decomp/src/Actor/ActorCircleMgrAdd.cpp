#include "Actor/ActorCircleMgrAdd.hpp"

#include "Actor/Actor.hpp"
#include "Scene/ActorCircle.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void ActorCircleMgr::add(Actor* actor, ActorCircleArg* arg)
{
    ActorCircle* freeCircles;
    if (mCircles.mPtrNum >= mCircles.mPtrNumMax) {
        freeCircles = NULL;
    } else {
        freeCircles = mFreeCircles;
        if (freeCircles) {
            mFreeCircles = freeCircles->mNextFree;
            freeCircles->mNextFree = NULL;
            freeCircles->mProfile = NULL;
            freeCircles->mCenter.x = 0.0f;
            freeCircles->mCenter.y = 0.0f;
            freeCircles->mCenter.z = 0.0f;
            freeCircles->mRadius = 0.0f;
            freeCircles->mRadiusSquared = 0.0f;
            freeCircles->mFramesLeft = 0;
            freeCircles->mDelay = 0;
        }
        s32 ptrNum = mCircles.mPtrNum;
        if (ptrNum < mCircles.mPtrNumMax) {
            mCircles.mPtrs[ptrNum] = freeCircles;
            mCircles.mPtrNum++;
        }
    }
    freeCircles->mNextFree = (ActorCircle*)actor->unk4C;
    freeCircles->mProfile = actor->mParamProfile;
    freeCircles->mCenter = arg->mCenter;
    freeCircles->mRadius = arg->mRadius;
    f32 radius = arg->mRadius;
    freeCircles->mRadiusSquared = radius * radius;
    freeCircles->mFramesLeft = arg->mFrameNum;
    u16 delay = arg->mDelay;
    freeCircles->mDelay = delay;
    if (delay <= 0) {
        s32 ptrNum2 = mActiveCircles.mPtrNum;
        if (ptrNum2 < mActiveCircles.mPtrNumMax) {
            mActiveCircles.mPtrs[ptrNum2] = freeCircles;
            mActiveCircles.mPtrNum++;
        }
    }
}
