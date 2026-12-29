#include "Menu/SRCSignBoardParts.hpp"

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCSignBoard.hpp"
#include "Menu/SRCSignBoardTextSearcher.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Message/MessageWriter.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkRoomMessage.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void func_00231994();

void ShadowLinkPanel::showRoom(MessageInfo* message)
{
    if (!mRoomText) return;
    mMessageWriter->start(message);
    MessageWriter* messageWriter = mMessageWriter;
    GameTextBox* roomText = mRoomText;
    messageWriter->mDrawnLineNum = 0;
    messageWriter->mDrawnPauseNum = 0;
    MessageWriter* messageWriter2 = mMessageWriter;
    roomText->setString(messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
}

void SRCSettingTop::enterBoardChange()
{
    mPanel->updateButtons();
}

void ShadowLinkPanel::setRoomTextBox(AnimLayout* layout, const sead::SafeString& name)
{
    if (!layout) return;
    nw::lyt::Pane* pane = layout->findPane(name.cstr());
    if (pane) {
        s32 typeInfo = pane->getRuntimeTypeInfo();
        while ((u32)typeInfo != (u32)(s32)&sTextBoxTypeInfo) {
            typeInfo = field<s32>(typeInfo, 0x0);
            if (typeInfo == 0) goto L29;
        }
        if (pane) {
            s32 textTypeInfo = pane->getRuntimeTypeInfo();
            do {
                if ((u32)textTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L2A;
                textTypeInfo = field<s32>(textTypeInfo, 0x0);
            } while (textTypeInfo != 0);
        }
    }
L29:;
    pane = NULL;
L2A:;
    mRoomText = (GameTextBox*)pane;
}

void ShadowLinkPanel::showHearts(s32 num)
{
    s32 line = num > 0xA ? 1 : 0;
    LayoutAnim* heartLineAnims = mHeartLineAnims[safeIndex(line, 2)];
    if (heartLineAnims) heartLineAnims->play(1.0f);
    s32 index = (s32)mLifeGauge;
    if (index == 0) {
        do {
            nw::lyt::Pane** p = &mHeartPanes[safeIndex(index, 0x14)];
            if (*p) {
                nw::lyt::Pane* heartPane = mHeartPanes[safeIndex(index, 0x14)];
                heartPane->mFlags = (index < num ? 1 : 0) | heartPane->mFlags & 0xFE;
            }
            index++;
        } while (index < 0x14);
    }
}

void ShadowLinkPanel::showItem(s32 index, ItemIconKind iconKind, s32 level)
{
    if (index >= 0) {
        s32 v = mItemIconNum;
        if (v > index) {
            ItemIcon* itemIcons = mItemIcons;
            if ((u32)v > (u32)index) itemIcons = &itemIcons[index];
            itemIcons->setIcon(iconKind, level, 0);
        }
    }
}

void ShadowLinkPanel::showMedalNum(s16 num)
{
    MessageInfo message;
    if (mMedalNumText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, mMessageFile, mMedalNumText->mTextId);
        if (message.mText) {
            mMessageWriter->mNumbers[0] = num;
            mMessageWriter->start(&message);
            MessageWriter* messageWriter = mMessageWriter;
            GameTextBox* medalNumText = mMedalNumText;
            messageWriter->mDrawnLineNum = 0;
            messageWriter->mDrawnPauseNum = 0;
            MessageWriter* messageWriter2 = mMessageWriter;
            medalNumText->setString(messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
        }
    }
}

void ShadowLinkPanel::showUserName(const char16* name)
{
    MessageInfo message;
    s32 nameString[2];
    if (mUserNameText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, mMessageFile, mUserNameText->mTextId);
        if (message.mText) {
            MessageWriter* messageWriter = mMessageWriter;
            field<s32>(((sead::SafeString*)nameString), 0x0) = (s32)data_006F599C;
            ((sead::SafeString*)nameString)->mStringTop = (const char*)name;
            messageWriter->mString.mText = (const char16*)((sead::SafeString*)nameString)->cstr();
            s32 length = ((sead::WSafeString*)((sead::SafeString*)nameString))->calcLength();
            messageWriter->mString.mSize = length << 1;
            mMessageWriter->start(&message);
            MessageWriter* messageWriter2 = mMessageWriter;
            GameTextBox* userNameText = mUserNameText;
            messageWriter2->mDrawnLineNum = 0;
            messageWriter2->mDrawnPauseNum = 0;
            MessageWriter* messageWriter3 = mMessageWriter;
            userNameText->setString(messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
        }
    }
}

void ShadowLinkPanel::clearRoom()
{
    if (!mRoomText) return;
    func_005452D4();
}

void SRCSignBoard::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

bool SRCSignBoard::isInDone()
{
    s32 isDone;
    InOutWidget::isInDone();
    if (!mWindowAnim.isPlaying() && !((LayoutAnim*)&mInMode)->isPlaying()) {
        isDone = 1;
    } else {
        isDone = 0;
    }
    return isDone;
}

void SRCSignBoard::close()
{
    if ((u8)mState == 3 && (u8)mNextState == 3) {
        requestOut();
        ArrowIcon* arrowIcon = mArrowIcon;
        if ((u8)arrowIcon->mState == 3 && (u8)arrowIcon->mNextState == 3) arrowIcon->requestOut();
    }
}

void SRCSignBoard::startWait()
{
    LayoutWidget::startWait();
    mGuideAnim.play(1.0f);
}

void SRCSignBoard::startIn()
{
    s32 playerName[2];
    MessageInfo roomMessage;
    InOutWidget::startIn();
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) {
        ShadowLinkEntry* shadowLinkEntry = sShadowLinkMgr2->mOpponent;
        if (shadowLinkEntry) {
            ((sead::WSafeString*)playerName)->mStringTop = &shadowLinkEntry->mPlayerName[0];
            field<s32>(((sead::WSafeString*)playerName), 0x0) = (s32)data_006F599C;
            mPanel->showPlayerName((*(sead::WSafeString*)playerName));
            mPanel->showUserName(&shadowLinkEntry->mUserName[0]);
            s32 reward = shadowLinkEntry->getReward();
            mPanel->showReward(reward, 0);
            roomMessage.mIndex = -1;
            roomMessage.mText = NULL;
            roomMessage.mFile = NULL;
            roomMessage.mSize = 0;
            if (getShadowLinkRoomMessage(&roomMessage, shadowLinkEntry->mRoom)) mPanel->showRoom(&roomMessage);
            mPanel->showMedalNum((s8)shadowLinkEntry->mMedalNum);
        }
    }
    mWindowAnim.mLayout = mLayout;
    mWindowAnim.mIndex = 2;
    mWindowAnim.mMode = 0;
    mWindowAnim.play(1.0f);
    mOutLayout = mLayout;
    mOutAnim = 1;
    mOutMode = 0;
    mStateMachine.change(cState_ArrowIn);
    playSE(sead::SafeString("SE_S_CROSS_BOARD_APPEAR"), NULL);
    nw::lyt::Pane* guidePane = mGuidePane;
    if (guidePane) guidePane->mFlags = guidePane->mFlags & 0xFE | 1;
}

bool SRCSignBoard::isOutDone()
{
    s32 isDone;
    InOutWidget::isOutDone();
    if (!mWindowAnim.isPlaying() && !((LayoutAnim*)&mOutMode)->isPlaying()) {
        ArrowIcon* arrowIcon = mArrowIcon;
        if ((u8)arrowIcon->mState == 0 && (u8)arrowIcon->mNextState == 0) {
            isDone = 1;
            return isDone;
        }
    }
    isDone = 0;
    return isDone;
}

void SRCSignBoard::executeArrowIn()
{
    ArrowIcon* arrowIcon = mArrowIcon;
    if ((u8)arrowIcon->mState != 3 || (u8)arrowIcon->mNextState != 3) return;
    mStateMachine.change(cState_Wait);
}

void SRCSignBoard::executeAskLeave()
{

}

void SRCSignBoard::enterWait()
{
    takeInput();
    mArrowIcon->mTouchArea->reset();
    TouchArea* touchArea = mArrowIcon->mTouchArea;
    touchArea->mFlags &= ~1;
}

void SRCSignBoard::executeGuideRemove()
{
    if (!mWindowAnim.isPlaying()) mStateMachine.change(cState_AskLeave);
}

void SRCSignBoard::enterArrowIn()
{
    mArrowIcon->mNextState = 1;
}

void SRCSignBoard::executeLeaveDecide()
{
    if (!mWindowAnim.isPlaying()) mStateMachine.change(cState_GuideRemove);
}

void SRCSignBoard::enterAskLeave()
{
    mOutLayout = mLayout;
    mOutAnim = 6;
    mOutMode = 0;
    mPosAnim.mLayout = mLayout;
    mPosAnim.mIndex = 5;
    mPosAnim.mMode = 0;
    mPosAnim.play(1.0f);
    nw::lyt::Pane* guidePane = mGuidePane;
    if (guidePane) guidePane->mFlags &= 0xFE;
}

void SRCSignBoard::enterGuideRemove()
{
    mWindowAnim.mLayout = mLayout;
    mWindowAnim.mIndex = 3;
    mWindowAnim.mMode = 0;
    mWindowAnim.play(1.0f);
}

void SRCSignBoard::enterLeaveDecide()
{
    mWindowAnim.mLayout = mLayout;
    mWindowAnim.mIndex = 4;
    mWindowAnim.mMode = 0;
    mWindowAnim.play(1.0f);
    giveUpInput();
    TouchArea* touchArea = mArrowIcon->mTouchArea;
    touchArea->mFlags |= 1;
    mArrowIcon->requestOut();
}

void SRCSignBoard::onHidden()
{
    InOutWidget::onHidden();
    mGuideAnim.stop();
    mPanel->clearRoom();
    giveUpInput();
}

void SRCSignBoard::executeWait()
{
    if ((mArrowIcon->mTouchArea->mFlags & 4) == 0) {
        if ((mTouchArea->mFlags & 128) != 0) {
            mStateMachine.change(cState_LeaveDecide);
            playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
        }
    } else if ((u8)mState == 3 && (u8)mNextState == 3) {
        mWindowAnim.mLayout = mLayout;
        mWindowAnim.mIndex = 3;
        mWindowAnim.mMode = 0;
        mWindowAnim.play(1.0f);
        requestOut();
        ArrowIcon* arrowIcon = mArrowIcon;
        if ((u8)arrowIcon->mState == 3 && (u8)arrowIcon->mNextState == 3) arrowIcon->requestOut();
        playSE(sead::SafeString("SE_S_CROSS_BOARD_DISAPPEAR"), NULL);
    }
}

SRCSignBoard::SRCSignBoard()
    : LayoutWindow(1)
{
    s32 b40[5];
    mStateMachine.mOwner = NULL;
    mPanel = new ShadowLinkPanel(sSRCSignBoardTLayoutName);
    mArrowIcon = NULL;
    mGuidePane = NULL;
    mPosAnim.mMode = 0;
    mPosAnim.mIndex = -1;
    mPosAnim.mFrame = 0.0f;
    mPosAnim.mLayout = NULL;
    mWindowAnim.mMode = 0;
    mWindowAnim.mIndex = -1;
    mWindowAnim.mFrame = 0.0f;
    mWindowAnim.mLayout = NULL;
    mGuideAnim.mMode = 0;
    mGuideAnim.mIndex = -1;
    mGuideAnim.mFrame = 0.0f;
    mGuideAnim.mLayout = NULL;
    mRankAnimNum = 0;
    mRankAnims = NULL;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_ArrowIn, "cState_ArrowIn", &SRCSignBoard::enterArrowIn, &SRCSignBoard::executeArrowIn, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SRCSignBoard::enterWait, &SRCSignBoard::executeWait, NULL);
    mStateMachine.registerState(cState_LeaveDecide, "cState_LeaveDecide", &SRCSignBoard::enterLeaveDecide, &SRCSignBoard::executeLeaveDecide, NULL);
    mStateMachine.registerState(cState_GuideRemove, "cState_GuideRemove", &SRCSignBoard::enterGuideRemove, &SRCSignBoard::executeGuideRemove, NULL);
    mStateMachine.registerState(cState_AskLeave, "cState_AskLeave", &SRCSignBoard::enterAskLeave, &SRCSignBoard::executeAskLeave, NULL);
    sAreTextCommandsDynamic = true;
    SRCSignBoardTextSearcher textSearcher;
    init(sSRCSignBoardTLayoutName, &textSearcher);
    AnimLayout* layout = mLayout;
    sAreTextCommandsDynamic = false;
    layout->createTracks(0xC);
    for (s32 i = 0; i < 8; i++) {
        layout->addTrack(i, sSRCSignBoardTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mGuideAnim.mLayout = layout;
    mGuideAnim.mIndex = 7;
    mGuideAnim.mMode = 0;
    mGuideAnim.showFirstFrame();
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    addTouchArea(touchArea_);
    mTouchArea->mButtons = 16;
    void* p3 = operator new(0x44);
    void* p4 = p3;
    if (p4) {
        new (p4) ArrowIcon(layout, "L_Arrow_00");
        p3 = p4;
    }
    mArrowIcon = (ArrowIcon*)p3;
    addWidget((Widget*)p3);
    mArrowIcon->mTouchArea->mButtons = 0x8003;
    new (b40) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    mPanel->setRoomTextBox(layout, sSRCSignBoardTMessagePaneName);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    void* p5 = operator new[](0x30, NULL, 4);
    if (p5) {
        __aeabi_vec_ctor_nocookie_nodtor(p5, (void*)&func_00231994, 0xC, 4);
        if (p5) {
            mRankAnims = (LayoutAnim*)p5;
            mRankAnimNum = 4;
        }
    }
    s32 level = 0;
    do {
        layout->addTrack(level + 8, sSRCSignBoardTLevelAnimNames[level], NULL);
        LayoutAnim* rankAnim = (u32)mRankAnimNum > (u32)level ? &mRankAnims[level] : mRankAnims;
        s32 v30 = (s32)b40 + (safeIndex(level, 4) << 2);
        rankAnim->mMode = 0;
        rankAnim->mLayout = layout;
        rankAnim->mIndex = level + 8;
        s32 rankAnimNum = mRankAnimNum;
        s32* p7 = &mRankAnimNum;
        s32 v31 = rankAnimNum;
        s32 v32 = level;
        if ((u32)v31 > (u32)v32) {
            rankAnimNum = p7[1];
            p7 = (s32*)(level * 3);
        }
        level++;
        field<s32>(v30, 0x0) = (u32)v31 > (u32)v32 ? rankAnimNum + ((s32)p7 << 2) : p7[1];
    } while (level < 4);
    mPanel->setRankAnims((LayoutAnim*)field<s32>(b40, 0x0), (LayoutAnim*)field<s32>(b40, 0x4), (LayoutAnim*)field<s32>(b40, 0x8), (LayoutAnim*)field<s32>(b40, 0xC));
    mGuidePane = layout->findPane("N_Guide_00");
    addToDrawList(2);
}
