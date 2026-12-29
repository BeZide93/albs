#include "Scene/CapFaderUraOmote.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/Heap.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern const char* sSlitChangeAnimNames[4];

void CapFaderUraOmote::loadResources(sead::Heap* heap)
{
    loadModel("SlitChange.bch", heap);
    ModelResource* resource = mModel->mModelData->mResource;
    mAnimator = new Animator(4, "SlitChange", 1);
    for (s32 i = 0; i < 4; i++) {
        mAnimator->loadResource(i, sSlitChangeAnimNames[i], resource);
    }
    mAnimator->createBuffers(-1, -1, mModel);
    Animator* animator_ = mAnimator;
    s32 resourceNum = animator_->mResourceNum;
    f32 frameNum = (*animator_->mResources)->mAnimation->mFrameNum;
    s32 frames = toInt(frameNum);
    if ((f32)frames != frameNum && 0.0f <= frameNum) frames++;
    AnimData** secondResource = animator_->mResources;
    if ((u32)resourceNum > 2) secondResource = &secondResource[2];
    f32 frameNum2 = (*secondResource)->mAnimation->mFrameNum;
    s32 frames2 = toInt(frameNum2);
    if ((f32)frames2 != frameNum2 && 0.0f <= frameNum2) frames2++;
    setFadeFrames(frames, 2, frames2 << 1);
}

void CapFaderUraOmote::updateCapture()
{
    sead::Vector3f offset;
    f32 x;
    if (mFadeState == 3) {
        bool isStillCovering = isCovering();
        AnimTrack* tracks = mAnimator->mTracks;
        if (!isStillCovering) {
            tracks->mSpeed = 1.0f;
        } else if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    offset.setMul(sead::Vector3f::ez, 0.0f);
    f32 y = offset.y;
    f32 z = offset.z;
    u32 flags = model->mFlags;
    model->mMatrix.m[0][3] = offset.x;
    model->mMatrix.m[1][3] = y;
    model->mMatrix.m[2][3] = z;
    model->mFlags = flags | 0x40000000;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = 4000.0f;
    model2->mScale.y = 4000.0f;
    model2->mScale.z = 4000.0f;
    mModel->updateMatrix();
}

void CapFaderUraOmote::startFade()
{
    setFadeFrames(0x1E, 2, 0x1E);
}

void CapFaderUraOmote::onCaptureFadeChange(s32* change)
{
    AnimRequest request;
    Animator* animator;
    s32 state = *change;
    AnimTrack* sIsSlitChangeFlipped2 = (AnimTrack*)sIsSlitChangeFlipped;
    if (state == 0) {
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = sIsSlitChangeFlipped2 ? 2 : 3;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        animator = mAnimator;
    } else {
        if (state == 2) {
            request.mTrackNum = 0;
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mBlendFrames = 0;
            request.mKeepsPrevMoving = false;
            request.mTrackBuffer[0].mAnim = (s32)sIsSlitChangeFlipped2 ^ 1;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mAnimator->play(&request);
            return;
        }
        if (state != 3) return;
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mAnimator->apply(mModel, 1);
        animator = mAnimator;
    }
    sIsSlitChangeFlipped2 = animator->mTracks;
    sIsSlitChangeFlipped2->mSpeed = 0.0f;
}

void CapFaderUraOmote::drawFade(FaderDrawInfo* info)
{
    s32 color[5];
    u8 screen = info->mScreen;
    if (screen == 2) {
        RenderViewport* viewport = info->mViewport;
        f32 alpha = mRate * 2.0f;
        if (!(alpha < 1.0f)) alpha = 1.0f;
        ((sead::Color4f*)color)->r = 0.0f;
        ((sead::Color4f*)color)->g = 0.0f;
        ((sead::Color4f*)color)->b = 0.0f;
        ((sead::Color4f*)color)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)color));
    } else if (mFrame != 0 && (u8)mCapture->mStateMachine.mState == 2) {
        drawModel(screen);
    }
}

CapFaderUraOmote::~CapFaderUraOmote()
{

}
