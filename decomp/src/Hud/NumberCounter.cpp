#include "Hud/NumberCounterParts.hpp"

#include "Hud/CounterDisplayStates.hpp"
#include "Hud/NumberCounter.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s64 func_0056D3E4(void*, void*);

void NumberCounter::executeCounting()
{
    s32 upBit;
    s32* soundIds;
    u32 timer = mStateMachine.mTimer;
    s32 shownNumber = mShownNumber;
    s32 isUp = mDigitFlags & lsl(1, mUpBit);
    if ((s32)((s32)timer % mStepFrames) != 0) {
        f32 progress = mStepRate * (f32)(s32)timer;
        if (isUp == 0) {
            shownNumber--;
            progress = 1.0f - progress;
        }
        s32 i = 0;
        if (mDigitNum > 0) {
            do {
                if ((mDigitFlags & lsl(1, i)) != 0) {
                    s32 quotientBits = (s32)(((s64)0x66666667 * shownNumber) >> 32);
                    s32 negativeQuotient = -((quotientBits >> 2) - (quotientBits >> 0x1F));
                    mNumberWidget->setDigit(i, shownNumber + negativeQuotient * 0xA, progress);
                }
                s32 quotientBits2 = (s32)(((s64)0x66666667 * shownNumber) >> 32);
                i++;
                shownNumber = (quotientBits2 >> 2) - (quotientBits2 >> 0x1F);
            } while (mDigitNum > i);
        }
        holdCountSE(*((mDigitFlags & lsl(1, mUpBit)) == 0 && (u32)mSoundIdNum > 2 ? &mSoundIds[2] : mSoundIds));
        return;
    }
    s32 nextNumber = isUp != 0 ? shownNumber + 1 : shownNumber - 1;
    mShownNumber = nextNumber;
    mNumberWidget->setNumber(nextNumber);
    u8* number = (u8*)getNumber();
    s32 shownNumber2 = mShownNumber;
    s32 shownNumberNow = shownNumber2;
    u8* target = number;
    if ((u32)shownNumberNow != (u32)(s32)target) {
        upBit = mUpBit;
        if (shownNumberNow > (s32)target) shownNumber2 = 0;
        number = &mDigitFlags;
    }
    if (shownNumberNow < (s32)target) shownNumber2 = 1;
    if ((u32)shownNumberNow != (u32)(s32)target) {
        u8 number7 = *number;
        s32 upMask = (u8)lsl(1, upBit);
        *number = shownNumber2 != 0 ? upMask | number7 : number7 & ~upMask;
        updateDigitFlags();
        mStateMachine.mTimer = 0;
        return;
    }
    s32 soundIdNum = mSoundIdNum;
    if ((mDigitFlags & lsl(1, mUpBit)) == 0) {
        if ((u32)soundIdNum > 3) {
            soundIds = &mSoundIds[3];
            goto L37;
        }
    } else if ((u32)soundIdNum > 1) {
        soundIds = &mSoundIds[1];
        goto L37;
    }
    soundIds = mSoundIds;
L37:;
    playEndSE(*soundIds);
    mStateMachine.change(1);
}

void NumberCounter::enterHold()
{
    mNumberWidget->setNumber(mShownNumber);
    mIsDone = false;
}

void NumberCounter::initialize(AnimLayout* layout, LayoutWindow* window)
{
    sead::SafeString* paneName = getPaneName();
    mNumberWidget->initialize(layout, *paneName);
    window->addWidget(mNumberWidget);
}

s32 NumberCounter::restartHold()
{
    if ((u8)mStateMachine.mState == 1) {
        mStateMachine.mTimer = 0;
        mIsDone = false;
    }
    return 0;
}

void NumberCounter::setSounds(const sead::SafeString& name)
{
    sead::FixedSafeString<32> soundName(name);
    soundName.append("_UP", -1);
    *mSoundIds = sSoundMgr->getSoundId(soundName);
    soundName.append("_FIN", -1);
    s32 upEndSoundId = sSoundMgr->getSoundId(soundName);
    s32* soundIds = mSoundIds;
    if ((u32)mSoundIdNum > 1) soundIds = &soundIds[1];
    *soundIds = upEndSoundId;
    soundName.format("%s_DOWN", name.cstr());
    s32 downSoundId = sSoundMgr->getSoundId(soundName);
    s32* soundIds2 = mSoundIds;
    if ((u32)mSoundIdNum > 2) soundIds2 = &soundIds2[2];
    *soundIds2 = downSoundId;
    soundName.append("_FIN", -1);
    s32 downEndSoundId = sSoundMgr->getSoundId(soundName);
    s32* soundIds3 = mSoundIds;
    if ((u32)mSoundIdNum > 3) soundIds3 = &soundIds3[3];
    *soundIds3 = downEndSoundId;
}

void NumberCounter::updateDigitFlags()
{
    s32 shownNumber = mShownNumber;
    s32 digitNum = mDigitNum;
    s32 nextNumber = (mDigitFlags & lsl(1, mUpBit)) != 0 ? shownNumber + 1 : shownNumber - 1;
    s32 i = 0;
    if (digitNum > 0) {
        do {
            s32 shownQuotientBits = (s32)(((s64)0x66666667 * shownNumber) >> 32);
            s32 nextQuotientBits = (s32)(((s64)0x66666667 * nextNumber) >> 32);
            s32 shownQuotient = (shownQuotientBits >> 2) - (shownQuotientBits >> 0x1F);
            s32 nextQuotient = (nextQuotientBits >> 2) - (nextQuotientBits >> 0x1F);
            s32 shownDigit = shownNumber + -shownQuotient * 0xA;
            s32 nextDigit = nextNumber + -nextQuotient * 0xA;
            s32 isDigitChanged = shownDigit == nextDigit ? shownDigit - nextDigit : 1;
            u8 digitFlags = mDigitFlags;
            s32 digitMask = (u8)lsl(1, i);
            i++;
            mDigitFlags = isDigitChanged != 0 ? digitMask | digitFlags : digitFlags & ~digitMask;
            shownNumber = shownQuotient;
            nextNumber = nextQuotient;
        } while (digitNum > i);
    }
}

void NumberCounter::enterCounting()
{
    mNumberWidget->setNumber(mShownNumber);
    mDigitFlags = 0;
    s32 upBit = mUpBit;
    s32 number = getNumber();
    s32 isUp = number > mShownNumber ? 1 : 0;
    u8 digitFlags = mDigitFlags;
    s32 upMask = (u8)lsl(1, upBit);
    mDigitFlags = isUp != 0 ? upMask | digitFlags : digitFlags & ~upMask;
    updateDigitFlags();
    mStateMachine.mTimer = 1;
    mIsDone = false;
}

void NumberCounter::executeHold()
{
    s32 number = getNumber();
    if (number == mShownNumber) {
        if (isHeld() == 0 && (sMenuMgr->mCounterDisplay->mShownCounters.mPtrNum > 1 || mHoldFrames < (s32)mStateMachine.mTimer)) mIsDone = true;
    } else {
        mStateMachine.change(0);
    }
}

NumberCounter::NumberCounter(s32 digitNum, s32 maxNumber, s32 stepFrames, s32 holdFrames)
{
    mDigitNum = digitNum;
    mUpBit = digitNum;
    mStateMachine.mOwner = NULL;
    mNumberWidget = new NumberWidget(digitNum, maxNumber);
    mShownNumber = -1;
    mDigitFlags = 0;
    mSoundIdNum = 0;
    mSoundIds = NULL;
    mIsDone = true;
    mStepFrames = stepFrames;
    mHoldFrames = holdFrames;
    mStepRate = 1.0f / (f32)stepFrames;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(0, "cState_Counting", &NumberCounter::enterCounting, &NumberCounter::executeCounting, NULL);
    mStateMachine.registerState(1, "cState_Hold", &NumberCounter::enterHold, &NumberCounter::executeHold, NULL);
    void* soundIds = operator new[](16, NULL, 4);
    if (soundIds) {
        mSoundIds = (s32*)soundIds;
        mSoundIdNum = 4;
    }
    setSounds("");
}

void NumberCounter::holdCountSE(s32 soundId)
{
    if (soundId == -1) return;
    SoundHandle handle;
    sSoundMgr->playSEById(soundId, &handle);
    handle.addPan(0.4f);
    handle.extendHold(3);
}

void NumberCounter::playEndSE(s32 soundId)
{
    if (soundId == -1) return;
    SoundHandle handle;
    sSoundMgr->playSEId(soundId, &handle);
    handle.addPan(0.4f);
}

bool SoundMgr::playSEId(s32 soundId, SoundHandle* handle)
{
    s32 result = (s32)mSEPlayer->play(soundId);
    SndObj* sndObj = (SndObj*)result;
    if (sndObj) {
        if (handle) handle->set(sndObj);
        result = 1;
    }
    return result;
}

s32 SoundMgr::getSoundId(const sead::SafeString& name)
{
    s64 q1;
    const char* itemName = name.cstr();
    q1 = func_0056D3E4(mPlayer->mDataMgr->getArchive(), (void*)itemName);
    s32 itemId = (s32)q1;
    s32 itemId2 = (s32)(q1 >> 32);
    return itemId;
}
