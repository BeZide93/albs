#include "Event/TalkFlowPlayerParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/FlowNodeType.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/S_007260E4.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern S_007260E4* data_007260E4;
extern s32 data_007260E8;
extern u8 data_007269AC[];

void PlayerMgr::walkOnRail(u8 rail, u8 isReversed, f32 speed)
{
    mStateMgr->walkOnRail(rail, isReversed, speed);
}

// Whom a number in a flowchart means: 0 the speaker, 0x64 the player, 0x65 Zelda, 0xC8 to 0xCA the attention points.
s32 TalkFlowPlayer::getActorId(s32 id)
{
    s32* actorId;
    s32 result;
    if (id == 0) return getSpeakerActor()->getActorId();
    if (id != 0x64) {
        if (id == 0x65) {
            actorId = &cActorId_NpcZelda;
        } else if (id == 0xC8) {
            actorId = &cActorId_NpcAttention1;
        } else if (id == 0xC9) {
            actorId = &cActorId_NpcAttention2;
        } else {
            if (id != 0xCA) {
                result = (u32)(id - 1) < 0x4F ? sFlowActorIds[id] : 0xFFFF;
                return result;
            }
            actorId = &cActorId_NpcAttention3;
        }
        return *actorId;
    }
    result = cActorId_PlayerObject;
    return result;
}

TalkActor* TalkFlowPlayer::findSceneActor(s32 id)
{
    Actor* actor = findActor(id);
    TalkActor* talkActor = sead::DynamicCast<TalkActor>(actor);
    return talkActor;
}

// Lets the camera follow the walking actor, then goes on with the flowchart.
void FlowPlayer::calc()
{
    if (mIsTrailWaitSkipped && mCameraFollowsWalk) {
        s32 walkActor = mWalkActor;
        if (walkActor == 0x64) {
            moveCamera(sPlayerMgr->mPlayerPosition);
        } else {
            Actor* actor = findActor(walkActor);
            TalkActor* talkActor = sead::DynamicCast<TalkActor>(actor);
            if (talkActor) moveCamera(&talkActor->mPosition);
        }
    }
    update();
}

void TalkFlowPlayer::end()
{
    clearTalkers();
    FlowPlayer::end();
}

// 0 is the main talker, 100 the player.
bool TalkFlowPlayer::setSpeaker(s32 id)
{
    sead::Vector3f speakerDirection;
    sead::Vector3f playerDirection;
    s32 talker;
    s32 talkersOffset;
    s32 nextNode;
    s32 isChanged;
    f32 x;
    if (id == 0) {
        Talker* speaker = mSpeaker;
        if (speaker) speaker->onSpeakEnd();
        Talker* mainTalker = mMainTalker;
        mSpeaker = mainTalker;
        mainTalker->onSpeakStart();
        mEventTalker = mSpeaker;
    } else if (id == 0x64) {
        Talker* speaker2 = mSpeaker;
        if (speaker2) speaker2->onSpeakEnd();
        PlayerTalker* playerTalker = sPlayerMgr->getPlayerTalker();
        mSpeaker = playerTalker;
        playerTalker->onSpeakStart();
        mEventTalker = mSpeaker;
    } else {
        TalkActor* talkActor = findTalkActor(id);
        if (!talkActor) {
            addTalker(id);
            talkActor = findTalkActor(id);
            if (!talkActor) goto L4A;
        }
        if (!talkActor->mIsDead) {
            Talker* speaker3 = mSpeaker;
            if (speaker3) {
                Actor* actor = speaker3->getActor();
                Talker* speaker4 = mSpeaker;
                if (actor == talkActor) {
                    mEventTalker = speaker4;
                    isChanged = 0;
                    return isChanged;
                }
                speaker4->onSpeakEnd();
            }
            mSpeaker = &talkActor->mTalker;
            talkActor->mTalker.onSpeakStart();
            mEventTalker = mSpeaker;
        }
    }
L4A:;
    Talker* speaker5 = mSpeaker;
    if (speaker5) {
        s32 specialId = 0x64;
        if (id != specialId) specialId = 0xC8;
        if (id != specialId && id != 0xC9 && id != 0xCA && speaker5->getActor() && !mPlayerTurnsBody) {
            makeVector(&playerDirection, *sPlayerMgr->mPlayerAngle, 1.0f);
            Actor* speakerActor = mSpeaker->getActor();
            makeVector(&speakerDirection, speakerActor->mAngle, 1.0f);
            speakerDirection.y = 0.0f;
            PlayerMgr* playerMgr = sPlayerMgr;
            if (!(playerDirection.x * speakerDirection.x + 0.0f * 0.0f + playerDirection.z * speakerDirection.z >= 0.0f)) {
                playerMgr->getPlayerTalker()->mTurnsBody = false;
            } else {
                playerMgr->getPlayerTalker()->mTurnsBody = true;
            }
        }
        if (mTalkers.mCount <= 0) {
            talker = 0;
        } else {
            sead::ListNode* next = mTalkers.mStartEnd.mNext;
            if (!next) goto L92;
            talker = (s32)((u8*)next + -mTalkersOffset);
        }
        if (talker != 0) {
            do {
                field<s32>(talker, 0x18) = (s32)mSpeaker;
                talkersOffset = mTalkersOffset;
                nextNode = field<s32>(talker, talkersOffset + 0x4);
                if ((u32)nextNode == (u32)(s32)&mTalkers) break;
                talker = nextNode - talkersOffset;
            } while (nextNode != talkersOffset);
        }
    }
L92:;
    isChanged = 1;
    return isChanged;
}

s32 TalkFlowPlayer::executeEvent()
{
    Talker* speaker;
    LMS_FlowNode* node = mNode;
    u16 kind = node->mKind;
    if (kind != 7) {
        if (kind >= 7) {
            if (kind == 0x22) {
                s32 turnsBody = getParamPart(2);
                s32 targetId = getParamPart(1);
                setTalkTarget(getParamPart(0), targetId, turnsBody);
                return 0;
            }
            if (kind == 0x23) {
                clearTalkTarget(node->mParam);
                return 0;
            }
            if (kind == 0x30) mStartCameraRequest.~CameraRequest();
        } else {
            if (kind == 4) {
                s32 param = node->mParam;
                if (param == 0) {
                    speaker = mSpeaker;
                } else if (param == 0x64) {
                    speaker = (Talker*)sPlayerMgr->getPlayerTalker();
                } else {
                    speaker = findTalker(param);
                    if (!speaker) return 0;
                }
                mEventTalker = speaker;
                return 0;
            }
            if (kind == 5) {
                addTalker(node->mParam);
                return 0;
            }
            if (kind == 6) {
                removeTalker(node->mParam);
                return 0;
            }
        }
        return MessageFlowPlayer::executeEvent();
    }
    MenuMgr* menuMgr = sMenuMgr;
    if (menuMgr && !menuMgr->isMessageClosed()) {
        closeMessage();
        return 2;
    }
    setSpeaker(mNode->mParam);
    return 0;
}

void TalkFlowPlayer::clearTalkTarget(s32 id)
{
    s32 v;
    if (id == 0) {
        mSpeaker->mTalkTarget = NULL;
        Actor* speakerActor = mSpeaker->getActor();
        TalkActor* talkActor = sead::DynamicCast<TalkActor>(speakerActor);
        v = (s32)talkActor;
        if (v != 0) vcall<void>(v, 0x8C, 0, 0);
    } else if (id == 0x64) {
        v = (s32)sPlayerMgr->getPlayerTalker();
        field<s32>(v, 0x18) = 0;
    } else {
        v = (s32)findTalker(id);
        Talker* talker = (Talker*)v;
        if (talker) {
            Actor* actor7 = ((Talker*)v)->getActor();
            v = (s32)data_007260E4;
            if ((v & 1) == 0) {
                v = __cxa_guard_acquire((s32*)&data_007260E4);
                if (v != 0) {
                    data_007260E8 = (s32)data_006F6314;
                    v = (s32)&data_007260E4;
                }
            }
            v = 1;
            if (sead::IsDerivedFrom<TalkActor>(actor7)) {
                Actor* otherActor = talker->getActor();
                TalkActor* talkActor2 = sead::DynamicCast<TalkActor>(otherActor);
                talkActor2->setTalkTarget(NULL, 0);
                talker->mTalkTarget = NULL;
            }
        }
    }
}

void TalkFlowPlayer::setTalkTarget(s32 id, s32 targetId, s32 turnsBody)
{
    Talker* speaker = findTalker(targetId);
    Talker* target = speaker;
    if (id == 0) {
        speaker = mSpeaker;
        if (speaker && target) speaker->mTalkTarget = target;
    } else if (id == 0x64) {
        if (target) {
            mPlayerTurnsBody = turnsBody != 0 ? 1 : 0;
            sPlayerMgr->getPlayerTalker()->mTurnsBody = turnsBody != 0 ? 1 : 0;
            sPlayerMgr->getPlayerTalker()->mTalkTarget = target;
        }
    } else {
        speaker = findTalker(id);
        Talker* talkerOfId = speaker;
        if (!talkerOfId) {
            addTalker(id);
            speaker = findTalker(id);
            talkerOfId = speaker;
        }
        if (target && talkerOfId) {
            Actor* actor = speaker->getActor();
            speaker = (Talker*)actor->mIsDead;
            if (!speaker) {
                Actor* checkedActor = talkerOfId->getActor();
                if (sead::IsDerivedFrom<TalkActor>(checkedActor)) {
                    Actor* turningActor = talkerOfId->getActor();
                    TalkActor* talkActor = sead::DynamicCast<TalkActor>(turningActor);
                    Actor* targetActor = target->getActor();
                    talkActor->setTalkTarget(targetActor, turnsBody != 0 ? 1 : 0);
                }
                talkerOfId->mTalkTarget = target;
            }
        }
    }
}

void TalkFlowPlayer::finish()
{
    mPlayerTurnsBody = false;
    sPlayerMgr->getPlayerTalker()->mTurnsBody = false;
    MessageFlowPlayer::finish();
}

s32 TalkFlowPlayer::evaluateBranch()
{
    LMS_FlowNode* node = mNode;
    u16 kind = node->mKind;
    if (kind != 0 && kind != 1 && kind != 2) return FlowPlayer::evaluateBranch();
    FlowBranchHandler* branchHandler = mBranchHandler;
    if (branchHandler) return vcall<s32>(branchHandler, 0x0, (u8)node->mBranchNum, (u16)node->mParam, (s32)branchHandler);
    Talker* speaker = mSpeaker;
    return vcall<s32>(speaker, 0x4, (u8)kind, (u8)node->mBranchNum, (u16)node->mParam);
}

void TalkFlowPlayer::setMessageNumbers()
{
    Talker* eventTalker = mEventTalker;
    if (eventTalker && sMenuMgr) {
        eventTalker->getNumber0();
        Talker* eventTalker2 = mEventTalker;
        s32 number0_ = eventTalker2->getNumber0();
        sMenuMgr->setMessageNumber((s16)number0_, 0);
        Talker* eventTalker3 = mEventTalker;
        eventTalker3->getNumber1();
        Talker* eventTalker4 = mEventTalker;
        s32 number1_ = eventTalker4->getNumber1();
        sMenuMgr->setMessageNumber((s16)number1_, 1);
        Talker* eventTalker5 = mEventTalker;
        eventTalker5->getNumber2();
        Talker* eventTalker6 = mEventTalker;
        s32 number2_ = eventTalker6->getNumber2();
        sMenuMgr->setMessageNumber((s16)number2_, 2);
        Talker* eventTalker7 = mEventTalker;
        if (eventTalker7->getStringFile()) {
            Talker* eventTalker8 = mEventTalker;
            if (eventTalker8->getStringLabel()) {
                Talker* eventTalker9 = mEventTalker;
                const char* label = eventTalker9->getStringLabel();
                Talker* eventTalker10 = mEventTalker;
                const char* file = eventTalker10->getStringFile();
                sMenuMgr->setMessageLabel((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(file), (sead::SafeString*)&(const sead::SafeString&)sead::SafeString(label));
            }
        }
    }
}

TalkActor* TalkFlowPlayer::findTalkActor(s32 id)
{
    Talker* talker = findTalker(id);
    if (talker) {
        Actor* actor_ = findTalker(id)->getActor();
        TalkActor* talkActor = sead::DynamicCast<TalkActor>(actor_);
        talker = (Talker*)talkActor;
    }
    return (TalkActor*)talker;
}

void TalkFlowPlayer::beginNode()
{
    s32 isReversed;
    LMS_FlowNode* node = mNode;
    if (node->mType == cFlowNodeType_Event && node->mKind == 8) {
        if (getParamByte(3) == 0) {
            MenuMgr* menuMgr = sMenuMgr;
            if (menuMgr && !menuMgr->isMessageClosed()) closeMessage();
        }
        if (getParamByte(2) == 0x64) {
            if (getParamByte(1) != 0) {
                isReversed = 1;
            } else {
                isReversed = 0;
            }
            s32 rail = getParamByte(0);
            sPlayerMgr->walkOnRail((u8)rail, isReversed, mWalkSpeed);
        }
    }
    FlowPlayer::beginNode();
}

Talker* TalkFlowPlayer::findTalker(s32 id)
{
    Talker* candidate;
    if (id == 0) return mSpeaker;
    s32 actorId_ = getActorId(id);
    sead::ListNode* next = mTalkers.mStartEnd.mNext;
    s32 talkersOffset = mTalkersOffset;
    Talker* found = NULL;
    for (;;) {
        candidate = (Talker*)((u8*)next + -talkersOffset);
        if ((u32)(s32)candidate != (u32)(s32)((u8*)this + -mTalkersOffset + 0x148)) {
            Actor* actor = candidate->getActor();
            if (actor->mProfile->mId == actorId_) break;
            next = (sead::ListNode*)field<s32>(candidate, talkersOffset + 0x4);
            continue;
        }
        return found;
    }
    found = candidate;
    return found;
}

void TalkFlowPlayer::removeTalker(s32 id)
{
    sead::ListNode* node;
    if (id == 0) {
        Talker* speaker = mSpeaker;
        speaker->onLeave();
        Talker* mainTalker = mMainTalker;
        mainTalker->mFlowPlayer = NULL;
        node = (sead::ListNode*)((u8*)mainTalker + mTalkersOffset);
        if (!node->mNext && !node->mPrev) return;
    } else if (id == 0x64) {
        PlayerTalker* playerTalker = sPlayerMgr->getPlayerTalker();
        playerTalker->onLeave();
        PlayerTalker* leavingTalker = sPlayerMgr->getPlayerTalker();
        leavingTalker->mFlowPlayer = NULL;
        node = (sead::ListNode*)((u8*)leavingTalker + mTalkersOffset);
        if (!node->mNext && !node->mPrev) return;
    } else {
        TalkActor* talkActor = findTalkActor(id);
        if (!talkActor) return;
        talkActor->mTalker.onLeave();
        talkActor->mTalker.mFlowPlayer = NULL;
        node = (sead::ListNode*)((u8*)talkActor + mTalkersOffset + 0x75C);
        if (!node->mNext && !node->mPrev) return;
    }
    node->erase();
    mTalkers.mCount--;
}

void TalkFlowPlayer::clearTalkers()
{
    s32 talkersOffset = mTalkersOffset;
    s32 end = (s32)((u8*)this + -mTalkersOffset + 0x148);
    s32 talker = (s32)((u8*)mTalkers.mStartEnd.mNext + -talkersOffset);
    s32 nextNode = field<s32>(talker, talkersOffset + 0x4);
    while (talker != end) {
        field<s32>(talker, 0x14) = 0;
        vcall<void>(talker, 0x1C);
        ((sead::ListNode*)(mTalkersOffset + talker))->erase();
        talker = nextNode - talkersOffset;
        mTalkers.mCount--;
        nextNode = field<s32>(nextNode, 0x4);
    }
    mTalkers.clear();
}

// 0 is the main talker, 100 the player.
void TalkFlowPlayer::addTalker(s32 id)
{
    Talker* talker;
    if (id == 0) {
        talker = mMainTalker;
        s32 mainNode = (s32)((u8*)talker + mTalkersOffset);
        if (field<s32>(mainNode, 0x4) != 0 || field<s32>(mainNode, 0x0) != 0) return;
    } else if (id == 0x64) {
        talker = sPlayerMgr->getPlayerTalker();
        s32 playerNode = (s32)((u8*)talker + mTalkersOffset);
        if (field<s32>(playerNode, 0x4) != 0 || field<s32>(playerNode, 0x0) != 0) return;
    } else {
        if (findTalkActor(id)) return;
        TalkActor* talkActor = findSceneActor(id);
        if (!talkActor) return;
        talker = &talkActor->mTalker;
        if (mReplacesMainTalker) mMainTalker = &talkActor->mTalker;
        s32 actorNode = (s32)((u8*)talker + mTalkersOffset);
        if (field<s32>(actorNode, 0x4) != 0 || field<s32>(actorNode, 0x0) != 0) return;
    }
    talker->mFlowPlayer = this;
    talker->onJoin();
    mTalkers.mStartEnd.insertFront((sead::ListNode*)((u8*)talker + mTalkersOffset));
    mTalkers.mCount++;
    return;
}

TalkFlowPlayer::TalkFlowPlayer()
{
    mReplacesMainTalker = false;
    mTalkers.mStartEnd.mNext = &mTalkers.mStartEnd;
    mTalkers.mCount = 0;
    mTalkersOffset = -1;
    mTalkers.mStartEnd.mPrev = &mTalkers.mStartEnd;
    mPlayerTurnsBody = false;
    mTalkersOffset = 4;
}

TalkFlowPlayer::~TalkFlowPlayer()
{
    clearTalkers();
}

void TalkFlowPlayer::start(const sead::SafeString& label)
{
    MessageFlowPlayer::start(label);
}

bool TalkFlowPlayer::isMessageDone()
{
    return MessageFlowPlayer::isMessageDone();
}

void MenuMgr::setMessageNumber(s16 value, s32 index)
{
    mMessageSlot.mNumbers[index] = value;
    MessageWindow* window = mMessageSlot.mWindow;
    if (window) {
        MessageWriter* writer = window->mText.mWriter;
        if (writer) writer->mNumbers[index] = value;
    }
}

void MenuMgr::setMessageLabel(sead::SafeString* file, sead::SafeString* label)
{
    MessageInfo info;
    info.mText = NULL;
    info.mFile = NULL;
    info.mSize = 0;
    info.mIndex = -1;
    if (sMessageMgr->getMessage(&info, *file, *label)) {
        s32 index = info.mIndex;
        const char16* text = info.mText;
        MessageFile* messageFile = info.mFile;
        s32 size = info.mSize;
        mMessageSlot.mString.mIndex = index;
        mMessageSlot.mString.mText = text;
        mMessageSlot.mString.mFile = messageFile;
        mMessageSlot.mString.mSize = size;
        MessageWindow* window = mMessageSlot.mWindow;
        if (window) {
            MessageWriter* writer = window->mText.mWriter;
            if (writer) {
                const char16* writerText = mMessageSlot.mString.mText;
                MessageFile* writerFile = mMessageSlot.mString.mFile;
                writer->mString.mSize = mMessageSlot.mString.mSize;
                writer->mString.mIndex = index;
                writer->mString.mText = writerText;
                writer->mString.mFile = writerFile;
            }
        }
    }
}

// Part 0 is the lower half of the node's parameter, parts 1 and 2 are the bytes above it.
s32 TalkFlowPlayer::getParamPart(s32 index)
{
    s32 param = mNode->mParam;
    return index == 0 ? (u16)param : (u8)lsr(param, (index << 3) + 8);
}

s32 TalkFlowPlayer::getParamByte(s32 index)
{
    return (u8)lsr(mNode->mParam, index << 3);
}

bool TalkFlowPlayer::isAtEnd()
{
    s32 isDone;
    if (mNodeIndex - 0xFF00 == 0xFF) {
        MenuMgr* menuMgr = sMenuMgr;
        if (menuMgr && menuMgr->isMessageClosed()) {
            isDone = 1;
            return isDone;
        }
    }
    isDone = 0;
    return isDone;
}

bool TalkFlowPlayer::isActorInvolved(Actor* actor)
{
    s32 talkersOffset;
    s32 nextNode;
    Talker* talker;
    s32 isInvolved;
    if (mTalkers.mCount <= 0) {
        talker = NULL;
    } else {
        sead::ListNode* next = mTalkers.mStartEnd.mNext;
        if (!next) goto L1A;
        talker = (Talker*)((u8*)next + -mTalkersOffset);
    }
    if (talker) {
        do {
            if (talker->getActor() == actor) goto L1F;
            talkersOffset = mTalkersOffset;
            nextNode = field<s32>(talker, talkersOffset + 0x4);
            if ((u32)nextNode == (u32)(s32)&mTalkers) break;
            talker = (Talker*)(nextNode - talkersOffset);
        } while (nextNode != talkersOffset);
    }
L1A:;
    if (actor->mId != mCameraTrailId) {
        isInvolved = 0;
        return isInvolved;
    }
L1F:;
    isInvolved = 1;
    return isInvolved;
}
