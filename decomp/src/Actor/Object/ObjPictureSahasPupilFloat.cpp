#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPictureSahasPupil.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Types.hpp"

void ObjPictureSahasPupil::executeFloat()
{
    if (!mModel) return;
    if (mIsMaterialAnimPlaying) {
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
        AnimTrack* tracks = mMaterialAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L29;
            } else if (frame != tracks->mEndFrame) {
                goto L29;
            }
            mIsMaterialAnimPlaying = false;
        }
    }
L29:;
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
        if (!mIsFloatEnd) {
            AnimTrack* tracks2 = mAnimator->mTracks;
            if (!tracks2->mIsLoop) {
                f32 frame2 = tracks2->mFrame;
                if (!(tracks2->mSpeed >= 0.0f)) {
                    if (!(frame2 <= 0.0f)) goto L54;
                } else if (frame2 != tracks2->mEndFrame) {
                    goto L54;
                }
                mIsFloatEnd = true;
                AnimRequest request(1, 0, false);
                mAnimator->play(&request);
            }
        }
    }
L54:;
    mModel->updateMatrix();
}
