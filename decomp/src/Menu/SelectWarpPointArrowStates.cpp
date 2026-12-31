#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SelectWarpPointArrow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void SelectWarpPointArrow::executeDecide()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void SelectWarpPointArrow::executeOnAnim()
{
    bool isDone = mAnim.isDone();
    if (isDone) {
        void* sWindowFocusMgr2 = sWindowFocusMgr;
        s32 windowNum = field<s32>(sWindowFocusMgr2, 0x18);
        u8 padIndex = field<u8>((u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(sWindowFocusMgr2, 0x20), windowNum * 4 - 0x4) : 0, 0x70);
        if ((s32)(mButtons & sPadMgr->mPads[padIndex].mBase.mPadHold) == 0) {
            mStateMachine.change(cState_Decide);
            return;
        }
        mStateMachine.change(cState_OnWait);
    }
}

void SelectWarpPointArrow::executeOnWait()
{
    void* sWindowFocusMgr2 = sWindowFocusMgr;
    s32 windowNum = field<s32>(sWindowFocusMgr2, 0x18);
    u8 padIndex = field<u8>((u32)windowNum > (u32)(windowNum - 1) ? field<s32>(field<s32>(sWindowFocusMgr2, 0x20), windowNum * 4 - 0x4) : 0, 0x70);
    if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadHold & mButtons) != 0) return;
    mStateMachine.change(cState_Decide);
}
