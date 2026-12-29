#include "Scene/FilterFade.hpp"

#include "Gfx/FilterMgrExtra.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool FilterFade::update()
{
    s32 isOver;
    if (!mIsPaused) {
        u16 inFrames = mInFrames;
        if (inFrames == 0) {
            u16 holdFrames = mHoldFrames;
            if (holdFrames == 0) {
                u16 outFrames = mOutFrames;
                if (outFrames != 0) {
                    f32 outRate = mOutRate;
                    s32 framesLeft = (u16)(outFrames - 1);
                    mOutFrames = framesLeft;
                    mColor.a = (f32)(u32)framesLeft * outRate;
                    if ((u16)framesLeft == 0) {
                        onEnd();
                        isOver = 1;
                        goto L2E;
                    }
                }
            } else {
                mColor.a = 1.0f;
                mHoldFrames = holdFrames - 1;
            }
        } else {
            f32 inRate = mInRate;
            s32 framesLeft2 = (u16)(inFrames - 1);
            mInFrames = framesLeft2;
            mColor.a = 1.0f - (f32)(u32)framesLeft2 * inRate;
            if ((u16)framesLeft2 == 0) onCovered();
        }
    }
    isOver = 0;
L2E:;
    if (mInFrames == 0 && mHoldFrames != 0) sFilterMgr->calc();
    return isOver;
}
