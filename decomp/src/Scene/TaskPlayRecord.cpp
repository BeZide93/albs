#include "Scene/TaskPlayRecord.hpp"

#include "Heap/Heap.hpp"
#include "Layout/PlayRecord.hpp"
#include "Layout/PlayRecordWindow.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Layout/StaffCreditMgrDisposer.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Save/SaveState.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskScene.hpp"
#include "Scene/TaskStaffrollStates.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006DAB14[];
extern u8 data_006EF6CC[];
extern const char* sHardModeOpenFanfareName;

// Starts it even while the manager holds back other music (mCanStart).
Bgm* BgmMgr::playNow_00293D10(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return NULL;
    return playNow(soundId, false);
}

void TaskPlayRecord::calcScene()
{
    sSleepMgr->endScenePreparation();
    mStateMachine.execute();
}

void TaskPlayRecord::exitScene()
{
    sStaffCreditMgr->unload();
    while (!sSaveMgr->setHardModeUnlocked(true)) {
    }
}

void TaskPlayRecord::executeSleep()
{
    if ((s32)mStateMachine.mTimer < 0x3C) return;
    mStateMachine.change(cState_DispRecord);
}

void TaskPlayRecord::enterScene()
{

}

void TaskPlayRecord::enterEnd()
{

}

void TaskPlayRecord::prepareScene()
{
    sSleepMgr->startScenePreparation();
    StaffCreditMgr::createInstance(NULL);
    sStaffCreditMgr->load(1);
}

void TaskPlayRecord::executeDispInfo()
{
    if (sStaffCreditMgr->isMessageClosed()) mStateMachine.change(cState_End);
}

void TaskPlayRecord::enterSleep()
{

}

void TaskPlayRecord::executeDispRecord()
{
    if (sStaffCreditMgr->isPlayRecordDone()) {
        if (!sStaffCreditMgr->isPlayRecordOfHardMode()) {
            mStateMachine.change(cState_DispInfo);
            return;
        }
        mStateMachine.change(cState_End);
    }
}

void TaskPlayRecord::enterDispInfo()
{
    sStaffCreditMgr->showHardModeMessage(!sSaveMgr->mSaveData.mIsHardModeUnlocked ? 1 : 0);
    sSoundMgr->forcePlayBgmNow(sHardModeOpenFanfareName);
}

void TaskPlayRecord::enterDispRecord()
{
    sStaffCreditMgr->openPlayRecord();
}

void TaskPlayRecord::executeEnd()
{
    sead::TaskClassId classId;
    classId.mFactory = (s32)&createTaskFileSelect;
    classId.mType = 2;
    sSceneMgr->requestScene(classId, cFaderKind_SimpleBlack);
}

TaskPlayRecord::TaskPlayRecord(sead::TaskConstructArg* arg)
    : TaskScene(arg, "TaskPlayRecord")
{
    mStateMachine.mOwner = NULL;
    sSleepMgr->startScenePreparation();
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &TaskPlayRecord::enterSleep, &TaskPlayRecord::executeSleep, NULL);
    mStateMachine.registerState(cState_DispRecord, "cState_DispRecord", &TaskPlayRecord::enterDispRecord, &TaskPlayRecord::executeDispRecord, NULL);
    mStateMachine.registerState(cState_DispInfo, "cState_DispInfo", &TaskPlayRecord::enterDispInfo, &TaskPlayRecord::executeDispInfo, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &TaskPlayRecord::enterEnd, &TaskPlayRecord::executeEnd, NULL);
    mStateMachine.change(cState_Sleep);
}

TaskPlayRecord::~TaskPlayRecord()
{

}

StaffCreditMgr* StaffCreditMgr::createInstance(sead::Heap* heap)
{
    if (!sStaffCreditMgr) {
        void* mgr = operator new[](0x24, heap, 4);
        sead::IDisposer* disposer = (sead::IDisposer*)((u8*)mgr + 0x4);
        if (disposer) new (disposer) StaffCreditMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sStaffCreditMgrDisposer = disposer;
        if (mgr) {
            field<s32>(mgr, 0x14) = 0;
            field<s32>(mgr, 0x18) = 0;
            field<s32>(mgr, 0x0) = (s32)data_006DAB14;
            field<s32>(mgr, 0x1C) = 0;
            field<s32>(mgr, 0x20) = 0;
        }
        sStaffCreditMgr = (StaffCreditMgr*)mgr;
    }
    return sStaffCreditMgr;
}

void StaffCreditMgr::showHardModeMessage(bool isFirstTime)
{
    if (!mRecordWindow) return;
    if (!isFirstTime) {
        mRecordWindow->setMessage(sead::SafeString("T_Message_01"));
    } else {
        mRecordWindow->setMessage(sead::SafeString("T_Message_00"));
    }
    mRecordWindow->requestIn();
}

void StaffCreditMgr::startRights()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (staffCredit) staffCredit->mAreRightsWanted = true;
}

void StaffCreditMgr::closeStaffCredit()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (!staffCredit) return;
    staffCredit->requestClose();
}

void StaffCreditMgr::openPlayRecord()
{
    PlayRecord* recordCount = mRecordCount;
    if (!recordCount) return;
    recordCount->requestIn();
}

// False while the save file is busy or the console goes to sleep: ask again.
bool SaveMgr::setHardModeUnlocked(bool isUnlocked)
{
    if (mThread && mIsMounted && !mFile->mIsInactive) {
        if (sSleepMgr->mState != cSleepState_None || (u32)mState > 1) return false;
        mSaveData.mIsHardModeUnlocked = isUnlocked;
        s32 commonChecksum = mSaveData.mCommonChecksum;
        s32 newChecksum = calcCrc32(&mSaveData.mVersion, 0x1FC);
        mSaveData.mCommonChecksum = newChecksum;
        if (newChecksum != commonChecksum) {
            mState = cSaveState_SaveCommon;
            return true;
        }
    }
    return true;
}

void SoundMgr::forcePlayBgmNow(const sead::SafeString& name)
{
    mBgmMgr->playNow_00293D10(name);
    mEnvSoundMgr->onBgmPlayed();
}

bool StaffCreditMgr::isPlayRecordOfHardMode()
{
    PlayRecord* recordCount = mRecordCount;
    if (recordCount) recordCount = (PlayRecord*)recordCount->mIsHardMode;
    return (s32)recordCount;
}

bool StaffCreditMgr::isMessageClosed()
{
    PlayRecordWindow* recordWindow = mRecordWindow;
    return recordWindow && ((u8)recordWindow->mState != 0 || (u8)recordWindow->mNextState != 0) ? 0 : 1;
}

bool StaffCreditMgr::isStaffCreditClosed()
{
    StaffCredit* staffCredit = mStaffCredit;
    return staffCredit && ((u8)staffCredit->mState != 0 || (u8)staffCredit->mNextState != 0) ? 0 : 1;
}

bool StaffCreditMgr::areNamesDone()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (!staffCredit) return true;
    return staffCredit->areNamesDone();
}

bool StaffCreditMgr::isPlayRecordDone()
{
    PlayRecord* recordCount = mRecordCount;
    return recordCount ? recordCount->mIsDone : 1;
}

bool StaffCredit::areNamesDone()
{
    return (u8)mStateMachine.mState == cState_Interval && mTimer == 0 && mCreditIndex >= 0x2F ? 1 : 0;
}
