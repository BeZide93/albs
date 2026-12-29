#include "Menu/MainSystemBaseButtonWidth.hpp"

#include "Layout/AnimTouchButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Types.hpp"

void MainSystemBase::playBaseAnim()
{
    mBaseAnim.mLayout = mLayout;
    mBaseAnim.mIndex = 0x12;
    mBaseAnim.mMode = 0;
    mBaseAnim.play(1.0f);
}

void MainSystemBase::setButtonWidth(f32 width)
{
    f32 x;
    nw::lyt::Pane* collectWindow = mCollectButton->mLayout->findPane("W_Btn_00");
    if (collectWindow) {
        collectWindow->mSize.x = width;
        collectWindow->mFlags = collectWindow->mFlags & 0xEF | 16;
    }
    nw::lyt::Pane* collectBounding = mCollectButton->mLayout->findPane("B_Btn_00");
    if (collectBounding) {
        collectBounding->mSize.x = width - 2.0f;
        collectBounding->mFlags = collectBounding->mFlags & 0xEF | 16;
    }
    nw::lyt::Pane* itemWindow = mItemButton->mLayout->findPane("W_Btn_00");
    if (itemWindow) {
        itemWindow->mSize.x = width;
        itemWindow->mFlags = itemWindow->mFlags & 0xEF | 16;
    }
    nw::lyt::Pane* itemBounding = mItemButton->mLayout->findPane("B_Btn_00");
    if (itemBounding) {
        itemBounding->mSize.x = width - 2.0f;
        itemBounding->mFlags = itemBounding->mFlags & 0xEF | 16;
    }
}

void MainSystemBase::executeStepBellGet()
{
    if (-1 != mItemMenu->mNewPanel >> 0x1F) return;
    mStepMachine.change(3);
}
