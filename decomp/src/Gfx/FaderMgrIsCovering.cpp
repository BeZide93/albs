#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

// Whether a fade hides both screens completely, so that nothing behind it has to be drawn.
bool FaderMgr::isCovering()
{
    s32 i = 0;
    for (;;) {
        sead::FaderTaskBase* fader = mFaders[i];
        if (vcall<s32>(fader, 0x64) == 0) {
            i++;
            if ((u32)i < 0xF) continue;
            break;
        }
        return true;
    }
    if (mColorFades.mCount > 0) {
        s32 colorFadesOffset = mColorFadesOffset;
        s32 coversTop = 0;
        s32 colorFade = (s32)((u8*)mColorFades.mStartEnd.mNext + -colorFadesOffset);
        s32 listEnd = (s32)((u8*)this + -colorFadesOffset + 0x4C);
        s32 coversBottom = coversTop;
        while (colorFade != listEnd) {
            if (field<u16>(colorFade, 0x10) == 0 && field<u16>(colorFade, 0x12) != 0) {
                u8 screenFlags = field<u8>(colorFade, 0x17);
                if ((screenFlags & 1) != 0) coversTop = 1;
                if ((screenFlags & 2) != 0) coversBottom = 1;
            }
            colorFade = field<s32>(colorFade, colorFadesOffset + 0x4) - colorFadesOffset;
        }
        if ((coversTop & coversBottom) != 0) return true;
    }
    return false;
}
