#include "Menu/WindowFocusCheck.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool isWindowClicked(void* windowFocusMgr, LayoutWindow* window)
{
    s32 windowNum = field<s32>(windowFocusMgr, 0x18);
    if (windowNum != 0) {
        if (window) {
            s32 focusWindow = (u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4 - 0x4) : 0;
            if ((u32)focusWindow != (u32)(s32)window) return false;
        }
        u8 padIndex = field<u8>((u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4 - 0x4) : 0, 0x70);
        s32 isClicked = sPadMgr->mPads[padIndex].mBase.mPointerFlag & 2;
        if (isClicked != 0) isClicked = 1;
        return isClicked;
    }
    return false;
}

bool hasWindowFocus(void* windowFocusMgr, LayoutWindow* window)
{
    s32 hasFocus;
    s32 windowNum = field<s32>(windowFocusMgr, 0x18);
    if (windowNum != 0 && window) {
        s32 focusWindow = (u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4 - 0x4) : 0;
        if ((u32)focusWindow == (u32)(s32)window) {
            hasFocus = 1;
            return hasFocus;
        }
    }
    hasFocus = 0;
    return hasFocus;
}
