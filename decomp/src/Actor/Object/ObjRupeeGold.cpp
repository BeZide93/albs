#include "Actor/Object/ObjRupeeGold.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

ObjRupeeGold::ObjRupeeGold(ActorParam* param)
    : RupeeBase(param)
{
    AnimRequest request;
    mKind = cRupeeKind_Gold;
    mRupeeNum = 0x12C;
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "RupeeGold", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    if (usesGetDemo()) registerEventReceiver();
}

ObjRupeeGold::~ObjRupeeGold()
{

}
