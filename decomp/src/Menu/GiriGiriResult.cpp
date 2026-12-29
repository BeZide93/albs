#include "Menu/GiriGiriResultParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/GiriGiriResult.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "Types.hpp"

extern u8 data_006F3C20[];

void GiriGiriResult::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void GiriGiriResult::startIn()
{
    InOutWidget::startIn();
    setUp();
    sMenuMgr->mCounterDisplay->holdLivers(3);
    mStateMachine.change(cState_Wait);
    mLinkColorAnim.setFrame((f32)(u32)(sPlayerMgr->getItemLevel(0x1F) - 2));
}

void GiriGiriResult::startOut()
{
    InOutWidget::startOut();
    sMenuMgr->mCounterDisplay->endHold();
}

void GiriGiriResult::executeEndWait()
{
    if ((s32)mStateMachine.mTimer < 0x4B || mClosesAfterCount != 1) return;
    requestOut();
}

bool GiriGiriResult::updateCount()
{
    f32* quickPlace;
    f32 x18;
    f32 newDigit;
    u16 rupeeNum = mRupeeNum;
    f32 shownRupeeNum = mShownRupeeNum;
    if ((f32)(u32)rupeeNum <= shownRupeeNum) {
        if (!mStateAnim.isPlaying()) mStateAnim.play(1.0f);
        return true;
    }
    s32 countFrames = (s16)mCountFrames;
    f32 step = ((f32)(u32)rupeeNum - shownRupeeNum) / (f32)countFrames;
    if (0.2f > step) step = 0.2f;
    f32 countStep = step;
    if (!(shownRupeeNum < (f32)(u32)rupeeNum)) {
        if (!(shownRupeeNum > (f32)(u32)rupeeNum)) goto L3C;
        if (!(shownRupeeNum - countStep <= (f32)(u32)rupeeNum) && !(shownRupeeNum - countStep > shownRupeeNum)) {
            mShownRupeeNum = shownRupeeNum - countStep;
            goto L3C;
        }
    } else if (!((f32)(u32)rupeeNum <= shownRupeeNum + countStep) && !(shownRupeeNum > shownRupeeNum + countStep)) {
        mShownRupeeNum = shownRupeeNum + countStep;
        goto L3C;
    }
    mShownRupeeNum = (f32)(u32)rupeeNum;
L3C:;
    s32 framesLeft = (s16)(countFrames - 1);
    mCountFrames = framesLeft;
    if (framesLeft > 0) {
        f32 shownRupeeNum2 = mShownRupeeNum;
        f32 difference = shownRupeeNum2 - (f32)(u32)rupeeNum;
        if (!(-0.1f <= difference) || !(difference <= 0.1f)) {
            s32 roundedUp = toInt(shownRupeeNum2);
            if ((f32)roundedUp != shownRupeeNum2 && 0.0f <= shownRupeeNum2) roundedUp++;
            s32 i = 0;
            s32 digit = i;
            do {
                s32 whole = toInt(shownRupeeNum2);
                s32 v10 = (s32)(((s64)0x66666667 * whole) >> 32);
                s32 v11 = -((v10 >> 2) - (v10 >> 0x1F));
                s32 v12 = (s32)(((s64)0x66666667 * roundedUp) >> 32);
                s32 nextRoundedUp = (v12 >> 2) - (v12 >> 0x1F);
                s32 digitTarget = roundedUp + -nextRoundedUp * 0xA;
                u8 digitStep = mDigitStep[i];
                if (digitStep == 0) {
                    if (digitTarget == 0) {
                        f32* p = &mShownDigits[digit];
                        if (*p > 8.0f) *p = -1.0f;
                    }
                    f32* digitPlace = &mShownDigits[digit];
                    f32 oldDigit = *digitPlace;
                    if (!(oldDigit < (f32)digitTarget)) {
                        if (!(oldDigit > (f32)digitTarget)) goto LF3;
                        newDigit = oldDigit - 0.2f;
                        if (!(newDigit <= (f32)digitTarget) && !(newDigit > oldDigit)) goto LF2;
                    } else {
                        newDigit = oldDigit + 0.2f;
                        if (!((f32)digitTarget <= newDigit) && !(oldDigit > newDigit)) goto LF2;
                    }
                    *digitPlace = (f32)digitTarget;
                    goto LF3;
                LF2:;
                    *digitPlace = newDigit;
                LF3:;
                    f32* p3 = &mShownDigits[digit];
                    f32 x17 = *p3 - (f32)digitTarget;
                    if (x17 >= -0.1f && x17 <= 0.1f) *p3 = (f32)digitTarget;
                } else {
                    if (digitStep == 1) {
                        quickPlace = &mShownDigits[digit];
                        x18 = (f32)(whole + v11 * 0xA) + (shownRupeeNum2 - (f32)whole);
                    } else {
                        quickPlace = &mShownDigits[digit];
                        x18 = (f32)digitTarget;
                    }
                    *quickPlace = x18;
                }
                s32 v15 = digit;
                f32 shownDigits = mShownDigits[digit];
                NumberWidget* rupeeNumber = mRupeeNumber;
                s32 digitWhole = toInt(shownDigits);
                if ((f32)digitWhole != shownDigits && !(0.0f <= shownDigits)) digitWhole--;
                rupeeNumber->setDigit(v15, digitWhole, shownDigits - (f32)digitWhole);
                shownRupeeNum2 *= 0.1f;
                digit++;
                i++;
                roundedUp = nextRoundedUp;
            } while (digit != 4);
            sead::FixedSafeString<32> seName;
            seName.copy("SE_S_RUPEE_UP");
            if (mDigitStep[0] != 0) {
                const char* stringTop = seName.mStringTop;
                s32 oldLength = seName.calcLength();
                s32 appendPosition = oldLength;
                if (appendPosition < 0) appendPosition = 0;
                s32 appendLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->calcLength();
                s32 spaceLeft = seName.mBufferSize - appendPosition;
                if (spaceLeft <= appendLength) appendLength = spaceLeft - 1;
                if (appendLength > 0) {
                    memcpy((void*)&stringTop[appendPosition], (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->cstr(), appendLength);
                    s32 newLength = appendPosition + appendLength;
                    if (newLength > oldLength) ((char*)stringTop)[newLength] = 0;
                }
            }
            holdSE(seName, NULL);
            return false;
        }
    }
    mRupeeNumber->setNumber(rupeeNum);
    mShownRupeeNum = (f32)(u32)mRupeeNum;
    mStateAnim.play(1.0f);
    playSE(sead::SafeString("SE_S_RUPEE_UP_FIN"), NULL);
    return true;
}

void GiriGiriResult::enterWait()
{

}

void GiriGiriResult::calcCountSpeed()
{
    s32 i = 0;
    s32 v = i;
    f32 step = ((f32)(u32)mRupeeNum - mShownRupeeNum) * 0.008333334f;
    do {
        if (step <= 0.2f) {
            mDigitStep[i] = v;
        } else if (step <= 0.5f) {
            mDigitStep[i] = 1;
        } else {
            mDigitStep[i] = 2;
        }
        step *= 0.1f;
        i++;
    } while (i != 4);
}

void GiriGiriResult::enterBonus()
{
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void GiriGiriResult::enterCount()
{
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 2;
    mStateAnim.mMode = 0;
}

void GiriGiriResult::enterEndWait()
{

}

void GiriGiriResult::setHasBonus(bool hasBonus)
{
    mClosesAfterCount = hasBonus ^ 1;
}

void GiriGiriResult::setUp()
{
    MessageInfo timeInfo;
    MessageInfo resultInfo;
    if (mResultText) {
        resultInfo.mText = NULL;
        resultInfo.mFile = NULL;
        resultInfo.mSize = 0;
        resultInfo.mIndex = -1;
        sMessageMgr->getMessage(&resultInfo, sGiriGiriResultTLayoutName, sGiriGiriResultLabel);
        if (resultInfo.mText) {
            nw::lyt::TextBox* resultText = mResultText;
            resultText->setString(resultInfo.mText, 0, (u32)(resultInfo.mSize << 0xF) >> 16);
        }
    }
    if (mTimeText) {
        timeInfo.mText = NULL;
        timeInfo.mFile = NULL;
        timeInfo.mSize = 0;
        timeInfo.mIndex = -1;
        sMessageMgr->getMessage(&timeInfo, sGiriGiriResultTLayoutName, mTimeText->mTextId);
        if (timeInfo.mText) {
            MessageWriter* messageWriter = mMessageWriter;
            messageWriter->mNumbers[0] = sMiniGameMgr->getGiriGiriSecondsPartLeft();
            MessageWriter* messageWriter2 = mMessageWriter;
            messageWriter2->mNumbers[1] = sMiniGameMgr->getGiriGiriCentisecondsPartLeft();
            mMessageWriter->start(&timeInfo);
            MessageWriter* messageWriter3 = mMessageWriter;
            nw::lyt::TextBox* timeText = mTimeText;
            messageWriter3->mDrawnLineNum = 0;
            messageWriter3->mDrawnPauseNum = 0;
            MessageWriter* messageWriter4 = mMessageWriter;
            timeText->setString(messageWriter4->mText, 0, messageWriter4->mTextSize >> 1);
        }
    }
    mRupeeNum = sMiniGameMgr->mScore;
    mShownRupeeNum = 0.0f;
    mCountFrames = 0x78;
    s32 rest = 0;
    mRupeeNumber->setNumber(rest);
    s32 i = 0;
    do {
        s32 v10 = (s32)(((s64)0x66666667 * rest) >> 32);
        f32* shownDigit = &mShownDigits[i];
        i++;
        s32 nextRest = (v10 >> 2) - (v10 >> 0x1F);
        s32 digit = rest + -nextRest * 0xA;
        rest = nextRest;
        *shownDigit = (f32)digit;
    } while (i != 4);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    calcCountSpeed();
}

void GiriGiriResult::playPosAnim()
{
    mPosAnim.play(1.0f);
}

void GiriGiriResult::executeWait()
{

}

GiriGiriResult::GiriGiriResult()
    : LayoutWindow(0)
{
    LayoutTextSearcher textSearcher;
    mStateMachine.mOwner = NULL;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mPosAnim.mMode = 0;
    mPosAnim.mIndex = -1;
    mPosAnim.mFrame = 0.0f;
    mPosAnim.mLayout = NULL;
    mLinkColorAnim.mMode = 0;
    mLinkColorAnim.mIndex = -1;
    mLinkColorAnim.mFrame = 0.0f;
    mLinkColorAnim.mLayout = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mTimeText = NULL;
    mResultText = NULL;
    mRupeeNumber = new NumberWidget(4);
    mShownRupeeNum = 0.0f;
    mBonusLabel = NULL;
    mRupeeNum = 0;
    mCountFrames = 0;
    mClosesAfterCount = false;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &GiriGiriResult::enterWait, &GiriGiriResult::executeWait, NULL);
    mStateMachine.registerState(cState_Count, "cState_Count", &GiriGiriResult::enterCount, &GiriGiriResult::executeCount, NULL);
    mStateMachine.registerState(cState_EndWait, "cState_EndWait", &GiriGiriResult::enterEndWait, &GiriGiriResult::executeEndWait, NULL);
    mStateMachine.registerState(cState_Bonus, "cState_Bonus", &GiriGiriResult::enterBonus, &GiriGiriResult::executeBonus, NULL);
    field<s32>(&textSearcher, 0x0) = (s32)data_006F3C20;
    init(sGiriGiriResultTLayoutName, &textSearcher);
    AnimLayout* layout = mLayout;
    layout->createTracks(6);
    for (s32 i = 0; i < 6; i++) {
        layout->addTrack(i, sGiriGiriResultTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPosAnim.mLayout = layout;
    mPosAnim.mIndex = 3;
    mPosAnim.mMode = 0;
    mPosAnim.showFirstFrame();
    mLinkColorAnim.mLayout = layout;
    mLinkColorAnim.mIndex = 5;
    mLinkColorAnim.mMode = 0;
    nw::lyt::Pane* pane = layout->findPane("T_Time_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L192;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L192:;
    mTimeText = (nw::lyt::TextBox*)pane;
    nw::lyt::Pane* pane2 = layout->findPane("T_Result_00");
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sTextBoxTypeInfo) goto L1A6;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane2 = NULL;
L1A6:;
    mResultText = (nw::lyt::TextBox*)pane2;
    mRupeeNumber->initialize(layout, "L_RupeeNum_00");
    mPriority = 0xC0;
    addToDrawList(2);
}

s32 MiniGameMgr::getGiriGiriSecondsPartLeft()
{
    s32 result;
    s32 lastTimeLeft = mLastTimeLeft;
    if (lastTimeLeft == -1) {
        result = 0;
    } else {
        f32 seconds = (f32)(u32)(lastTimeLeft - sGiriGiriExtraTime) * 0.016666668f;
        if (0.0f > seconds) seconds = 0.0f;
        result = (s16)toInt(seconds);
    }
    return result;
}

s32 MiniGameMgr::getGiriGiriCentisecondsPartLeft()
{
    s32 result;
    s32 lastTimeLeft = mLastTimeLeft;
    if (lastTimeLeft == -1) {
        result = 0;
    } else {
        f32 centiseconds = 0.0f;
        f32 x2 = (f32)(u32)(lastTimeLeft - sGiriGiriExtraTime) * 0.016666668f * 100.0f;
        if (!(centiseconds > x2)) centiseconds = x2;
        s32 rounded = toInt(centiseconds >= 0.0f ? centiseconds + 0.5f : centiseconds - 0.5f);
        s32 v3 = (s32)(((s64)0x51EB851F * rounded) >> 32);
        result = (s16)(rounded + (((v3 >> 5) - (v3 >> 0x1F)) * (-0x19) << 2));
    }
    return result;
}
