#include "Actor/Npc/NpcGameTreasureBaseParts.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameTreasureBase.hpp"
#include "Actor/Npc/NpcGameTreasureStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/NpcGameTreasureEmptyEvent.hpp"
#include "Gfx/Shadow.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern f32 data_0069F4FC;
extern f32 data_0069F500;
extern f32 data_0069F504;
extern f32 data_0069F508;
extern f32 data_0069F50C;
extern f32 data_0069F510;
extern f32 data_0069F514;
extern f32 data_0069F518;
extern s32 data_0069F51C;
extern s32 data_0069F520;
extern f32 data_0069F524;
extern f32 data_0069F528;
extern f32 data_0069F52C;
extern f32 data_0069F530;
extern f32 data_0069F534;
extern f32 data_0069F538;
extern f32 data_0069F53C;
extern f32 data_0069F540;
extern f32 data_0069F544;
extern f32 data_0069F548;
extern f32 data_0069F54C;
extern f32 data_0069F550;
extern f32 data_0069F554;
extern f32 data_0069F558;
extern f32 data_0069F55C;
extern f32 data_0069F560;
extern f32 data_0069F564;
extern f32 data_0069F568;
extern f32 data_0069F56C;
extern f32 data_0069F570;
extern f32 data_0069F574;
extern f32 data_0069F578;
extern f32 data_0069F57C;
extern f32 data_0069F580;
extern s32 data_0069F584;
extern s32 data_0069F588;
extern s32 data_0069F58C;
extern s32 data_0069F590;
extern s32 data_0069F594;
extern s32 data_0069F598;
extern s32 data_0069F59C;
extern s32 data_0069F5A0;
extern s32 data_0069F5A4;
extern s32 data_0069F5A8;

void NpcGameTreasureBase::onRoomLeave(s32 kind, s32 roomParity)
{
    ActorBase::onRoomLeave(kind, roomParity);
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    sMiniGameMgr2->mFlags &= ~8;
}

bool NpcGameTreasureBase::updateTalkAction(s32 action)
{
    if (action != 0) return TalkActor::updateTalkAction(action);
    s8 state = mGameStateMachine.mState;
    if (state == 0) {
        mCountTimer.mDuration = 0x14;
        mCountTimer.mRate = 0.05f;
        mCountTimer.mTime = 0;
        mGameStateMachine.change(1);
    } else if (state == 2) {
        mGameStateMachine.change(0);
        return true;
    }
    return false;
}

void NpcGameTreasureBase::init()
{
    s32 param[178];
    f32 x;
    NpcBase::init();
    createItems();
    updateItems();
    PadMgr* sPadMgr2 = sPadMgr;
    if (mItems.mPtrNum == 2) {
        if ((s32)(sPadMgr2->mRandom.getU32() & 1) != 0) {
            s32 ptrNum = mItems.mPtrNum;
            if (ptrNum != 0 && (u32)ptrNum > 1) {
                void** ptrs = mItems.mPtrs;
                void* item = ptrs[1];
                ptrs[1] = *ptrs;
                *mItems.mPtrs = item;
            }
        }
    } else {
        shufflePtrArray(&mItems, &sPadMgr2->mRandom);
    }
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MojTreasureBoxS);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mAngleY = 0;
    MapMgr* sMapMgr2 = sMapMgr;
    if ((sMapMgr2->hasRails() ^ 1) == 0) {
        sead::PtrArrayImpl* rails = sMapMgr2->getRails();
        if (rails->mPtrNum != 0) {
            void* rail = *rails->mPtrs;
            if (rail) {
                s32 itemNum = mItems.mPtrNum;
                for (s32 i = 0; i < itemNum; i++) {
                    s32 pointNum = field<s32>(rail, 0x20);
                    if (pointNum > i) {
                        s32 points = field<s32>(rail, 0x28);
                        if (points != 0 && (u32)pointNum > (u32)i) {
                            s32 point = field<s32>(points, i * 4);
                            if (point != 0) {
                                f32 pointX = field<f32>(point, 0x18);
                                f32 pointY = field<f32>(point, 0x1C);
                                ((ActorParam*)param)->mPosition.z = field<f32>(point, 0x20);
                                ((ActorParam*)param)->mPosition.x = pointX;
                                ((ActorParam*)param)->mPosition.y = pointY;
                                ((ActorParam*)param)->mArgs[0] = i;
                                sActorMgr->requestSpawn(((ActorParam*)param));
                            }
                        }
                    }
                }
            }
        }
    }
    Shadow* shadow = mShadow;
    if (shadow) shadow->setVisible(true);
}

void NpcGameTreasureBase::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mGameStateMachine.execute();
    updateModel();
}

void NpcGameTreasureBase::createItems()
{

}

void NpcGameTreasureBase::startGame()
{

}

void NpcGameTreasureBase::updateItems()
{

}

void NpcGameTreasureBase::executeEmptyEvent()
{

}

void NpcGameTreasureBase::executeCountFinish()
{

}

void NpcGameTreasureBase::executeFinishEvent()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2->mWaiting.mCount > 0 || sEventMgr2->mSuspended.mCount > 0) return;
    mGameStateMachine.change(0);
}

void NpcGameTreasureBase::executeWaitCounting()
{
    u32 time = mCountTimer.mTime;
    if (time < mCountTimer.mDuration) {
        mCountTimer.mTime = (s32)time + 1;
        return;
    }
    mGameStateMachine.change(2);
}

void NpcGameTreasureBase::onEventCalc(Event* event)
{
    TalkActor::onEventCalc(event);
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (sMiniGameMgr2->mKind == cMiniGameKind_Treasure && sMiniGameMgr2->mTreasureNumMax <= sMiniGameMgr2->mTreasureNum) {
        s8 state = mGameStateMachine.mState;
        if (state == 0) {
            if (sEventMgr->request(&mEvent, false)) mGameStateMachine.change(3);
        } else if (state == 3 && startEndTalk()) {
            mGameStateMachine.change(4);
        }
    }
}

bool NpcGameTreasureBase::startEndTalk()
{
    return true;
}

void NpcGameTreasureBase::exitFinishEvent(s32 next)
{
    sMiniGameMgr->finish();
}

void NpcGameTreasureBase::enterFinishEvent()
{

}

void NpcGameTreasureBase::enterWaitCounting()
{
    startGame();
    updateItems();
    PadMgr* sPadMgr2 = sPadMgr;
    if (mItems.mPtrNum != 2) {
        shufflePtrArray(&mItems, &sPadMgr2->mRandom);
        return;
    }
    if ((s32)(sPadMgr2->mRandom.getU32() & 1) != 0) {
        s32 ptrNum = mItems.mPtrNum;
        if (ptrNum != 0 && (u32)ptrNum > 1) {
            void** ptrs = mItems.mPtrs;
            void* item = ptrs[1];
            ptrs[1] = *ptrs;
            *mItems.mPtrs = item;
        }
    }
}

void NpcGameTreasureBase::executeIdle()
{

}

NpcGameTreasureBase::NpcGameTreasureBase(ActorParam* param)
    : NpcGameTreasureStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mEvent((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("\214\251\202\271\202\321\202\347\202\251\202\265\227\160\213\363\203\103\203\170\203\223\203\147" /* 見せびらかし用空イベント */), 0, true)
{
    s32 animTable[1];
    s32 b6c[1];
    mGameStateMachine.mOwner = NULL;
    mGameStateMachine.mEnter = NULL;
    mGameStateMachine.mExecute = NULL;
    mGameStateMachine.mExit = NULL;
    mItems.mPtrNum = 0;
    mItems.mPtrNumMax = 0;
    mItems.mPtrs = NULL;
    mEvent.mTimer = 0;
    mCountTimer.mTime = 0;
    mCountTimer.mDuration = 0;
    mCountTimer.mRate = 1.0f;
    field<s32>(animTable, 0x0) = (s32)sNpcGameTreasureAnimTable;
    initAnim(3, 0, "\225\363\224\240\211\256" /* 宝箱屋 */, (NpcAnimEntry*)field<s32>(animTable, 0x0));
    mMoveKind = cNpcMoveKind_Stand;
    field<u8>(animTable, 0x0) = 5;
    mStateMachine.initialize(this, *(u8*)animTable);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Wait");
    f32 x13 = data_0069F504;
    f32 x14 = data_0069F508;
    f32 x15 = data_0069F4FC;
    f32 x16 = data_0069F500;
    f32 x17 = data_0069F50C;
    f32 x18 = data_0069F510;
    field<u8>(b6c, 0x0) = 0;
    StateMachine<NpcGameTreasureStateBase>::Enter* enter = mStateMachine.mEnter;
    field<f32>(enter, 0x0) = x15;
    field<f32>(enter, 0x4) = x16;
    StateMachine<NpcGameTreasureStateBase>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x13;
    field<f32>(execute, 0x4) = x14;
    StateMachine<NpcGameTreasureStateBase>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x17;
    field<f32>(exit, 0x4) = x18;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_Walk");
    f32 x23 = data_0069F514;
    f32 x24 = data_0069F518;
    s32 v9 = data_0069F51C;
    s32 v10 = data_0069F520;
    field<u8>(b6c, 0x0) = 1;
    StateMachine<NpcGameTreasureStateBase>::Enter* enter2 = mStateMachine.mEnter;
    field<f32>(enter2, 0x8) = x23;
    field<f32>(enter2, 0xC) = x24;
    StateMachine<NpcGameTreasureStateBase>::Execute* execute2 = mStateMachine.mExecute;
    field<s32>(execute2, 0x8) = v9;
    field<s32>(execute2, 0xC) = v10;
    StateMachine<NpcGameTreasureStateBase>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x17;
    field<f32>(exit2, 0xC) = x18;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_Event");
    f32 x29 = data_0069F524;
    f32 x30 = data_0069F528;
    f32 x31 = data_0069F52C;
    f32 x32 = data_0069F530;
    field<u8>(b6c, 0x0) = 2;
    StateMachine<NpcGameTreasureStateBase>::Enter* enter3 = mStateMachine.mEnter;
    field<f32>(enter3, 0x10) = x29;
    field<f32>(enter3, 0x14) = x30;
    StateMachine<NpcGameTreasureStateBase>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x31;
    field<f32>(execute3, 0x14) = x32;
    StateMachine<NpcGameTreasureStateBase>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x17;
    field<f32>(exit3, 0x14) = x18;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_EventEnd");
    f32 x37 = data_0069F534;
    f32 x38 = data_0069F538;
    f32 x39 = data_0069F53C;
    f32 x40 = data_0069F540;
    f32 x41 = data_0069F544;
    f32 x42 = data_0069F548;
    field<u8>(b6c, 0x0) = 3;
    StateMachine<NpcGameTreasureStateBase>::Enter* enter4 = mStateMachine.mEnter;
    field<f32>(enter4, 0x18) = x37;
    field<f32>(enter4, 0x1C) = x38;
    StateMachine<NpcGameTreasureStateBase>::Execute* execute4 = mStateMachine.mExecute;
    field<f32>(execute4, 0x18) = x39;
    field<f32>(execute4, 0x1C) = x40;
    StateMachine<NpcGameTreasureStateBase>::Exit* exit4 = mStateMachine.mExit;
    field<f32>(exit4, 0x18) = x41;
    field<f32>(exit4, 0x1C) = x42;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_Hide");
    f32 x47 = data_0069F54C;
    f32 x48 = data_0069F550;
    f32 x49 = data_0069F554;
    f32 x50 = data_0069F558;
    f32 x51 = data_0069F55C;
    f32 x52 = data_0069F560;
    field<u8>(b6c, 0x0) = 4;
    StateMachine<NpcGameTreasureStateBase>::Enter* enter5 = mStateMachine.mEnter;
    field<f32>(enter5, 0x20) = x47;
    field<f32>(enter5, 0x24) = x48;
    StateMachine<NpcGameTreasureStateBase>::Execute* execute5 = mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x49;
    field<f32>(execute5, 0x24) = x50;
    StateMachine<NpcGameTreasureStateBase>::Exit* exit5 = mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x51;
    field<f32>(exit5, 0x24) = x52;
    changeState(mFirstState, 0);
    field<u8>(b6c, 0x0) = 5;
    ((StateMachine<NpcGameTreasureStateBase>*)&mGameStateMachine)->initialize(this, *(u8*)b6c);
    ((StateMachineBase*)&mGameStateMachine)->setName(0, "cState_Idle");
    f32 x65 = data_0069F564;
    f32 x66 = data_0069F568;
    f32 x67 = data_0069F56C;
    f32 x68 = data_0069F570;
    f32 x69 = data_0069F50C;
    f32 x70 = data_0069F510;
    field<u8>(b6c, 0x0) = 0;
    StateMachine<NpcGameTreasureBase>::Enter* enter6 = mGameStateMachine.mEnter;
    field<f32>(enter6, 0x0) = x65;
    field<f32>(enter6, 0x4) = x66;
    StateMachine<NpcGameTreasureBase>::Execute* execute6 = mGameStateMachine.mExecute;
    field<f32>(execute6, 0x0) = x67;
    field<f32>(execute6, 0x4) = x68;
    StateMachine<NpcGameTreasureBase>::Exit* exit6 = mGameStateMachine.mExit;
    field<f32>(exit6, 0x0) = x69;
    field<f32>(exit6, 0x4) = x70;
    ((StateMachineBase*)&mGameStateMachine)->setName(1, "cState_WaitCounting");
    f32 x75 = data_0069F574;
    f32 x76 = data_0069F578;
    f32 x77 = data_0069F57C;
    f32 x78 = data_0069F580;
    field<u8>(b6c, 0x0) = 1;
    StateMachine<NpcGameTreasureBase>::Enter* enter7 = mGameStateMachine.mEnter;
    field<f32>(enter7, 0x8) = x75;
    field<f32>(enter7, 0xC) = x76;
    StateMachine<NpcGameTreasureBase>::Execute* execute7 = mGameStateMachine.mExecute;
    field<f32>(execute7, 0x8) = x77;
    field<f32>(execute7, 0xC) = x78;
    StateMachine<NpcGameTreasureBase>::Exit* exit7 = mGameStateMachine.mExit;
    field<f32>(exit7, 0x8) = x69;
    field<f32>(exit7, 0xC) = x70;
    ((StateMachineBase*)&mGameStateMachine)->setName(2, "cState_CountFinish");
    f32 x83 = data_0069F564;
    f32 x84 = data_0069F568;
    s32 v27 = data_0069F584;
    s32 v28 = data_0069F588;
    field<u8>(b6c, 0x0) = 2;
    StateMachine<NpcGameTreasureBase>::Enter* enter8 = mGameStateMachine.mEnter;
    field<f32>(enter8, 0x10) = x83;
    field<f32>(enter8, 0x14) = x84;
    StateMachine<NpcGameTreasureBase>::Execute* execute8 = mGameStateMachine.mExecute;
    field<s32>(execute8, 0x10) = v27;
    field<s32>(execute8, 0x14) = v28;
    StateMachine<NpcGameTreasureBase>::Exit* exit8 = mGameStateMachine.mExit;
    field<f32>(exit8, 0x10) = x69;
    field<f32>(exit8, 0x14) = x70;
    ((StateMachineBase*)&mGameStateMachine)->setName(3, "cState_EmptyEvent");
    s32 v31 = data_0069F58C;
    s32 v32 = data_0069F590;
    field<u8>(b6c, 0x0) = 3;
    StateMachine<NpcGameTreasureBase>::Enter* enter9 = mGameStateMachine.mEnter;
    field<f32>(enter9, 0x18) = x83;
    field<f32>(enter9, 0x1C) = x84;
    StateMachine<NpcGameTreasureBase>::Execute* execute9 = mGameStateMachine.mExecute;
    field<s32>(execute9, 0x18) = v31;
    field<s32>(execute9, 0x1C) = v32;
    StateMachine<NpcGameTreasureBase>::Exit* exit9 = mGameStateMachine.mExit;
    field<f32>(exit9, 0x18) = x69;
    field<f32>(exit9, 0x1C) = x70;
    ((StateMachineBase*)&mGameStateMachine)->setName(4, "cState_FinishEvent");
    s32 v35 = data_0069F59C;
    s32 v36 = data_0069F5A0;
    s32 v37 = data_0069F5A4;
    s32 v38 = data_0069F5A8;
    s32 v40 = data_0069F594;
    s32 v39 = data_0069F598;
    field<u8>(b6c, 0x0) = 4;
    StateMachine<NpcGameTreasureBase>::Enter* enter10 = mGameStateMachine.mEnter;
    field<s32>(enter10, 0x20) = v40;
    field<s32>(enter10, 0x24) = v39;
    StateMachine<NpcGameTreasureBase>::Execute* execute10 = mGameStateMachine.mExecute;
    field<s32>(execute10, 0x20) = v35;
    field<s32>(execute10, 0x24) = v36;
    StateMachine<NpcGameTreasureBase>::Exit* exit10 = mGameStateMachine.mExit;
    field<s32>(exit10, 0x20) = v37;
    field<s32>(exit10, 0x24) = v38;
    mGameStateMachine.change(0);
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    sMiniGameMgr2->mFlags |= 8;
    returnToStart();
    updateModel();
}

NpcGameTreasureBase::~NpcGameTreasureBase()
{

}

// Puts the elements in a random order.
void shufflePtrArray(sead::PtrArrayImpl* array, sead::Random* random)
{
    s32 ptrNum = array->mPtrNum;
    while (ptrNum > 1) {
        u32 other = random->getU32(ptrNum);
        void** ptrs = array->mPtrs;
        ptrNum--;
        void* last = ptrs[ptrNum];
        ptrs[ptrNum] = ptrs[other];
        array->mPtrs[other] = last;
    }
}

void NpcGameTreasureBase::returnToStart()
{
    mMoveKind = cNpcMoveKind_Stand;
    mPrevPosition = mStartPosition;
    f32 x = mStartPosition.x;
    f32 y = mStartPosition.y;
    mPosition.z = mStartPosition.z;
    mPosition.x = x;
    mPosition.y = y;
}
