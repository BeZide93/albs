#include "Actor/Npc/NpcGameKokko.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameKokkoStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

bool NpcGameKokko::updateTalkAction(s32 action)
{
    if (action != 0) {
        if (action == 1) goto LA;
    } else if (action == 0) {
        goto LA;
    }
    if (action != 2 && action != 3) return TalkActor::updateTalkAction(action);
LA:;
    FlowPlayer* flowPlayer = mTalkEvent.getFlowPlayer();
    if (!flowPlayer->mIsSceneChangeRequested) {
        sMiniGameMgr->mKokkoLevel = action;
        mTalkEvent.getFlowPlayer()->requestSceneChange(0, 0x29, 0, 0);
    }
    FlowPlayer* flowPlayer12 = mTalkEvent.getFlowPlayer();
    return flowPlayer12->mIsSceneChangeStarted;
}

s32 NpcGameKokko::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 result;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (branch == 3) {
        s32 kokkoTalk = (s8)sMiniGameMgr2->mKokkoTalk;
        if (kokkoTalk >= 0) {
            sMiniGameMgr2->mKokkoTalk = 0xFF;
            result = kokkoTalk;
        } else {
            result = 0;
        }
    } else {
        if (branch != 4) return TalkActor::checkTalkBranch(a1, a2, branch);
        if (sMiniGameMgr2->hasRecord(0)) {
            mTalker.mNumber0 = sMiniGameMgr->getKokkoRecordSecondsPart();
            mTalker.mNumber1 = sMiniGameMgr->getKokkoRecordCentisecondsPart();
            return 0;
        }
        result = 1;
    }
    return result;
}

void NpcGameKokko::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcGameKokko::onEventCalc(Event* event)
{
    TalkActor::onEventCalc(event);
    if (!mIsResultTalkDone && ((s8)sMiniGameMgr->mKokkoTalk == -1 || startTalk(&sNpcGameKokkoResultLabel))) mIsResultTalkDone = true;
}

NpcGameKokko::NpcGameKokko(ActorParam* param)
    : NpcGameKokkoStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    unk989 = 0;
    unk98A = 0;
    mIsResultTalkDone = false;
    initAnim(3, 0, "\203\122\203\142\203\122\211\256" /* コッコ屋 */, &sNpcGameKokkoAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameKokko::enterWait, &NpcGameKokko::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameKokko::enterWalk, &NpcGameKokko::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameKokko::enterEvent, &NpcGameKokko::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameKokko::enterEventEnd, &NpcGameKokko::executeEventEnd, &NpcGameKokko::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameKokko::enterHide, &NpcGameKokko::executeHide, &NpcGameKokko::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcGameKokkoParam);
    if (!((ActorParam*)&mParamProfile)->isAppearFlagOn()) mIsResultTalkDone = true;
    updateModel();
}

NpcGameKokko::~NpcGameKokko()
{

}

bool NpcGameKokko::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcGameKokko::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcGameKokko::executeWait()
{
    updateWait(true);
}
