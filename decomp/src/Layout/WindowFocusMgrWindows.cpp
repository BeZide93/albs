#include "Layout/WindowFocusMgrWindows.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// The window added last gets the touches and buttons.
void addFocusWindow(void* windowFocusMgr, LayoutWindow* window)
{
    s32 i;
    s32 windows2;
    s32 v2;
    s32 windowNum = field<s32>(windowFocusMgr, 0x18);
    if (windowNum <= 0) {
        v2 = 0;
    } else {
        v2 = windowNum & 1;
        i = 0;
        if (v2 > 0) {
            s32 windows = field<s32>(windowFocusMgr, 0x20);
            do {
                if ((u32)field<s32>(windows, i * 4) == (u32)(s32)window) goto L1D;
                i++;
            } while (v2 > i);
        }
    }
    i = v2;
    if (v2 >= windowNum) goto L1F;
    windows2 = field<s32>(windowFocusMgr, 0x20);
    for (;;) {
        if ((u32)field<s32>(windows2, i * 4) == (u32)(s32)window) goto L1D;
        if ((u32)field<s32>(windows2, i * 4 + 0x4) == (u32)(s32)window) break;
        i += 2;
        if (windowNum <= i) goto L1F;
    }
    i++;
L1D:;
    if (i >= 0) return;
L1F:;
    if (windowNum < field<s32>(windowFocusMgr, 0x1C)) {
        field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4) = (s32)window;
        field<s32>(windowFocusMgr, 0x18)++;
    }
}

// If it was the last one, the touch areas of the next one are reset.
void removeFocusWindow(void* windowFocusMgr, LayoutWindow* window)
{
    s32 i;
    s32 windows2;
    s32 windowNum = field<s32>(windowFocusMgr, 0x18);
    if (windowNum <= 0) {
        i = 0;
    } else {
        i = windowNum & 1;
        s32 j = 0;
        if (i > 0) {
            s32 windows = field<s32>(windowFocusMgr, 0x20);
            while ((u32)field<s32>(windows, j * 4) != (u32)(s32)window) {
                j++;
                if (i <= j) goto L14;
            }
            i = j;
            goto L20;
        }
    }
L14:;
    if (i >= windowNum) return;
    windows2 = field<s32>(windowFocusMgr, 0x20);
    for (;;) {
        if ((u32)field<s32>(windows2, i * 4) == (u32)(s32)window) goto L20;
        if ((u32)field<s32>(windows2, i * 4 + 0x4) == (u32)(s32)window) break;
        i += 2;
        if (windowNum <= i) return;
    }
    i++;
L20:;
    if (i >= 0) {
        s32 lastWindow = (u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4 - 0x4) : 0;
        if ((u32)lastWindow == (u32)(s32)window) field<u8>(windowFocusMgr, 0xA5) = 1;
        ((sead::PtrArrayImpl*)((u8*)windowFocusMgr + 0x18))->erase(i, 1);
    }
}
