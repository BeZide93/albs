#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/HeartEffect.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

void HeartEffect::startIn()
{
    LayoutWidget::startIn();
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    if (rootPane) {
        u8 flags = rootPane->mFlags;
        if ((flags & 1) != 0) rootPane->mFlags = flags & 0xFE;
    }
}

void HeartEffect::onHidden()
{
    LayoutWidget::onHidden();
    if (!mAnim.isPlaying()) return;
    mAnim.finish();
}

HeartEffect::HeartEffect()
{
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
}
