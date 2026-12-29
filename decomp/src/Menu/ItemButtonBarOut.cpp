#include "Hud/ItemShortCut.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemButton::executeBarOut()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_OffIdle);
}

void ItemButton::executeBarTap()
{
    MenuMgr* menuMgr;
    if (!isWindowTouched(sWindowFocusMgr)) {
        mScrollTopAnim.showFirstFrame();
        mScrollBottomAnim.showFirstFrame();
        mStateMachine.change(cState_BarDecide);
        playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_OFF"), NULL);
    } else {
        s16 tapFrames = mTapFrames;
        if (tapFrames < 0x1E) {
            menuMgr = (MenuMgr*)(tapFrames + 1);
            mTapFrames = (s32)menuMgr;
        } else {
            menuMgr = sMenuMgr;
            ItemShortCut* itemShortCut = menuMgr->mItemShortCut;
            if (itemShortCut) {
                f32 offset = field<f32>(sWindowFocusMgr, 0x14) - mTouchStartY;
                if (offset >= 12.0f) {
                    itemShortCut->setInput(cShortCutInput_Up, false);
                    mScrollTopAnim.showLastFrame();
                    mScrollBottomAnim.showFirstFrame();
                    return;
                }
                if ((u32)bits(offset) < (u32)(s32)(s32)0xC1400000) {
                    itemShortCut->setInput((ShortCutInput)0, false);
                    mScrollTopAnim.showFirstFrame();
                    mScrollBottomAnim.showFirstFrame();
                    return;
                }
                mScrollTopAnim.showFirstFrame();
                mScrollBottomAnim.showLastFrame();
                itemShortCut->setInput(cShortCutInput_Down, false);
            }
        }
    }
}
