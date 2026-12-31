#include "Cutscene/DemoLinkSetLook.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Cutscene/DemoLink.hpp"
#include "Cutscene/DemoLinkPart.hpp"
#include "Types.hpp"

void DemoLink::setLook(DemoLinkPart part, s32 look)
{
    AnimTrack* tracks5;
    AnimTrack* tracks;
    s32 isSheathVisible;
    AnimTrack* tracks2;
    s32 isBraceletVisible;
    AnimTrack* tracks3;
    AnimTrack* tracks4;
    f32 frame = 0.0f;
    switch (part) {
    case cDemoLinkPart_Cloth:
        if (look == 1) {
            frame = 1.0f;
        } else if (look == 2) {
            frame = 2.0f;
        }
        tracks = mClothAnimator->mTracks;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
        mClothAnimator->apply(mModel, 0);
        return;
    case cDemoLinkPart_Sheath:
        isSheathVisible = 1;
        if (look == 0) {
            isSheathVisible = 0;
        } else if (look != 1 && look == 2) {
            frame = 1.0f;
        }
        tracks2 = mSheathAnimator->mTracks;
        if (tracks2->mFrame != frame) {
            tracks2->mFrame = frame;
            tracks2->mIsFrameSet = true;
        }
        mModel->setMeshVisible(isSheathVisible, 8);
        mSheathAnimator->apply(mModel, 0);
        return;
    case cDemoLinkPart_Bracelet:
        isBraceletVisible = 1;
        if (look == 0) {
            isBraceletVisible = 0;
        } else if (look != 1 && look == 2) {
            frame = 1.0f;
        }
        tracks3 = mBraceletAnimator->mTracks;
        if (tracks3->mFrame != frame) {
            tracks3->mFrame = frame;
            tracks3->mIsFrameSet = true;
        }
        mModel->setMeshVisible(isBraceletVisible, 6);
        mBraceletAnimator->apply(mModel, 0);
        return;
    case cDemoLinkPart_Glove:
        if (look != 0) {
            if (look == 1) {
                frame = 1.0f;
            } else if (look == 2) {
                frame = 2.0f;
            }
        }
        tracks4 = mGloveAnimator->mTracks;
        if (tracks4->mFrame != frame) {
            tracks4->mFrame = frame;
            tracks4->mIsFrameSet = true;
        }
        mGloveAnimator->apply(mModel, 0);
        return;
    case cDemoLinkPart_Boots:
        if (look != 0 && look == 1) frame = 1.0f;
        tracks5 = mBootsAnimator->mTracks;
        if (tracks5->mFrame != frame) {
            tracks5->mFrame = frame;
            tracks5->mIsFrameSet = true;
        }
        mBootsAnimator->apply(mModel, 0);
        return;
    default:
        return;
    }
}

LitEmitterSet::LitEmitterSet()
{
    mColor.r = 0.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = 1.0f;
}
