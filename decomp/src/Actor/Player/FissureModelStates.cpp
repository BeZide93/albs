#include "Actor/Player/FissureModelStates.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void FissureModel::executeActive()
{

}

void FissureModel::executeFadeIn()
{
    f32 progress;
    s32 frames = mFrames;
    if ((u32)frames < (u32)mDuration) {
        mFrames = frames + 1;
    } else {
        ((StateMachine<FissureModel>*)this)->change(2);
    }
    s32 duration = mDuration;
    if (duration != 0) {
        s32 frames2 = mFrames;
        if (frames2 != 0) {
            progress = (u32)duration <= (u32)frames2 ? 1.0f : (f32)(u32)frames2 * mRate;
            goto L18;
        }
    }
    progress = 0.0f;
L18:;
    f32 alphaValue = progress * 255.0f;
    s32 alpha = toInt(alphaValue);
    if ((f32)alpha != alphaValue && 0.0f <= alphaValue) alpha++;
    mModel->setMaterialAlpha(0, 0, (u8)alpha);
}

void FissureModel::executeFadeOut()
{
    f32 progress;
    s32 frames = mFrames;
    if ((u32)frames < (u32)mDuration) {
        mFrames = frames + 1;
    } else {
        ((StateMachine<FissureModel>*)this)->change(0);
    }
    s32 duration = mDuration;
    if (duration != 0) {
        s32 frames2 = mFrames;
        if (frames2 != 0) {
            progress = (u32)duration <= (u32)frames2 ? 1.0f : (f32)(u32)frames2 * mRate;
            goto L19;
        }
    }
    progress = 0.0f;
L19:;
    f32 alphaValue = 1.0f - progress * 255.0f;
    s32 alpha = toInt(alphaValue);
    if ((f32)alpha != alphaValue && 0.0f <= alphaValue) alpha++;
    mModel->setMaterialAlpha(0, 0, (u8)alpha);
}

void FissureModel::enterActive()
{

}

void FissureModel::enterFadeIn()
{
    mModel->setRegistered(true, -1);
    mModel->setVisible(true);
    mModel->setMaterialAlpha(0, 0, 0);
    mModel->setGlowFlag(true);
}

void FissureModel::enterFadeOut()
{
    mModel->setRegistered(true, -1);
    mModel->setVisible(true);
    mModel->setMaterialAlpha(0, 0, 0xFF);
    mModel->setGlowFlag(true);
}
