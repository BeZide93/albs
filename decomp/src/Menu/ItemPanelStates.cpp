#include "Menu/ItemPanelTypes.hpp"

void ItemPanel::enterOff()
{
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void ItemPanel::enterHide()
{
    mEmptyAnim.mLayout = mLayout;
    mEmptyAnim.mIndex = 5;
    mEmptyAnim.mMode = 0;
    mEmptyAnim.play(1.0f);
}

void ItemPanel::enterPush()
{

}

void ItemPanel::executeOn()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_Idle);
}

void ItemPanel::executeOff()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_Hide);
}

void ItemPanel::executeHide()
{

}
