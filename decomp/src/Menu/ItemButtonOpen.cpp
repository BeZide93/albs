#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Input/Pad.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Types.hpp"

void ItemButton::enterBarDecide()
{
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (!itemShortCut) return;
    itemShortCut->setInput((ShortCutInput)0, false);
}

void ItemButton::executeSet()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_OnIdle);
}

void ItemButton::executeHide()
{

}

void ItemButton::executeOpen()
{
    if (!mAnim.isPlaying()) {
        mIsEnabled = true;
        mStateMachine.change(cState_OffIdle);
    }
}

void ItemButton::executeSlot()
{
    LayoutWindow* window = mWindow;
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (hasWindowFocus(sWindowFocusMgr, window)) {
        u8 padIndex = window->mPadIndex;
        Pad* pad = &sPadMgr->mPads[padIndex];
        u32 held = pad->mBase.mPadHold;
        if ((s32)(held & 0x4000) != 0) {
            if (!itemShortCut) return;
            u32 pressed = pad->mBase.mPadTrig;
            if (!mIsY) {
                if ((s32)(pressed & 8) != 0) goto L1F;
                if ((s32)(held & 8) != 0) goto L2E;
                if ((s32)(pressed & 1) != 0) goto L35;
                if ((s32)(held & 1) != 0) goto L3B;
            } else {
                if ((s32)(pressed & 16) != 0) goto L1F;
                if ((s32)(held & 16) != 0) goto L2E;
                if ((s32)(pressed & 2) != 0) goto L35;
                if ((s32)(held & 2) != 0) goto L3B;
            }
            itemShortCut->setInput((ShortCutInput)0, false);
            return;
        L3B:;
            itemShortCut->setInput(cShortCutInput_Down, false);
            return;
        L35:;
            itemShortCut->queueStep(cShortCutInput_Down);
            return;
        L2E:;
            itemShortCut->setInput(cShortCutInput_Up, false);
            return;
        L1F:;
            itemShortCut->queueStep(cShortCutInput_Up);
            return;
        }
    }
    sMenuMgr->decideItemSelectBalloon();
    mStateMachine.change(cState_BarWait);
}
