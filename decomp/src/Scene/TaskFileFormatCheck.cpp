#include "Scene/TaskFileFormatCheck.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Layout/FileFormatLayoutMgr.hpp"
#include "Layout/FileFormatLayoutMgrDisposer.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/Applet.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskFileFormatCheckStates.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskScene.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern u8 data_006DD8F8[];
extern u8 data_006EF760[];

void SleepMgr::startScenePreparation()
{
    mIsScenePreparing = true;
}

void SleepMgr::enableSleep()
{
    if (!mIsEnabled) {
        nn::applet::enableSleep(true);
        mIsEnabled = true;
    }
}

void FileFormatLayoutMgr::openAsk()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatAskLabel)) mWindow->setMessage(&message);
    mWindow->requestIn();
}

FileFormatLayoutMgr* FileFormatLayoutMgr::createInstance(sead::Heap* heap)
{
    if (!sFileFormatLayoutMgr) {
        void* memory = operator new[](0x18, heap, 4);
        sead::IDisposer* disposer = (sead::IDisposer*)((u8*)memory + 0x4);
        if (disposer) new (disposer) FileFormatLayoutMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sFileFormatLayoutMgrDisposer = disposer;
        if (memory) {
            field<s32>(memory, 0x14) = 0;
            field<s32>(memory, 0x0) = (s32)data_006DD8F8;
        }
        sFileFormatLayoutMgr = (FileFormatLayoutMgr*)memory;
    }
    return sFileFormatLayoutMgr;
}

void FileFormatLayoutMgr::showAsk()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatAskLabel)) mWindow->setNextMessage(&message);
}

void TaskFileFormatCheck::calcScene()
{
    sSleepMgr->endScenePreparation();
    mStateMachine.execute();
}

void TaskFileFormatCheck::exitScene()
{

}

void TaskFileFormatCheck::enterScene()
{
    sSaveMgr->start(sSceneMgr->mSaveThread);
    sSceneMgr->setVSyncsPerFrame(1);
    sSceneMgr->setCanSkipBottom(true);
    sSceneMgr->setStereoDisplay(true);
    sSleepMgr->enableSleep();
}

void TaskFileFormatCheck::executeConfirm()
{
    if (sFileFormatLayoutMgr->isMessageDone()) {
        if (sFileFormatLayoutMgr->getChoice() == 0) {
            mStateMachine.change(cState_Ask);
            return;
        }
        if (sFileFormatLayoutMgr->getChoice() == 1) mStateMachine.change(cState_DeleteStart);
    }
}

void TaskFileFormatCheck::executeDeleted()
{
    if (!sFileFormatLayoutMgr->isSaveIconShown()) mStateMachine.change(cState_DeleteEnd);
}

void TaskFileFormatCheck::enterAsk()
{
    sFileFormatLayoutMgr->clearChoice();
    FileFormatLayoutMgr* sFileFormatLayoutMgr2 = sFileFormatLayoutMgr;
    if ((u8)mStateMachine.mPrevState == cState_Wait) {
        sFileFormatLayoutMgr2->openAsk();
        return;
    }
    sFileFormatLayoutMgr2->showAsk();
}

void TaskFileFormatCheck::prepareScene()
{
    if (!sFileSelectShadowLinks) FileSelectShadowLinkList::createInstance(NULL);
    FileFormatLayoutMgr::createInstance(NULL);
    sFileFormatLayoutMgr->createLayouts();
    mStateMachine.change(cState_Wait);
    sSleepMgr->startScenePreparation();
}

void TaskFileFormatCheck::executeDeleting()
{
    if ((u32)sSaveMgr->mState > 1) return;
    mStateMachine.change(cState_Deleted);
}

void TaskFileFormatCheck::enterWait()
{
    if ((u32)sSaveMgr->mState <= 1) return;
    mStateMachine.change(cState_Preparing);
}

void TaskFileFormatCheck::executeWait()
{
    s16 waitFrames = mWaitFrames;
    if (waitFrames <= 0) {
        sSceneMgr->requestFileSelect();
        return;
    }
    mWaitFrames = waitFrames - 1;
    if ((s32)(0x1B & ~sPadMgr->mPads[3].mBase.mPadHold) == 0) mStateMachine.change(cState_Ask);
}

TaskFileFormatCheck::TaskFileFormatCheck(sead::TaskConstructArg* a1)
    : TaskScene(a1, "TaskFileFormatCheck")
{
    mWaitFrames = 6;
    unkBE = -1;
    mStateMachine.mOwner = NULL;
    sSceneMgr->mSceneKind = cSceneKind_FileFormatCheck;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TaskFileFormatCheck::enterWait, &TaskFileFormatCheck::executeWait, NULL);
    mStateMachine.registerState(cState_Preparing, "cState_Preparing", &TaskFileFormatCheck::enterPreparing, &TaskFileFormatCheck::executePreparing, NULL);
    mStateMachine.registerState(cState_Prepared, "cState_Prepared", &TaskFileFormatCheck::enterPrepared, &TaskFileFormatCheck::executePrepared, NULL);
    mStateMachine.registerState(cState_Ask, "cState_Ask", &TaskFileFormatCheck::enterAsk, &TaskFileFormatCheck::executeAsk, NULL);
    mStateMachine.registerState(cState_Confirm, "cState_Confirm", &TaskFileFormatCheck::enterConfirm, &TaskFileFormatCheck::executeConfirm, NULL);
    mStateMachine.registerState(cState_DeleteStart, "cState_DeleteStart", &TaskFileFormatCheck::enterDeleteStart, &TaskFileFormatCheck::executeDeleteStart, NULL);
    mStateMachine.registerState(cState_Deleting, "cState_Deleting", &TaskFileFormatCheck::enterDeleting, &TaskFileFormatCheck::executeDeleting, NULL);
    mStateMachine.registerState(cState_Deleted, "cState_Deleted", &TaskFileFormatCheck::enterDeleted, &TaskFileFormatCheck::executeDeleted, NULL);
    mStateMachine.registerState(cState_DeleteEnd, "cState_DeleteEnd", &TaskFileFormatCheck::enterDeleteEnd, &TaskFileFormatCheck::executeDeleteEnd, NULL);
    sSleepMgr->startScenePreparation();
}

TaskFileFormatCheck::~TaskFileFormatCheck()
{

}

void FileFormatLayoutMgr::createLayouts()
{
    MessageWindowSystem* window = new MessageWindowSystem();
    mWindow = window;
    ((LayoutWindow*)window)->addToDrawList(2);
}

bool FileFormatLayoutMgr::isSaveIconShown()
{
    MessageWindowSystem* window = mWindow;
    return window->isSaveIconShown();
}

bool FileFormatLayoutMgr::isMessageDone()
{
    return mWindow->MessageWindow::mStateMachine.mState == MessageWindow::cState_cBaseState_EndMsg;
}

s32 FileFormatLayoutMgr::getChoice()
{
    return mWindow->mChoice;
}
