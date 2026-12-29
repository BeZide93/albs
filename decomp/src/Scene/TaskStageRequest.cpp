#include "Scene/TaskStageRequest.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskStage.hpp"
#include "System/FramebufferState.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

bool TaskStage::requestChange(TaskStage** outTask, s32 fader)
{
    sead::TaskClassId classId;
    sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader((FaderKind)data_00694802[fader]);
    classId.mType = 2;
    classId.mFactory = (s32)&createTaskStage;
    sead::TaskCreateArg taskCreateArg(&classId, NULL);
    taskCreateArg.mFader = faderTaskBase;
    sead::TreeNode* parentNode = mParentNode;
    if (parentNode) parentNode = (sead::TreeNode*)parentNode->mObject;
    taskCreateArg.mOutTask = (sead::TaskBase**)outTask;
    taskCreateArg.mParent = (sead::TaskBase*)parentNode;
    return sead::TaskBase::requestChange(&taskCreateArg);
}
