#include "Layout/AutoScaleTextBox.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Types.hpp"

void SelectWarpPoint::enterScrollLeft()
{
    GameTextBox* leftNameText = mLeftNameText;
    s32 leftLength = mPrevPointName.calcLength();
    const char16* leftName = mPrevPointName.cstr();
    leftNameText->setString(leftName, 0, (u16)leftLength);
    GameTextBox* rightNameText = mRightNameText;
    s32 rightLength = mPointName.calcLength();
    const char16* rightName = mPointName.cstr();
    rightNameText->setString(rightName, 0, (u16)rightLength);
    mNameAnim.finish();
    mNameAnim.mLayout = mLayout;
    mNameAnim.mIndex = 3;
    mNameAnim.mMode = 0;
    mNameAnim.play(1.0f);
    if (*mNextPointName.mStringTop == 0) {
        mNameAnim.setRate(1.0f);
        return;
    }
    mNameAnim.setRate(3.0f);
}

void SelectWarpPoint::enterScrollRight()
{
    GameTextBox* leftNameText = mLeftNameText;
    s32 leftLength = mPointName.calcLength();
    const char16* leftName = mPointName.cstr();
    leftNameText->setString(leftName, 0, (u16)leftLength);
    GameTextBox* rightNameText = mRightNameText;
    s32 rightLength = mPrevPointName.calcLength();
    const char16* rightName = mPrevPointName.cstr();
    rightNameText->setString(rightName, 0, (u16)rightLength);
    mNameAnim.finish();
    mNameAnim.mLayout = mLayout;
    mNameAnim.mIndex = 2;
    mNameAnim.mMode = 0;
    mNameAnim.play(1.0f);
    if (*mNextPointName.mStringTop == 0) {
        mNameAnim.setRate(1.0f);
        return;
    }
    mNameAnim.setRate(3.0f);
}

void SelectWarpPoint::decide()
{
    mStateMachine.change(cState_Decide);
}
