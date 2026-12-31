#include "Scene/TaskStaffrollParts.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StaffrollPicture.hpp"
#include "Scene/StaffrollShadowLinksDisposer.hpp"
#include "Scene/StaffrollStage.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStaffroll.hpp"
#include "Scene/TaskStaffrollCalcDelegate.hpp"
#include "Scene/TaskStaffrollStates.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u16 data_006A4BA4[];
extern u8 data_006D7118[];
extern u8 data_006EF69C[];

void TaskStaffroll::calcScene()
{
    TaskMainGame::calcScene();
    sSceneMgr->setBottomClearing(true);
    mCameraAnimPlayer->calc();
    mStateMachine.execute();
    StaffrollPicture* picture = mPicture;
    picture->calc();
}

void TaskStaffroll::exitScene()
{
    mCameraAnimPlayer->stop();
    sStaffCreditMgr->unload();
    u8* rendererFlags = &sWorldRenderer->mFlags;
    *rendererFlags &= ~1;
    u8* skipFlags = &sWorldRenderer->mListSkipFlags;
    *skipFlags &= ~1;
    u8* rendererFlags2 = &sWorldRenderer->mFlags;
    *rendererFlags2 &= ~2;
    sSceneMgr->setClearing(true);
    TaskMainGame::exitScene();
}

void TaskStaffroll::enterScene()
{
    TaskMainGame::enterScene();
    sEventMgr->addReceiver(&mEventReceiver);
    sSleepMgr->endScenePreparation();
    mStateMachine.change(cState_Wait);
}

void TaskStaffroll::prepareGame()
{
    s32 eventFlags[32];
    s32 loadArg[20];
    sSleepMgr->startScenePreparation();
    field<s32>(loadArg, 0x8) = 0;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
    field<u8>(loadArg, 0x34) = 7;
    field<u8>(loadArg, 0x36) = 0;
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    new ((void*)((s32)loadArg + 0x3C)) sead::SafeString("Environment/StaffRollCamera.bch");
    field<u8>(loadArg, 0x4C) = 0;
    field<u8>(loadArg, 0x37) = 1;
    field<u8>(loadArg, 0x35) = 0xFF;
    field<u8>(loadArg, 0x38) = 1;
    mCameraAnimResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
    if (!sStaffrollShadowLinks) createStaffrollShadowLinks(NULL);
    StaffrollPicture* picture = new StaffrollPicture();
    mPicture = picture;
    (picture)->setPictureFrame(sStaffrollStages[0].mPictureFrame);
    StaffCreditMgr::createInstance(NULL);
    sStaffCreditMgr->load(0);
    sSaveMgr->load();
    __aeabi_memclr(eventFlags, 128);
    s32 lastFlagNum = getEventFlagIndex(0x2DA) + 1;
    s32 i = 0;
    if (lastFlagNum > 0) {
        do {
            s32 wordIndex = (u32)i >> 5;
            s32 bitIndex = i & 0x1F;
            i++;
            field<s32>(eventFlags, wordIndex * 4) |= lsl(1, bitIndex);
        } while (lastFlagNum > i);
    }
    s32 eventFlagIndex2 = getEventFlagIndex(0xFA);
    field<s32>(eventFlags, ((u32)eventFlagIndex2 >> 5) * 4) = field<s32>(eventFlags, ((u32)eventFlagIndex2 >> 5) * 4) & ~lsl(1, eventFlagIndex2 & 0x1F);
    u32* savedFlags = &sSaveMgr->mFile->mEventFlags[0];
    s32 eventFlagIndex4 = getEventFlagIndex(0x381);
    s32 flagMask = lsl(1, eventFlagIndex4 & 0x1F);
    if ((s32)(savedFlags[((u32)eventFlagIndex4 >> 5)] & flagMask) != 0) field<s32>(eventFlags, ((u32)eventFlagIndex4 >> 5) * 4) |= flagMask;
    s32 eventFlagIndex6 = getEventFlagIndex(0x3E9);
    s32 flagMask2 = lsl(1, eventFlagIndex6 & 0x1F);
    if ((s32)(savedFlags[((u32)eventFlagIndex6 >> 5)] & flagMask2) != 0) {
        s32 flagWord = (s32)eventFlags + ((u32)eventFlagIndex6 >> 5 << 2);
        field<s32>(flagWord, 0x0) = flagMask2 | field<s32>(flagWord, 0x0);
    }
    s32 j = 0;
    do {
        s32 eventFlagIndex8 = getEventFlagIndex(data_006A4BA4[j]);
        j++;
        field<s32>(eventFlags, ((u32)eventFlagIndex8 >> 5) * 4) = field<s32>(eventFlags, ((u32)eventFlagIndex8 >> 5) * 4) | lsl(1, eventFlagIndex8 & 0x1F);
    } while (j < 2);
    memcpy((void*)sEventMgr->mFlags, eventFlags, 128);
}

void TaskStaffroll::executeEnd()
{

}

void TaskStaffroll::executeWait()
{
    if ((s32)mStateMachine.mTimer == 0) sSoundMgr->playBgmNow(sStaffrollBgmName);
    if ((s32)mStateMachine.mTimer >= 0x258 && sStaffCreditMgr->isTitleDone()) mStateMachine.change(cState_Fadein);
}

TaskStaffroll::TaskStaffroll(sead::TaskConstructArg* a1)
    : TaskMainGame(a1, "TaskStaffroll"),
      mCameraAnimResource(NULL),
      mCameraAnimPlayer(new CameraAnimPlayer()),
      mStageIndex(0),
      mNeedsStageChange(false),
      unk148(0)
{
    mStageLocation.mCourse = sStaffrollStages[0].mCourse;
    mStageLocation.mStage = sStaffrollStages[0].mStage;
    mStageLocation.mEntrance = 63;
    mStageLocation.mHasEntrance = true;

    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    TaskStaffrollCalcDelegate* calcDelegate = new (&mEventReceiver.mDefaultDelegate) TaskStaffrollCalcDelegate(this, &TaskStaffroll::onEventCalc);
    mEventReceiver.mDelegate = (EventDelegate*)calcDelegate;

    sSleepMgr->startScenePreparation();
    sSceneMgr->mSceneKind = cSceneKind_Staffroll;
    sSleepMgr->startScenePreparation();

    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TaskStaffroll::enterWait, &TaskStaffroll::executeWait, NULL);
    mStateMachine.registerState(cState_Fadein, "cState_Fadein", &TaskStaffroll::enterFadein, &TaskStaffroll::executeFadein, NULL);
    mStateMachine.registerState(cState_Picture, "cState_Picture", &TaskStaffroll::enterPicture, &TaskStaffroll::executePicture, NULL);
    mStateMachine.registerState(cState_FadeoutWait, "cState_FadeoutWait", NULL, &TaskStaffroll::executeFadeoutWait, NULL);
    mStateMachine.registerState(cState_Fadeout, "cState_Fadeout", &TaskStaffroll::enterFadeout, &TaskStaffroll::executeFadeout, NULL);
    mStateMachine.registerState(cState_Copyright, "cState_Copyright", NULL, &TaskStaffroll::executeCopyright, NULL);
    mStateMachine.registerState(cState_EndWait, "cState_EndWait", NULL, &TaskStaffroll::executeEndWait, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &TaskStaffroll::enterEnd, &TaskStaffroll::executeEnd, NULL);
}

TaskStaffroll::~TaskStaffroll()
{
    if (mEventReceiver.mIsRegistered) {
        sead::ListImpl* list = mEventReceiver.mList;
        if (list) {
            mEventReceiver.mList = NULL;
            mEventReceiver.mListNode.erase();
            list->mCount--;
        }
        mEventReceiver.mIsRegistered = false;
    }
}

void createStaffrollShadowLinks(sead::Heap* heap)
{
    ShadowLinkList* shadowLinkList;
    if (!sStaffrollShadowLinks) {
        void* buffer = operator new[](0x514, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)buffer + 0x504);
        if (iDisposer) new (iDisposer) StaffrollShadowLinksDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sStaffrollShadowLinksDisposer = (StaffrollShadowLinksDisposer*)iDisposer;
        if (!buffer) {
            shadowLinkList = NULL;
        } else {
            shadowLinkList = new (buffer) ShadowLinkList();
            field<s32>(shadowLinkList, 0x0) = (s32)data_006D7118;
        }
        sStaffrollShadowLinks = shadowLinkList;
    }
}

bool StaffCreditMgr::isTitleDone()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (!staffCredit) return true;
    return staffCredit->isTitleDone();
}

bool StaffCredit::isTitleDone()
{
    return (u8)mStateMachine.mState == cState_Title && (u8)mTitle.mState == 0 && (u8)mTitle.mNextState == 0 ? 1 : 0;
}
