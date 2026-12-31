#include "Hud/CounterDisplayStates.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"

void CounterDisplay::enterItemOut()
{
    mItemAnim.mLayout = mWindow->mLayout;
    mItemAnim.mIndex = 3;
    mItemAnim.mMode = 0;
    ((LayoutAnim*)this)->play(1.0f);
    mFlags &= ~2;
}
