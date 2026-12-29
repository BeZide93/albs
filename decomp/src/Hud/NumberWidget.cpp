#include "Hud/NumberWidget.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Library/CameraActivate.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void NumberWidget::createBuffers()
{
    sead::allocatePtrArrayBuffer(&mMaterials, mDigitNum, NULL, 4);
    s32 digitNum = mDigitNum;
    if (digitNum > 0) {
        void* digits = operator new[](digitNum << 2, NULL, 4);
        if (digits) {
            mShownDigits = (f32*)digits;
            mShownDigitNum = digitNum;
        }
    }
    s32 digitNum2 = mDigitNum;
    if (digitNum2 > 0) {
        void* modes = operator new[](digitNum2, NULL, 4);
        if (modes) {
            mDigitModes = (u8*)modes;
            mDigitModeNum = digitNum2;
        }
    }
    void* soundIds = operator new[](0x18, NULL, 4);
    if (soundIds) mSoundIds = (s32*)soundIds;
    if (soundIds) mSoundIdNum = 6;
    setSounds("SE_S_RUPEE");
}

void NumberWidget::setSounds(const sead::SafeString& name)
{
    sead::FixedSafeString<32> soundName(name);
    soundName.append("_UP", -1);
    *mSoundIds = sSoundMgr->getSoundId(soundName);
    soundName.append("_QUICK", -1);
    s32 upQuickId = sSoundMgr->getSoundId(soundName);
    s32* soundIds = mSoundIds;
    if ((u32)mSoundIdNum > 1) soundIds = &soundIds[1];
    *soundIds = upQuickId;
    soundName.format("%s_UP_FIN", name.cstr());
    s32 upEndId = sSoundMgr->getSoundId(soundName);
    s32* soundIds2 = mSoundIds;
    if ((u32)mSoundIdNum > 2) soundIds2 = &soundIds2[2];
    *soundIds2 = upEndId;
    soundName.format("%s_DOWN", name.cstr());
    s32 downId = sSoundMgr->getSoundId(soundName);
    s32* soundIds3 = mSoundIds;
    if ((u32)mSoundIdNum > 3) soundIds3 = &soundIds3[3];
    *soundIds3 = downId;
    soundName.append("_QUICK", -1);
    s32 downQuickId = sSoundMgr->getSoundId(soundName);
    s32* soundIds4 = mSoundIds;
    if ((u32)mSoundIdNum > 4) soundIds4 = &soundIds4[4];
    *soundIds4 = downQuickId;
    soundName.format("%s_DOWN_FIN", name.cstr());
    s32 downEndId = sSoundMgr->getSoundId(soundName);
    s32* soundIds5 = mSoundIds;
    if ((u32)mSoundIdNum > 5) soundIds5 = &soundIds5[5];
    *soundIds5 = downEndId;
}

void NumberWidget::setMaxColor(bool isMax)
{
    s32 v;
    s32 v2;
    s32 ptrNum = mMaterials.mPtrNum;
    void** ptrs = mMaterials.mPtrs;
    if (isMax) {
        v = 0xFE;
        v2 = 0;
    } else {
        v = 0x4C;
        v2 = 0x23;
    }
    void** end = &ptrs[ptrNum];
    while (ptrs != end) {
        field<u8>(*ptrs, 0x6C) = v;
        void* ptrs2 = *ptrs;
        ptrs = &ptrs[1];
        field<u8>(ptrs2, 0x6D) = v2;
    }
}

void NumberWidget::setDigit(s32 index, s32 digit, f32 rate)
{
    f32 x2;
    s32 materialNum = mMaterials.mPtrNum;
    if (materialNum > index) {
        void* material = (u32)materialNum > (u32)index ? mMaterials.mPtrs[index] : NULL;
        if (digit < 9) {
            if (digit < -1) digit = -1;
            f32 x = (f32)digit;
            if (rate < 0.0f) {
                rate = 0.0f;
            } else if (rate > 1.0f) {
                rate = 1.0f;
            }
            x2 = 0.09f + (x + rate) * 0.09f;
        } else {
            if (rate < 0.0f) {
                rate = 0.0f;
            } else if (rate > 1.0f) {
                rate = 1.0f;
            }
            x2 = rate * 0.09f;
        }
        field<f32>(field<s32>(material, 0x7C), ((u32)(field<s32>(material, 0x74) << 0x1E) >> 0x19) + 0x4) = x2;
        field<u8>(material, 0x9E) &= 0xFB;
    }
}

void NumberWidget::setNumber(s32 number)
{
    s32 v7;
    s32 v8;
    s32 i = 0;
    s32 maxNumber = mMaxNumber;
    if (maxNumber <= number) number = maxNumber;
    s32 shownNumber = number;
    if (mDigitNum > 0) {
        do {
            s32 v2 = number;
            s32 v3 = (s32)(((s64)0x66666667 * v2) >> 32);
            s32 materialNum = mMaterials.mPtrNum;
            s32 v5 = i;
            f32 textureY = 0.0f;
            number = (v3 >> 2) - (v3 >> 0x1F);
            s32 digit = v2 + -number * 0xA;
            if (materialNum > v5) {
                void* material = (u32)materialNum > (u32)v5 ? mMaterials.mPtrs[i] : NULL;
                if (digit < 9) {
                    if (digit < -1) digit = -1;
                    textureY = 0.09f + ((f32)digit + textureY) * 0.09f;
                }
                field<f32>(field<s32>(material, 0x7C), ((u32)(field<s32>(material, 0x74) << 0x1E) >> 0x19) + 0x4) = textureY;
                field<u8>(material, 0x9E) &= 0xFB;
            }
            i++;
        } while (mDigitNum > i);
    }
    s32 ptrNum = mMaterials.mPtrNum;
    void** ptrs = mMaterials.mPtrs;
    if (shownNumber >= mMaxNumber) {
        v7 = 0xFE;
        v8 = 0;
    } else {
        v7 = 0x4C;
        v8 = 0x23;
    }
    void** end = &ptrs[ptrNum];
    while (ptrs != end) {
        field<u8>(*ptrs, 0x6C) = v7;
        void* ptrs2 = *ptrs;
        ptrs = &ptrs[1];
        field<u8>(ptrs2, 0x6D) = v8;
    }
}

NumberWidget::NumberWidget(s32 digitNum)
{
    s32 limit = 0xA;
    mMaterials.mPtrNum = 0;
    mMaterials.mPtrNumMax = 0;
    mMaterials.mPtrs = NULL;
    mDigitNum = digitNum;
    if (digitNum - 1 > 0) {
        if ((digitNum & 1) == 0) limit = 0x64;
        s32 pairNum = digitNum - 1 >> 1;
        if (pairNum != 0) {
            do {
                pairNum--;
                s32 v3 = limit * 0xA;
                limit = v3 * 0xA;
            } while (pairNum != 0);
        }
    }
    mMaxNumber = limit - 1;
    mShownDigitNum = 0;
    mShownDigits = NULL;
    mDigitModeNum = 0;
    mDigitModes = NULL;
    mTargetNumber = 0;
    mShownNumber = 0.0f;
    mFramesLeft = 0;
    mSoundIdNum = 0;
    mSoundIds = NULL;
    mPlaysSounds = true;
    createBuffers();
}

NumberWidget::NumberWidget(s32 digitNum, s32 maxNumber)
{
    mMaterials.mPtrNum = 0;
    mMaterials.mPtrNumMax = 0;
    mMaterials.mPtrs = NULL;
    mShownDigitNum = 0;
    mDigitNum = digitNum;
    mMaxNumber = maxNumber;
    mShownDigits = NULL;
    mDigitModeNum = 0;
    mDigitModes = NULL;
    mTargetNumber = 0;
    mShownNumber = 0.0f;
    mFramesLeft = 0;
    mSoundIdNum = 0;
    mSoundIds = NULL;
    mPlaysSounds = true;
    createBuffers();
}
