#include "Hud/RupeeCounterParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/LiverNumberCounter.hpp"
#include "Hud/NumberCounter.hpp"
#include "Hud/NumberWidget.hpp"
#include "Hud/RupeeCounter.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

f32 func_001B6C04(void*);

s32 RupeeCounter::isChanged()
{
    if (sMiniGameMgr->mKind != cMiniGameKind_GiriGiri) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2) {
            mRupeeNum = -1;
        } else {
            s32 rupeeNum = sPlayerMgr2->getRupeeNum();
            s32 rupeeNum2 = mRupeeNum;
            if (rupeeNum2 == -1) {
                mRupeeNum = rupeeNum;
                mCountGoal = rupeeNum;
                mNumberWidget->setNumber(rupeeNum);
                sMenuMgr->mShownRupeeNum = mRupeeNum;
            } else if ((sMenuMgr->mCounterDisplay->mFlags & 4) != 0 || rupeeNum2 != rupeeNum) {
                return 1;
            }
        }
    }
    return 0;
}

void RupeeCounter::initialize(AnimLayout* layout, LayoutWindow* window)
{
    s32 shareName[11];
    if (layout) new (((sead::FormatFixedSafeString<32>*)shareName)) sead::FormatFixedSafeString<32>("share[%s]", layout->mName.cstr());
    mLayout = layout;
    mFlags |= 0x18;
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    const char* paneName = sRupeeNumPaneName.cstr();
    mNumberWidget->initialize(layout, paneName);
    window->addWidget(mNumberWidget);
    mPane = layout->findPane("N_Rupee_00");
    setShown(0);
}

void RupeeCounter::updateWait()
{
    s32 lastNumber = toInt(mShownNumber);
    mStateMachine.execute();
    s32 number = toInt(mShownNumber);
    if (lastNumber != number) sMenuMgr->mShownRupeeNum = number;
    LiverNumberCounter* heldLiverCounter = *mHeldLiverCounter;
    if (heldLiverCounter) {
        heldLiverCounter->mStateMachine.execute();
    }
}

void RupeeCounter::startWait()
{
    LayoutWidget::startWait();
    mHasCounted = false;
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    if (mRupeeNum == rupeeNum) {
        mStateMachine.change(cState_Hold);
        return;
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 rupeeNum2 = sPlayerMgr2->getRupeeNum();
    s32 rupeeNum3 = mRupeeNum;
    s32 difference = rupeeNum3 - rupeeNum2;
    if ((difference ^ difference >> 0x1F) - (difference >> 0x1F) <= 1) {
        mCountGoal = rupeeNum3;
        mRupeeNum = sPlayerMgr2->getRupeeNum();
        mStateMachine.change(cState_LastOne);
    } else {
        mStateMachine.change(cState_Counting);
    }
    mNumberWidget->setMaxColor(false);
}

void RupeeCounter::startIn()
{
    setShown(1);
    setShown(1);
    f32 x9 = func_001B6C04(this);
    isChanged();
    mNumberWidget->setNumber(mRupeeNum);
    LiverNumberCounter* heldLiverCounter = *mHeldLiverCounter;
    if (!heldLiverCounter) return;
    heldLiverCounter->show();
}

void RupeeCounter::reset()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) {
        mRupeeNum = -1;
        mCountGoal = -1;
        return;
    }
    s32 rupeeNum = sPlayerMgr2->getRupeeNum();
    mRupeeNum = rupeeNum;
    mCountGoal = rupeeNum;
    sMenuMgr->mShownRupeeNum = rupeeNum;
}

void RupeeCounter::executeLastOne()
{
    if ((s32)mStateMachine.mTimer >= 5) {
        mNumberWidget->setNumber(mRupeeNum);
        mShownNumber = (f32)mRupeeNum;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            s32 rupeeNum2 = sPlayerMgr2->getRupeeNum();
            if (mRupeeNum != rupeeNum2) {
                PlayerMgr* sPlayerMgr3 = sPlayerMgr;
                s32 rupeeNum3 = sPlayerMgr3->getRupeeNum();
                s32 rupeeNum4 = mRupeeNum;
                s32 difference = rupeeNum4 - rupeeNum3;
                if ((difference ^ difference >> 0x1F) - (difference >> 0x1F) <= 1) {
                    mCountGoal = rupeeNum4;
                    mRupeeNum = sPlayerMgr3->getRupeeNum();
                    mStateMachine.change(cState_LastOne);
                } else {
                    mStateMachine.change(cState_Counting);
                }
                mNumberWidget->setMaxColor(false);
                sSoundMgr->stopSound(sead::SafeString("SE_S_RUPEE_UP_FIN"), 0);
                sSoundMgr->stopSound(sead::SafeString("SE_S_RUPEE_DOWN_FIN"), 0);
                return;
            }
        }
        mStateMachine.change(cState_Hold);
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if ((mChangedDigits & lsl(1, i)) != 0) {
            s32 rupeeNum = mRupeeNum;
            s32 countGoal = mCountGoal;
            f32* p = &mShownDigits[safeIndex(i, 4)];
            f32* p2 = &mShownDigits[safeIndex(i, 4)];
            *p = (countGoal < rupeeNum ? 0.2f : -0.2f) + *p;
            if (*p2 < 0.0f) {
                f32* p3 = &mShownDigits[safeIndex(i, 4)];
                *p3 += 10.0f;
            }
            f32* p4 = &mShownDigits[safeIndex(i, 4)];
            if (*p4 >= 10.0f) {
                f32* p5 = &mShownDigits[safeIndex(i, 4)];
                *p5 -= 10.0f;
            }
            s32 v = toInt(mShownDigits[safeIndex(i, 4)]);
            mNumberWidget->setDigit(i, v, mShownDigits[safeIndex(i, 4)] - (f32)v);
        }
    }
}

void RupeeCounter::executeCounting()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 rupeeNum = sPlayerMgr2->getRupeeNum();
        if (mRupeeNum != rupeeNum) {
            mStateMachine.change(cState_ChangeStandby);
            return;
        }
    }
    if (updateCount()) mStateMachine.change(cState_LastOne);
}

// True when the goal is reached.
bool RupeeCounter::updateCount()
{
    f32* p5;
    f32 nextDigit;
    s32 i;
    f32 nextNumber;
    s32 countGoal = mCountGoal;
    f32 shownNumber = mShownNumber;
    f32 speed = 0.2f;
    s32 framesLeft = mFramesLeft;
    f32 distance = (f32)countGoal - shownNumber;
    if (!(distance > 0.0f)) distance = -distance;
    f32 neededSpeed = distance / (f32)framesLeft;
    if (!(speed > neededSpeed)) speed = neededSpeed;
    f32 step = speed;
    if (!(shownNumber < (f32)countGoal)) {
        if (!(shownNumber > (f32)countGoal)) goto L30;
        nextNumber = shownNumber - step;
        if (!(nextNumber <= (f32)countGoal) && !(nextNumber > shownNumber)) goto L2F;
    } else {
        nextNumber = shownNumber + step;
        if (!((f32)countGoal <= nextNumber) && !(shownNumber > nextNumber)) goto L2F;
    }
    mShownNumber = (f32)countGoal;
    goto L30;
L2F:;
    mShownNumber = nextNumber;
L30:;
    mFramesLeft = framesLeft - 1;
    if (framesLeft - 1 > 0) {
        f32 shownNumber2 = mShownNumber;
        f32 numberLeft = (f32)countGoal - shownNumber2;
        if (!(-0.1f <= numberLeft) || !(numberLeft <= 0.1f)) {
            f32 number = shownNumber2;
            s32 goalLeft = toInt(number);
            f32 x8 = (f32)goalLeft;
            if (!((f32)countGoal > shownNumber2)) {
                if (x8 != number && !(0.0f <= number)) goalLeft--;
            } else if (x8 != number && 0.0f <= number) {
                goalLeft++;
            }
            for (i = 0; i < 4; i++) {
                s32 wholeNumber = toInt(shownNumber2);
                s32 v3 = (s32)(((s64)0x66666667 * wholeNumber) >> 32);
                s32 v4 = -((v3 >> 2) - (v3 >> 0x1F));
                s32 v5 = goalLeft;
                s32 v6 = (s32)(((s64)0x66666667 * v5) >> 32);
                goalLeft = (v6 >> 2) - (v6 >> 0x1F);
                s32 goalDigit = v5 + -goalLeft * 0xA;
                u8* p = &mDigitModes[safeIndex(i, 4)];
                if (*p == 0) {
                    if (goalDigit == 0) {
                        f32* p2 = &mShownDigits[safeIndex(i, 4)];
                        if (*p2 > 8.0f) mShownDigits[safeIndex(i, 4)] = -1.0f;
                    } else if (goalDigit == 9) {
                        f32* p3 = &mShownDigits[safeIndex(i, 4)];
                        if (*p3 < 2.0f) mShownDigits[safeIndex(i, 4)] = 10.0f;
                    }
                    f32* p4 = &mShownDigits[safeIndex(i, 4)];
                    f32 shownDigit = *p4;
                    if (!(shownDigit < (f32)goalDigit)) {
                        if (!(shownDigit > (f32)goalDigit)) goto LC3;
                        nextDigit = shownDigit - 0.2f;
                        if (!(nextDigit <= (f32)goalDigit) && !(nextDigit > shownDigit)) goto LC2;
                    } else {
                        nextDigit = shownDigit + 0.2f;
                        if (!((f32)goalDigit <= nextDigit) && !(shownDigit > nextDigit)) goto LC2;
                    }
                    *p4 = (f32)goalDigit;
                    goto LC3;
                LC2:;
                    *p4 = nextDigit;
                LC3:;
                    f32 digitDifference = mShownDigits[safeIndex(i, 4)] - (f32)goalDigit;
                    if (digitDifference < -0.1f || digitDifference > 0.1f) goto LE1;
                    p5 = &mShownDigits[0];
                    if ((u32)i >= 4) goto LD4;
                } else {
                    u8* p6 = &mDigitModes[safeIndex(i, 4)];
                    if (*p6 == 1) {
                        mShownDigits[safeIndex(i, 4)] = (f32)(wholeNumber + v4 * 0xA) + (shownNumber2 - (f32)wholeNumber);
                        goto LE1;
                    }
                    p5 = &mShownDigits[0];
                    if ((u32)i >= 4) goto LD4;
                }
                p5 = &p5[i];
            LD4:;
                *p5 = (f32)goalDigit;
            LE1:;
                s32 v8 = i;
                f32 digitValue = mShownDigits[safeIndex(i, 4)];
                f32* p7 = &mShownDigits[0];
                s32 digit = toInt(digitValue);
                if ((f32)digit != digitValue && !(0.0f <= digitValue)) digit--;
                s32 v10 = digit;
                if ((u32)i < 4) p7 = &p7[i];
                mNumberWidget->setDigit(v8, digit, *p7 - (f32)v10);
                shownNumber2 *= 0.1f;
            }
            sead::FixedSafeString<32> soundName;
            if (mCountGoal >= mRupeeNum) {
                soundName.format("SE_S_RUPEE_DOWN");
            } else {
                soundName.format("SE_S_RUPEE_UP");
            }
            if (mDigitModes[0] != 0) {
                const char* stringTop = soundName.mStringTop;
                s32 length = soundName.calcLength();
                s32 start = length;
                if (start < 0) start = 0;
                s32 addedLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->calcLength();
                s32 space = soundName.mBufferSize - start;
                if (space <= addedLength) addedLength = space - 1;
                if (addedLength > 0) {
                    memcpy((void*)&stringTop[start], (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->cstr(), addedLength);
                    s32 end = start + addedLength;
                    if (end > length) ((char*)stringTop)[end] = 0;
                }
            }
            SoundHandle sound;
            holdSE(soundName, &sound);
            sound.setPan(0, 0.4f);
            mHasCounted = true;
            return false;
        }
    }
    mNumberWidget->setNumber(countGoal);
    return true;
}

void RupeeCounter::restart()
{
    if ((u8)mStateMachine.mState == cState_Hold) mStateMachine.mTimer = 0;
}

void RupeeCounter::enterLastOne()
{
    s32 countGoal = mCountGoal;
    mFramesLeft = 5;
    mShownNumber = (f32)countGoal;
    mNumberWidget->setNumber(toInt((f32)countGoal));
    mChangedDigits = 0;
    s32 countGoal2 = mCountGoal;
    s32 rupeeNum = mRupeeNum;
    s32 index = 0;
    do {
        s32 v4 = countGoal2;
        s32 v5 = (s32)(((s64)0x66666667 * v4) >> 32);
        countGoal2 = (v5 >> 2) - (v5 >> 0x1F);
        s32 goalDigit = v4 + -countGoal2 * 0xA;
        mShownDigits[safeIndex(index, 4)] = (f32)goalDigit;
        s32 v7 = (s32)(((s64)0x66666667 * rupeeNum) >> 32);
        s32 rupeesLeft = (v7 >> 2) - (v7 >> 0x1F);
        if (rupeeNum + -rupeesLeft * 0xA != goalDigit) mChangedDigits |= lsl(1, index);
        index++;
        rupeeNum = rupeesLeft;
    } while (index < 4);
    if (mCountGoal >= mRupeeNum) {
        SoundHandle downSound;
        playSE(sead::SafeString("SE_S_RUPEE_DOWN_FIN"), &downSound);
        downSound.setPan(0, 0.4f);
    } else if (mHasCounted) {
        SoundHandle upSound;
        playSE(sead::SafeString("SE_S_RUPEE_UP_FIN"), &upSound);
        upSound.setPan(0, 0.4f);
    }
    mHasCounted = false;
}

void RupeeCounter::enterCounting()
{
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    s32 rupeeNum2 = mRupeeNum;
    s32 newRupeeNum = rupeeNum;
    s32 i = 0;
    s32 v2 = i;
    f32 rate = (f32)((rupeeNum2 - newRupeeNum ^ rupeeNum2 - newRupeeNum >> 0x1F) - (rupeeNum2 - newRupeeNum >> 0x1F) - 1) * 0.008695652f;
    do {
        if (rate > 0.2f) {
            if (rate > 0.5f) {
                mDigitModes[safeIndex(i, 4)] = 2;
            } else {
                mDigitModes[safeIndex(i, 4)] = 1;
            }
        } else {
            mDigitModes[safeIndex(i, 4)] = v2;
        }
        s32 v3 = (s32)(((s64)0x66666667 * rupeeNum2) >> 32);
        rate *= 0.1f;
        s32 numberLeft = (v3 >> 2) - (v3 >> 0x1F);
        f32* p = &mShownDigits[safeIndex(i, 4)];
        i++;
        s32 digit = rupeeNum2 + -numberLeft * 0xA;
        rupeeNum2 = numberLeft;
        *p = (f32)digit;
    } while (i < 4);
    s32 rupeeNum3 = mRupeeNum;
    mFramesLeft = 0x73;
    mShownNumber = (f32)rupeeNum3;
    mRupeeNum = newRupeeNum;
    mCountGoal = (rupeeNum3 < newRupeeNum ? -1 : 1) + newRupeeNum;
}

void RupeeCounter::executeChangeStandby()
{
    if (updateCount()) {
        mRupeeNum = mCountGoal;
        s32 rupeeNum = sPlayerMgr->getRupeeNum();
        if (mRupeeNum != rupeeNum) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            s32 rupeeNum2 = sPlayerMgr2->getRupeeNum();
            s32 rupeeNum3 = mRupeeNum;
            s32 difference = rupeeNum3 - rupeeNum2;
            if ((difference ^ difference >> 0x1F) - (difference >> 0x1F) <= 1) {
                mCountGoal = rupeeNum3;
                mRupeeNum = sPlayerMgr2->getRupeeNum();
                mStateMachine.change(cState_LastOne);
            } else {
                mStateMachine.change(cState_Counting);
            }
            mNumberWidget->setMaxColor(false);
            return;
        }
        mStateMachine.change(cState_Hold);
    }
}

void RupeeCounter::forgetNumber()
{
    mRupeeNum = -1;
}

void RupeeCounter::enterChangeStandby()
{
    f32 shownNumber = mShownNumber;
    s32 wholeNumber = toInt(shownNumber);
    f32 wholeShown = (f32)wholeNumber;
    if (!((f32)mCountGoal > shownNumber)) {
        if (wholeShown != shownNumber && !(0.0f <= shownNumber)) wholeNumber--;
    } else if (wholeShown != shownNumber && 0.0f <= shownNumber) {
        wholeNumber++;
    }
    mCountGoal = wholeNumber;
}

void RupeeCounter::onHidden()
{
    InOutWidget::onHidden();
    setShown(0);
    setShown(0);
    LiverNumberCounter* heldLiverCounter = *mHeldLiverCounter;
    if (heldLiverCounter) {
        heldLiverCounter->hide();
        *mHeldLiverCounter = NULL;
    }
}

void RupeeCounter::executeHold()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 rupeeNum = sPlayerMgr2->getRupeeNum();
        if (mRupeeNum != rupeeNum) {
            PlayerMgr* sPlayerMgr3 = sPlayerMgr;
            s32 rupeeNum2 = sPlayerMgr3->getRupeeNum();
            s32 rupeeNum3 = mRupeeNum;
            s32 difference = rupeeNum3 - rupeeNum2;
            if ((difference ^ difference >> 0x1F) - (difference >> 0x1F) <= 1) {
                mCountGoal = rupeeNum3;
                mRupeeNum = sPlayerMgr3->getRupeeNum();
                mStateMachine.change(cState_LastOne);
            } else {
                mStateMachine.change(cState_Counting);
            }
            mNumberWidget->setMaxColor(false);
            return;
        }
    }
    CounterDisplay* counterDisplay = sMenuMgr->mCounterDisplay;
    if ((counterDisplay->mFlags & 4) == 0) {
        if (counterDisplay->mShownCounters.mPtrNum <= 1) {
            counterDisplay = (CounterDisplay*)mStateMachine.mTimer;
            if ((s32)counterDisplay <= 0x3C) return;
        }
        LiverNumberCounter* heldLiverCounter = *mHeldLiverCounter;
        if (heldLiverCounter) {
            counterDisplay = (CounterDisplay*)heldLiverCounter->mIsDone;
            if ((u32)(s32)counterDisplay != (u32)1) return;
        }
        requestOut();
    }
}

RupeeCounter::RupeeCounter(LiverNumberCounter** heldLiverCounter)
{
    mPane = NULL;
    mStateMachine.mOwner = NULL;
    NumberWidget* numberWidget_ = new NumberWidget(4);
    mRupeeNum = -1;
    mNumberWidget = numberWidget_;
    mHeldLiverCounter = heldLiverCounter;
    mCountGoal = -1;
    mFramesLeft = 0;
    mShownNumber = 0.0f;
    mChangedDigits = 0;
    mHasCounted = false;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Counting, "cState_Counting", &RupeeCounter::enterCounting, &RupeeCounter::executeCounting, NULL);
    mStateMachine.registerState(cState_LastOne, "cState_LastOne", &RupeeCounter::enterLastOne, &RupeeCounter::executeLastOne, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", NULL, &RupeeCounter::executeHold, NULL);
    mStateMachine.registerState(cState_ChangeStandby, "cState_ChangeStandby", &RupeeCounter::enterChangeStandby, &RupeeCounter::executeChangeStandby, NULL);
}

void LiverNumberCounter::hide()
{
    nw::lyt::Pane* pane = mPane;
    if (pane) pane->mFlags &= 0xFE;
    place(1);
}

void LiverNumberCounter::place(s32 isAtOwnPlace)
{
    nw::lyt::Pane* pane = mPane;
    if (isAtOwnPlace == 0) {
        if (pane) {
            pane->mTranslate = *&sSingleLiverPosition;
            pane->mFlags = pane->mFlags & 0xEF | 16;
        }
    } else if (pane) {
        f32 x = mPosition.x;
        f32 y = mPosition.y;
        pane->mTranslate.z = mPosition.z;
        pane->mTranslate.x = x;
        pane->mTranslate.y = y;
        pane->mFlags = pane->mFlags & 0xEF | 16;
    }
}

void LiverNumberCounter::show()
{
    nw::lyt::Pane* pane = mPane;
    if (pane) pane->mFlags = pane->mFlags & 0xFE | 1;
    s32 v2 = isNumberChanged() ^ 1;
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<NumberCounter>::Exit* exit = mStateMachine.mExit;
        if (field<s32>(exit, state * 8) == 0) {
            s32 v3 = field<s32>(exit, state * 8 + 0x4);
            if ((v3 & 1) == 0 || v3 == 0) goto L27;
        }
        (mStateMachine.mOwner->*exit[state])(v2);
    }
L27:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = v2;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s8 state3 = mStateMachine.mState;
        const char* p = ((u32)field<s32>(this, 0x14) <= (u32)state3 ? (sead::SafeString*)field<s32>(this, 0x18) : (sead::SafeString*)(field<s32>(this, 0x18) + state3 * 0x24))->cstr();
        mStateMachine.mEvents->start(p);
    }
    s8 state4 = mStateMachine.mState;
    StateMachine<NumberCounter>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state4 * 8) == 0) {
        s32 v8 = field<s32>(enter, state4 * 8 + 0x4);
        if ((v8 & 1) == 0 || v8 == 0) goto L58;
    }
    (mStateMachine.mOwner->*enter[state4])();
L58:;
    place(0);
}

bool LayoutWidget::holdSE(const sead::SafeString& name, SoundHandle* handle)
{
    return sSoundMgr->holdPanePositionSE(name, this, handle);
}

bool SoundMgr::holdPanePositionSE(const sead::SafeString& name, LayoutWidget* widget, SoundHandle* handle)
{
    nw::snd::Sound3DInfo soundInfo;
    s32 isPlaying;
    s32 isHeld;
    const char* soundName = name.cstr();
    s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(soundName);
    if (itemId == -1) {
        isPlaying = 0;
    } else {
        SoundHandle* usedHandle = handle;
        s32 hasPan = 1;
        if (mPlayer->mDataMgr->getArchive()->readSound3DInfo(itemId, &soundInfo) && (soundInfo.mFlags & 4) == 0) hasPan = 0;
        {
            SoundHandle ownHandle;
            SEPlayer* sEPlayer = mSEPlayer;
            if (!usedHandle) usedHandle = &ownHandle;
            SndObj* sndObj = sEPlayer->hold(itemId);
            if (!sndObj) {
                isHeld = 0;
            } else {
                SoundHandle* soundHandle8 = usedHandle;
                if (soundHandle8) soundHandle8->set(sndObj);
                isHeld = 1;
            }
            if ((isHeld & hasPan) != 0 && widget) {
                AnimLayout* layout = widget->mLayout;
                if (layout) {
                    nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
                    if (rootPane) usedHandle->setPan(0, getPanePan(rootPane));
                }
            }
        }
        isPlaying = isHeld;
    }
    return isPlaying;
}
