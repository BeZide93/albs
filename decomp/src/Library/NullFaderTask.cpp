#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/NullFaderTaskTypes.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void NullFaderTask::attachDrawImpl()
{

}

void NullFaderTask::detachDrawImpl()
{

}

sead::MethodTreeNode* NullFaderTask::getMethodTreeNode(s32 methodType)
{
    return NULL;
}

void NullFaderTask::pauseDraw(bool isPaused)
{

}

NullFaderTask::NullFaderTask(sead::TaskConstructArg* arg)
    : sead::FaderTaskBase(arg, "NullFaderTask")
{
    mFadeOutEnd = 0;
    mWaitEnd = 0;
    mFadeInEnd = 0;
}

NullFaderTask::~NullFaderTask()
{

}
