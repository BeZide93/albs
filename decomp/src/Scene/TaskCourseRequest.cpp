#include "Scene/TaskCourseRequest.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/TaskCourse.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskStage.hpp"
#include "Scene/TaskStageRequest.hpp"
#include "System/FramebufferState.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

bool TaskCourse::requestStage(s32 fader)
{
    TaskStage* stage = mStage;
    if (!stage) return false;
    return stage->requestChange(&mStage, fader);
}

bool TaskCourse::requestCourse(TaskCourse** outTask, s32 fader)
{
    sead::TaskClassId classId;
    sead::FaderTaskBase* faderTask = sFaderMgr->startFader((FaderKind)data_00694802[fader]);
    classId.mType = 2;
    classId.mFactory = (s32)&createTaskCourse;
    sead::TaskCreateArg arg(&classId, NULL);
    arg.mFader = faderTask;
    sead::TreeNode* parentNode = mParentNode;
    if (parentNode) parentNode = (sead::TreeNode*)parentNode->mObject;
    arg.mOutTask = (sead::TaskBase**)outTask;
    arg.mParent = (sead::TaskBase*)parentNode;
    return requestChange(&arg);
}
