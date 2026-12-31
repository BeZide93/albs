#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void LightMgr::changeEnvironment(s32 envIndex, f32 frameNum)
{
    LightTransition* previous = mTransition;
    if (!previous) return;
    s32 i = 0;
    mTransition = (LightTransition*)i;
    if (mTransitions.mPtrNum > 0) {
        s32 ptrNum = mTransitions.mPtrNum;
        for (;;) {
            void* transition = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
            if (field<s16>(transition, 0x6) == envIndex) break;
            i++;
            if (ptrNum <= i) goto L1D;
        }
        mTransition = (u32)ptrNum > (u32)i ? (LightTransition*)mTransitions.mPtrs[i] : NULL;
    }
L1D:;
    mTransition->start(toInt(frameNum), previous);
    sWorldRenderer->resetActorLightSets();
    applyPlayerLights();
}
