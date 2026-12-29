#include "Layout/ButtonWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Types.hpp"

void ButtonWidget::enterDecide()
{
    mSelectAnim.stop();
    mTouchAnim.stop();
    mDecideAnim.play(1.0f);
    playOwnSE("SE_S_DECIDE", NULL, 0);
}

void ButtonWidget::enterSelect()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    mReleaseAnim.stop();
    mSelectAnim.play(1.0f);
    playOwnSE("SE_S_SELECT", NULL, 0);
}
