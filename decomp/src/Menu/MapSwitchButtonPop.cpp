#include "Menu/MapSwitchButton.hpp"

void MapSwitchButton::enterPop()
{
    mPushAnim.mLayout = mLayout;
    mPushAnim.mIndex = 2;
    mPushAnim.mMode = 0;
    mPushAnim.play(1.0f);
}

void MapSwitchButton::executeInvalid()
{

}
