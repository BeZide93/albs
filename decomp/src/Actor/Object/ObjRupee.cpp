#include "Actor/Object/ObjRupee.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

ObjRupee::ObjRupee(ActorParam* param)
    : RupeeBase(param)
{
    AnimRequest request;
    s32 eventPlayerArg[9];
    s32 rupeeNum;
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "twinkle", mProfile->mModelResources[0]);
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
    mColorAnimator = new Animator(1, sEmptyString, 1);
    mColorAnimator->loadResource(0, "color", mProfile->mModelResources[0]);
    mColorAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mColorAnimator->play(&request);
    s32 args = (u16)param->mArgs[2];
    s32 kind = (u8)(u16)param->mArgs[1];
    mKind = (RupeeKind)kind;
    if (kind == 0) {
        mRupeeNum = 1;
    } else if (kind == 1) {
        mRupeeNum = 5;
    } else {
        if (kind == 2) {
            rupeeNum = 0x14;
        } else {
            if (kind != 3) goto L8D;
            rupeeNum = 0x32;
        }
        mRupeeNum = rupeeNum;
    }
L8D:;
    f32 colorFrame = getRupeeColorFrame(kind, (u8)args);
    AnimTrack* tracks2 = mColorAnimator->mTracks;
    if (tracks2->mFrame != colorFrame) {
        tracks2->mFrame = colorFrame;
        tracks2->mIsFrameSet = true;
    }
    new (eventPlayerArg) EventPlayerArg(getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(eventPlayerArg, 0x18) = toInt(colorFrame);
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventPlayerArg, this);
    mColorAnimator->apply(mModel, 0);
}

ObjRupee::~ObjRupee()
{

}
