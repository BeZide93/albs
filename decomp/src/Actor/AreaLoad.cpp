#include "Actor/AreaLoad.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/MapMgr.hpp"
#include "Resource/BackgroundLoadCallback.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/BackgroundLoadState.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void AreaLoad::onPlayerTouch()
{
    if (!sPlayerMgr->canLeave() || mLocation.mCourse == (Course)-1) return;
    sStageMgr->preloadArchive(&mLocation);
}

AreaLoad::~AreaLoad()
{

}

bool StageMgr::preloadArchive(StageLocation* location)
{
    BackgroundLoadRequest request;
    s32 isLoaded;
    if ((u32)mStageFrame >= 3) {
        BackgroundLoadThread* loadThread = sSceneMgr->mLoadThread;
        if (loadThread->mLoadState == cBackgroundLoadState_Idle) {
            if (mPreloadedArchive) {
                if (mPreloadedLocation.mCourse == location->mCourse && mPreloadedLocation.mStage == location->mStage) {
                    isLoaded = 1;
                    return isLoaded;
                }
                mPreloadedArchive = NULL;
            }
            mPreloadedLocation = *location;
            request.mLoadArg.mInstanceHeap = NULL;
            new (&request) sead::SafeString((const char*)data_006C57E0);
            request.mLoadArg.mLoadDataHeap = NULL;
            request.mLoadArg.mInstanceAlignment = 32;
            request.mLoadArg.mLoadDataAlignment = 0;
            request.mLoadArg.mLoadDataBuffer = NULL;
            request.mLoadArg.mLoadDataBufferSize = 0;
            request.mLoadArg.mFactory = NULL;
            request.mLoadArg.mDevice = NULL;
            request.mLoadArg.mDivSize = 0;
            new (&request.mLoadArg.mFolder) sead::SafeString("World");
            request.mLoadArg.mLevel = 7;
            request.mLoadArg.mArchive = 4;
            request.mLoadArg.unk36 = 0;
            request.mLoadArg.mCopiesData = false;
            request.mLoadArg.mIsUnlisted = false;
            request.mCallback = NULL;
            mArchivePath.format("Archive/%s.szs", sMapMgr->getStageInfo(location->mCourse, location->mStage)->mName.cstr());
            request.mCallback = (BackgroundLoadCallback*)&mLoadDelegate;
            request.mLoadArg.mPath.mStringTop = mArchivePath.mStringTop;
            loadThread->request(&request);
            return true;
        }
        if (mPreloadedLocation.mCourse != location->mCourse || mPreloadedLocation.mStage != location->mStage) sGameResourceMgr->mIsCancelRequested = true;
    }
    isLoaded = 0;
    return isLoaded;
}

sead::SafeString* AreaLoad::getEventPlayerName()
{
    return &sEmptyString;
}
