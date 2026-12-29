#include "Actor/Npc/NpcZeldaDemo.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcZeldaDemoStateBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void NpcZeldaDemo::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateExtraAnim();
    applyVelocity();
    if (mAnim == 5 && isAnimEnd()) playAnim(6, -1);
    updateModel();
}

NpcZeldaDemo::NpcZeldaDemo(ActorParam* param)
    : NpcZeldaDemoStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(7, 7, "\203\133\203\213\203\137\203\146\203\202" /* ゼルダデモ */, &sNpcZeldaDemoAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZeldaDemo::enterWait, &NpcZeldaDemo::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZeldaDemo::enterWalk, &NpcZeldaDemo::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcZeldaDemo::enterEvent, &NpcZeldaDemo::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZeldaDemo::enterEventEnd, &NpcZeldaDemo::executeEventEnd, &NpcZeldaDemo::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZeldaDemo::enterHide, &NpcZeldaDemo::executeHide, &NpcZeldaDemo::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcZeldaDemoParam);
    updateModel();
    mFlags |= 2;
    mNpcFlags |= 0x1000;
    hide();
}

NpcZeldaDemo::~NpcZeldaDemo()
{

}
