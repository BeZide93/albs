#include "Gfx/LayoutArchiveMgr.hpp"
#include "Scene/ColorFade.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

// Registered fades are drawn and updated by the fader manager; the others by their owner.
void ColorFade::start(u16 inFrames, u16 holdFrames, u16 outFrames, ColorFadeColor color, u8 screens, bool isRegistered)
{
    ColorFade* self = this;
    self->mScreens = screens;
    self->mInFrames = inFrames;
    self->mHoldFrames = holdFrames;
    self->mOutFrames = outFrames;
    if (color == cColorFadeColor_Black) {
        self->mColor.r = 0.0f;
        self->mColor.g = 0.0f;
        self->mColor.b = 0.0f;
    } else {
        if (color != cColorFadeColor_White) {
            if (color != cColorFadeColor_LightGray) goto L1F;
            self->mColor.r = 0.91f;
            self->mColor.g = 0.91f;
            self->mColor.b = 0.91f;
            self->mColor.a = 0.0f;
            goto L1F;
        }
        self->mColor.r = 1.0f;
        self->mColor.g = 1.0f;
        self->mColor.b = 1.0f;
    }
    self->mColor.a = 0.0f;
L1F:;
    if (inFrames == 0) {
        self->mInRate = 0.0f;
    } else {
        self->mInRate = 1.0f / (f32)(u32)inFrames;
    }
    if (outFrames == 0) {
        self->mOutRate = 0.0f;
    } else {
        self->mOutRate = 1.0f / (f32)(u32)outFrames;
    }
    if (isRegistered) {
        ColorFade* colorFade = self;
        FaderMgr* sFaderMgr2 = sFaderMgr;
        self = (ColorFade*)sFaderMgr2->mColorFades.indexOf((sead::ListNode*)((u8*)colorFade + sFaderMgr2->mColorFadesOffset));
        if ((s32)self < 0) {
            sFaderMgr2->mColorFades.mStartEnd.insertFront((sead::ListNode*)((u8*)colorFade + sFaderMgr2->mColorFadesOffset));
            self = (ColorFade*)(sFaderMgr2->mColorFades.mCount + 1);
            sFaderMgr2->mColorFades.mCount = (s32)self;
        }
    }
}
