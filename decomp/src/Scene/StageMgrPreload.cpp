#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/BackgroundLoadState.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

bool StageMgr::preload(StageLocation* location)
{
    GameLoadArg loadArg;
    s32 isStarted;
    bool isStageScrolling = StageMgr::isScrolling(location);
    if ((isStageScrolling - 1 | mPreloadNum) != 0) {
        isStarted = 0;
    } else {
        f32 x = field<f32>(this, 0x18);
        f32 stage = flt(mLocation.mStage);
        f32 x2 = field<f32>(this, 0x20);
        if (location->mCourse != (Course)-1) {
            s32 stage2 = location->mStage;
            s32 v4 = field<s32>(location, 0x8);
            field<s32>(this, 0x18) = field<s32>(location, 0x0);
            mLocation.mStage = stage2;
            field<s32>(this, 0x20) = v4;
            mNextLocation.mCourse = (Course)255;
            sMapMgr->getStageInfo(mLocation.mCourse, stage2);
        }
        BackgroundLoadThread* loadThread = sSceneMgr->mLoadThread;
        if (loadThread->mLoadState != cBackgroundLoadState_Idle) loadThread->waitUntilIdle();
        ArchiveResource* preloadedArchive = mPreloadedArchive;
        if (!preloadedArchive || mPreloadedLocation.mCourse != mLocation.mCourse || mPreloadedLocation.mStage != mLocation.mStage) {
            loadArg.mInstanceHeap = NULL;
            new (&loadArg) sead::SafeString((const char*)data_006C57E0);
            loadArg.mLoadDataHeap = NULL;
            loadArg.mInstanceAlignment = 32;
            loadArg.mLoadDataAlignment = 0;
            loadArg.mLoadDataBuffer = NULL;
            loadArg.mLoadDataBufferSize = 0;
            loadArg.mFactory = NULL;
            loadArg.mDevice = NULL;
            loadArg.mDivSize = 0;
            new (&loadArg.mFolder) sead::SafeString("World");
            loadArg.mLevel = 7;
            loadArg.mArchive = 4;
            loadArg.unk36 = 0;
            loadArg.mCopiesData = false;
            loadArg.mIsUnlisted = false;
            sead::FormatFixedSafeString<256> path("Archive/%s.szs", sMapMgr->getStageInfo(location->mCourse, location->mStage)->mName.cstr());
            loadArg.mPath.mStringTop = path.mStringTop;
            preloadedArchive = sGameResourceMgr->loadStageArchive(&loadArg, false);
        }
        mPreloadedArchive = sGameResourceMgr->exchangeArchive(4, preloadedArchive);
        field<f32>(this, 0xD8) = x;
        (f32&)mPreloadedLocation.mStage = stage;
        field<f32>(this, 0xE0) = x2;
        sGameResourceMgr->switchStageHeap();
        sActorMgr->cancelRequests();
        mPreloadNum++;
        isStarted = 1;
    }
    return isStarted;
}
