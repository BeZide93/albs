#include "Event/GameOverEvent.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Npc/NpcBirdLiftCollectStart.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageEvent.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern f32 data_0069B438;
extern f32 data_0069B43C;
extern s32 data_0069B440;
extern s32 data_0069B444;
extern s32 data_0069B448;
extern s32 data_0069B44C;
extern u8 data_0069B450[];
extern u8 data_0069B458[];
extern s32 sRentalItemIds[9];
extern u8 data_006F7BA8[];

void MiniGameMgr::endByPlayerDown()
{
    end(cMiniGameEnd_PlayerDown);
}

bool hasRentalItem()
{
    s32 itemLevel;
    s32 i = 0;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    for (;;) {
        itemLevel = sPlayerMgr2->getItemLevel(sRentalItemIds[i]);
        if (itemLevel == 1) break;
        i++;
        if (i >= 9) {
            itemLevel = 0;
            break;
        }
    }
    return itemLevel;
}

bool dropRentalItems()
{
    sead::PtrArrayImpl items;
    s32 itemBuffer[18];
    s32 birdParam[177];
    sead::Vector3f position;
    s32 hasDropped;
    s32 v = 0;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 nodeNum = 8;
    items.mPtrNum = 0;
    items.mPtrNumMax = 0;
    items.mPtrs = NULL;
    s32 v2 = (s32)itemBuffer;
    do {
        nodeNum--;
        itemBuffer[v] = (s32)&itemBuffer[v + 1];
        v++;
    } while (nodeNum != 0);
    itemBuffer[8] = 0;
    items.setBuffer(9, &itemBuffer[9]);
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    for (s32 j = 0; j < 9; j++) {
        s32 sRentalItemIds2 = sRentalItemIds[j];
        if (sPlayerMgr2->getItemLevel(sRentalItemIds2) == 1 && items.mPtrNum < items.mPtrNumMax) {
            s32 node = v2;
            if (node != 0) {
                v2 = field<s32>(node, 0x0);
                field<s32>(node, 0x0) = sRentalItemIds2;
            }
            if (items.mPtrNum < items.mPtrNumMax) {
                items.mPtrs[items.mPtrNum] = (void*)node;
                items.mPtrNum++;
            }
        }
    }
    if (items.mPtrNum <= 0) {
        hasDropped = 0;
    } else {
        f32 z = playerPosition->z;
        f32 x = playerPosition->x;
        f32 y = playerPosition->y + 1.0f;
        ((ActorParam*)birdParam)->mAngleY = 0;
        ((ActorParam*)birdParam)->mAngleZ = 0;
        ((ActorParam*)birdParam)->mAngleX = 0;
        ((ActorParam*)birdParam)->mPlacementType = 0;
        ((ActorParam*)birdParam)->mParentId = 0;
        field<s32>(((ActorParam*)birdParam), 0x2C0) = 0;
        ((ActorParam*)birdParam)->reset();
        ((ActorParam*)birdParam)->mProfile = ActorProfile::get(cActorId_NpcBirdLift);
        ((ActorParam*)birdParam)->mScale.x = 1.0f;
        ((ActorParam*)birdParam)->mScale.y = 1.0f;
        ((ActorParam*)birdParam)->mScale.z = 1.0f;
        ((ActorParam*)birdParam)->mPosition.x = x;
        ((ActorParam*)birdParam)->mPosition.y = y;
        ((ActorParam*)birdParam)->mArgs[0] = 1;
        ((ActorParam*)birdParam)->mPosition.z = z;
        sActorMgr->requestSpawn(((ActorParam*)birdParam));
        s32 ptrNum = items.mPtrNum;
        void** ptrs = items.mPtrs;
        void** end = &ptrs[ptrNum];
        s32 angle = 0;
        while (ptrs != end) {
            angle = angle + degToAngle(360.0f / (f32)ptrNum);
            s32 item = field<s32>(*ptrs, 0x0);
            position = *playerPosition;
            spawnDropRentalItem(&position, angle, item);
            ptrs = &ptrs[1];
        }
        hasDropped = 1;
    }
    return hasDropped;
}

void NpcBirdLift::executePreCollectRental()
{

}

bool collectRentalItems()
{
    ActorBase* bird;
    s32 isDone;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    if (actors != end) {
        for (;;) {
            ActorBase** found = sActorMgr2->findNextActor(cActorId_NpcBirdLift, actors);
            if (found == end) goto L24;
            bird = *found;
            if ((u16)bird->mArgs[0] == 1) break;
            actors = &found[1];
            if (actors == end) goto L24;
        }
        if (bird) {
            if (field<u8>(bird, 0x78C) == 2) ((StateMachine<NpcBirdLift>*)((u8*)bird + 0x788))->change(NpcBirdLift::cState_CollectRental);
            isDone = field<u8>(bird, 0x883);
            if (isDone == 0) return isDone;
        }
    }
L24:;
    isDone = 1;
    return isDone;
}

s32 spawnDropRentalItem(sead::Vector3f* position, s32 angle, s16 item)
{
    s32 param[178];
    f32 z = position->z;
    f32 x = position->x + 0.2f;
    f32 y = position->y + 0.2f;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjDropRentalItem);
    ((ActorParam*)param)->mScale.x = 1.0f;
    ((ActorParam*)param)->mScale.y = 1.0f;
    ((ActorParam*)param)->mScale.z = 1.0f;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[0] = item;
    ((ActorParam*)param)->mArgs[1] = 0;
    sActorMgr->requestSpawn(((ActorParam*)param));
    return 0;
}

void PlayerMgr::setRefillsLifeOnEnter(bool refills)
{
    mPlayer->mRefillsLifeOnEnter = refills;
}

void MenuMgr::playGameOverEndAnim()
{
    mGameOver->playEndAnim();
}

ObjFairy* spawnReviveFairy()
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFairy);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mArgs[1] = 3;
    ((ActorParam*)param)->mArgs[3] = -1;
    return (ObjFairy*)sActorMgr->spawn(((ActorParam*)param), 0);
}

bool StageMgr::requestLastEntrance(FaderKind fader)
{
    sMapMgr->clearRemoved();
    return requestChange(&mLastEntrance, fader, false);
}

bool GameOverEvent::updateAction(s32 action)
{
    bool v5;
    u8 fairyStep;
    ObjFairy* fairy;
    MenuMgr* sMenuMgr2 = sMenuMgr;
    switch (action) {
    case 0:
        if (!mCanContinue) return false;
        sMenuMgr2->openItemScreenForGetItem(0);
        dropRentalItems();
        v5 = true;
        break;
    case 1:
        if (!mFairy && mCanContinue) {
            mFairy = spawnReviveFairy();
            mFairyStep = 0;
        }
        fairyStep = mFairyStep;
        if (fairyStep != 0) {
            if (fairyStep == 1 && mCanEndRevival) return true;
            return false;
        }
        fairy = mFairy;
        if (!fairy || !fairy->mIsFlyingAway) return false;
        mFairyStep = 1;
        return false;
    case 2:
        v5 = collectRentalItems();
        if (v5) return true;
        break;
    case 3:
        if (mIsStageChangeRequested || mIsWaitingForChoice) return false;
        sEventMgr->addReceiver(&mEventReceiver);
        mIsWaitingForChoice = true;
        return false;
    case 4: case 5:
        return false;
    case 6:
        sMenuMgr2->endRentItemBack();
        return true;
    case 7:
        sMenuMgr2->playGameOverEndAnim();
        return true;
    default:
        return true;
    }
    return v5;
}

s32 GameOverEvent::evaluateBranch(s32 branchNum, s32 branch)
{
    if (branchNum != 2) return 0;
    return checkBranch(branch);
}

s32 GameOverEvent::checkBranch(s32 branch)
{
    if (branch == 0) {
        if (hasRentalItem()) return 0;
    } else if (branch == 1) {
        if (!sPlayerMgr->hasFairyLeft()) return 0;
    } else if (branch == 3) {
        if (sMenuMgr->isGameOverContinueChosen()) return 0;
        if (!sMenuMgr->isGameOverQuitChosen()) {
            if (!sMenuMgr->isGameOverOpen() && mCanContinue) {
                sMenuMgr->closeMessage();
                sMenuMgr->openGameOver();
            }
            return -1;
        }
        sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader(cFaderKind_Loading);
        FaderBase* faderBase = sead::DynamicCast<FaderBase>(faderTaskBase);
        if (!faderBase) {
            sSceneMgr->saveAndRequestFileSelect();
        } else {
            ((LoadingFader*)faderBase)->setFrames(0x78, 2, 0x1E);
            sSceneMgr->saveAndRequestFileSelect();
            ((LoadingFader*)faderBase)->resetFrames();
        }
    } else {
        if (branch != 4) return 0;
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) return 0;
    }
    return 1;
}

void GameOverEvent::updateStageChange()
{
    s32 destination4[3];
    s32 destination3[3];
    s32 destination2[3];
    s32 destination[3];
    bool isRequested2;
    if (mIsWaitingForChoice) {
        sPlayerMgr->setRefillsLifeOnEnter(true);
        if (!sMenuMgr->isGameOverDungeonChosen()) {
            if (!sMenuMgr->isGameOverHouseChosen()) return;
            ((StageLocation*)destination)->mEntrance = 0;
            ((StageLocation*)destination)->mCourse = cCourse_FieldLight;
            ((StageLocation*)destination)->mStage = 0;
            ((StageLocation*)destination)->mHasEntrance = false;
            switch (sStageMgr->mLocation.mCourse) {
            case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
                if (!sMenuMgr->isGameOverHouseBlackSmith()) {
                    ((StageLocation*)destination)->mEntrance = 1;
                    ((StageLocation*)destination)->mCourse = cCourse_IndoorLight;
                    ((StageLocation*)destination)->mStage = 0;
                    ((StageLocation*)destination)->mHasEntrance = true;
                } else {
                    ((StageLocation*)destination)->mEntrance = 1;
                    ((StageLocation*)destination)->mCourse = cCourse_IndoorDark;
                    ((StageLocation*)destination)->mStage = 3;
                    ((StageLocation*)destination)->mHasEntrance = true;
                }
                break;
            case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
                ((StageLocation*)destination)->mEntrance = 1;
                ((StageLocation*)destination)->mCourse = cCourse_IndoorLight;
                ((StageLocation*)destination)->mHasEntrance = true;
                break;
            }
            bool isRequested = sStageMgr->requestChange(((StageLocation*)destination), cFaderKind_Loading, true);
            mIsStageChangeRequested = isRequested;
            if (!isRequested) return;
        } else {
            StageMgr* sStageMgr2 = sStageMgr;
            Course course = sStageMgr2->mLocation.mCourse;
            if (course == cCourse_DungeonBoss) {
                ((StageLocation*)destination2)->mEntrance = 0;
                ((StageLocation*)destination2)->mCourse = cCourse_DungeonGanon;
                ((StageLocation*)destination2)->mStage = 0;
                ((StageLocation*)destination2)->mHasEntrance = true;
                mIsStageChangeRequested = sStageMgr2->requestChange(((StageLocation*)destination2), cFaderKind_Loading, false);
            } else if (course == cCourse_DungeonDokuro) {
                ((StageLocation*)destination3)->mEntrance = 0;
                ((StageLocation*)destination3)->mCourse = cCourse_DungeonDokuro;
                ((StageLocation*)destination3)->mStage = 0;
                ((StageLocation*)destination3)->mHasEntrance = true;
                mIsStageChangeRequested = sStageMgr2->requestChange(((StageLocation*)destination3), cFaderKind_Loading, false);
            } else {
                if (course != cCourse_DungeonSand && !sMenuMgr->isGameOverInDungeonSand()) {
                    isRequested2 = sStageMgr->requestLastEntrance(cFaderKind_Loading);
                } else {
                    ((StageLocation*)destination4)->mEntrance = 0;
                    ((StageLocation*)destination4)->mStage = 0;
                    ((StageLocation*)destination4)->mCourse = cCourse_DungeonSand;
                    ((StageLocation*)destination4)->mHasEntrance = true;
                    isRequested2 = sStageMgr->requestChange(((StageLocation*)destination4), cFaderKind_Loading, false);
                }
                mIsStageChangeRequested = isRequested2;
            }
            if (!mIsStageChangeRequested) return;
        }
        mIsWaitingForChoice = false;
    }
}

void GameOverEvent::end()
{
    if (sPlayerMgr->getLife() == 0) sPlayerMgr->setItemLevel(5, 0);
    FlowEvent::end();
}

void GameOverEvent::start()
{
    mIsWaitingForChoice = false;
    mIsStageChangeRequested = false;
    mCanContinue = false;
    mCanEndRevival = false;
    mFairy = NULL;
    if (sMiniGameMgr->mKind != cMiniGameKind_None && !sPlayerMgr->hasFairyLeft()) sMiniGameMgr->endByPlayerDown();
    sMenuMgr->cancelItemSelection();
    FlowEvent::start();
}

GameOverEvent::GameOverEvent()
    : MessageEvent(sEmptyString, 0, 0xB, true)
{
    mIsWaitingForChoice = false;
    mIsStageChangeRequested = false;
    mCanContinue = false;
    mCanEndRevival = false;
    mFairy = NULL;
    mFairyStep = 0;
    mBranchDelegate.mOwner = NULL;
    copy<2>((void*)mBranchDelegate.mFunction, (void*)data_0069B450);
    mActionDelegate.mOwner = NULL;
    copy<2>((void*)mActionDelegate.mFunction, (void*)data_0069B458);
    f32 x = data_0069B438;
    f32 x2 = data_0069B43C;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    EventDelegate* eventDelegate = &mEventReceiver.mDefaultDelegate;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (!&mEventReceiver.mDefaultDelegate) {
        eventDelegate = NULL;
    } else {
        eventDelegate->mObject = (ActorBase*)this;
        (f32&)eventDelegate->mFunction = x;
        (f32&)eventDelegate->mAdjust = x2;
        field<s32>(eventDelegate, 0x0) = (s32)data_006F7BA8;
    }
    mEventReceiver.mDelegate = eventDelegate;
    s32 v3 = data_0069B440;
    s32 v2 = data_0069B444;
    mActionDelegate.mOwner = this;
    mActionDelegate.mFunction[0] = v3;
    mActionDelegate.mFunction[1] = v2;
    s32 v5 = data_0069B448;
    s32 v4 = data_0069B44C;
    mBranchDelegate.mOwner = this;
    mBranchDelegate.mFunction[0] = v5;
    mBranchDelegate.mFunction[1] = v4;
    mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    mFlowPlayer.mEventHandler = &mActionDelegate;
}

GameOverEvent::~GameOverEvent()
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

void MenuMgr::openItemScreenForGetItem(u8 kind)
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->openForGetItem(kind);
}

void MenuMgr::openGameOver()
{
    GameOver* gameOver = mGameOver;
    if ((u8)gameOver->mState == 0 && (u8)gameOver->mNextState == 0) gameOver->mNextState = 1;
}

void MenuMgr::endRentItemBack()
{
    mGameOver->mIsRentItemBackDone = true;
}

bool MenuMgr::isGameOverQuitChosen()
{
    s32 v = mGameOver->mResult & 2;
    if (v != 0) v = 1;
    return v;
}

bool MenuMgr::isGameOverOpen()
{
    GameOver* gameOver = mGameOver;
    if ((u8)gameOver->mState != 3 || (u8)gameOver->mNextState != 3 || ((u8)gameOver->mStateMachine.mState == 0xE && !gameOver->mButtonAnim.isPlaying() && !gameOver->mWindowAnim.isPlaying())) return false;
    return true;
}

bool MenuMgr::isGameOverHouseBlackSmith()
{
    s32 v = mGameOver->mResult & 16;
    if (v != 0) v = 1;
    return v;
}

bool MenuMgr::isGameOverContinueChosen()
{
    s32 v = mGameOver->mResult & 1;
    if (v != 0) v = 1;
    return v;
}

bool MenuMgr::isGameOverInDungeonSand()
{
    s32 v = mGameOver->mResult & 32;
    if (v != 0) v = 1;
    return v;
}

bool MenuMgr::isGameOverHouseChosen()
{
    s32 v = mGameOver->mResult & 8;
    if (v != 0) v = 1;
    return v;
}

bool MenuMgr::isGameOverDungeonChosen()
{
    s32 v = mGameOver->mResult & 4;
    if (v != 0) v = 1;
    return v;
}
