#include "Actor/Object/TagMiniGameTowerStart.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_006A46EC;
extern f32 data_006A46F0;
extern f32 data_006A46F4;
extern f32 data_006A46F8;

void TagMiniGameTowerStart::onEventEnd()
{
    mIsEventRunning = false;
}

void TagMiniGameTowerStart::onEventStart()
{
    mIsEventRunning = true;
}

void TagMiniGameTowerStart::onEventCalc(Event* event)
{
    if (mIsEventWanted) {
        CameraEvent* event2 = mEvent;
        if (event2->requestWithoutCamera(false)) mIsEventWanted = false;
    }
}

void TagMiniGameTowerStart::calc()
{
    u8 step = mStep;
    s32 sMiniGameMgr2 = (s32)sMiniGameMgr;
    if (step == 0) {
        if (mIsEventRunning == 1) {
            mTimer = 0;
            mStep = 1;
            s16 args = mArgs[0];
            if (args == 0) {
                ((MiniGameMgr*)sMiniGameMgr2)->startGame(cMiniGameKind_Tower0, 0x57E3F, 0);
                return;
            }
            if (args == 1) {
                ((MiniGameMgr*)sMiniGameMgr2)->startGame(cMiniGameKind_Tower1, 0x57E3F, 0);
                return;
            }
            if (args != 2) return;
            ((MiniGameMgr*)sMiniGameMgr2)->startGame(cMiniGameKind_Tower2, 0x57E3F, 0);
            return;
        }
    } else if (step == 1 && (field<s32>(sMiniGameMgr2, 0x2B4) & 4) != 0) {
        mEvent->requestEnd(0);
        sMiniGameMgr2 = 1;
        mIsDead = sMiniGameMgr2;
        return;
    }
    mTimer++;
    return;
}

TagMiniGameTowerStart::TagMiniGameTowerStart(ActorParam* param)
    : ActorBase(param)
{
    mEvent = NULL;
    f32 x = data_006A46EC;
    f32 x2 = data_006A46F0;
    mStartDelegate.mOwner = this;
    (f32&)mStartDelegate.mFunction[0] = x;
    (f32&)mStartDelegate.mFunction[1] = x2;
    f32 x3 = data_006A46F4;
    f32 x4 = data_006A46F8;
    mEndDelegate.mOwner = this;
    (f32&)mEndDelegate.mFunction[0] = x3;
    (f32&)mEndDelegate.mFunction[1] = x4;
    mIsEventWanted = false;
    mIsEventRunning = false;
    void* memory = operator new(0x108);
    void* event = memory;
    if (event) {
        new (event) CameraEvent("\203\122\203\215\203\126\203\101\203\200\212\112\216\156\203\103\203\170\203\223\203\147" /* コロシアム開始イベント */, mId, 0, true);
        memory = event;
    }
    mEvent = (CameraEvent*)memory;
    field<s32>(memory, 0x14) = (s32)&mStartDelegate;
    mEvent->mEndCallback = (EventCallback*)&mEndDelegate;
    mFlags |= 2;
    registerEventReceiver();
    mTimer = 0;
    mStep = 0;
    mIsEventWanted = true;
}

TagMiniGameTowerStart::~TagMiniGameTowerStart()
{

}
