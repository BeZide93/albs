#include "Actor/Object/MojLightHole.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Event/Event.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MojLightHole::enterWait()
{

}

void MojLightHole::enterLight()
{

}

void MojLightHole::onEventCalc(Event* event)
{
    if (mFlagNums[0] != 0 && isFlagOn(0)) {
        s8 state = mStateMachine.mState;
        if (state != 1) {
            if (state != -1) {
                StateMachine<MojLightHole>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 v = field<s32>(exit, state * 8 + 0x4);
                    if ((v & 1) == 0 || v == 0) goto L22;
                }
                (mStateMachine.mOwner->*exit[state])(1);
            }
        L22:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 state2 = (u8)mStateMachine.mState;
            mStateMachine.mState = 1;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = state2;
            if (events) {
                const char* p = ((u32)field<s32>(this, 0x414) > 1 ? (sead::SafeString*)(field<s32>(this, 0x418) + 0x24) : (sead::SafeString*)field<s32>(this, 0x418))->cstr();
                mStateMachine.mEvents->start(p);
            }
            s8 state3 = mStateMachine.mState;
            StateMachine<MojLightHole>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, state3 * 8) == 0) {
                s32 v6 = field<s32>(enter, state3 * 8 + 0x4);
                if ((v6 & 1) == 0 || v6 == 0) return;
            }
            (mStateMachine.mOwner->*enter[state3])();
        }
    }
}

void MojLightHole::calc()
{

}

void MojLightHole::executeWait()
{

}

MojLightHole::MojLightHole(ActorParam* param)
    : Actor(param)
{
    s32 b50[10];
    field<s32>(b50, 0x24) = (s32)&mStateMachine;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojLightHole::enterWait, &MojLightHole::executeWait, NULL);
    mStateMachine.registerState(cState_Light, "cState_Light", &MojLightHole::enterLight, &MojLightHole::executeLight, NULL);
    if (!isFlagOn(0)) {
        ((StateMachine<MojLightHole>*)field<s32>(b50, 0x24))->change(cState_Wait);
    } else {
        ((StateMachine<MojLightHole>*)field<s32>(b50, 0x24))->change(cState_Light);
    }
    new (b50) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(b50, 0xC) = (s32)&mPosition;
    s16 kind = mArgs[0];
    if (kind == 0) {
        field<s32>(b50, 0x18) = 0;
    } else if (kind == 1) {
        field<s32>(b50, 0x18) = 1;
    }
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b50, NULL);
    registerEventReceiver();
}

MojLightHole::~MojLightHole()
{

}
