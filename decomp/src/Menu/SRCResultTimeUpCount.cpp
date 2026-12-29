#include "Menu/SRCResultTimeUpCount.hpp"

#include "Menu/SRCResultGauge.hpp"
#include "Menu/SRCResultTimeUp.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SRCResultTimeUp::executeCount()
{
    if (!mPlayerGauge->isDone() || !mShadowLinkGauge->isDone()) {
        holdSE(sead::SafeString("SE_S_CROSS_RESULT_GAUGE"), NULL);
        return;
    }
    mStateMachine.change(cState_Finish);
}
