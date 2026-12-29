#include "Actor/Npc/NpcZoraQueenSmall.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcZoraQueenSmallStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojCaveZoraSpring.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/CompareText.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void MojCaveZoraSpring::startSecondFade()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** found = actorMgr->findNextActor(cActorId_MojCaveZoraSpring, actorMgr->mTable.mActors);
    if (sActorMgr->mTable.mEnd != found) {
        ActorBase* actor = *found;
        if (actor) {
            MojCaveZoraSpring* spring = sead::DynamicCast<MojCaveZoraSpring>(actor);
            if (spring) {
                spring->mFadeTimer = 0;
                spring->mFadeDuration = 0x3C;
            }
        }
    }
}

void NpcZoraQueenSmall::init()
{
    NpcBase::init();
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->setVisible(mModel->mIsVisible);
}

void NpcZoraQueenSmall::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    Animator* animator = mAnimator;
    if (animator->mTracks->mAnim == 3) {
        Shadow* shadow = mShadow;
        if (shadow) {
            f32* trackFrame = &animator->mTracks->mFrame;
            f32 frame = *trackFrame;
            f32 prevFrame = trackFrame[1];
            f32 endFrame = trackFrame[3];
            if (!(prevFrame <= frame)) {
                if (!(endFrame <= prevFrame)) {
                    if ((!(15.0f > prevFrame) || !(15.0f <= endFrame)) && !(15.0f <= frame)) goto L48;
                } else if (!(15.0f <= frame)) {
                    goto L48;
                }
            } else if (!(prevFrame < 15.0f) || !(frame >= 15.0f)) {
                goto L48;
            }
            shadow->setVisible(true);
        }
    L48:;
        mUsesNpcRange = true;
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L66;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L66;
            }
            playAnim(0, -1);
            MojCaveZoraSpring::startSecondFade();
        }
    }
L66:;
    applyVelocity();
    updateModel();
}

void NpcZoraQueenSmall::enterIdle()
{
    playAnim(0, -1);
}

void NpcZoraQueenSmall::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

bool NpcZoraQueenSmall::isInRange()
{
    if (!mUsesNpcRange) return InteractActor::isInRange();
    return NpcBase::isInRange();
}

void NpcZoraQueenSmall::executeIdle()
{

}

NpcZoraQueenSmall::NpcZoraQueenSmall(ActorParam* param)
    : NpcZoraQueenSmallStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    f32 x;
    s32 v13;
    mUsesNpcRange = true;
    mKind = 0;
    mKind = (u16)mArgs[3];
    initAnimInOwnHeap(4, 0, "\203\135\201\133\203\211\217\227\211\244(\217\254)" /* ゾーラ女王(小) */, &sNpcZoraQueenSmallAnimTable[0]);
    setParam(&sNpcZoraQueenSmallParam);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZoraQueenSmall::enterWait, &NpcZoraQueenSmall::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZoraQueenSmall::enterWalk, &NpcZoraQueenSmall::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcZoraQueenSmall::enterEvent, &NpcZoraQueenSmall::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZoraQueenSmall::enterEventEnd, &NpcZoraQueenSmall::executeEventEnd, &NpcZoraQueenSmall::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZoraQueenSmall::enterHide, &NpcZoraQueenSmall::executeHide, &NpcZoraQueenSmall::exitHide);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &NpcZoraQueenSmall::enterIdle, &NpcZoraQueenSmall::executeIdle, NULL);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(5, 0);
        if (!sEventMgr->isFlagOn(0x144)) {
            mModel->setVisible(false);
            mUsesNpcRange = false;
        }
        mNpcFlags |= 16;
        sead::SafeString* modelName = param->mModelName;
        if (!modelName || modelName->isEqual("Invalid")) {
            v13 = 1;
        } else {
            v13 = 0;
        }
        if (v13 == 0) {
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            model->mScale.x = 1.2f;
            model->mScale.y = 1.2f;
            model->mScale.z = 1.2f;
        } else {
            ActorModel* model2 = mModel;
            if (sStageMgr->mLocation.mCourse == cCourse_CaveLight) {
                model2->mFlags |= 0x40000000;
                model2->mScale.x = 1.3f;
                model2->mScale.y = 1.3f;
                model2->mScale.z = 1.3f;
            } else {
                model2->mFlags |= 0x40000000;
                model2->mScale.x = 1.0f;
                model2->mScale.y = 1.0f;
                model2->mScale.z = 1.0f;
            }
        }
    }
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    updateModel();
}

NpcZoraQueenSmall::~NpcZoraQueenSmall()
{

}

bool NpcZoraQueenSmall::updateTalkAction(s32 action)
{
    s32 isDone;
    if (mKind == 0xA) return updateSageTalkAction(action);
    if (action != 0) {
        isDone = 1;
    } else {
        playAnim(3, 0);
        mModel->setVisible(true);
        isDone = 1;
    }
    return isDone;
}

s32 NpcZoraQueenSmall::getAction(ActionInfo* info)
{
    s32 action = NpcBase::getAction(info);
    if (action == 0xB && !mModel->mIsVisible) action = 0;
    return action;
}
