#include "Actor/Npc/NpcGameGiriGiriBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/GiriGiriResult.hpp"
#include "Menu/GiriGiriResultParts.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Minigame/GiriGiriEnd.hpp"
#include "Minigame/GiriGiriPhase.hpp"
#include "Minigame/GiriGiriTalker.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/FramebufferState.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "Types.hpp"

void MiniGameMgr::setRecord(s32 kind, s32 record)
{
    if ((u32)kind < 9) {
        mRecords[kind] = record;
        if ((u32)kind <= 7) {
            mRecordFlags |= lsl(1, kind);
            return;
        }
        mRecordFlagsHigh = mRecordFlagsHigh | lsl(1, kind - 8);
    }
}

void MiniGameMgr::addRupees(s32 num)
{
    s32 v = num + mScore;
    if ((u32)v > 0x3E7) v = 0x3E7;
    mScore = v;
}

void MiniGameMgr::startGiriGiri()
{
    s32 sGiriGiriExtraTime2 = sGiriGiriExtraTime;
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_DungeonWind) {
        if (course > cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L1A;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto L1A;
        }
        s32 sGiriGiriUraTime2 = sGiriGiriUraTime;
        mGiriGiriTime = sGiriGiriUraTime2;
        start(cMiniGameKind_GiriGiriUra, sGiriGiriUraTime2 + sGiriGiriExtraTime2, 0);
        return;
    }
L1A:;
    s32 sGiriGiriTime2 = sGiriGiriTime;
    mGiriGiriTime = sGiriGiriTime2;
    start(cMiniGameKind_GiriGiri, sGiriGiriTime2 + sGiriGiriExtraTime2, 0);
}

s32 PlayerMgr::takeCountedRupees()
{
    return mPlayer->mItems.takeCountedRupees();
}

s32 PlayerMgr::addRupees(s32 num)
{
    return mPlayer->mItems.addRupees(num);
}

void PlayerMgr::startCountingRupees()
{
    mPlayer->mItems.startCountingRupees();
}

void NpcGameGiriGiriBase::onRoomLeave(s32 kind, s32 roomParity)
{
    ActorBase::onRoomLeave(kind, roomParity);
    if (kind == 0 && mIsCounterShown) {
        s32 rupeeNum = sPlayerMgr->getRupeeNum();
        s32 gainedNum = rupeeNum - mStartRupeeNum;
        if (gainedNum > 0) sPlayerMgr->addRupees(-gainedNum);
        CounterDisplay* counterDisplay = sMenuMgr->mCounterDisplay;
        counterDisplay->mFlags &= ~1;
        mIsCounterShown = false;
    }
}

bool NpcGameGiriGiriBase::updateTalkAction(s32 action)
{
    bool isDone;
    bool isReady;
    s32 timer;
    MenuMgr* sMenuMgr3;
    s32 rupeeNum;
    s32 gainedNum;
    s32 collectedRupeeNum2;
    bool isBonusShown;
    s32 timer2;
    f32 rate = 2.0f;
    if (mTalkAction != action) {
        mTalkAction = action;
        mTalkActionTimer = 0;
    }
    MenuMgr* sMenuMgr2 = sMenuMgr;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    switch (action) {
    case 0:
        mStageChangeStep = 1;
        return true;
    case 1:
        if (mTalkActionTimer == 0) {
            mTalkActionTimer = 1;
            CounterDisplay* counterDisplay = sMenuMgr2->mCounterDisplay;
            counterDisplay->mFlags |= 1;
            mIsCounterShown = true;
            sMiniGameMgr->startGiriGiri();
            mStartRupeeNum = sPlayerMgr->getRupeeNum();
            sPlayerMgr->startCountingRupees();
            ActorMgr* sActorMgr2 = sActorMgr;
            s32 actorId = getActorIdFromIndex(0x230);
            ActorBase** found = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
            ActorBase* rupeeTag = *found;
            if (rupeeTag) rupeeTag->onSignal(1);
            if (mTalkActionTimer == 0) return true;
        }
        isDone = sMenuMgr->isMiniGameTextClosed();
        if (isDone) return true;
        break;
    case 2:
        if (mTalkActionTimer == 0) {
            mTalkActionTimer = 1;
            s32 countedNum = sPlayerMgr2->takeCountedRupees();
            mCollectedRupeeNum = countedNum;
            sMiniGameMgr->addRupees(countedNum);
            MiniGameMgr* sMiniGameMgr3 = sMiniGameMgr;
            if (sMiniGameMgr3->mKind != cMiniGameKind_None) sMiniGameMgr3->finish();
            s32 timeRank = checkTalkBranch(0, 0, 4);
            s32 collectedRupeeNum = mCollectedRupeeNum;
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_FieldLight) course = cCourse_FieldDark;
            MiniGameMgr* sMiniGameMgr4 = sMiniGameMgr;
            if (sMiniGameMgr4->mGiriGiriResult != cGiriGiriEnd_InTime || collectedRupeeNum < 0 || (timeRank <= course ? 1 : 0) != 0) collectedRupeeNum = 0;
            mBonusLevel = 0;
            if (sMiniGameMgr4->mGiriGiriResult == cGiriGiriEnd_InTime) {
                f32 lastSeconds = sMiniGameMgr4->getLastSeconds();
                if (30.0f - lastSeconds <= 3.0f) mBonusLevel = 1;
                f32 lastSeconds2_ = sMiniGameMgr->getLastSeconds();
                if (30.0f - lastSeconds2_ <= 1.0f) mBonusLevel = 2;
            }
            updateRecord(collectedRupeeNum);
            ActorMgr* sActorMgr3 = sActorMgr;
            s32 actorId2 = getActorIdFromIndex(0x230);
            ActorBase** found2 = sActorMgr3->findNextActor(actorId2, sActorMgr3->mTable.mActors);
            ActorBase* rupeeTag2 = *found2;
            if (rupeeTag2) rupeeTag2->onSignal(0);
            if (mTalkActionTimer == 0) return true;
        }
        isDone = sMenuMgr->isMiniGameTextClosed();
        if (isDone) return true;
        break;
    case 3:
        if (mTalkActionTimer == 0) {
            mTalkActionTimer = 1;
            s32 bonusLevel = mBonusLevel;
            if (bonusLevel != 0) bonusLevel = 1;
            sMenuMgr2->openGiriGiriResult(bonusLevel);
            if (mTalkActionTimer == 0) return true;
        }
        isReady = sMenuMgr->isGiriGiriReadyToCount();
        if (!isReady && (u32)mTalkActionTimer < 0x14) return false;
        timer = mTalkActionTimer + 1;
        mTalkActionTimer = timer;
        if ((u32)timer < 0x14) return false;
        if (timer == 0x14) sMenuMgr->startGiriGiriCount();
        sMenuMgr3 = sMenuMgr;
        if (mBonusLevel != 0) return sMenuMgr3->isGiriGiriCountEnd();
        isDone = sMenuMgr3->isGiriGiriResultClosed();
        if (isDone) goto L129;
        break;
    case 4:
        rupeeNum = sPlayerMgr->getRupeeNum();
        gainedNum = rupeeNum - mStartRupeeNum;
        if (gainedNum <= 0) return true;
        sPlayerMgr->addRupees(-gainedNum);
        return true;
    case 5: case 6:
        collectedRupeeNum2 = mCollectedRupeeNum;
        if (sMiniGameMgr2->mGiriGiriResult != cGiriGiriEnd_InTime || collectedRupeeNum2 < 0) collectedRupeeNum2 = 0;
        if (mTalkActionTimer == 0) {
            u8 bonusLevel2 = mBonusLevel;
            if (sStageMgr->mLocation.mCourse == cCourse_FieldDark) {
                if (bonusLevel2 == 1) goto LF6;
            } else if (bonusLevel2 == 1) {
                goto LF6;
            }
            rate = 3.0f;
        LF6:;
            sPlayerMgr2->addRupees(toInt((rate - 1.0f) * (f32)collectedRupeeNum2));
            mTalkActionTimer++;
            sMenuMgr->startGiriGiriBonus(rate);
            mCollectedRupeeNum = toInt((f32)mCollectedRupeeNum * rate);
            if (mTalkActionTimer == 0) return true;
        }
        isBonusShown = sMenuMgr->isGiriGiriBonusShown();
        if (!isBonusShown && (u32)mTalkActionTimer < 0x14) return false;
        timer2 = mTalkActionTimer + 1;
        mTalkActionTimer = timer2;
        if ((u32)timer2 < 0x14) return false;
        if (timer2 == 0x14) sMenuMgr->countGiriGiriBonus();
        isDone = sMenuMgr->isGiriGiriResultClosed();
        if (isDone) goto L129;
        break;
    default:
        return true;
    }
    return isDone;
L129:;
    CounterDisplay* counterDisplay2 = sMenuMgr->mCounterDisplay;
    counterDisplay2->mFlags &= ~1;
    mIsCounterShown = false;
    return true;
}

s32 NpcGameGiriGiriBase::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 collectedRupeeNum;
    s32 collectedRupeeNum2;
    s32 collectedRupeeNum3;
    u8 bonusLevel;
    GiriGiriPhase phase;
    GiriGiriPhase isNewRecord;
    Course course;
    s32 kind;
    f32 lastSeconds;
    f32 lastSeconds2_;
    f32 lastSeconds3;
    switch (branch) {
    case 0:
        phase = mPhase;
        if (phase == cGiriGiriPhase_TimeUp && !sMenuMgr->isMiniGameTextClosed()) {
            isNewRecord = (GiriGiriPhase)-1;
        } else {
            isNewRecord = phase;
        }
        break;
    case 1:
        course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_DungeonWind) {
            if (course > cCourse_DungeonWind) {
                if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L32;
            } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                goto L32;
            }
            kind = 2;
            return sMiniGameMgr->hasRecord(kind);
        }
    L32:;
        kind = 1;
        return sMiniGameMgr->hasRecord(kind);
    case 2:
        isNewRecord = (GiriGiriPhase)mIsNewRecord;
        if (isNewRecord != cGiriGiriPhase_None) return 1;
        break;
    case 3:
        if (sMiniGameMgr->mGiriGiriResult != cGiriGiriEnd_InTime) return 0;
        return 1;
    case 4:
        lastSeconds = sMiniGameMgr->getLastSeconds();
        if (lastSeconds <= 19.99f) return 0;
        if (lastSeconds <= 19.99f) return 1;
        if (lastSeconds <= 40.0f) return 2;
        return 3;
    case 5:
        lastSeconds2_ = sMiniGameMgr->getLastSeconds();
        if (lastSeconds2_ <= 29.89f) return 0;
        if (lastSeconds2_ <= 29.99f) return 1;
        if (lastSeconds2_ <= 30.0f) return 2;
        return 3;
    case 6:
        lastSeconds3 = sMiniGameMgr->getLastSeconds();
        if (lastSeconds3 <= 40.0f) return 0;
        if (lastSeconds3 <= 60.0f) return 1;
        if (lastSeconds3 <= 60.0f) return 2;
        return 3;
    case 7:
        collectedRupeeNum = mCollectedRupeeNum;
        if (collectedRupeeNum <= 0) return 0;
        if (collectedRupeeNum <= 0x63) return 1;
        if (collectedRupeeNum <= 0x95) return 2;
        return 3;
    case 8:
        collectedRupeeNum2 = mCollectedRupeeNum;
        if (collectedRupeeNum2 <= 0x1E) return 0;
        if (collectedRupeeNum2 <= 0x32) return 1;
        if (collectedRupeeNum2 <= 0x50) return 2;
        return 3;
    case 9:
        collectedRupeeNum3 = mCollectedRupeeNum;
        if (collectedRupeeNum3 <= 0xC8) return 0;
        if (collectedRupeeNum3 <= 0xFA) return 1;
        if (collectedRupeeNum3 > 0x12C) return 3;
        return 2;
    case 10:
        if (mBonusLevel != 0) sMenuMgr->playGiriGiriResultPosAnim();
        bonusLevel = mBonusLevel;
        if (bonusLevel != 1 && bonusLevel != 2) return 0;
        return bonusLevel;
    default:
        return 0;
    }
    return isNewRecord;
}

void NpcGameGiriGiriBase::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    applyVelocity();
    updateModel();
}

void NpcGameGiriGiriBase::enterMain()
{
    if (mPhase == cGiriGiriPhase_None && mEntrance == 0xA) mPhase = cGiriGiriPhase_Start;
}

void NpcGameGiriGiriBase::updateRecord(s32 rupeeNum)
{
    s32 kind3;
    s32 kind;
    s32 kind2;
    s32 rupees = rupeeNum;
    u8 bonusLevel = mBonusLevel;
    MiniGameMgr* record = NULL;
    if (bonusLevel == 1) {
        rupees = toUInt((f32)(u32)rupeeNum * 2.0f);
    } else if (bonusLevel == 2) {
        rupees = toUInt((f32)(u32)rupeeNum * 3.0f);
    }
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_DungeonWind) {
        if (course > cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L55;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto L55;
        }
        kind = 2;
        goto L24;
    }
L55:;
    kind = 1;
L24:;
    MiniGameMgr* sMiniGameMgr2 = (MiniGameMgr*)sMiniGameMgr->hasRecord(kind);
    if (sMiniGameMgr2) {
        Course course2 = sStageMgr->mLocation.mCourse;
        if (course2 != cCourse_DungeonWind) {
            if (course2 > cCourse_DungeonWind) {
                if (course2 == cCourse_DungeonHera || course2 == cCourse_DungeonCastle || course2 == cCourse_DungeonSand || course2 == cCourse_AttractionLight) goto L5D;
            } else if (course2 == cCourse_FieldLight || course2 == cCourse_IndoorLight || course2 == cCourse_CaveLight || course2 == cCourse_DungeonEast) {
                goto L5D;
            }
            kind2 = 2;
            goto L36;
        }
    L5D:;
        kind2 = 1;
    L36:;
        sMiniGameMgr2 = (MiniGameMgr*)sMiniGameMgr->getRecord(kind2);
        record = sMiniGameMgr2;
    }
    if ((u32)(s32)record < (u32)rupees) {
        mIsNewRecord = true;
        record = (MiniGameMgr*)rupees;
        Course course3 = sStageMgr->mLocation.mCourse;
        if (course3 != cCourse_DungeonWind) {
            if (course3 > cCourse_DungeonWind) {
                if (course3 == cCourse_DungeonHera || course3 == cCourse_DungeonCastle || course3 == cCourse_DungeonSand || course3 == cCourse_AttractionLight) goto L65;
            } else if (course3 == cCourse_FieldLight || course3 == cCourse_IndoorLight || course3 == cCourse_CaveLight || course3 == cCourse_DungeonEast) {
                goto L65;
            }
            kind3 = 2;
            goto L4A;
        }
    L65:;
        kind3 = 1;
    L4A:;
        sMiniGameMgr2 = sMiniGameMgr;
        sMiniGameMgr2->setRecord(kind3, (s32)record);
    }
    mGameTalker.mRecord = (s32)record;
}

void NpcGameGiriGiriBase::playAnim(u8 anim, s32 blendFrames)
{
    s32 npcFlags = mNpcFlags;
    mNpcFlags = anim == 3 ? npcFlags | 0x1000 : npcFlags & ~0x1000;
    NpcBase::playAnim(anim, blendFrames);
}

void NpcGameGiriGiriBase::onEventCalc(Event* event)
{
    s32 destination[4];
    s32 entrance2;
    s32 stage;
    if (mStageChangeStep == 1) {
        mStageChangeStep = 2;
        sMapMgr->clearRemoved();
        s32 entrance = mEntrance;
        s32 course2 = 0;
        StageMgr* sStageMgr2 = sStageMgr;
        if (entrance == 0xA) entrance2 = 9;
        Course course = sStageMgr2->mLocation.mCourse;
        if (entrance != 0xA) {
            entrance2 = 0xA;
            stage = 0x2C;
        } else {
            stage = 0x16;
        }
        if (course == cCourse_FieldDark) {
            course2 = 1;
            stage = entrance == 0xA ? 0x16 : 0x26;
        }
        ((StageLocation*)destination)->mEntrance = entrance2;
        ((StageLocation*)destination)->mCourse = (Course)course2;
        ((StageLocation*)destination)->mStage = stage;
        ((StageLocation*)destination)->mHasEntrance = (entrance2 >> 0x1F) + 1;
        sStageMgr2->requestChange(((StageLocation*)destination), cFaderKind_Wipe, false);
        return;
    }
    if (mStartTalkStep == 1) {
        bool isFading = sFaderMgr->isFading();
        if (!isFading) {
            mStartTalkStep = 2;
            initTalkOption((u8*)((StageLocation*)destination));
            mTalkEvent.requestTalk(&mGameTalker, (u8*)((StageLocation*)destination), NULL);
        }
    } else {
        if (mTimeUpTalkStep == 1) {
            bool isInWall = sPlayerMgr->isPlayerScaled();
            if (isInWall) {
                sPlayerMgr->requestWallOut(false);
                return;
            }
            mTimeUpTalkStep = 2;
            initTalkOption((u8*)((StageLocation*)destination));
            mTalkEvent.requestTalk(&mGameTalker, (u8*)((StageLocation*)destination), NULL);
            return;
        }
        if (!mIsTalkRequested) {
            TalkActor::onEventCalc(event);
            return;
        }
        initTalkOption((u8*)((StageLocation*)destination));
        mTalkEvent.requestTalk(&mGameTalker, (u8*)((StageLocation*)destination), NULL);
        mIsTalkRequested = false;
    }
}

bool NpcGameGiriGiriBase::isInRange()
{
    if (mPhase != cGiriGiriPhase_None) return true;
    return NpcBase::isInRange();
}

void NpcGameGiriGiriBase::executeMain()
{
    s32 nextPhase;
    updateWait(true);
    GiriGiriPhase phase = mPhase;
    if (phase != cGiriGiriPhase_None) {
        MiniGameMgr** kind = &sMiniGameMgr;
        if (phase == cGiriGiriPhase_Start) {
            if (mStartTalkStep == 0) mStartTalkStep = 1;
            kind = (MiniGameMgr**)(*kind)->mKind;
            if ((u32)(s32)kind == (u32)9) return;
            nextPhase = 2;
        } else {
            if (phase != cGiriGiriPhase_Play) {
                if (phase != cGiriGiriPhase_TimeUp) return;
                kind = (MiniGameMgr**)mTimeUpTalkStep;
                if (kind) return;
                mTimeUpTalkStep = 1;
                return;
            }
            MiniGameMgr* kind2 = *kind;
            if (kind2->mGiriGiriResult != cGiriGiriEnd_TimeUp) {
                MiniGameKind kind3 = kind2->mKind;
                if (kind3 == cMiniGameKind_None) {
                    kind3 = cMiniGameKind_Kokko;
                    mPhase = (GiriGiriPhase)kind3;
                }
                return;
            }
            nextPhase = 3;
        }
        mPhase = (GiriGiriPhase)nextPhase;
    }
}

NpcGameGiriGiriBase::NpcGameGiriGiriBase(ActorParam* param)
    : NpcGameGiriGiriStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mGameTalker(this)
{
    mStageChangeStep = 0;
    mStartTalkStep = 0;
    mTimeUpTalkStep = 0;
    mPhase = cGiriGiriPhase_None;
    mStartRupeeNum = 0;
    mCollectedRupeeNum = 0;
    mEntrance = 0;
    mTalkAction = 7;
    mTalkActionTimer = 0;
    mGameTalker.mRecord = 0;
    mIsNewRecord = false;
    mBonusLevel = 0;
    mIsCounterShown = false;
    mEntrance = sStageMgr->mLocation.mEntrance;
    updateRecord(0);
    initAnim(4, 0, "\203\115\203\212\203\115\203\212\211\256" /* ギリギリ屋 */, &sNpcGameGiriGiriAnimTable[0]);
    mIdleAnim = 3;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameGiriGiriBase::enterWait, &NpcGameGiriGiriBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameGiriGiriBase::enterWalk, &NpcGameGiriGiriBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameGiriGiriBase::enterEvent, &NpcGameGiriGiriBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameGiriGiriBase::enterEventEnd, &NpcGameGiriGiriBase::executeEventEnd, &NpcGameGiriGiriBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameGiriGiriBase::enterHide, &NpcGameGiriGiriBase::executeHide, &NpcGameGiriGiriBase::exitHide);
    mStateMachine.registerState(cState_Main, "cState_Main", &NpcGameGiriGiriBase::enterMain, &NpcGameGiriGiriBase::executeMain, NULL);
    changeState(mFirstState, 0);
    registerEventReceiver();
    followRootJoint();
    updateModel();
}

NpcGameGiriGiriBase::~NpcGameGiriGiriBase()
{

}

void GiriGiriResult::startBonus(f32 rate)
{
    mRupeeNum = toUInt((f32)(u32)mRupeeNum * rate);
    calcCountSpeed();
    mBonusLabel = rate < 3.0f ? &sGiriGiriBonusLabel : &sGiriGiriBonusLabel2;
    mStateMachine.change(cState_Bonus);
}

void GiriGiriResult::countBonus()
{
    mCountFrames = 0x78;
    mClosesAfterCount = true;
    mStateMachine.change(cState_Count);
}

void GiriGiriResult::startCount()
{
    mStateMachine.change(cState_Count);
}

void MenuMgr::openGiriGiriResult(bool hasBonus)
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (giriGiriResult && (u8)giriGiriResult->mState == 0 && (u8)giriGiriResult->mNextState == 0) {
        giriGiriResult->setHasBonus(hasBonus);
        mGiriGiriResult->mNextState = 1;
        sSoundMgr->playBgmNow("FANFARE_GIRIGIRI_RESULT");
    }
}

void MenuMgr::playGiriGiriResultPosAnim()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return;
    giriGiriResult->playPosAnim();
}

void MenuMgr::startGiriGiriBonus(f32 rate)
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return;
    giriGiriResult->startBonus(rate);
}

void MenuMgr::showLinkCheckerMapState()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker) return;
    linkChecker->showMapState();
}

void MenuMgr::countGiriGiriBonus()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return;
    giriGiriResult->countBonus();
}

void MenuMgr::startGiriGiriCount()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return;
    giriGiriResult->startCount();
}

// In frames, or points for the ball game.
s32 MiniGameMgr::getRecord(s32 kind)
{
    return (u32)kind < 9 ? mRecords[kind] : 0;
}

f32 MiniGameMgr::getSecondsLeft()
{
    s32 timeLeft;
    MiniGameKind kind = mKind;
    if (kind != cMiniGameKind_None) {
        s32 timeLimit = mTimeLimit;
        if ((mTimeLimitHigh ^ (-1) | (-1) ^ timeLimit) != 0) {
            s32 time = mTime;
            if (timeLimit - time >= 0) {
                timeLeft = timeLimit - time;
                return (f32)(u32)timeLeft * 0.016666668f;
            }
        }
    }
    timeLeft = 0;
    return (f32)(u32)timeLeft * 0.016666668f;
}

bool MiniGameMgr::hasRecord(s32 kind)
{
    s32 v;
    if ((u32)kind <= 7) {
        v = mRecordFlags & lsl(1, kind);
        if (v == 0) return v;
    } else {
        v = mRecordFlagsHigh & lsl(1, kind - 8);
        if (v == 0) return v;
    }
    v = 1;
    return v;
}

f32 MiniGameMgr::getLastSeconds()
{
    return (f32)(u32)mLastTime * 0.016666668f;
}

bool GiriGiriResult::isBonusShown()
{
    s32 v2;
    if ((u8)mStateMachine.mState == cState_Bonus && (s32)mStateMachine.mTimer >= 0x1E && !mStateAnim.isPlaying()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool GiriGiriResult::isReadyToCount()
{
    return (u8)mStateMachine.mState == cState_Wait && (u8)mState == 3 && (u8)mNextState == 3 && (s32)mStateMachine.mTimer >= 0x1E ? 1 : 0;
}

bool GiriGiriResult::isCountEnd()
{
    return (u8)mStateMachine.mState == cState_EndWait && (s32)mStateMachine.mTimer >= 0x4B ? 1 : 0;
}

bool MenuMgr::isGiriGiriResultClosed()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    return giriGiriResult && ((u8)giriGiriResult->mState != 0 || (u8)giriGiriResult->mNextState != 0) ? 0 : 1;
}

bool MenuMgr::isGiriGiriBonusShown()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return true;
    return giriGiriResult->isBonusShown();
}

bool MenuMgr::isGiriGiriReadyToCount()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return true;
    return giriGiriResult->isReadyToCount();
}

bool MenuMgr::isGiriGiriCountEnd()
{
    GiriGiriResult* giriGiriResult = mGiriGiriResult;
    if (!giriGiriResult) return true;
    return giriGiriResult->isCountEnd();
}

void NpcGameGiriGiriBase::onTalkEnd()
{
    NpcGameGiriGiriStateBase::onTalkEnd();
    if (mAnim == 1) playAnim(0, -1);
    changeState(mFirstState, 0);
}

bool NpcGameGiriGiriBase::updateWait(bool looksAtPlayer)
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
                    s32 walkWait = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)walkWait >> 16;
                    if ((s32)((u32)walkWait >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcGameGiriGiriBase::enterWait()
{
    s32 walkWait;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        walkWait = 0;
    } else {
        walkWait = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = walkWait;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcGameGiriGiriBase::executeWait()
{
    updateWait(true);
}
