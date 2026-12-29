#include "Layout/PlayRecord.hpp"

#include "Actor/EventPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern const char* sHardModeFanfareName;

void PlayRecord::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void PlayRecord::startIn()
{
    MessageInfo message;
    s32 file = (s32)sSaveMgr->mFile;
    if (file != 0) {
        file = field<u8>(file, 0xD76);
        if (file != 0) file = 1;
    }
    mIsHardMode = file;
    AnimLayout* layout = mLayout;
    if (file == 1) {
        mInLayout = layout;
        mInAnim = 2;
        mInMode = 0;
        mOutLayout = mLayout;
        mOutAnim = 3;
        mOutMode = 0;
    } else {
        mInLayout = layout;
        mInAnim = 0;
        mInMode = 0;
        mOutLayout = mLayout;
        mOutAnim = 1;
        mOutMode = 0;
    }
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mRupeeNumber->setNumber(0);
    mGameOverNumber->setNumber(0);
    sSoundMgr->playSE(sead::SafeString("FANFARE_CLEAR"), NULL);
    sSoundMgr->prepareBgm(sHardModeFanfareName);
    if (mNameText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, sPlayRecordTLayoutName, mNameText->mTextId);
        if (message.mText) {
            mMessageWriter->start(&message);
            MessageWriter* messageWriter = mMessageWriter;
            GameTextBox* nameText = mNameText;
            messageWriter->mDrawnLineNum = 0;
            messageWriter->mDrawnPauseNum = 0;
            MessageWriter* messageWriter2 = mMessageWriter;
            nameText->setString(messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
        }
    }
    mStateMachine.change(cState_Wait);
    mIsDone = false;
    InOutWidget::startIn();
}

void PlayRecord::onHidden()
{
    InOutWidget::onHidden();
    mIsDone = true;
}

void PlayRecord::executeWait()
{
    if ((s32)mStateMachine.mTimer < 0x50) return;
    mStateMachine.change(cState_RupeeCount);
}

PlayRecord::PlayRecord()
    : LayoutWindow(1)
{
    mStateMachine.mOwner = NULL;
    mRupeeNumber = new NumberWidget(5);
    mGameOverNumber = new NumberWidget(5);
    mArrowIcon = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mNameText = NULL;
    mIsDone = false;
    mIsHardMode = false;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &PlayRecord::executeWait, NULL);
    mStateMachine.registerState(cState_RupeeCount, "cState_RupeeCount", &PlayRecord::enterRupeeCount, &PlayRecord::executeRupeeCount, NULL);
    mStateMachine.registerState(cState_RupeeFinish, "cState_RupeeFinish", NULL, &PlayRecord::executeRupeeFinish, NULL);
    mStateMachine.registerState(cState_DieCount, "cState_DieCount", &PlayRecord::enterDieCount, &PlayRecord::executeDieCount, NULL);
    mStateMachine.registerState(cState_DieFinish, "cState_DieFinish", NULL, &PlayRecord::executeDieFinish, NULL);
    mStateMachine.registerState(cState_KeyWait, "cState_KeyWait", &PlayRecord::enterKeyWait, &PlayRecord::executeKeyWait, NULL);
    init(sPlayRecordTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sPlayRecordTAnimNames[i], NULL);
    }
    mInLayout = mLayout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mRupeeNumber->initialize(layout, "L_Rupee_00");
    mGameOverNumber->initialize(layout, "L_GameOver_00");
    mGameOverNumber->setSounds("SE_S_DIE_COUNT");
    void* memory = operator new(0x44);
    void* arrowIcon_ = memory;
    if (arrowIcon_) {
        new (arrowIcon_) ArrowIcon(layout, "L_Arrow_00");
        memory = arrowIcon_;
    }
    mArrowIcon = (ArrowIcon*)memory;
    ((Widget*)memory)->setTouchButtons(0x1B);
    nw::lyt::Pane* pane = layout->findPane("T_Name_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L135;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L135:;
    mNameText = (GameTextBox*)pane;
    addWidget(mArrowIcon);
    addToDrawList(2);
}
