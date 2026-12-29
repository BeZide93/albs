#include "Scene/TaskFileFormatCheckStates.hpp"

#include "Layout/FileFormatLayoutMgr.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Types.hpp"

void TaskFileFormatCheck::executePrepared()
{
    if (!sFileFormatLayoutMgr->isMessageDone()) return;
    sFileFormatLayoutMgr->close();
    sSceneMgr->requestFileSelect();
}

void TaskFileFormatCheck::executeDeleteEnd()
{
    if (!sFileFormatLayoutMgr->isMessageDone()) return;
    sFileFormatLayoutMgr->close();
    sSceneMgr->requestFileSelect();
}

void TaskFileFormatCheck::executePreparing()
{
    sFileFormatLayoutMgr->showSaveIcon();
    if ((u32)sSaveMgr->mState <= 1 && sFileFormatLayoutMgr->isMessageDone()) mStateMachine.change(cState_Prepared);
}

void TaskFileFormatCheck::executeDeleteStart()
{
    sFileFormatLayoutMgr->showSaveIcon();
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if ((u32)sSaveMgr2->mState <= 1 && sSaveMgr2->requestFormat()) mStateMachine.change(cState_Deleting);
}

void TaskFileFormatCheck::enterConfirm()
{
    sFileFormatLayoutMgr->clearChoice();
    sFileFormatLayoutMgr->showConfirm();
}

void TaskFileFormatCheck::enterDeleted()
{
    sFileFormatLayoutMgr->hideSaveIcon();
}

void TaskFileFormatCheck::enterDeleting()
{

}

void TaskFileFormatCheck::enterPrepared()
{
    sFileFormatLayoutMgr->showPrepared();
    sFileFormatLayoutMgr->hideSaveIcon();
}

void TaskFileFormatCheck::enterDeleteEnd()
{
    sFileFormatLayoutMgr->showFormatted();
}

void TaskFileFormatCheck::enterPreparing()
{
    sFileFormatLayoutMgr->showPreparing();
}

void TaskFileFormatCheck::enterDeleteStart()
{
    sFileFormatLayoutMgr->clearChoice();
    sFileFormatLayoutMgr->showFormatting();
}

void TaskFileFormatCheck::executeAsk()
{
    if (sFileFormatLayoutMgr->isMessageDone()) {
        if (sFileFormatLayoutMgr->getChoice() == 0) {
            mStateMachine.change(cState_Confirm);
        } else if (sFileFormatLayoutMgr->getChoice() == 1) {
            sSceneMgr->requestFileSelect();
        }
    }
}
