#include "Actor/AreaLoad.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrCalcDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Library/CompareText.hpp"
#include "Menu/MapMgr.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern s32 data_006CE278[];

// Once the cutscene is over and no event runs, goes to the stage or scene that comes after it.
void DemoMgr::onEventCalc(Event* event)
{
    s32 location[3];
    if (mIsFinished && !event) {
        StageMgr* sStageMgr2 = sStageMgr;
        bool isLastDemo = isEqual(sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName, "Demo10");
        if (!isLastDemo) {
            if (mNumber == 8) {
                ((StageLocation*)location)->mCourse = cCourse_IndoorLight;
                ((StageLocation*)location)->mStage = (s32)&createTaskStaffroll;
                sSceneMgr->requestScene(*(sead::TaskClassId*)((StageLocation*)location), cFaderKind_Loading);
                mIsFinished = false;
                return;
            }
            if (mIsSkipped && mNumber == 7) {
                mNextCourse = 0;
                mNumber = 4;
                mNextStage = 0x2A;
                mNextEntrance = 0;
                mIsSkipped = false;
            }
            ((StageLocation*)location)->mEntrance = 0;
            ((StageLocation*)location)->mCourse = cCourse_FieldLight;
            ((StageLocation*)location)->mHasEntrance = false;
            s32 entrance = (s16)mNextEntrance;
            s32 course = (s8)mNextCourse;
            s32 stage = (s16)mNextStage;
            ((StageLocation*)location)->mEntrance = entrance;
            ((StageLocation*)location)->mCourse = (Course)course;
            ((StageLocation*)location)->mStage = stage;
            ((StageLocation*)location)->mHasEntrance = (entrance >> 0x1F) + 1;
            if (course != -1) {
                bool isRequested = sStageMgr->requestChange(((StageLocation*)location), (FaderKind)(mNumber == 4 ? 6 : 5), false);
                if (isRequested) {
                    mIsFinished = false;
                    sEventMgr->removeReceiver(&mEventReceiver);
                }
            }
        } else {
            ((StageLocation*)location)->mCourse = cCourse_IndoorLight;
            ((StageLocation*)location)->mStage = (s32)&createTaskFileSelect;
            sSceneMgr->requestScene(*(sead::TaskClassId*)((StageLocation*)location), cFaderKind_Loading);
            mIsFinished = false;
        }
    }
}

static void setRoom(sead::PtrArrayImpl* array, s32 max, void** buffer)
{
    array->mPtrNum = 0;
    array->mPtrNumMax = 0;
    array->mPtrs = NULL;
    array->setBuffer(max, buffer);
}

DemoMgr::DemoMgr()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mHeap(NULL),
      mWaitHeap(NULL),
      mResource(NULL),
      mEventReceiver(DemoMgrCalcDelegate(this, &DemoMgr::onEventCalc)),
      mName(""),
      mActorLightStart(0.0f, 0.0f, 0.0f),
      mActorLightEnd(0.0f, 0.0f, 0.0f),
      mActorLightFrameNum(0),
      mActorLightFrame(0),
      mIsActorLightFading(false),
      mState(2),
      mOffset(),
      mTotalFrame(0),
      mFrame(0),
      mActorNum(0),
      mPropNum(0),
      mPaintingNum(0),
      mNextCourse(-1),
      mNextStage(-1),
      mNextEntrance(-1),
      mMessageFrame(-1),
      mForceCullingFrame(2),
      mNumber(0),
      mMessageState(2),
      mIsPaused(false),
      mIsFinished(false),
      mIsSkipped(false),
      mIsScreenFading(false),
      mScreenColor(0.0f, 0.0f, 0.0f, 0.0f)
{
    // Link's painting is of a class of its own.
    *(const void**)&mLinkPainting = data_006CE278;
    unk16C0 = -1;

    setRoom(&mCommands, 512, mCommandBuffer);
    setRoom(&mWaitCommands, 40, mWaitCommandBuffer);

    mFogFade.mFrameNum = -1;
    mFogFade.mFrame = -1;
    (u32&)mFogFade.mStart = 0;
    (u32&)mFogFade.mEnd = 0;
    mFogFade.mIsActive = false;

    for (s32 i = 0; i < 16; i++) mActors[i] = NULL;
    for (s32 i = 0; i < 4; i++) mPaintings[i] = NULL;
}

DemoMgr::~DemoMgr()
{
}
