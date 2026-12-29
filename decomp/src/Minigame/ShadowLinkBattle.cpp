#include "Minigame/ShadowLinkBattleParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCJudge.hpp"
#include "Menu/SRCTimeUp.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkBattleState.hpp"
#include "Minigame/ShadowLinkMedals.hpp"
#include "Minigame/ShadowLinkResultCamera.hpp"
#include "Minigame/ShadowLinkResultEvent.hpp"
#include "Minigame/ShadowLinkResultStep.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkPractice.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

extern f32 data_00694810;
extern f32 data_00694814;
extern u8 data_006F7B18[];

void ShadowLinkMenu::showCountdown(s16 index)
{
    SRCTimeUp* timeUp = mTimeUp;
    if (!timeUp || (u8)timeUp->mState != 3 || (u8)timeUp->mNextState != 3) return;
    timeUp->show(index);
}

void ShadowLinkMenu::hideCountdown()
{
    SRCTimeUp* timeUp = mTimeUp;
    if (!timeUp || (u8)timeUp->mState != 3 || (u8)timeUp->mNextState != 3) return;
    timeUp->requestOut();
}

void ShadowLinkMenu::showWin()
{
    SRCJudge* judge = mJudge;
    if (!judge) return;
    judge->show(0, 0);
}

void ShadowLinkMenu::showDraw(bool isTimeUp)
{
    SRCJudge* judge = mJudge;
    if (!judge) return;
    judge->show(2, isTimeUp ? 1 : 2);
}

void ShadowLinkMenu::showLose(bool isTimeUp)
{
    SRCJudge* judge = mJudge;
    if (!judge) return;
    judge->show(1, isTimeUp ? 1 : 2);
}

void PlayerMgr::startResultState(s32 result)
{
    mStateMgr->startResultState(result);
}

void SoundMgr::playFanfare(const sead::SafeString& name)
{
    mBgmMgr->stop(0xF);
    mBgmMgr->playNow(name);
}

void SoundMgr::stopSE(s32 fadeFrames)
{
    mSndObjPool->stopSE(fadeFrames);
    mSEPlayer->mIsEnabled = false;
    mSourceMgr->blockSE();
    mSourceMgr->disableAll();
}

s32 SoundSourceMgr::disableAll()
{
    SoundSource** sources = mSources.ptrs();
    SoundSource** end = &sources[mSources.mPtrNum];
    while (sources != end) {
        SoundSource* source = *sources;
        sources = &sources[1];
        source->unk4A = 0;
    }
    return (s32)end;
}

SoundSource* SoundMgr::getFreeSource(Actor* actor)
{
    return mSourceMgr->allocate(actor);
}

SoundSource* SoundSourceMgr::allocate(Actor* actor)
{
    S_0019A2DC* count = (S_0019A2DC*)mFree.mCount;
    if (count) {
        sead::ListNode* listNode = ((sead::ListImpl*)&mFree)->popFront();
        S_0019A2DC* source = listNode ? (S_0019A2DC*)((u8*)listNode + -mFree.mOffset) : NULL;
        mUsed.mStartEnd.insertFront((sead::ListNode*)((u8*)source + mUsed.mOffset));
        mUsed.mCount++;
        func_0019A2DC(source);
        if (actor) source->unk38 = actor->mId;
        count = source;
    }
    return (SoundSource*)count;
}

void SoundSourceMgr::restoreAfterMenu(s32 frames)
{
    mFxSendFader.set(frames, flt((s32)unk90));
}

void SoundSourceMgr::blockSE()
{
    SoundSource** sources = mSources.ptrs();
    SoundSource** end = &sources[mSources.mPtrNum];
    while (sources != end) {
        SoundSource* source = *sources;
        sources = &sources[1];
        source->mIsSEBlocked = true;
    }
}

void SndObjPool::stopSE(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 next = field<s32>(sndObj, offset + 0x4);
        s32 listEnd = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)listEnd) {
            if (sndObj->isActive()) {
                switch (sSoundMgr->getPlayerId(sndObj->getSoundId()) + (s32)(s32)0xFBFFFFFE) {
                case 0: case 1: case 3: case 4: case 5:
                    goto L2D;
                case 2: default:
                    sndObj->stop(fadeFrames);
                    if (fadeFrames != 0) goto L2D;
                    break;
                }
            }
            free(sndObj);
        L2D:;
            sndObj = (SndObj*)(next - offset);
            next = field<s32>(next, 0x4);
        }
    }
}

void ShadowLinkBattle::changeState(ShadowLinkBattleState state)
{
    ShadowLinkMgr* sShadowLinkMgr3;
    ShadowLinkMedals* medals2;
    ShadowLinkMedals* medals3;
    sead::Vector3f* playerPosition;
    s32 x;
    s32 y;
    ShadowLinkMedals* medals;
    s32 sShadowLinkMgr2 = 1;
    ShadowLinkMenu* menu4 = sMenuMgr->mShadowLinkMenu;
    switch (state) {
    case cShadowLinkBattleState_None:
        mTimeLeft = 0;
        mShadowLinkId = 0;
        break;
    case cShadowLinkBattleState_Fight:
        mTimeLeft = 0x2A30;
        sShadowLinkMgr2 = (s32)&mStartPosition;
        playerPosition = sPlayerMgr->mPlayerPosition;
        x = bits(playerPosition->x);
        y = bits(playerPosition->y);
        mStartPosition.z = playerPosition->z;
        field<s32>(sShadowLinkMgr2, 0x0) = x;
        field<s32>(sShadowLinkMgr2, 0x4) = y;
        break;
    case cShadowLinkBattleState_TimeUp:
        mNeedsResultEvent = sShadowLinkMgr2;
        mIsTimeUp = sShadowLinkMgr2;
        menu4->showCountdown(5);
        sSoundMgr->playSE(sead::SafeString("SE_S_TIME_UP"), NULL);
        sSoundMgr->stopBgm(0xF);
        sSoundMgr->playBgm("BGM_CROSS_BATTLE_ROLL", 0x78);
        sSoundMgr->stopSE(0x1E);
        break;
    case cShadowLinkBattleState_Win:
        if (!mIsTimeUp) mNeedsResultEvent = sShadowLinkMgr2;
        medals = mMedals;
        medals->mConditions[0] |= 1;
        if (mTimeLeft >= 0x27D8) {
            u32* p = &mMedals->mConditions[0];
            p[1] |= 0x8000;
        }
        mMedals->update();
        menu4->hideCountdown();
        menu4->showWin();
        if (!mIsTimeUp) {
            sSoundMgr->playFanfare("FANFARE_CROSS_BATTLE_WIN");
        } else {
            sSoundMgr->playFanfare("FANFARE_CROSS_BATTLE_WIN_TIME_UP");
        }
        sSoundMgr->playBgm("BGM_CROSS_BATTLE_WIN", 0x1E);
        sSoundMgr->stopSE(0x1E);
        sShadowLinkMgr3 = sShadowLinkMgr;
        if (sShadowLinkMgr3->mPractice == cShadowLinkPractice_Running) sShadowLinkMgr3->mPractice = cShadowLinkPractice_Won;
        sShadowLinkMgr2 = sPlayerMgr->isPlayerScaled();
        if (sShadowLinkMgr2 == 0) mResultEvent->startCameraReturn();
        break;
    case cShadowLinkBattleState_Lose:
        medals2 = mMedals;
        medals2->mConditions[0] |= 2;
        mMedals->update();
        menu4->hideCountdown();
        menu4->showLose(mIsTimeUp);
        if (mIsTimeUp) sSoundMgr->playFanfare("FANFARE_CROSS_BATTLE_LOSE");
        sSoundMgr->stopSE(0x1E);
        sShadowLinkMgr2 = (s32)sShadowLinkMgr;
        if (field<u8>(sShadowLinkMgr2, 0x5AC) == 1) field<u8>(sShadowLinkMgr2, 0x5AC) = 2;
        break;
    case cShadowLinkBattleState_Draw:
        medals3 = mMedals;
        medals3->mConditions[0] |= 4;
        mMedals->update();
        menu4->hideCountdown();
        menu4->showDraw(mIsTimeUp);
        if (mIsTimeUp) sSoundMgr->playFanfare("FANFARE_CROSS_BATTLE_DRAW");
        sSoundMgr->stopSE(0x1E);
        sShadowLinkMgr2 = (s32)sShadowLinkMgr;
        if (field<u8>(sShadowLinkMgr2, 0x5AC) == 1) field<u8>(sShadowLinkMgr2, 0x5AC) = 3;
        break;
    default:
        break;
    }
    mState = state;
    mStateFrame = 0;
}

void ShadowLinkBattle::setMedalCondition(s32 medal)
{
    u32* conditions = &mMedals->mConditions[0];
    if ((u32)medal < 0x32) conditions[(medal >> 5)] = conditions[(medal >> 5)] | lsl(1, medal & 0x1F);
}

void ShadowLinkBattle::onEventCalc()
{
    if (mNeedsResultEvent && mResultEvent->requestResult(&mMedals->mNewMedals[0], mIsTimeUp)) mNeedsResultEvent = false;
    if (mIsFinished) {
        ShadowLinkBattleState state = mState;
        if ((state == cShadowLinkBattleState_Win || state == cShadowLinkBattleState_Lose || state == cShadowLinkBattleState_Draw) && sShadowLinkMgr->requestReturn(1)) {
            mIsFinished = false;
            sMenuMgr->closeMessage();
            changeState(cShadowLinkBattleState_End);
        }
    }
}

void ShadowLinkBattle::startFight(s32 shadowLinkId)
{
    changeState(cShadowLinkBattleState_Fight);
    mShadowLinkId = shadowLinkId;
}

void ShadowLinkBattle::onShadowLinkDead()
{
    if (mState == cShadowLinkBattleState_Fight) mIsShadowLinkDead = true;
    mShadowLinkId = 0;
}

void ShadowLinkBattle::refreshShadowLinkItems()
{
    EnemyShadowLink* shadowLink = getShadowLink();
    if (!shadowLink) return;
    shadowLink->refreshItems();
}

// Ends the battle when the time is up or somebody has no hearts left, and notes what counts for the medals.
void ShadowLinkBattle::update()
{
    u32* p4;
    s32 timeLeft;
    s32 isEventRunning;
    f32 x;
    bool isShadowLinkDead2;
    PadMgr* sPadMgr2;
    bool v9;
    sead::Vector3f* playerPosition;
    f32 distanceX;
    if (mNeedsBgm) {
        mNeedsBgm = false;
        bool v = sSoundMgr->isBgmPlaying();
        if (!v) sSoundMgr->playLocationBgmNow(true);
    }
    mResultEvent->updateCamera();
    ShadowLinkBattleState state = mState;
    s32 stateFrame3 = mStateFrame + 1;
    mStateFrame = stateFrame3;
    switch (state) {
    case cShadowLinkBattleState_Fight:
        sPadMgr2 = sPadMgr;
        if ((s32)(sPadMgr2->mPads[2].mBase.mPadTrig & 0x18) != 0) {
            u32* p = &mMedals->mConditions[0];
            s32 v8 = p[1] | 0x10000;
            p[1] = v8;
            mMedals->mConditions[1] = v8 | 0x20000;
        }
        if ((s32)(sPadMgr2->mPads[2].mBase.mPadTrig & 2) != 0) {
            u32* p2 = &mMedals->mConditions[0];
            p2[1] |= 0x20000;
        }
        v9 = sPlayerMgr->isPlayerScaled();
        if (v9) {
            u32* p3 = &mMedals->mConditions[0];
            p3[1] |= 0x1000;
        }
        playerPosition = sPlayerMgr->mPlayerPosition;
        distanceX = playerPosition->x - mStartPosition.x;
        if (!(distanceX > 0.0f)) distanceX = -distanceX;
        if (distanceX < 0.1f) {
            f32 distanceY = playerPosition->y - mStartPosition.y;
            if (!(0.0f < distanceY)) distanceY = -distanceY;
            if (distanceY < 0.1f) {
                f32 distanceZ = playerPosition->z - mStartPosition.z;
                if (!(0.0f < distanceZ)) distanceZ = -distanceZ;
                if (distanceZ < 0.1f) goto L6C;
            }
        }
        p4 = &mMedals->mConditions[0];
        p4[1] |= 0x4000;
    L6C:;
        timeLeft = mTimeLeft;
        isEventRunning = sEventMgr->mCurrent ? 1 : 0;
        if (timeLeft > 0 && isEventRunning == 0) {
            mTimeLeft = timeLeft - 1;
            ShadowLinkMenu* shadowLinkMenu = sMenuMgr->mShadowLinkMenu;
            if (timeLeft - 1 == 0xB4) {
                shadowLinkMenu->showCountdown(2);
            } else if (timeLeft - 1 > 0xB4) {
                if (timeLeft - 1 == 0xF0) {
                    shadowLinkMenu->showCountdown(1);
                } else if (timeLeft - 1 == 0x12C) {
                    shadowLinkMenu->showCountdown(0);
                }
            } else if (timeLeft - 1 == 0x3C) {
                shadowLinkMenu->showCountdown(4);
            } else if (timeLeft - 1 == 0x78) {
                shadowLinkMenu->showCountdown(3);
            }
        }
        if (!mIsShadowLinkDead && !getShadowLink()) mIsShadowLinkDead = true;
        if (!mIsPlayerDead) {
            s32 life = sPlayerMgr->getLife();
            if (life == 0 && !sPlayerMgr->hasFairyLeft()) {
                mIsPlayerDead = true;
            } else if (!mIsPlayerDead) {
                goto LC8;
            }
        }
        if (mIsShadowLinkDead) {
            changeState(cShadowLinkBattleState_Draw);
            return;
        }
        if (mIsPlayerDead) {
            changeState(cShadowLinkBattleState_Lose);
            return;
        }
    LC8:;
        isShadowLinkDead2 = mIsShadowLinkDead;
        if (isShadowLinkDead2) {
            changeState(cShadowLinkBattleState_Win);
            return;
        }
        if ((mTimeLeft | isEventRunning) == 0) {
            changeState(cShadowLinkBattleState_TimeUp);
            return;
        }
        break;
    case cShadowLinkBattleState_Win:
        if (stateFrame3 == 0x78) sPlayerMgr->startResultState(0);
        if (mIsTimeUp && mStateFrame == 0x82) {
            EnemyShadowLink* shadowLink = getShadowLink();
            if (shadowLink) shadowLink->playResultAnim(2);
        }
        if (!mIsFinished && mResultEvent->isFinished() && sLayoutMgr->isCaptureHidden()) goto LF4;
        break;
    case cShadowLinkBattleState_Lose:
        if (mIsTimeUp) {
            if (stateFrame3 == 0xB) sPlayerMgr->startResultState(2);
            if (mStateFrame == 1) {
                EnemyShadowLink* shadowLink7 = getShadowLink();
                if (shadowLink7) shadowLink7->playResultAnim(0);
            }
        }
        if (!mIsFinished) {
            s32 stateFrame = mStateFrame;
            if (!mIsTimeUp) {
                if ((u32)stateFrame >= 0x14A) goto LF4;
            } else if ((u32)stateFrame >= 0xB4 && mResultEvent->isFinished()) {
                goto LF4;
            }
        }
        break;
    case cShadowLinkBattleState_Draw:
        if (mIsTimeUp && stateFrame3 == 0x1E) {
            sPlayerMgr->startResultState(1);
            if (mStateFrame == 0x1E) {
                EnemyShadowLink* shadowLink13 = getShadowLink();
                if (shadowLink13) shadowLink13->playResultAnim(1);
            }
        }
        if (!mIsFinished) {
            s32 stateFrame2 = mStateFrame;
            if (!mIsTimeUp) {
                if ((u32)stateFrame2 >= 0x14A) goto LF4;
                return;
            }
            if ((u32)stateFrame2 >= 0xB4 && mResultEvent->isFinished()) goto LF4;
        }
        break;
    case cShadowLinkBattleState_None: case cShadowLinkBattleState_TimeUp: default:
        break;
    }
    return;
LF4:;
    mIsFinished = true;
}

ShadowLinkBattle::ShadowLinkBattle(ShadowLinkMgr* mgr, u32* medals, s32 winNum, s32 winStreak, s32 reward)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mReward = reward;
    mState = cShadowLinkBattleState_None;
    mStateFrame = 0;
    mTimeLeft = 0;
    mNeedsBgm = true;
    mNeedsResultEvent = false;
    mIsFinished = false;
    mIsPlayerDead = false;
    mIsShadowLinkDead = false;
    mIsTimeUp = false;
    mStartPosition.x = 0.0f;
    mStartPosition.y = 0.0f;
    mStartPosition.z = 0.0f;
    mPlayerDamage = 0;
    mShadowLinkDamage = 0;
    f32 x5 = data_00694810;
    f32 x6 = data_00694814;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        mEventReceiver.mDefaultDelegate.mObject = (ActorBase*)this;
        (f32&)mEventReceiver.mDefaultDelegate.mFunction = x5;
        (f32&)mEventReceiver.mDefaultDelegate.mAdjust = x6;
        field<s32>(this, 0x60) = (s32)data_006F7B18;
    }
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
    mShadowLinkId = 0;
    mMedals = new ShadowLinkMedals(this, medals, winNum, winStreak);
    mResultEvent = new ShadowLinkResultEvent(this, reward);
    sEventMgr->addReceiver(&mEventReceiver);
}

ShadowLinkBattle::~ShadowLinkBattle()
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

void ShadowLinkResultEvent::startCameraReturn()
{
    mCamera->startReturn();
}

void ShadowLinkResultCamera::startReturn()
{
    mReturnTimer = 0x3C;
}

void ShadowLinkResultEvent::updateCamera()
{
    mCamera->update();
}

// Starts the event unless one of a higher priority runs.
bool ShadowLinkResultEvent::requestResult(u32* newMedals, bool isTimeUp)
{
    bool isRequested = requestFlow(sCrossBattleResultFlowName, false);
    if (isRequested) {
        ShadowLinkResultStep step = mStep;
        mNewMedals = newMedals;
        mIsTimeUp = isTimeUp;
        if (step == cShadowLinkResultStep_None) changeStep(cShadowLinkResultStep_Camera);
        isRequested = true;
    }
    return isRequested;
}

// A lost battle earns nothing and ends the streak; a draw earns nothing.
void ShadowLinkMedals::update()
{
    s32 isBroken;
    s32 medal;
    s32 medal2;
    s32 v;
    s32 v2;
    s32 v3;
    s32 medal3;
    s32 isMet;
    s32 v7;
    s32 v8;
    s32 v9;
L0_0:;
    u32 conditions = mConditions[0];
    if ((s32)(conditions & 2) == 0) goto LB;
    goto L7;
LB:;
    if ((s32)(conditions & 4) == 0) goto L10;
    goto LD;
L10:;
    if ((s32)(conditions & 1) == 0) goto L78;
    goto L12;
L78:;
    medal2 = 0;
    v = medal2 >> 5;
    v2 = lsl(1, medal2 & 0x1F);
    if ((s32)(mMedals[v] & v2) == 0) goto L86;
    goto L80;
L12:;
    medal = 0;
    v3 = mWinNum + 1;
    mWinStreak++;
    mWinNum = v3;
L1A:;
    medal3 = (u8)medal;
    if (medal3 == 0x1D) goto L4F;
    goto L1D;
L4F:;
    isMet = sPlayerMgr->isInvincible();
    goto L5C;
L1D:;
    if (medal3 > 0x1D) goto L2B;
    goto L1E;
L2B:;
    if (medal3 == 0x2D) goto L54;
    goto L2D;
L54:;
    isBroken = (mConditions[1] & 0x2000) >> 0xD;
    goto L5B;
L2D:;
    if (medal3 == 0x2E) goto L58;
    goto L2F;
L58:;
    isBroken = (mConditions[1] & 0x4000) >> 0xE;
    goto L5B;
L2F:;
    if (medal3 == 0x30) goto L67;
    goto L31;
L67:;
    isBroken = (mConditions[1] & 0x10000) >> 16;
    goto L5B;
L31:;
    if (medal3 == 0x31) goto L6B;
    goto L33;
L6B:;
    isBroken = (mConditions[1] & 0x20000) >> 0x11;
L5B:;
    isMet = isBroken ^ 1;
    goto L5C;
L1E:;
    if (medal3 == 2) goto L42;
    goto L20;
L42:;
    if (mWinNum < 0xA) goto L75;
L5E_420_2:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
    goto L6F;
L20:;
    if (medal3 >= 2) goto L26;
    goto L21;
L26:;
    if (medal3 == 3) goto L46;
    goto L28;
L46:;
    if (mWinNum < 0x14) goto L75;
L5E_460_3:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
    goto L6F;
L28:;
    if (medal3 != 0x1A) goto L33;
L4A:;
    isMet = sPlayerMgr->isUsingHintGlasses();
L5C:;
    if (isMet == 0) goto L75;
L5E_5C0_4:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
    goto L6F;
L21:;
    if (medal3 == 0) goto L3A;
    goto L23;
L3A:;
    if (mWinNum < 1) goto L75;
L5E_3A0:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
    goto L6F;
L23:;
    if (medal3 != 1) goto L33;
    goto L3E;
L33:;
    if ((s32)(mConditions[((u32)medal3 >> 5)] & lsl(1, medal3 & 0x1F)) == 0) goto L75;
L5E:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
    goto L6F;
L3E:;
    if (mWinNum < 5) goto L75;
L5E_3E0_1:;
    v7 = (u8)medal;
    v8 = (u32)v7 >> 5;
    v9 = lsl(1, v7 & 0x1F);
    if ((s32)(mMedals[v8] & v9) != 0) goto L75;
L6F:;
    if ((u32)v7 >= 0x32) goto L75;
L72:;
    mNewMedals[v8] = v9 | mNewMedals[v8];
L75:;
    medal++;
    if (medal < 0x32) goto L1A;
L78_750:;
    medal2 = 0;
    v = medal2 >> 5;
    v2 = lsl(1, medal2 & 0x1F);
    if ((s32)(mMedals[v] & v2) == 0) goto L86;
L80:;
    if ((u32)medal2 >= 0x32) goto L86;
L83:;
    mNewMedals[v] &= ~v2;
L86:;
    medal2++;
    if (medal2 < 0x32) goto L79_860;
    goto L89;
L79_860:;
    v = medal2 >> 5;
    v2 = lsl(1, medal2 & 0x1F);
    if ((s32)(mMedals[v] & v2) == 0) goto L86;
    goto L80;
L89:;
    return;
LD:;
    mNewMedals[0] = 0;
    mNewMedals[1] = 0;
    return;
L7:;
    mNewMedals[0] = 0;
    mNewMedals[1] = 0;
    mWinStreak = 0;
}

void SRCJudge::show(s16 kind, s32 position)
{
    s32 paneName[2];
    s32 paneName2[3];
    nw::lyt::Pane* positionPane;
    nw::lyt::Pane* state = (nw::lyt::Pane*)(u8)mState;
    if (!state) {
        state = (nw::lyt::Pane*)(u8)mNextState;
        if (!state) {
            AnimLayout* layout = mLayout;
            ((LayoutAnim*)&mInMode)->stop();
            mInLayout = layout;
            mInAnim = kind;
            nw::lyt::Pane* judgePane = NULL;
            mInMode = 0;
            for (s32 index = 0; index < 3; index++) {
                state = layout->findPane(sSRCJudgeTPaneNames[index]);
                if (index != kind) {
                    if (state) {
                        u8 flags = state->mFlags;
                        if ((flags & 1) != 0) state->mFlags = flags & 0xFE;
                    }
                } else {
                    if (state) {
                        u8 flags2 = state->mFlags;
                        if ((flags2 & 1) == 0) {
                            state->mFlags = flags2 & 0xFE | 1;
                            layout->mFlags |= 2;
                        }
                    }
                    judgePane = state;
                }
            }
            if (judgePane) {
                state = (nw::lyt::Pane*)data_006F5988;
                if (position == 1) {
                    field<s32>(((sead::SafeString*)paneName), 0x0) = (s32)state;
                    ((sead::SafeString*)paneName)->mStringTop = "N_PosC_00";
                    state = layout->findPane((*(sead::SafeString*)paneName));
                    positionPane = state;
                } else {
                    if (position != 2) goto L55;
                    field<s32>(((sead::SafeString*)paneName2), 0x0) = (s32)state;
                    ((sead::SafeString*)paneName2)->mStringTop = "N_PosT_00";
                    state = layout->findPane((*(sead::SafeString*)paneName2));
                    positionPane = state;
                }
                if (positionPane) {
                    nw::lyt::Pane* parent = judgePane->mParent;
                    if (parent) parent->removeChild(judgePane);
                    positionPane->appendChild(judgePane);
                    state = (nw::lyt::Pane*)(layout->mFlags | 2);
                    layout->mFlags = (s32)state;
                }
            }
        L55:;
            mNextState = 1;
        }
    }
}

bool ShadowLinkMgr::requestReturn(s32 a1)
{
    return sStageMgr->requestChange(&mReturnLocation, (FaderKind)(a1 != 0 ? 0xD : 2), false);
}

bool ShadowLinkResultEvent::isFinished()
{
    return mStep == cShadowLinkResultStep_End ? 1 : 0;
}
