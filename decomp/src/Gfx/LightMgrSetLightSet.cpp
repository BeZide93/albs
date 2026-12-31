#include "Gfx/LightMgrSetLightSet.hpp"

#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool LightMgr::setLightSet(s32 slotIndex, s32 envIndex, const sead::SafeString& name, sead::Color4f* color)
{
    s32 result = (s32)findOrLoadLightSet(name);
    LightSet* lightSet = (LightSet*)result;
    if (lightSet) {
        void* index = NULL;
        if (mTransitions.mPtrNum > 0) {
            void** ptrNum = (void**)mTransitions.mPtrNum;
            for (;;) {
                void* transition = (u32)ptrNum > (u32)index ? mTransitions.mPtrs[(s32)index] : NULL;
                if (field<s16>(transition, 0x6) == envIndex) break;
                index = (u8*)index + 0x1;
                if ((s32)ptrNum <= (s32)index) return false;
            }
            void** transitionNum = ptrNum;
            void* foundIndex = index;
            if ((u32)transitionNum > (u32)foundIndex) ptrNum = mTransitions.mPtrs;
            if ((u32)transitionNum > (u32)foundIndex) index = ptrNum[(s32)index];
            u8 heapIndex = mHeapIndex;
            if ((u32)transitionNum <= (u32)foundIndex) index = NULL;
            ((LightTransition*)index)->setLightSet(slotIndex, lightSet, color, mHeaps[heapIndex]);
            result = 1;
            return result;
        }
        return false;
    }
    return result;
}
