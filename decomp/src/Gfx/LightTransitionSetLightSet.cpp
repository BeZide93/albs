#include "Gfx/LightTransitionSetLightSet.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006D3BAC[];
extern u8 data_006E62DC[];

void LightTransition::setLightSet(s32 slotIndex, LightSet* lightSet, sead::Color4f* color, sead::Heap* heap)
{
    f32 x;
    s32 entry;
    setSlot(slotIndex, lightSet, color);
    LightSlot* slot = mSlots[safeIndex(slotIndex, 6)];
    LightSet* light = lightSet->mLights.at(0);
    if (field<u8>(light, 0x28) == 0xA) {
        LightFollower* playerLights = mPlayerLights;
        if (!playerLights) {
            playerLights = (LightFollower*)operator new(0xA4, heap, 4);
            if (playerLights) {
                field<s32>(playerLights, 0x0) = (s32)data_006D3BAC;
                playerLights->mEntryNum = 0;
                s32* p = &playerLights->mEntryNum;
                playerLights->mEntryNumMax = 0x12;
                playerLights->mEntries = NULL;
                s32 buffer = (s32)((u8*)playerLights + 0x10);
                if ((s32)((u8*)playerLights + 0x10) != 0) p[2] = buffer;
                playerLights->mPositions[0] = sead::Vector3f::zero;
                playerLights->mPositions[1] = sead::Vector3f::zero;
                playerLights->mPositions[2] = sead::Vector3f::zero;
                field<s32>(playerLights, 0x0) = (s32)data_006E62DC;
                playerLights->mFrame = 0;
                playerLights->mFlags = 0;
                playerLights->mFrameNum = 0;
                playerLights->mStep = 0.0f;
                playerLights->mKind = 0;
                playerLights->mDirection.x = sead::Vector3f::ey.x;
                playerLights->mDirection.y = flt((s32)data_007A9240);
                playerLights->mDirection.z = flt((s32)data_007A9244);
                playerLights->mTargetRate = 0.0f;
                playerLights->mRate = 0.0f;
                playerLights->mDistance = 0.0f;
            }
            mPlayerLights = playerLights;
        }
        s32 kind = 1;
        LightFollower* lightFollower = playerLights;
        if (slotIndex == 4) {
            StageMgr* sStageMgr2 = sStageMgr;
            if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_IndoorDark && sStageMgr2->mLocation.mStage == 4) goto L96;
        } else if (slotIndex != 5) {
            if (slotIndex == 3) goto L96;
            goto L55;
        }
        kind = 0;
        goto L55;
    L96:;
        kind = 2;
    L55:;
        lightFollower->calcParams();
        s32 entryNum = lightFollower->mEntryNum;
        s32 slotNum = (u16)slot->mIndex;
        s32 j = 0;
        if (entryNum > 0) {
            void* entries = lightFollower->mEntries;
            do {
                s32 other = (s32)((u32)entryNum > (u32)j ? (u8*)entries + j * 4 : (u8*)entries);
                if (field<u16>(other, 0x0) == slotNum) {
                    s32 other2 = (s32)((u32)entryNum > (u32)j ? (u8*)entries + j * 4 : (u8*)entries);
                    if (field<u8>(other2, 0x2) == 0) goto L7B;
                }
                j++;
            } while (entryNum > j);
        }
        if (entryNum >= lightFollower->mEntryNumMax) {
            entry = 0;
        } else {
            void* entries2 = lightFollower->mEntries;
            lightFollower->mEntryNum = entryNum + 1;
            entry = (s32)((u8*)entries2 + entryNum * 4);
        }
        field<u16>(entry, 0x0) = slotNum;
        field<u8>(entry, 0x3) = kind;
        field<u8>(entry, 0x2) = 0;
    L7B:;
        lightFollower->mFlags |= 2;
    }
    s32 slotNum2 = (u16)slot->mIndex;
    RenderLightSet* environmentLights = &sLightMgr->mEnvironment.mLightSets[slotNum2];
    environmentLights->mFlags |= 1;
}

void LightTransition::setSlot(s32 slotIndex, LightSet* lightSet, sead::Color4f* color)
{
    s16 index = mIndex;
    s32 slotNum = slotIndex + index * 6;
    LightSlot* lightSlot = &sLightMgr->mSlots[0];
    if ((u32)slotNum < 0x33) lightSlot = &lightSlot[slotNum];
    LightSlot** p = &mSlots[0];
    LightSlot** p2 = &p[slotIndex];
    if ((u32)slotIndex < 6) {
        p = p2;
    } else {
        p2 = &mSlots[0];
    }
    *p = lightSlot;
    LightSlot* slot = *p2;
    slot->mIsDirty = true;
    slot->mIsForced = true;
    slot->mUsesEffectLights = true;
    slot->mPosition.x = 0.0f;
    slot->mPosition.y = 0.0f;
    slot->mPosition.z = 0.0f;
    slot->mLightSet = lightSet;
    slot->mHasColor = true;
    f32 r = color->r;
    f32 g = color->g;
    f32 b = color->b;
    f32 a = color->a;
    slot->mSecondColor.r = r;
    slot->mSecondColor.g = g;
    slot->mSecondColor.b = b;
    slot->mSecondColor.a = a;
    slot->mIndex = slotNum;
    slot->mColor.r = r;
    slot->mColor.g = g;
    slot->mColor.b = b;
    slot->mColor.a = a;
}
