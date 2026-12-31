#include "Menu/WindowTouchedCheck.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool isWindowTouched(void* windowFocusMgr)
{
    s32 isTouched;
    s32 windowNum = field<s32>(windowFocusMgr, 0x18);
    if (windowNum == 0) {
        isTouched = 0;
    } else {
        u8 padIndex = field<u8>((u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), windowNum * 4 - 0x4) : 0, 0x70);
        isTouched = sPadMgr->mPads[padIndex].mBase.mPointerFlag & 1;
        if (isTouched != 0) isTouched = 1;
    }
    return isTouched;
}
