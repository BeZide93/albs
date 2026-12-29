#include "Scene/TaskCreators.hpp"

#include "Collision/DynamicMeshTexCoords.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Gfx/TaskRender.hpp"
#include "Input/ControllerMgr.hpp"
#include "Raw.hpp"
#include "Scene/BattleStartFader.hpp"
#include "Scene/BootLoadFaderTypes.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "Scene/FaderNoneTypes.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/LoadingFaderBattleOut.hpp"
#include "Scene/LoadingFaderWhite.hpp"
#include "Scene/MosaicFader.hpp"
#include "Scene/MosaicOutWhiteFader.hpp"
#include "Scene/SimpleFader.hpp"
#include "Scene/SimpleWhiteFader.hpp"
#include "Scene/StageMosaicFader.hpp"
#include "Scene/StageMosaicOutWhiteFader.hpp"
#include "Scene/TaskCircleWipe.hpp"
#include "Scene/TaskCourse.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStaffroll.hpp"
#include "Scene/TaskStage.hpp"
#include "Scene/WipeFader.hpp"
#include "Sound/AudioTask.hpp"
#include "System/DelegateThread.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern u8 data_006D6AA0[];
extern u8 data_006EAB8C[];

DynamicMeshTexCoords::DynamicMeshTexCoords()
{

}

DynamicMeshTriangle::DynamicMeshTriangle()
{

}

sead::TaskBase* createTaskCourse(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskCourse(arg);
}

sead::TaskBase* createTaskRender(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskRender(arg);
}

sead::TaskBase* createTaskMainGame(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskMainGame(arg);
}

sead::TaskBase* createTaskFaderNone(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) FaderNone(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("FaderNone"))->cstr());
}

sead::TaskBase* createTaskStaffroll(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskStaffroll(arg);
}

sead::TaskBase* createTaskFileSelect(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskFileSelect(arg);
}

sead::TaskBase* createTaskPlayRecord(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskPlayRecord(arg);
}

sead::TaskBase* createTaskLoadingFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) LoadingFader(arg);
}

sead::TaskBase* createTaskBootLoadFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) BootLoadFader(arg);
}

sead::TaskBase* createTaskCircleWipe(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskCircleWipe(arg);
}

sead::TaskBase* createTaskFileFormatCheck(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskFileFormatCheck(arg);
}

sead::TaskBase* createTaskLoadingFaderWhite(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) LoadingFaderWhite(arg);
}

sead::TaskBase* createTaskBattleStartFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) BattleStartFader(arg);
}

sead::TaskBase* createTaskMosaicFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) MosaicFader(arg);
}

sead::TaskBase* createTaskCapFaderUraOmote(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) CapFaderUraOmote(arg, "CapFader_UraOmote");
}

sead::TaskBase* createTaskLoadingFaderBattleOut(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) LoadingFaderBattleOut(arg);
}

sead::TaskBase* createTaskWipeFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) WipeFader(arg);
}

sead::TaskBase* createTaskStageMosaicFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) StageMosaicFader(arg);
}

sead::TaskBase* createTaskSimpleBlackFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) SimpleFader(arg, "SimpleBlack");
}

sead::TaskBase* createTaskSimpleWhiteFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    void* p = operator new(0x208, heapArray->mHeaps[heapArray->mPrimaryIndex], 4);
    if (p) {
        new (p) SimpleWhiteFader(arg, "SimpleWhite");
        field<f32>(p, 0x1EC) = 0.9f;
        field<f32>(p, 0x1F0) = 0.9f;
        field<f32>(p, 0x1F4) = 0.9f;
        field<f32>(p, 0x1F8) = 1.0f;
    }
    return (sead::TaskBase*)p;
}

sead::TaskBase* createTaskMosaicOutWhiteFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) MosaicOutWhiteFader(arg);
}

sead::TaskBase* createTaskStageMosaicOutWhiteFader(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) StageMosaicOutWhiteFader(arg);
}

sead::TaskBase* createTaskStage(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) TaskStage(arg);
}

sead::TaskBase* createTaskControllerMgr(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) sead::ControllerMgr(arg);
}

sead::TaskBase* createTaskAudio(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    return new (heapArray->mHeaps[heapArray->mPrimaryIndex], 4) sead::AudioTask(arg);
}
