#include "Layout/ToggleButton.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

void DungeonMapFloorButton::enterCheckOnAnim()
{
    f32 rate;
    LayoutAnim* layoutAnim;
    mCheckOffAnim.stop();
    mTouchOnAnim.stop();
    mTouchOffAnim.stop();
    if (!mIsDecided) {
        mTouchDecideAnim.stop();
        rate = 1.0f;
        layoutAnim = &mDecideAnim;
    } else {
        mDecideAnim.stop();
        rate = 1.0f;
        layoutAnim = &mTouchDecideAnim;
    }
    layoutAnim->play(rate);
    TouchArea* touchArea = mTouchArea;
    mIsDecided = false;
    touchArea->mFlags &= ~64;
    mTouchArea->reset();
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~2;
}

void DungeonMapFloorButton::enterCheckOffAnim()
{
    mIsDecided = false;
    mDecideAnim.stop();
    mCheckOffAnim.play(1.0f);
    mSelectedLoopAnim.stop();
}
