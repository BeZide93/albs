#include "Gfx/DarkLightFollowerParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/CompareText.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sLightNamesGuard;
extern u8 data_0074F6A0[];
extern u8 data_0074F6A8[];
extern u8 data_0074F6B0[];
extern u8 data_0074F6B8[];

void DarkLightFollower::blendParams(f32 rate)
{
    s32 level = mLevel;
    f32 distance = mDistance;
    f32 rate2 = mRate;
    if (level == 0) {
        mDistance = distance + (2.0f - distance) * rate;
        mRate = rate2 + (1.0f - rate2) * rate;
        mTargetRate = 1.0f;
        return;
    }
    if (level == 4) {
        mDistance = distance + (5.0f - distance) * rate;
        mRate = rate2 + (0.1f - rate2) * rate;
        mTargetRate = 0.1f;
        return;
    }
    mDistance = distance + (0.6f - distance) * rate;
    mRate = rate2 + (1.0f - rate2) * rate;
    mTargetRate = 1.0f;
}

void DarkLightFollower::preCalc()
{
    s32 color[5];
    s32 duration2;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2 = (PlayerMgr*)sPlayerMgr2->hasItemOnButton(cItem_Kandelaar);
    s32 litNum = mLitNum;
    PlayerMgr* level2 = litNum >= 2 ? (PlayerMgr*)4 : litNum < 1 ? sPlayerMgr2 : sPlayerMgr2 ? (PlayerMgr*)3 : (PlayerMgr*)2;
    f32 rate = 1.0f;
    if ((mFlags & 1) == 0) {
        duration2 = 1;
    } else {
        if ((u32)mLevel == (u32)(s32)level2) goto L29;
        duration2 = 0x78;
    }
    mTimer.mDuration = duration2;
    if (duration2 == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = rate / (f32)(u32)duration2;
    }
    mLevel = (s32)level2;
    mTimer.mTime = 0;
L29:;
    if (sPlayerMgr2) {
        LightMgr* sLightMgr2 = sLightMgr;
        sLightMgr2->mIsJumpingToPlayer = false;
        sLightMgr2->mIsBlendingToPlayer = false;
    }
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) {
        u32 v2 = duration;
        s32 v3 = 0;
        if ((s32)v2 != v3) {
            v2 = (s32)time + 1;
            v3 = 0;
            if ((s32)v2 != v3) {
                v2 = duration;
                v3 = (s32)time + 1;
                goto L39;
            }
        }
        rate = 0.0f;
    L39:;
        mTimer.mTime = (s32)time + 1;
        if (v2 > (u32)v3) rate = (f32)(u32)((s32)time + 1) * mTimer.mRate;
        s32 level = mLevel;
        s8 index = mLightIndices[safeIndex(level, 5)];
        (mLights.mLights.mPtrNum != 0 ? (Light*)*mLights.mLights.ptrs() : NULL)->lerp((Light*)field<s32>(mLevelLights.mLights.at(index), 0x6C), false, rate);
        blendParams(rate);
        sead::Color4u8* darkColor = sSceneEnvMgr->getDarkColor(mLevel);
        s32 i = 0;
        f32 red = (f32)(u32)darkColor->r * 0.003921569f;
        f32 green = (f32)(u32)darkColor->g * 0.003921569f;
        f32 blue = (f32)(u32)darkColor->b * 0.003921569f;
        ((sead::Color4f*)color)->a = (f32)(u32)darkColor->a * 0.003921569f;
        ((sead::Color4f*)color)->r = red;
        ((sead::Color4f*)color)->g = green;
        ((sead::Color4f*)color)->b = blue;
        if (mEntryNum > 0) {
            do {
                void* entryNum = (void*)mEntryNum;
                LightMgr* sLightMgr3 = sLightMgr;
                void* p = entryNum;
                s32 v6 = i;
                if ((u32)(s32)p > (u32)v6) entryNum = mEntries;
                u16 slotIndex = field<u16>((u32)(s32)p <= (u32)v6 ? (u8*)mEntries : (u8*)entryNum + i * 4, 0x0);
                LightSlot* lightSlot = &sLightMgr3->mSlots[safeIndex(slotIndex, 0x33)];
                lightSlot->mColor.setLerp(lightSlot->mColor, (*(sead::Color4f*)color), rate);
                sLightMgr3->mIsAllForced = true;
                i++;
            } while (mEntryNum > i);
        }
        mLights.mFlags |= 2;
    }
    mLitNum = 0;
}

LightSet* DarkLightFollower::load(ModelResource* resource, sead::Heap* heap, s32 a3)
{
    s32 i;
    mLevelLights.load(resource, heap, a3);
    if ((sLightNamesGuard & 1) == 0 && __cxa_guard_acquire(&sLightNamesGuard) != 0) {
        new ((void*)sLightNames) sead::SafeString("L0_K0");
        new ((void*)data_0074F6A0) sead::SafeString("L0_K1");
        new ((void*)data_0074F6A8) sead::SafeString("L1_K0");
        new ((void*)data_0074F6B0) sead::SafeString("L1_K1");
        new ((void*)data_0074F6B8) sead::SafeString("L2");
    }
    mLightIndices[0] = -1;
    mLightIndices[1] = -1;
    mLightIndices[2] = -1;
    mLightIndices[3] = -1;
    mLightIndices[4] = -1;
    for (i = 0; i < 5; i++) {
        s32 j = 0;
        if (mLevelLights.mLights.mPtrNum > 0) {
            sead::SafeString* safeString = &sLightNames[i];
            for (;;) {
                bool isSame = safeString->isEqual((const char*)(mLevelLights.mLights.at(j))->mLights.mPtrNum);
                s32 v4 = isSame ? 1 : 0;
                if (v4 != 0) break;
                j++;
                if (mLevelLights.mLights.mPtrNum <= j) goto L67;
            }
            mLightIndices[safeIndex(i, 5)] = j;
            goto L6C;
        }
    L67:;
        mLightIndices[safeIndex(i, 5)] = 0;
    L6C:;
    }
    mLights.clear();
    mLights.add(heap, a3, mLevelLights.mLights.mPtrNum != 0 ? (Light*)*mLevelLights.mLights.ptrs() : NULL);
    mLights.mFlags |= 1;
    return &mLights;
}

void DarkLightFollower::calcParams()
{
    if (mTimer.mTime < mTimer.mDuration) return;
    blendParams(1.0f);
}

DarkLightFollower::DarkLightFollower()
{
    mEntryNum = 0;
    mEntryNumMax = 18;
    mEntries = unk10;
    for (s32 i = 0; i < 3; i++) mPositions[i] = sead::Vector3f::zero;
    mFrame = 0;
    mFlags = 0;
    mFrameNum = 0;
    mStep = 0.0f;
    mKind = 0;
    mDirection = sead::Vector3f::ey;
    mTargetRate = 0.0f;
    mRate = 0.0f;
    mDistance = 0.0f;
    mLevel = -1;
    mTimer.start(0xFFFF);
    mLitNum = 0;
}

sead::Color4u8* SceneEnvMgr::getDarkColor(s32 level)
{
    sead::Color4u8* darkColors = mColorSet.mDarkColors;
    if ((u32)mColorSet.mDarkColorNum > (u32)level) darkColors = &darkColors[level];
    return darkColors;
}

bool PlayerMgr::hasItemOnButton(ItemId item)
{
    if ((u32)item >= 0x18) return false;
    return mPlayer->hasItemOnButton(item);
}
