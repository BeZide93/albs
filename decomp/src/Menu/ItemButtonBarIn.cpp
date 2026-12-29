#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ItemButton::executeBarIn()
{
    bool isTouched = isWindowTouched(sWindowFocusMgr);
    if (!isTouched) {
        mStateMachine.change(cState_BarDecide);
        return;
    }
    nw::lyt::Pane* pane = mTouchArea->mPane;
    f32 maxDistance = 1.0f + (!pane ? 0.0f : pane->mSize.y) * 0.5f;
    f32 distance = field<f32>(sWindowFocusMgr, 0x14) - mTouchStartY;
    if (!(distance > 0.0f)) distance = -distance;
    if (!(distance > maxDistance)) {
        ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
        if (itemShortCut) itemShortCut->setInput((ShortCutInput)0, false);
    } else {
        mStateMachine.change(cState_BarTap);
    }
}
