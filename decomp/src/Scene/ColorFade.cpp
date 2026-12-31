#include "Scene/ColorFade.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void ColorFade::onCovered()
{

}

bool ColorFade::update()
{
    if (!mIsPaused) {
        u16 inFrames = mInFrames;
        if (inFrames == 0) {
            u16 holdFrames = mHoldFrames;
            if (holdFrames == 0) {
                u16 outFrames = mOutFrames;
                if (outFrames != 0) {
                    f32 outRate = mOutRate;
                    s32 v = (outFrames - 1) * 0x10000;
                    mOutFrames = (u32)v >> 16;
                    mColor.a = (f32)(u32)((u32)v >> 16) * outRate;
                    if ((s32)((u32)v >> 16) == 0) {
                        onEnd();
                        return true;
                    }
                }
            } else {
                mColor.a = 1.0f;
                mHoldFrames = holdFrames - 1;
            }
        } else {
            f32 inRate = mInRate;
            s32 v4 = (inFrames - 1) * 0x10000;
            mInFrames = (u32)v4 >> 16;
            mColor.a = 1.0f - (f32)(u32)((u32)v4 >> 16) * inRate;
            if ((s32)((u32)v4 >> 16) == 0) onCovered();
        }
    }
    return false;
}

void ColorFade::onEnd()
{

}

ColorFade::ColorFade(s32 nullOption)
    : sead::IDisposer(NULL, (sead::HeapNullOption)nullOption)
{
    mInFrames = 0x1E;
    mHoldFrames = 2;
    mOutFrames = 0x1E;
    mIsPaused = false;
    mScreens = 3;
    mInRate = 0.033333335f;
    mOutRate = 0.033333335f;
    mColor.r = 0.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = 0.0f;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
}

ColorFade::~ColorFade()
{
    sead::ListImpl* listImpl = &sFaderMgr->mColorFades;
    if (listImpl->indexOf((sead::ListNode*)((u8*)this + field<s32>(listImpl, 0xC))) >= 0) {
        ((sead::ListNode*)((u8*)this + field<s32>(listImpl, 0xC)))->erase();
        listImpl->mCount--;
    }
}
