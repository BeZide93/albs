#include "Scene/TaskScene.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskMgrDestruction.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Everything is calculated and drawn again.
void TaskRender::clearSkipFlags()
{
    sEffectSystem->exitStage();
    mCalcSkipFlags = 0;
    mDrawSkipFlags[0].mBits = 0;
    mDrawSkipFlags[1].mBits = 0;
    mDrawSkipFlags[2].mBits = 0;
}

void GameResourceMgr::popSceneHeap()
{
    popHeaps(1);
}

void TaskScene::calcScene()
{

}

void TaskScene::exitScene()
{

}

void TaskScene::enterScene()
{

}

void TaskScene::prepareScene()
{

}

void TaskScene::calc()
{
    calcScene();
}

void TaskScene::exit()
{
    sTaskRender->clearSkipFlags();
    exitScene();
    sGameResourceMgr->popSceneHeap();
    sSceneMgr->setStereoDisplay(false);
    sSceneMgr->setVSyncsPerFrame(1);
    sSceneMgr->setCanSkipBottom(false);
}

void TaskScene::enter()
{
    enterScene();
}

// Also gives back what the scene's heap has left over.
void TaskScene::prepare()
{
    sGameResourceMgr->resetSceneHeap();
    TaskRender::prepareScene();
    prepareScene();
    adjustHeap(mHeapArray.mPrimaryIndex);
}

TaskScene::TaskScene(sead::TaskConstructArg* arg, const char* name)
    : sead::CalculateTask(arg, name)
{

}

void sead::TaskBase::adjustHeap(s32 index)
{
    sead::CriticalSection* criticalSection = &mTaskMgr->mCriticalSection;
    criticalSection->lock();
    adjustHeapImpl(index, 0);
    criticalSection->unlock();
}

void sead::TaskBase::adjustHeapImpl(s32 index, s32 margin)
{
    void* marginBlock;
    sead::Heap* heap = (u32)sRootHeapNum > (u32)index ? mHeapArray.mHeaps[index] : mHeapArray.mHeaps[0];
    if (heap && mHeapArray.mIsAdjusted[index] != 1) {
        mHeapArray.mIsAdjusted[index] = true;
        if (margin == 0) {
            marginBlock = NULL;
        } else {
            marginBlock = heap->tryAlloc(margin, 4);
        }
        heap->adjust();
        if (marginBlock) heap->free(marginBlock);
    }
}
