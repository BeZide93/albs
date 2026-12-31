#include "Menu/PinStickedPlace.hpp"

#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinSticked.hpp"
#include "Types.hpp"

void PinSticked::place(f32 x, f32 y)
{
    mPosition.x = x;
    mPosition.y = y;
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mNextState = 1;
        skipIn();
    }
    nw::lyt::Pane* paneL = mPaneL;
    AnimLayout* layout = mLayout;
    if (paneL->mAlpha != 0) {
        paneL->mAlpha = 0;
        layout->mFlags |= 2;
    }
    nw::lyt::Pane* paneS = mPaneS;
    AnimLayout* layout2 = mLayout;
    if (paneS->mAlpha != 0) {
        paneS->mAlpha = 0;
        layout2->mFlags |= 2;
    }
    s8 state = mFieldMap->mStateMachine.mState;
    if (state == 2 || state == 1) {
        mStateMachine.change(cState_StandL);
        return;
    }
    mStateMachine.change(cState_StandS);
}

void PinSticked::setDisabled(bool isDisabled)
{
    LayoutAnim* layoutAnim2;
    LayoutAnim* layoutAnim;
    if ((u8)mStateMachine.mState != cState_Invalid) {
        bool isDisabled2 = mIsDisabled;
        if (!isDisabled) {
            if (isDisabled2) {
                if ((u8)mFieldMap->mStateMachine.mState != cState_StandS) {
                    mDisableAnimS.mMode = 2;
                    layoutAnim = &mDisableAnimS;
                } else {
                    mDisableAnimL.mMode = 2;
                    layoutAnim = &mDisableAnimL;
                }
                layoutAnim->play(1.0f);
                mIsDisabled = false;
            }
        } else if (!isDisabled2) {
            if ((u8)mFieldMap->mStateMachine.mState != cState_StandS) {
                mDisableAnimS.mMode = 0;
                layoutAnim2 = &mDisableAnimS;
            } else {
                layoutAnim2 = &mDisableAnimL;
                mDisableAnimL.mMode = 0;
            }
            layoutAnim2->play(1.0f);
            mIsDisabled = true;
        }
    }
}
