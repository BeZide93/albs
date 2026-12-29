#include "Layout/AnimShareGroupBind.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoStartFadeCommand.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/CurveFunctions.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundArchiveBankInfo.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::lyt::AnimTransformBasic* AnimShareGroup::bind(GameLayout* layout, nw::lyt::Group* group, nw::lyt::ResourceAccessor* accessor)
{
    nw::lyt::AnimTransformBasic* transform = NULL;
    void** ptrs = mPaneTrees.mPtrs;
    void** end = &ptrs[mPaneTrees.mPtrNum];
    while (ptrs != end) {
        nw::ut::internal::LinkListNode* next = group->mPanes.mNode.mNext;
        while (next != &group->mPanes.mNode) {
            nw::lyt::Pane* pane = (nw::lyt::Pane*)field<s32>(next, 0x8);
            s32 boundPane = field<s32>(*ptrs, 0x44);
            s32 v2 = pane->getRuntimeTypeInfo();
            if (v2 == vcall<s32>(boundPane, 0x8)) {
                transform = ((nw::lyt::AnimPaneTree*)*ptrs)->bind(layout, pane, accessor);
                if (transform) break;
            }
            next = next->mNext;
        }
        ptrs = &ptrs[1];
    }
    return transform;
}

bool AnimShareGroup::isOtherAnimation(AnimShareGroup* group, AnimLayoutTrack* track)
{
    return group->mResource.mInfo != track->mResource.mInfo ? 1 : 0;
}

void LightTransition::start(s32 frameNum, LightTransition* previous)
{
    s32 frames = frameNum;
    mIsActive = false;
    for (s32 slotIndex = 0; slotIndex < 6; slotIndex++) {
        LightSlot* slot = mSlots[safeIndex(slotIndex, 6)];
        if (slot && slot->mHasColor) {
            LightSet* lightSet = slot->mLightSet;
            if (lightSet) {
                LightSlot* previousSlot = previous->mSlots[safeIndex(slotIndex, 6)];
                if (previousSlot && previousSlot->mHasColor) {
                    LightSet* previousLightSet = previousSlot->mLightSet;
                    if (previousLightSet) {
                        for (s32 i = 0; lightSet->mLights.mPtrNum > i; i++) {
                            ((u32)lightSet->mLights.mPtrNum > (u16)i ? (Light*)lightSet->mLights.unsafeAt((u16)i) : NULL)->lerp((u32)previousLightSet->mLights.mPtrNum > (u32)i ? (Light*)previousLightSet->mLights.unsafeAt(i) : NULL, false, 1.0f);
                        }
                        slot->mColor.setLerp(slot->mColor, previousSlot->mColor, 1.0f);
                        mIsActive = true;
                    }
                }
            }
        }
    }
    if (mIsActive) {
        if (frames < 1) frames = 1;
        mFrameNum = frames;
        if (frames == 0) {
            mRate = 0.0f;
        } else {
            mRate = 1.0f / (f32)(u32)frames;
        }
        mFrame = 0;
    }
}

void LightTransition::setDarkLights(ModelResource* resource, sead::Heap* heap)
{
    s32 entry;
    DarkLightFollower* darkLights;
    s32 entry3;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    f32 x;
    s32 entryNum2;
    if (mDarkLights) {
        darkLights = mDarkLights;
    } else {
        darkLights = new (heap, 4) DarkLightFollower();
        mDarkLights = darkLights;
    }
    LightSet* lightSet = darkLights->load(resource, heap, 0);
    DarkLightFollower* darkLights2 = mDarkLights;
    darkLights2->calcParams();
    s32 i = 0;
    s32 isFixed = i;
    LightMgr* sLightMgr2 = sLightMgr;
    do {
        s16 index = mIndex;
        s32 slotIndex = i == 1 ? 2 : 0;
        s32 slotNum = slotIndex + index * 6;
        mSlots[safeIndex(slotIndex, 6)] = &sLightMgr->mSlots[safeIndex(slotNum, 0x33)];
        LightSlot* slot = mSlots[safeIndex(slotIndex, 6)];
        s32 j = 0;
        slot->mIsDirty = true;
        slot->mIsForced = true;
        slot->mUsesEffectLights = true;
        slot->mPosition.x = 0.0f;
        slot->mPosition.y = 0.0f;
        slot->mPosition.z = 0.0f;
        slot->mLightSet = lightSet;
        slot->mHasColor = true;
        r = sBlack.r;
        g = sBlack.g;
        b = sBlack.b;
        a = sBlack.a;
        slot->mSecondColor.r = r;
        slot->mSecondColor.g = g;
        slot->mSecondColor.b = b;
        slot->mSecondColor.a = a;
        slot->mColor.r = r;
        slot->mColor.g = g;
        slot->mColor.b = b;
        slot->mColor.a = a;
        slot->mIndex = slotNum;
        RenderLightSet* environmentLights = &sLightMgr2->mEnvironment.mLightSets[(u16)slotNum];
        environmentLights->mFlags |= 1;
        DarkLightFollower* darkLights3 = mDarkLights;
        s32 slotNum2 = (u16)slot->mIndex;
        if (darkLights3->mEntryNum > 0) {
            void* entries = darkLights3->mEntries;
            s32 entryNum = darkLights3->mEntryNum;
            do {
                s32 other = (s32)((u32)entryNum > (u32)j ? (u8*)entries + j * 4 : (u8*)entries);
                if (field<u16>(other, 0x0) == slotNum2) {
                    s32 other2 = (s32)((u32)entryNum > (u32)j ? (u8*)entries + j * 4 : (u8*)entries);
                    if (field<u8>(other2, 0x2) == 0) goto L6E;
                }
                j++;
            } while (entryNum > j);
        }
        entryNum2 = darkLights3->mEntryNum;
        if (entryNum2 >= darkLights3->mEntryNumMax) {
            entry = 0;
        } else {
            void* entries2 = darkLights3->mEntries;
            darkLights3->mEntryNum = entryNum2 + 1;
            entry = (s32)((u8*)entries2 + entryNum2 * 4);
        }
        field<u16>(entry, 0x0) = slotNum2;
        field<u8>(entry, 0x3) = isFixed;
        field<u8>(entry, 0x2) = 0;
    L6E:;
        i++;
    } while (i < 2);
    s16 index2 = mIndex;
    LightSlot* mainSlot = &sLightMgr->mSlots[0];
    s32 mainSlotNum = index2 * 6 + 3;
    if ((u32)mainSlotNum < 0x33) mainSlot = &mainSlot[mainSlotNum];
    mSlots[3] = mainSlot;
    mainSlot->mIsDirty = true;
    mainSlot->mIsForced = true;
    mainSlot->mUsesEffectLights = true;
    mainSlot->mPosition.x = 0.0f;
    mainSlot->mPosition.y = 0.0f;
    mainSlot->mPosition.z = 0.0f;
    mainSlot->mLightSet = lightSet;
    mainSlot->mHasColor = true;
    f32 r2 = sBlack.r;
    f32 g2 = sBlack.g;
    f32 b2 = sBlack.b;
    f32 a3 = sBlack.a;
    mainSlot->mSecondColor.a = a3;
    mainSlot->mSecondColor.b = b2;
    mainSlot->mSecondColor.r = r2;
    mainSlot->mSecondColor.g = g2;
    mainSlot->mColor.a = a3;
    mainSlot->mIndex = mainSlotNum;
    mainSlot->mColor.b = b2;
    mainSlot->mColor.r = r2;
    mainSlot->mColor.g = g2;
    RenderLightSet* environmentLights2 = &sLightMgr2->mEnvironment.mLightSets[(u16)mainSlotNum];
    environmentLights2->mFlags |= 1;
    DarkLightFollower* darkLights4 = mDarkLights;
    s32 entryNum3 = darkLights4->mEntryNum;
    s32 slotNum3 = (u16)mainSlot->mIndex;
    s32 k = 0;
    if (entryNum3 > 0) {
        void* entries3 = darkLights4->mEntries;
        do {
            s32 other3 = (s32)((u32)entryNum3 > (u32)k ? (u8*)entries3 + k * 4 : (u8*)entries3);
            if (field<u16>(other3, 0x0) == slotNum3) {
                s32 other4 = (s32)((u32)entryNum3 > (u32)k ? (u8*)entries3 + k * 4 : (u8*)entries3);
                if (field<u8>(other4, 0x2) == 0) goto LBC;
            }
            k++;
        } while (entryNum3 > k);
    }
    if (entryNum3 >= darkLights4->mEntryNumMax) {
        entry3 = 0;
    } else {
        void* entries4 = darkLights4->mEntries;
        darkLights4->mEntryNum = entryNum3 + 1;
        entry3 = (s32)((u8*)entries4 + entryNum3 * 4);
    }
    field<u16>(entry3, 0x0) = slotNum3;
    field<u8>(entry3, 0x3) = 0;
    field<u8>(entry3, 0x2) = 0;
LBC:;
    DarkLightFollower* darkLights5 = mDarkLights;
    darkLights5->mFlags |= 2;
}
