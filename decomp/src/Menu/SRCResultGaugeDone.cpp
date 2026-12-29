#include "Menu/SRCResultGaugeDone.hpp"

#include "Hud/CounterDisplayStates.hpp"
#include "Layout/LayoutAnimFrame.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCResultGauge.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool SRCResultGauge::isDone()
{
    s32 isDone;
    if (toUInt(mValue) == (s32)mTargetValue) {
        bool isAnimPlaying = ((u32)mAnims.mPtrNum > 1 ? (LayoutAnim*)mAnims.mPtrs[1] : NULL)->isPlaying();
        if (!isAnimPlaying) {
            isDone = 1;
            return isDone;
        }
    }
    isDone = 0;
    return isDone;
}
