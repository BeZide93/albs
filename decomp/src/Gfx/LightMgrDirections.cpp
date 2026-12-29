#include "Gfx/LightMgrDirections.hpp"

#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void LightMgr::setSecondLightDirection(s32 slotIndex, sead::Vector3f* direction)
{
    LightTransition* transition = mTransition;
    LightSlot** slot = &transition->mSlots[safeIndex(slotIndex + 3, 6)];
    if (*slot) {
        LightSet* lightSet = transition->mSlots[safeIndex(slotIndex + 3, 6)]->mLightSet;
        if (lightSet) {
            s32 x = bits(direction->x);
            s32 y = bits(direction->y);
            LightSet* light = lightSet->mLights.at(0);
            light->mLightBuffer[15] = (Light*)bits(direction->z);
            light->mLightBuffer[13] = (Light*)x;
            light->mLightBuffer[14] = (Light*)y;
        }
    }
}

bool LightMgr::setDarkLights(const sead::SafeString& name, s32 envIndex)
{
    s32 result = (s32)loadResource(name);
    ModelResource* resource = (ModelResource*)result;
    if (resource) {
        void* index = NULL;
        if (mTransitions.mPtrNum > 0) {
            void** ptrNum = (void**)mTransitions.mPtrNum;
            for (;;) {
                void* transition = (u32)ptrNum > (u32)index ? mTransitions.mPtrs[(s32)index] : NULL;
                if (field<s16>(transition, 0x6) == envIndex) break;
                index = (u8*)index + 0x1;
                if ((s32)ptrNum <= (s32)index) return true;
            }
            void** transitionNum = ptrNum;
            void* foundIndex = index;
            if ((u32)transitionNum > (u32)foundIndex) ptrNum = mTransitions.mPtrs;
            if ((u32)transitionNum > (u32)foundIndex) index = ptrNum[(s32)index];
            u8 heapIndex = mHeapIndex;
            if ((u32)transitionNum <= (u32)foundIndex) index = NULL;
            ((LightTransition*)index)->setDarkLights(resource, mHeaps[heapIndex]);
            result = 1;
            return result;
        }
        return true;
    }
    return result;
}

void LightMgr::setLightDirection(s32 slotIndex, sead::Vector3f* direction)
{
    LightTransition* transition = mTransition;
    LightSlot** slot = &transition->mSlots[safeIndex(slotIndex, 6)];
    if (*slot) {
        LightSet* lightSet = transition->mSlots[safeIndex(slotIndex, 6)]->mLightSet;
        if (lightSet) {
            s32 x = bits(direction->x);
            s32 y = bits(direction->y);
            LightSet* light = lightSet->mLights.at(0);
            light->mLightBuffer[15] = (Light*)bits(direction->z);
            light->mLightBuffer[13] = (Light*)x;
            light->mLightBuffer[14] = (Light*)y;
        }
    }
}

LightSet* LightMgr::findOrLoadLightSet(const sead::SafeString& name)
{
    ModelResource* result;
    ModelResource* resource;
    void* newLightSet;
    void* ptrs;
    s32 i = 0;
    if (mLightSets.mPtrNum > 0) {
        for (;;) {
            s32 ptrNum = mLightSets.mPtrNum;
            void* other = (u32)ptrNum > (u32)i ? mLightSets.mPtrs[i] : NULL;
            if ((field<u8>(other, 0x50) & 1) != 0) {
                bool isSame = (((u32)ptrNum > (u32)i ? (LightSet*)mLightSets.mPtrs[i] : NULL)->getName())->isEqual(name);
                if (isSame) break;
            }
            i++;
            if (mLightSets.mPtrNum <= i) goto L34;
        }
        if ((u32)mLightSets.mPtrNum > (u32)i) {
            ptrs = mLightSets.mPtrs[i];
            if (ptrs) goto L54;
        }
    }
L34:;
    result = loadResource(name);
    resource = result;
    if (!resource) return (LightSet*)result;
    if (mLightSets.mPtrNumMax <= mLightSets.mPtrNum) {
        newLightSet = NULL;
    } else {
        newLightSet = mFreeLightSets;
        if (newLightSet) {
            mFreeLightSets = (void*)field<s32>(newLightSet, 0x0);
            new (newLightSet) LightSet();
        }
        s32 ptrNum2 = mLightSets.mPtrNum;
        if (ptrNum2 < mLightSets.mPtrNumMax) {
            mLightSets.mPtrs[ptrNum2] = newLightSet;
            mLightSets.mPtrNum++;
        }
    }
    ptrs = newLightSet;
    ((LightSet*)ptrs)->load(resource, mHeaps[mHeapIndex], 0);
L54:;
    result = (ModelResource*)ptrs;
    return (LightSet*)result;
}
