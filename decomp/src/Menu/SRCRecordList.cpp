#include "Menu/SRCRecordListParts.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/SRCRecordList.hpp"
#include "Menu/SRCRecordPanel.hpp"
#include "Menu/SRCRecordTextSearcher.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageWriter.hpp"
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
#include "Types.hpp"

extern const char* sSRCRecordPanelGroupNames[5];

void SRCRecordList::updateWait()
{
    mFrame++;
    for (s32 i = 0; i != 6; i++) {
        mPanels[i].setLoopFrame(mFrame);
    }
    s32 targetFirstMedal = mTargetFirstMedal;
    if (targetFirstMedal != -2 && targetFirstMedal != mFirstMedal && mScrollAnim.isDone()) {
        mScrollAnim.mLayout = mListLayout;
        mScrollAnim.mIndex = 1;
        mScrollAnim.mMode = 0;
        mScrollAnim.play(1.0f);
        mScrollAnim.finish();
        updatePanels();
        s32 firstMedal = mFirstMedal;
        if (firstMedal >= mTargetFirstMedal) {
            if (firstMedal > -1) {
                mScrollAnim.mLayout = mListLayout;
                mScrollAnim.mIndex = 1;
                mScrollAnim.mMode = 0;
                mScrollAnim.play(mScrollRate);
                mFirstMedal--;
                sSoundMgr->playSEAtPane(sead::SafeString("SE_S_CROSS_RECORD_SCROLL"), mListLayout->mLayout->mRootPane, NULL);
                updatePanels();
            }
        } else if (firstMedal < 0x2E) {
            mScrollAnim.mLayout = mListLayout;
            mScrollAnim.mIndex = 0;
            mScrollAnim.mMode = 0;
            mScrollAnim.play(mScrollRate);
            mFirstMedal++;
            sSoundMgr->playSEAtPane(sead::SafeString("SE_S_CROSS_RECORD_SCROLL"), mListLayout->mLayout->mRootPane, NULL);
        }
    }
}

void SRCRecordList::startWait()
{
    s32 openedNum = 0;
    s32 word = openedNum;
    do {
        s32 bitNum = sead::BitFlagUtil::countOnBit(mMedals[word]);
        word++;
        openedNum += bitNum;
    } while ((u32)word < 2);
    if (openedNum < 0x32) return;
    mCompleteAnim.play(1.0f);
}

void SRCRecordList::startIn()
{
    mCountAnim.mLayout = mCountLayout;
    mCountAnim.mIndex = 1;
    mCountAnim.mMode = 0;
    mCountAnim.showFirstFrame();
    s32 i = 0;
    mFrame = i;
    do {
        mPanels[i].setLoopFrame(mFrame);
        i++;
    } while (i != 6);
}

void SRCRecordList::finishScroll()
{
    mScrollAnim.mLayout = mListLayout;
    mScrollAnim.mIndex = 1;
    mScrollAnim.mMode = 0;
    mScrollAnim.play(1.0f);
    mScrollAnim.finish();
    updatePanels();
}

void SRCRecordList::scrollUp()
{
    if (mFirstMedal > -1) {
        mScrollAnim.mLayout = mListLayout;
        mScrollAnim.mIndex = 1;
        mScrollAnim.mMode = 0;
        mScrollAnim.play(mScrollRate);
        mFirstMedal--;
        sSoundMgr->playSEAtPane(sead::SafeString("SE_S_CROSS_RECORD_SCROLL"), mListLayout->mLayout->mRootPane, NULL);
        updatePanels();
    }
}

void SRCRecordList::scrollDown()
{
    if (mFirstMedal < 0x2E) {
        mScrollAnim.mLayout = mListLayout;
        mScrollAnim.mIndex = 0;
        mScrollAnim.mMode = 0;
        mScrollAnim.play(mScrollRate);
        mFirstMedal++;
        sSoundMgr->playSEAtPane(sead::SafeString("SE_S_CROSS_RECORD_SCROLL"), mListLayout->mLayout->mRootPane, NULL);
    }
}

void SRCRecordList::setMedals(u32* medals)
{
    if (medals != mMedals) {
        memcpy((void*)mMedals, medals, 8);
        mMedals[1] &= 0x3FFFF;
    }
    showMedalNum(-1);
    updatePanels();
}

void SRCRecordList::updatePanels()
{
    for (s32 i = 0; i != 6; i++) {
        s32 medal = i + mFirstMedal;
        SRCRecordPanel* panel = &mPanels[i];
        if ((u32)medal >= 0x32) {
            panel->setVisible(false);
        } else {
            panel->setVisible(true);
            s32 isOpened = mMedals[(medal >> 5)] & lsl(1, medal & 0x1F);
            SRCRecordPanel* openedPanel = &mPanels[i];
            if (isOpened != 0) isOpened = 1;
            openedPanel->setOpened(isOpened);
            mPanels[i].setMedal(medal, mMessageWriter);
        }
    }
}

// Counts the medals when num is negative.
void SRCRecordList::showMedalNum(s32 num)
{
    s32 medalNum = num;
    if (num < 0) {
        medalNum = 0;
        s32 word = medalNum;
        do {
            s32 bitNum = sead::BitFlagUtil::countOnBit(mMedals[word]);
            word++;
            medalNum += bitNum;
        } while ((u32)word < 2);
    }
    if (mCountText && mCountMessage->mText) {
        mMessageWriter->mNumbers[0] = medalNum;
        mMessageWriter->start(mCountMessage);
        MessageWriter* messageWriter = mMessageWriter;
        nw::lyt::Pane* countText = mCountText;
        messageWriter->mDrawnLineNum = 0;
        messageWriter->mDrawnPauseNum = 0;
        MessageWriter* messageWriter2 = mMessageWriter;
        vcall<void>(countText, 0x60, (s32)messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
    }
    if (medalNum < 0x32) {
        mCompleteAnim.showFirstFrame();
    } else {
        mCompleteAnim.play(1.0f);
    }
    mMedalNum = medalNum;
}

void SRCRecordList::onHidden()
{
    mCompleteAnim.stop();
}

// The pane as a text box, or NULL if it is none.
static GameTextBox* toTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

SRCRecordList::SRCRecordList(AnimLayout* countLayout, AnimLayout* listLayout, LayoutWindow* window)
    : mCountLayout(countLayout), mListLayout(listLayout), mMessageWriter(new MessageWriter(0x400, NULL, false)), mCountText(NULL),
      mCountMessage(new MessageInfo()), mTurnedPanel(NULL), mMedals(), mFirstMedal(-1), mTargetFirstMedal(-2), mScrollRate(1.0f)
{
    mListLayout->addTrack(0, "ScrollT", NULL);
    mListLayout->addTrack(1, "ScrollB", NULL);
    mCountLayout->addTrack(0, "CountRecord", NULL);
    mCountLayout->addTrack(1, "CountComplete", NULL);
    mCountLayout->addTrack(2, "LoopComplete", NULL);
    mCompleteAnim.mLayout = mCountLayout;
    mCompleteAnim.mIndex = 2;
    mCompleteAnim.mMode = 0;

    window->addWidget(this);
    for (s32 i = 0; i < 6; i++) {
        sead::FormatFixedSafeString<36> panelName("L_Panel_%02d", i);
        mPanels[safeIndex(i, 6)].initialize(mListLayout, panelName);
        window->addWidget(&mPanels[safeIndex(i, 6)]);
    }

    sead::SafeString fileName = mCountLayout->mLayout->mName;
    GameTextBox* textBox = toTextBox(mCountLayout->findPane("T_Medal_00"));
    mCountText = textBox;
    if (textBox != NULL && textBox->mTextId != NULL) sMessageMgr->getMessage(mCountMessage, fileName, textBox->mTextId);
}

void SRCRecordPanel::initialize(AnimLayout* parent, const sead::SafeString& name)
{
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(0, "cState_Wait", NULL, &SRCRecordPanel::executeWait, NULL);
    mStateMachine.registerState(1, "cState_Open", &SRCRecordPanel::enterOpen, &SRCRecordPanel::executeOpen, NULL);
    mStateMachine.registerState(2, "cState_Finish", NULL, &SRCRecordPanel::executeFinish, NULL);
    AnimLayout* newLayout = new AnimLayout();
    void* layout = newLayout;
    (newLayout)->createPart(parent, name);
    mLayout = (AnimLayout*)layout;
    mFlags |= 16;
    nw::lyt::Pane* textPane = ((AnimLayout*)layout)->findPane(sSRCRecordTextPaneName);
    if (textPane) {
        s32 typeInfo = textPane->getRuntimeTypeInfo();
        while ((u32)typeInfo != (u32)(s32)&sTextBoxTypeInfo) {
            typeInfo = field<s32>(typeInfo, 0x0);
            if (typeInfo == 0) goto L107;
        }
        if (textPane) {
            s32 typeInfo2 = textPane->getRuntimeTypeInfo();
            do {
                if ((u32)typeInfo2 == (u32)(s32)&sGameTextBoxTypeInfo) goto L108;
                typeInfo2 = field<s32>(typeInfo2, 0x0);
            } while (typeInfo2 != 0);
        }
    }
L107:;
    textPane = NULL;
L108:;
    mText = textPane;
    ((AnimLayout*)layout)->createTracks(5);
    for (s32 i = 0; i < 5; i++) {
        const char* groupName = sSRCRecordPanelGroupNames[i];
        if (!groupName) {
            ((AnimLayout*)layout)->addTrack(i, sGetMedalAnimNames[i], NULL);
        } else {
            ((AnimLayout*)layout)->addTrack(i, sGetMedalAnimNames[i], ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(groupName))->cstr()));
        }
    }
    mOpenAnim.mLayout = (AnimLayout*)layout;
    mOpenAnim.mIndex = 0;
    mOpenAnim.mMode = 0;
    mLoopAnim.mLayout = (AnimLayout*)layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    mOnesAnim.mLayout = (AnimLayout*)layout;
    mOnesAnim.mIndex = 2;
    mOnesAnim.mMode = 0;
    mTensAnim.mLayout = (AnimLayout*)layout;
    mTensAnim.mIndex = 3;
    mTensAnim.mMode = 0;
    mDigitNumAnim.mLayout = (AnimLayout*)layout;
    mDigitNumAnim.mIndex = 4;
    mDigitNumAnim.mMode = 0;
    mStateMachine.change(0);
}

void SRCRecordPanel::setOpened(bool isOpened)
{
    if (!isOpened) {
        mStateMachine.change(0);
        mOpenAnim.showFirstFrame();
        mLoopAnim.stop();
    } else {
        mStateMachine.change(2);
        mOpenAnim.showLastFrame();
        mLoopAnim.showFirstFrame();
    }
    mIsOpened = isOpened;
    updateLayout();
    mOpenAnim.stop();
}

void SRCRecordPanel::setLoopFrame(s32 frame)
{
    AnimLayout* layout = mLayout;
    s32 trackNum = layout->mTrackNum;
    AnimLayoutTrack* tracks = layout->mTracks;
    s32 loopFrame = (u32)frame % (u32)toUInt(field<f32>((u32)trackNum > 1 ? (u8*)tracks + 0x38 : (u8*)tracks, 0x20));
    if ((u32)trackNum > 1) tracks = (AnimLayoutTrack*)((u8*)tracks + 0x38);
    tracks->mFrame = (f32)(u32)loopFrame;
    tracks->mTransform->mFrame = (f32)(u32)loopFrame;
}

void SRCRecordPanel::setMedal(s32 medal, MessageWriter* writer)
{
    MessageInfo message;
    s32 v = (s32)(((s64)0x66666667 * (medal + 1)) >> 32);
    s32 tens = (v >> 2) - (v >> 0x1F);
    mOnesAnim.setFrame((f32)(9 - (medal + -tens * 0xA + 1)));
    if (medal + 1 >= 0xA) {
        mTensAnim.setFrame((f32)(9 - tens));
        mDigitNumAnim.setFrame(0.0f);
    } else {
        mDigitNumAnim.setFrame(1.0f);
    }
    if (mText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sead::FormatFixedSafeString<32> label(sSRCRecordMessageLabelFormat.cstr(), medal + 1);
        const char* labelText = label.cstr();
        sMessageMgr->getMessage(&message, sSRCRecordMessageFile, labelText);
        if (message.mText) {
            writer->start(&message);
            nw::lyt::Pane* text = mText;
            writer->mDrawnLineNum = 0;
            writer->mDrawnPauseNum = 0;
            vcall<void>(text, 0x60, (s32)writer->mText, 0, writer->mTextSize >> 1);
        }
    }
}

void SRCRecordPanel::setVisible(bool isVisible)
{
    AnimLayout* layout = mLayout;
    if (layout) {
        nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
        if (rootPane) {
            u8 flags = rootPane->mFlags;
            s32 wasVisible = flags & 1;
            if (wasVisible != 0) wasVisible = 1;
            if (wasVisible != isVisible) {
                rootPane->mFlags = flags & 0xFE | isVisible;
                if (!isVisible) goto L19;
                layout->mFlags |= 2;
                return;
            }
        }
    }
    if (isVisible) return;
L19:;
    if (mText) func_005452D4();
}

bool SoundMgr::playSEAtPane(const sead::SafeString& name, nw::lyt::Pane* pane, SoundHandle* handle)
{
    nw::snd::Sound3DInfo info;
    s32 result;
    s32 isPlaying;
    const char* nameText = name.cstr();
    s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(nameText);
    if (itemId == -1) {
        result = 0;
    } else {
        SoundHandle* usedHandle = handle;
        s32 needsPan = 1;
        if (mPlayer->mDataMgr->getArchive()->readSound3DInfo(itemId, &info) && (info.mFlags & 4) == 0) needsPan = 0;
        {
            SoundHandle ownHandle;
            SEPlayer* player = mSEPlayer;
            if (!usedHandle) usedHandle = &ownHandle;
            SndObj* sound = player->play(itemId);
            if (!sound) {
                isPlaying = 0;
            } else {
                SoundHandle* playedHandle = usedHandle;
                if (playedHandle) playedHandle->set(sound);
                isPlaying = 1;
            }
            if ((isPlaying & needsPan) != 0) usedHandle->setPan(0, getPanePan(pane));
        }
        result = isPlaying;
    }
    return result;
}
