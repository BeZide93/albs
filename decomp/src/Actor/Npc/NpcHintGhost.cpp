#include "Actor/Npc/NpcHintGhost.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHintGhostStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Message/SpeakerKind.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/GameCoinThread.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

// Only with the hint glasses on.
s32 NpcHintGhost::startAction(ActionInfo* info)
{
    s32 action = sPlayerMgr->isUsingHintGlasses();
    if (action != 0) {
        mIsTalkRequested = true;
        action = TalkActor::startAction(info);
        if (action == 0xB) sIsHintGhostTalking = true;
    }
    return action;
}

// 0 and 2 wait for the Play Coins, 1 uses one, 3 gives the hint, 4 and 5 set and clear a flag of the counters.
bool NpcHintGhost::updateTalkAction(s32 action)
{
    s32 file[2];
    s32 label[3];
    CounterDisplay* counterDisplay;
    s32 flags;
    s32 result;
    GameCoinThread* gameCoinThread;
    const char* fileName;
    s32 i;
    TalkFlowPlayer* flowPlayer;
    MenuMgr* sMenuMgr2 = sMenuMgr;
    u16* p = &sSceneMgr->mSettings.mAddress.mAreaNames[950];
    switch (action) {
    case 0:
        result = field<u8>(field<s32>(p, 0x130), 0x8E);
        if (result == 0) return result;
        goto L22;
    case 1:
        ((GameCoinThread*)field<s32>(p, 0x130))->requestUse(1);
        gameCoinThread = sSceneMgr->mGameCoinThread;
        if (!gameCoinThread->mIsAsleep) return false;
        gameCoinThread->wakeUp();
        goto L22;
    case 2:
        result = field<u8>(field<s32>(p, 0x130), 0x8E);
        if (result == 0) return result;
        goto L22;
    case 3:
        fileName = mMessageFile.cstr();
        i = 0;
        while (fileName[i] != 0) {
            i++;
            if (i <= 0x40000) continue;
        L5B:;
            mTalkEvent.changeFlow(mMessageLabel);
            goto L22;
        }
        if (i > 0x40000 || i <= 0) goto L5B;
        flowPlayer = mTalker.mFlowPlayer;
        new (((sead::SafeString*)label)) sead::SafeString(mMessageLabel.cstr());
        new (((sead::SafeString*)file)) sead::SafeString(mMessageFile.cstr());
        return flowPlayer->showSingleMessage((*(sead::SafeString*)file), (*(sead::SafeString*)label));
    case 4:
        counterDisplay = sMenuMgr2->mCounterDisplay;
        flags = counterDisplay->mFlags | 16;
        break;
    case 5:
        counterDisplay = sMenuMgr2->mCounterDisplay;
        flags = counterDisplay->mFlags & ~16;
        break;
    default:
        return false;
    }
    counterDisplay->mFlags = flags;
L22:;
    result = 1;
    return result;
}

// Branch 0: 0 if there is a Play Coin to use. Branch 1: the first argument is 1.
s32 NpcHintGhost::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 result;
    if (branch == 0) {
        GameCoinThread* gameCoinThread = sSceneMgr->mGameCoinThread;
        if (gameCoinThread->mIsCoinNumRead && gameCoinThread->mCoinNum != 0) goto L13;
    } else if (branch == 1) {
        result = (u16)mArgs[0];
        if (result == 1) return result;
        goto L13;
    }
    return 1;
L13:;
    result = 0;
    return result;
}

void NpcHintGhost::executeAppear()
{
    u32 timer = mStateMachine.mTimer;
    setScaleRate((f32)(s32)timer * 0.06666667f);
    if ((s32)timer < 0xF) return;
    mNpcFlags |= 8;
    setScaleRate(1.0f);
    changeState(0, 0);
}

void NpcHintGhost::updateNpc()
{
    mHeadHeight = 0.8f;
    s8 state = mStateMachine.mState;
    StateMachine<NpcHintGhost>::Execute* execute = mStateMachine.mExecute;
    StateMachine<NpcHintGhost>::Execute* p = &execute[state];
    s32 v = field<s32>(execute, state * 8 + 0x4);
    s32 v2 = (s32)((u8*)mStateMachine.mOwner + (v >> 1));
    ((void (*)(s32))((v & 1) == 0 ? field<s32>(p, 0x0) : field<s32>(field<s32>(p, 0x0), field<s32>(v2, 0x0))))(v2);
    EventPlayer* events = mStateMachine.mEvents;
    s32 v5 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v5;
    if (events) events->update(true, (f32)(u32)v5);
    bool v8 = sPlayerMgr->isUsingHintGlasses();
    if (!v8) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 5 && state2 != 6) {
            if (state2 == 0) {
                changeState(5, 0);
            } else {
                changeState(6, 0);
            }
        }
    }
    applyVelocity();
    updateModel();
}

void NpcHintGhost::onTalkEnd()
{
    sIsHintGhostTalking = false;
    NpcHintGhostStateBase::onTalkEnd();
}

void NpcHintGhost::setScaleRate(f32 rate)
{
    if (rate < 0.01f) {
        rate = 0.01f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    f32 scale = rate * 1.15f;
    mScale = scale;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
}

void NpcHintGhost::executeDisappear()
{
    u32 timer = mStateMachine.mTimer;
    setScaleRate(1.0f - (f32)(s32)timer * 0.06666667f);
    if ((s32)timer < 0xF) return;
    setScaleRate(0.01f);
    changeState(6, 0);
}

void NpcHintGhost::enterAppear()
{
    mFirstState = 0;
}

void NpcHintGhost::onEventCalc(Event* event)
{
    if (mIsTalkRequested && startTalk(&sNpcHintGhostTalkLabel)) mIsTalkRequested = false;
}

void NpcHintGhost::executeDisappearWait()
{
    if ((s32)mStateMachine.mTimer <= 1) {
        hide();
        setScaleRate(0.01f);
    }
    if (!sPlayerMgr->isUsingHintGlasses()) return;
    show(true);
    disableCollision();
    setScaleRate(0.01f);
    changeState(7, 0);
}

void NpcHintGhost::executeEventFlagWait()
{

}

void NpcHintGhost::enterDisappear()
{
    mNpcFlags &= ~8;
}

void NpcHintGhost::initJoints()
{
    mHeadJoint = mModel->findJoint("Head");
    mSpineJoint = 1;
}

void NpcHintGhost::enterDisappearWait()
{
    mNpcFlags &= ~8;
    hide();
    setScaleRate(0.01f);
}

void NpcHintGhost::enterEventFlagWait()
{

}

void NpcHintGhost::onSpeakStart()
{
    sSceneMgr->mGameCoinThread->requestRead();
    GameCoinThread* gameCoinThread = sSceneMgr->mGameCoinThread;
    if (gameCoinThread->mIsAsleep) gameCoinThread->wakeUp();
    NpcHintGhostStateBase::onSpeakStart();
}

NpcHintGhost::NpcHintGhost(ActorParam* param)
    : NpcHintGhostStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(6, 0, "NPC\203\124\203\223\203\166\203\213" /* NPCサンプル */, &sNpcHintGhostAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcHintGhost::enterWait, &NpcHintGhost::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcHintGhost::enterWalk, &NpcHintGhost::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcHintGhost::enterEvent, &NpcHintGhost::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcHintGhost::enterEventEnd, &NpcHintGhost::executeEventEnd, &NpcHintGhost::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcHintGhost::enterHide, &NpcHintGhost::executeHide, &NpcHintGhost::exitHide);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &NpcHintGhost::enterDisappear, &NpcHintGhost::executeDisappear, NULL);
    mStateMachine.registerState(cState_DisappearWait, "cState_DisappearWait", &NpcHintGhost::enterDisappearWait, &NpcHintGhost::executeDisappearWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &NpcHintGhost::enterAppear, &NpcHintGhost::executeAppear, NULL);
    mStateMachine.registerState(cState_EventFlagWait, "cState_EventFlagWait", &NpcHintGhost::enterEventFlagWait, &NpcHintGhost::executeEventFlagWait, NULL);
    mFirstState = 8;
    disableCollision();
    if (!sPlayerMgr->isUsingHintGlasses()) {
        changeState(6, 0);
    } else {
        changeState(0, 0);
        mFirstState = 0;
    }
    setParam(&sNpcHintGhostParam);
    updateModel();
    s32 fileLength = param->getModelNameFile(&mMessageFile);
    s32 labelLength = param->getModelNameLabel(&mMessageLabel);
    if (fileLength < 0) {
        if (labelLength >= 0) {
            *((char*)mMessageFile.mStringTop) = 0;
            goto L1C9;
        }
    } else if (labelLength >= 0) {
        goto L1C9;
    }
    mMessageFile.copy("Common");
    mMessageLabel.copy("cmn_debug_goal_on");
L1C9:;
    mNpcFlags |= 0x450;
    sIsHintGhostTalking = false;
}

NpcHintGhost::~NpcHintGhost()
{

}

void TalkFlowPlayer::initTalkers(Talker* talker)
{
    sead::Vector3f cameraPosition;
    f32 x;
    sead::ListNode* next;
    s32 talkersOffset;
    sead::ListNode* listNode;
    clearTalkers();
    if (talker && !mReplacesMainTalker) {
        Talker* mainTalker = mMainTalker;
        mEventTalker = talker;
        if (!mainTalker) mMainTalker = talker;
        mSpeaker = talker;
        mMainTalker = talker;
        mTalkers.mStartEnd.insertFront((sead::ListNode*)((u8*)talker + mTalkersOffset));
        mTalkers.mCount++;
        talker->onSpeakStart();
        mEventTalker = talker;
        addTalker(0x64);
        MainCamera* camera = sCameraMgr->mCamera;
        f32 x13 = camera->mAt.x;
        f32 y = camera->mAt.y;
        cameraPosition.z = camera->mAt.z;
        cameraPosition.x = x13;
        cameraPosition.y = y;
        Actor* actor = talker->getActor();
        cameraPosition.z = actor->mPosition.z;
        Actor* actor7 = talker->getActor();
        cameraPosition.x = actor7->mPosition.x;
        startTalkCamera(&cameraPosition);
    } else {
        addTalker(0x64);
        setSpeaker(0x64);
        Talker* speaker = mSpeaker;
        mMainTalker = speaker;
        mEventTalker = speaker;
    }
    if (mTalkers.mCount <= 0) {
        next = NULL;
    } else {
        next = mTalkers.mStartEnd.mNext;
        if (!next) return;
        next = (sead::ListNode*)((u8*)next + -mTalkersOffset);
    }
    if (next) {
        do {
            field<s32>(next, 0x18) = (s32)mSpeaker;
            talkersOffset = mTalkersOffset;
            next = (sead::ListNode*)field<s32>(next, talkersOffset + 0x4);
            if ((s32)next == (s32)&mTalkers) break;
            listNode = next;
            next = (sead::ListNode*)((u8*)next + -talkersOffset);
        } while ((u32)(s32)listNode != (u32)talkersOffset);
    }
}

// The thread reads the number of Play Coins the next time it wakes up.
void GameCoinThread::requestRead()
{
    mIsUseRequested = false;
    mIsCoinNumRead = false;
}

// The thread takes the Play Coins the next time it wakes up.
void GameCoinThread::requestUse(u16 num)
{
    mIsUseRequested = true;
    mUseNum = num;
}

// Ends the flowchart that runs and starts another one with the same talker.
void TalkEvent::changeFlow(const sead::SafeString& label)
{
    SpeakerKind speakerKind = mFlowPlayer.mSpeakerKind;
    mFlowPlayer.TalkFlowPlayer::end();
    mFlowPlayer.TalkFlowPlayer::start(label);
    mFlowPlayer.initTalkers(mTalker);
    mFlowPlayer.setSpeakerKind(speakerKind);
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    flowMgr->mPlayer = getFlowPlayer();
}

s32 NpcHintGhost::getAction(ActionInfo* info)
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 distanceX = mPosition.x - playerPosition->x;
    f32 distanceZ = mPosition.z - playerPosition->z;
    if (distanceX * distanceX + distanceZ * distanceZ < 0.09f) return 0;
    return NpcBase::getAction(info);
}

s32 NpcHintGhost::getTalkPosition(sead::Vector3f* out)
{
    if (out) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 playerX = playerPosition->x;
            f32 playerZ = playerPosition->z;
            f32 distanceX = mPosition.x - playerX;
            f32 distanceZ = mPosition.z - playerZ;
            if (distanceX * distanceX + distanceZ * distanceZ < 0.64000005f) {
                f32 playerY = playerPosition->y;
                out->z = playerZ;
                out->x = playerX;
                out->y = playerY;
                moveByAngle(out, *sPlayerMgr2->mPlayerAngle, 1.0f);
                out->y = mPosition.y + mHeadHeight;
                return (s32)&mInteractOffset.z;
            }
        }
    }
    return NpcBase::getTalkPosition(out);
}

// What the name has in front of a slash. The result is its length, or -1 if there is no slash.
s32 ActorParam::getModelNameFile(sead::FixedSafeString<256>* outFile)
{
    if (outFile && mModelName) {
        s32 slashPos = findText(*mModelName, "/");
        if (slashPos != 0) {
            sead::SafeString* modelName = mModelName;
            const char* stringTop = outFile->mStringTop;
            s32 copyLength = slashPos;
            if (slashPos < 0) copyLength = modelName->calcLength();
            s32 bufferSize = outFile->mBufferSize;
            if (bufferSize <= copyLength) copyLength = bufferSize - 1;
            memcpy((void*)stringTop, (void*)modelName->cstr(), copyLength);
            ((char*)stringTop)[copyLength] = 0;
            return slashPos;
        }
    }
    return -1;
}

s32 ActorParam::getActorId()
{
    return mProfile->mId;
}

// What the name has behind a slash. The result is its length, or -1 if there is no slash.
s32 ActorParam::getModelNameLabel(sead::FixedSafeString<256>* outLabel)
{
    if (outLabel && mModelName) {
        s32 slashPos = findText(*mModelName, "/");
        if (slashPos >= 0) {
            s32 nameLength = mModelName->calcLength();
            s32 labelLength = nameLength - slashPos - 1;
            s32 copyLength = labelLength;
            const char* labelStart = &mModelName->cstr()[slashPos + 1];
            const char* stringTop = outLabel->mStringTop;
            if (labelLength < 0) copyLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(labelStart))->calcLength();
            s32 bufferSize = outLabel->mBufferSize;
            if (bufferSize <= copyLength) copyLength = bufferSize - 1;
            memcpy((void*)stringTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(labelStart))->cstr(), copyLength);
            ((char*)stringTop)[copyLength] = 0;
            return labelLength;
        }
    }
    return -1;
}

bool NpcHintGhost::updateWait(bool looksAtPlayer)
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

void NpcHintGhost::enterWait()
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

void NpcHintGhost::executeWait()
{
    updateWait(true);
}
