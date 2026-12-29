#include "Hud/HangonGauge.hpp"

void HangonGauge::executeMinus()
{
    if (!(mRate >= 0.0f)) return;
    mCautionOnOffAnim.mLayout = mLayout;
    mCautionOnOffAnim.mIndex = 9;
    mCautionOnOffAnim.mMode = 2;
    mCautionOnOffAnim.play(1.0f);
    mStateMachine.change(cState_Plus);
}
