#include "Minigame/StadiumParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/DoButton.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Minigame/Stadium.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays18.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

// Lets the counters forget what they showed last.
void CounterDisplay::resetIdleCounters()
{
    void** ptrs = mIdleCounters.mPtrs;
    void** end = &ptrs[mIdleCounters.mPtrNum];
    while (ptrs != end) {
        void* ptrs2 = *ptrs;
        vcall<void>(ptrs2, 0x48);
        ptrs = &ptrs[1];
    }
}

void Stadium::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

void Stadium::startIn()
{
    InOutWidget::startIn();
    mBallNum = sMiniGameMgr->mBallNum;
    mStateMachine.change(cState_Game);
    nw::lyt::Pane* ballNumPane = mBallNumPane;
    if (ballNumPane) {
        sead::WFormatFixedSafeString<16> ballNumText(L"%d", mBallNum);
        const char16* text = ballNumText.cstr();
        vcall<void>(ballNumPane, 0x5C, (s32)text, 0);
    }
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    CounterDisplay* counterDisplay = sMenuMgr->mCounterDisplay;
    counterDisplay->mFlags |= 1;
    mDoButton->mNextState = 1;
    mClothesAnim.setFrame((f32)(u32)(sPlayerMgr->getItemLevel(0x1F) - 2));
}

void Stadium::showResult()
{
    mStateMachine.change(cState_ResultWait);
}

void Stadium::executePayoff()
{
    s32 isScoreDone = mScoreCounter->updateCount();
    if ((mRupeeCounter->updateCount() & isScoreDone) != 0) mStateMachine.change(cState_GetRupee);
    sMenuMgr->mShownRupeeNum = toInt(mRupeeCounter->mShownNumber);
}

void Stadium::startOut()
{
    InOutWidget::startOut();
    mDoButton->requestOut();
    CounterDisplay* counterDisplay = sMenuMgr->mCounterDisplay;
    counterDisplay->mFlags &= ~1;
    sMenuMgr->mCounterDisplay->resetIdleCounters();
}

void Stadium::executeFinished()
{
    if ((s32)mStateMachine.mTimer < 0x3C) return;
    requestOut();
}

void Stadium::executeGetRupee()
{
    if (mResultAnim.isDone()) mStateMachine.change(cState_Finished);
}

void Stadium::enterGame()
{
    mScore = 0;
    mScoreCounter->setNumber(0);
    mRupeeNum = sPlayerMgr->getRupeeNum();
    mScoreCounter->mPlaysSounds = true;
}

void Stadium::executeResultWait()
{
    if (mScoreCounter->updateCount() && sMenuMgr->isMiniGameTextClosed()) mStateMachine.change(cState_ChangeResult);
}

void Stadium::executeChangeResult()
{
    if (mResultAnim.isDone()) mStateMachine.change(cState_Payoff);
}

void Stadium::enterGetRupee()
{
    MessageInfo message;
    nw::lyt::Pane* pane = mLayout->findPane("T_PlusRupee_00");
    if (pane) {
        s32 typeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L18;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    pane = NULL;
L18:;
    if (pane && field<s32>(pane, 0xA8) != 0) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, sStadiumTLayoutName, (const char*)field<s32>(pane, 0xA8));
        MessageWriter* messageWriter = mMessageWriter;
        s32 score = mScore;
        s32 gainedRupeeNum = mRupeeCounter->mMaxNumber - mRupeeNum;
        if (score < gainedRupeeNum) gainedRupeeNum = score;
        messageWriter->mNumbers[0] = gainedRupeeNum;
        mMessageWriter->start(&message);
        MessageWriter* messageWriter2 = mMessageWriter;
        messageWriter2->mDrawnLineNum = 0;
        messageWriter2->mDrawnPauseNum = 0;
        MessageWriter* messageWriter3 = mMessageWriter;
        vcall<void>(pane, 0x60, (s32)messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
    }
    mResultAnim.mLayout = mLayout;
    mResultAnim.mIndex = 3;
    mResultAnim.mMode = 0;
    mResultAnim.play(1.0f);
}

void Stadium::enterChangeResult()
{
    mResultAnim.mLayout = mLayout;
    mResultAnim.mIndex = 2;
    mResultAnim.mMode = 0;
    mResultAnim.play(1.0f);
    s32 rupeeNum = mRupeeNum;
    mRupeeCounter->startCount(rupeeNum, mScore + rupeeNum, 0x78);
    mScoreCounter->startCount(mScore, 0, 0x78);
    mScoreCounter->mPlaysSounds = false;
}

void Stadium::executeGame()
{
    s32 newBallNum = (s8)sMiniGameMgr->mBallNum;
    s8 oldBallNum = mBallNum;
    mBallNum = newBallNum;
    if (newBallNum != oldBallNum) {
        nw::lyt::Pane* ballNumPane = mBallNumPane;
        if (ballNumPane) {
            sead::WFormatFixedSafeString<16> ballNumText(L"%d", newBallNum);
            const char16* text = ballNumText.cstr();
            vcall<void>(ballNumPane, 0x5C, (s32)text, 0);
        }
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
    if (mScoreCounter->updateCount()) {
        s32 oldScore = mScore;
        s32 newScore = sMiniGameMgr->mScore;
        mScore = newScore;
        if (newScore != oldScore) mScoreCounter->startCount(oldScore, newScore, 0x3C);
    }
}

Stadium::Stadium()
    : LayoutWindow(0)
{
    mStateMachine.mOwner = NULL;
    mResultAnim.mMode = 0;
    mResultAnim.mIndex = -1;
    mResultAnim.mFrame = 0.0f;
    mResultAnim.mLayout = NULL;
    mClothesAnim.mMode = 0;
    mClothesAnim.mIndex = -1;
    mClothesAnim.mFrame = 0.0f;
    mClothesAnim.mLayout = NULL;
    mDoButton = NULL;
    mScoreCounter = new NumberWidget(3);
    mRupeeCounter = new NumberWidget(4);
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mBallNumPane = NULL;
    mScore = 0;
    mRupeeNum = 0;
    mBallNum = 0;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Game, "cState_Game", &Stadium::enterGame, &Stadium::executeGame, NULL);
    mStateMachine.registerState(cState_ResultWait, "cState_ResultWait", NULL, &Stadium::executeResultWait, NULL);
    mStateMachine.registerState(cState_ChangeResult, "cState_ChangeResult", &Stadium::enterChangeResult, &Stadium::executeChangeResult, NULL);
    mStateMachine.registerState(cState_Payoff, "cState_Payoff", NULL, &Stadium::executePayoff, NULL);
    mStateMachine.registerState(cState_GetRupee, "cState_GetRupee", &Stadium::enterGetRupee, &Stadium::executeGetRupee, NULL);
    mStateMachine.registerState(cState_Finished, "cState_Finished", NULL, &Stadium::executeFinished, NULL);
    init(sStadiumTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(5);
    for (s32 i = 0; i < 5; i++) {
        layout->addTrack(i, sStadiumTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mClothesAnim.mLayout = layout;
    mClothesAnim.mIndex = 4;
    mClothesAnim.mMode = 0;
    nw::lyt::Pane* pane = layout->findPane("T_Pitches_00");
    if (pane) {
        s32 typeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L149;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    pane = NULL;
L149:;
    mBallNumPane = pane;
    DoButton* doButton_ = new DoButton(layout, "L_DoButton_00");
    mDoButton = doButton_;
    addWidget((Widget*)doButton_);
    mScoreCounter->initialize(layout, "L_RupeeNum_00");
    addWidget(mScoreCounter);
    mRupeeCounter->initialize(layout, "L_RupeeNumL_00");
    addWidget(mRupeeCounter);
    addToDrawList(2);
}
