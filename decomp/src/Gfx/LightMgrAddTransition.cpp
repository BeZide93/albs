#include "Gfx/LightMgrAddTransition.hpp"

#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool LightMgr::addTransition(s16 envIndex)
{
    LightTransition* transition;
    s32 ptrNum = mTransitions.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        for (;;) {
            void* other = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
            if (field<s16>(other, 0x6) == envIndex) break;
            i++;
            if (ptrNum <= i) goto L14;
        }
        return false;
    }
L14:;
    if (ptrNum >= mTransitions.mPtrNumMax) {
        transition = NULL;
    } else {
        transition = mFreeTransitions;
        if (transition) {
            mFreeTransitions = (LightTransition*)field<s32>(transition, 0x0);
            field<s32>(transition, 0x0) = (s32)data_006CEEEC;
            transition->mIndex = -1;
            transition->mEnvIndex = -1;
            transition->mDarkLights = NULL;
            transition->mPlayerLights = NULL;
            transition->mFrame = 0;
            transition->mFrameNum = 0;
            transition->mRate = 1.0f;
            transition->mIsActive = false;
            field<u8>(transition, 0x35) = 0;
            transition->mSlots[0] = NULL;
            transition->mSlots[1] = NULL;
            transition->mSlots[2] = NULL;
            transition->mSlots[3] = NULL;
            transition->mSlots[4] = NULL;
            transition->mSlots[5] = NULL;
        }
        s32 ptrNum2 = mTransitions.mPtrNum;
        if (ptrNum2 < mTransitions.mPtrNumMax) {
            mTransitions.mPtrs[ptrNum2] = transition;
            mTransitions.mPtrNum++;
        }
    }
    transition->mEnvIndex = envIndex;
    transition->mIndex = envIndex + 1;
    return true;
}
