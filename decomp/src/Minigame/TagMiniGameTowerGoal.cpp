#include "Minigame/TagMiniGameTowerGoal.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern const char* sTagMiniGameTowerGoalClearBgm;

void TagMiniGameTowerGoal::enterWait()
{
    mFrames = 0;
}

void TagMiniGameTowerGoal::enterRupee()
{
    mFrames = 0;
}

void TagMiniGameTowerGoal::enterFinish()
{
    mFrames = 0;
    sMiniGameMgr->finish();
}

void TagMiniGameTowerGoal::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mFrames++;
}

void TagMiniGameTowerGoal::executeWait()
{
    if (isFlagOn(0)) {
        mStateMachine.change(cState_Finish);
        sSoundMgr->stopBgm(0xF);
        if (sStageMgr->mLocation.mCourse == cCourse_EnemyAttackM) sSoundMgr->playBgm(sTagMiniGameTowerGoalClearBgm, 0x2D);
    }
}

TagMiniGameTowerGoal::TagMiniGameTowerGoal(ActorParam* param)
    : Actor(param)
{
    s32 rupees;
    mStateMachine.mOwner = NULL;
    mRupeesLeft = 0;
    s16 args = param->mArgs[0];
    if (args == 0) {
        rupees = 0x12C;
    } else {
        if (args != 1) {
            if (args != 2) goto L1E;
            mRupeesLeft = 0x1388;
            goto L1E;
        }
        rupees = 0x3E8;
    }
    mRupeesLeft = rupees;
L1E:;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TagMiniGameTowerGoal::enterWait, &TagMiniGameTowerGoal::executeWait, NULL);
    mStateMachine.registerState(cState_Finish, "cState_Finish", &TagMiniGameTowerGoal::enterFinish, &TagMiniGameTowerGoal::executeFinish, NULL);
    mStateMachine.registerState(cState_Rupee, "cState_Rupee", &TagMiniGameTowerGoal::enterRupee, &TagMiniGameTowerGoal::executeRupee, NULL);
    mStateMachine.change(cState_Wait);
    mFlags |= 2;
}

TagMiniGameTowerGoal::~TagMiniGameTowerGoal()
{

}
