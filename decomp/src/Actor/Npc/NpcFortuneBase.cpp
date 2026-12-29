#include "Actor/Npc/NpcFortuneBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcFortuneShopBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjCrystalBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/StringParse.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Message/MessageSetLoad.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0070DDA0;
extern s32 data_0070DDA4;
extern u8 data_0070DDA8[];
extern u8 data_0070DDB0[];

bool LMS_GetLabelByTextIndex(LMS_Message* message, s32 index, const char* label)
{
    LMS_Block* lMS_Block = &message->mBlocks[message->mLabelBlock];
    LMS_BlockData* data = lMS_Block->mData;
    s32 size = lMS_Block->mSize;
    s32 v = (data->mNum << 3) + 4;
    while ((u32)size > (u32)v) {
        u8 v2 = field<u8>(data, v);
        if (field<s32>(data, v + v2 + 0x1) == index) {
            LMSi_MemCopy(label, (const char*)((u8*)data + v + 0x1), v2);
            ((char*)label)[v2] = 0;
            return true;
        }
        v = v + v2 + 5;
    }
    return false;
}

void LMSi_MemCopy(const char* dst, const char* src, s32 size)
{
    if (size > 0) {
        const char* p = &src[-1];
        const char* p2 = &dst[-1];
        if ((size & 1) != 0) {
            char p3 = p[1];
            p = &p[1];
            ((char*)p2)[1] = p3;
            p2 = &p2[1];
        }
        s32 v = size >> 1;
        if (v != 0) {
            do {
                v--;
                ((char*)p2)[1] = p[1];
                char p4 = p[2];
                p = &p[2];
                ((char*)p2)[2] = p4;
                p2 = &p2[2];
            } while (v != 0);
        }
    }
}

bool NpcFortuneBase::updateTalkAction(s32 action)
{
    ActorBase* crystalBall;
    ActorMgr* sActorMgr4;
    ActorMgr* sActorMgr5;
    ActorMgr* sActorMgr6;
    ActorMgr* sActorMgr3;
    switch (action) {
    case 0:
        if (!mTalksAboutGoods) {
            MessageMgr* sMessageMgr2 = sMessageMgr;
            if (sMessageMgr2) {
                if ((data_0070DDA0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070DDA0) != 0) new ((void*)data_0070DDA8) sead::SafeString("FortuneMessage");
                MessageFile* messageFile = sMessageMgr2->getMessageFile(*(sead::SafeString*)data_0070DDA8);
                if (messageFile) {
                    sead::FixedSafeString<256> label;
                    if (messageFile->mSet.getLabel(&label, mHintMessage)) {
                        TalkFlowPlayer* flowPlayer = mTalker.mFlowPlayer;
                        if (flowPlayer) return flowPlayer->showSingleMessage(*(sead::SafeString*)data_0070DDA8, label);
                    }
                }
            }
        } else {
            ActorMgr* sActorMgr2 = sActorMgr;
            if (sActorMgr2) {
                Actor* actor = sActorMgr2->mTable.findById(mGoodsId);
                if (actor) field<u8>(actor, 0x4CD) = 1;
            }
        }
        break;
    case 1:
        sActorMgr3 = sActorMgr;
        if (sActorMgr3) {
            if (mCrystalBallId == 0) {
                ActorBase** p = sActorMgr3->findNextActor(cActorId_ObjCrystalBall, sActorMgr3->mTable.mActors);
                if (sActorMgr3->mTable.mEnd != p) {
                    for (;;) {
                        crystalBall = *p;
                        if (crystalBall) break;
                        p = sActorMgr3->findNextActor(cActorId_ObjCrystalBall, &p[1]);
                        if (sActorMgr3->mTable.mEnd == p) goto L7A;
                    }
                    mCrystalBallId = crystalBall->mId;
                }
            }
        L7A:;
            mTalkEvent.addActiveActor(mCrystalBallId);
            Actor* actor2 = sActorMgr3->mTable.findById(mCrystalBallId);
            if (actor2) return ((ObjCrystalBall*)actor2)->startTwinkle();
        }
        break;
    case 2:
        sActorMgr4 = sActorMgr;
        if (sActorMgr4) {
            Actor* actor3 = sActorMgr4->mTable.findById(mCrystalBallId);
            if (actor3) return ((ObjCrystalBall*)actor3)->endTwinkle();
        }
        break;
    case 3:
        sActorMgr5 = sActorMgr;
        if (sActorMgr5) {
            Actor* actor4 = sActorMgr5->mTable.findById(mCrystalBallId);
            if (actor4) return ((ObjCrystalBall*)actor4)->resetTwinkle();
        }
        break;
    case 4:
        sActorMgr6 = sActorMgr;
        if (sActorMgr6) {
            Actor* actor5 = sActorMgr6->mTable.findById(mCrystalBallId);
            if (actor5) return ((ObjCrystalBall*)actor5)->stopTwinkle();
        }
        break;
    case 5:
        selectHint(0);
        return true;
    case 6:
        selectHint(1);
        return true;
    case 7:
        selectHint(2);
        return true;
    case 8:
        selectHint(3);
        return true;
    case 9:
        selectHint(4);
        return true;
    case 10:
        selectHint(5);
        return true;
    case 11:
        selectHint(6);
        return true;
    case 12:
        selectHint(7);
        return true;
    case 13:
        selectHint(8);
        return true;
    default:
        break;
    }
    return true;
}

s32 NpcFortuneBase::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 v3;
    if (branch == 0) {
        if (mHintMessage != -1) return 0;
    } else {
        EventMgr* sEventMgr2 = sEventMgr;
        if (branch != 1) {
            if (branch != 2 || ((!sEventMgr2->isFlagOn(0x136) || sEventMgr->isFlagOn(0x177)) && (!sEventMgr->isFlagOn(0x1FE) || sEventMgr->isFlagOn(0x29E))) || !mIsTopicDone) return 0;
            mIsTopicDone = false;
            return 1;
        }
        if (!sEventMgr2->isFlagOn(0x136) || sEventMgr->isFlagOn(0x177)) {
            if (!sEventMgr->isFlagOn(0x1FE) || sEventMgr->isFlagOn(0x29E)) return 0;
            v3 = 2;
            return v3;
        }
    }
    v3 = 1;
    return v3;
}

// The labels of the file FortuneMessage are flag numbers: the hint is the message after the last one whose flag is on. Topic -1 looks at all, 0 to 8 are the dungeons.
s32 NpcFortuneBase::selectHint(s32 topic)
{
    s32 number[5];
    s32* p5;
    MessageMgr** r5 = &sMessageMgr;
    MessageMgr* r52 = *r5;
    if (r52) {
        if ((data_0070DDA4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070DDA4) != 0) new ((void*)data_0070DDB0) sead::SafeString("FortuneMessage");
        r5 = (MessageMgr**)r52->getMessageFile(*(sead::SafeString*)data_0070DDB0);
        MessageMgr** p = r5;
        if (p) {
            sead::FixedSafeString<256> label;
            r5 = (MessageMgr**)p[3];
            mHintMessage = -1;
            s32 lastMessage = (s32)((u8*)r5 + -0x1);
            s32 message = lastMessage;
            if (lastMessage >= 0) {
                s32* topicFlags = &mTopicFlags[0];
                for (;;) {
                    s32 v3 = ((MessageSet*)&p[1])->getLabel(&label, message);
                    if (v3 != 0) {
                        field<s32>(number, 0x0) = 0;
                        v3 = parseS32((s32*)number, label, 0xA);
                        if (v3 != 0) {
                            s32 v5 = field<s32>(number, 0x0);
                            s32 v6 = (s32)(((s64)0x10624DD3 * v5) >> 32);
                            s32 v7 = (v6 >> 6) - (v6 >> 0x1F);
                            EventMgr* sEventMgr2 = sEventMgr;
                            s32 flag = v5 + (v7 * (-0x7D) << 3) + (v7 + (v7 - 1) * 8 + (v7 - 1) * 16 - 1) * 4;
                            if (v7 > 6) flag += 0x64;
                            bool v9 = sEventMgr2->isFlagOn(0x136);
                            if (((v9 && !sEventMgr->isFlagOn(0x177)) || (sEventMgr->isFlagOn(0x1FE) && !sEventMgr->isFlagOn(0x29E))) && topic >= 0) {
                                s32* p3 = &topicFlags[safeIndex(topic, 9) * 2];
                                if (flag == (u16)*p3 && mHintMessage == -1) mHintMessage = message + 1;
                            }
                            EventMgr* sEventMgr3 = sEventMgr;
                            v3 = topic;
                            if (topic != -1) {
                                s32* p4 = topicFlags;
                                if ((u32)v3 < 9) {
                                    p5 = &p4[v3 * 2];
                                    p4 = &p4[v3 * 2];
                                } else {
                                    p5 = topicFlags;
                                }
                                s32 lastFlag = (u16)p4[1];
                                s32 firstIndex = getEventFlagIndex((u16)*p5);
                                s32 lastIndex = getEventFlagIndex(lastFlag);
                                v3 = getEventFlagIndex((u16)flag);
                                if ((u32)firstIndex > (u32)v3 || (u32)v3 > (u32)lastIndex) goto LB3;
                            }
                            if (sEventMgr3) {
                                v3 = sEventMgr3->isFlagOn((u16)flag);
                                if (v3 != 0) break;
                            }
                        }
                    }
                LB3:;
                    message--;
                    if (message < 0) return v3;
                }
                s32 hint = message + 1;
                mHintMessage = hint;
                if (topic == -1) {
                    if (hint > lastMessage) {
                        hint = -1;
                        mHintMessage = hint;
                    }
                    return hint;
                }
                if ((u32)topic < 9) topicFlags = &topicFlags[topic * 2];
                r5 = (MessageMgr**)sEventMgr->isFlagOn((u16)topicFlags[1]);
                if (r5) {
                    r5 = (MessageMgr**)-1;
                    mHintMessage = (s32)r5;
                    mIsTopicDone = true;
                }
            }
        }
    }
    return (s32)r5;
}

void NpcFortuneBase::onEventCalc(Event* event)
{
    updateShopEvent(event, 0x35, &sHintGlassesItemName, false);
}

// The first and the last event flag of each of the nine dungeons.
void NpcFortuneBase::initTopicFlags()
{
    s32* p;
    s32 v2;
    s32 i = 0;
    s32 v = i;
    do {
        switch (v) {
        case 0:
            mTopicFlags[i * 2] = 0xD6;
            mTopicFlags[i * 2 + 1] = 0x174;
            goto L3A;
        case 1:
            mTopicFlags[i * 2] = 0xA8;
            mTopicFlags[i * 2 + 1] = 0x156;
            goto L3A;
        case 2:
            mTopicFlags[i * 2] = 0x19C;
            mTopicFlags[i * 2 + 1] = 0x21A;
            goto L3A;
        case 3:
            mTopicFlags[i * 2] = 0x1B2;
            mTopicFlags[i * 2 + 1] = 0x22E;
            goto L3A;
        case 4:
            mTopicFlags[i * 2] = 0x1CA;
            mTopicFlags[i * 2 + 1] = 0x242;
            goto L3A;
        case 5:
            p = &mTopicFlags[i * 2];
            mTopicFlags[i * 2] = 0x1F7;
            v2 = 0x26A;
            break;
        case 6:
            p = &mTopicFlags[i * 2];
            mTopicFlags[i * 2] = 0x216;
            v2 = 0x27E;
            break;
        case 7:
            p = &mTopicFlags[i * 2];
            mTopicFlags[i * 2] = 0x236;
            v2 = 0x292;
            break;
        case 8:
            p = &mTopicFlags[i * 2];
            mTopicFlags[i * 2] = 0x1E2;
            v2 = 0x256;
            break;
        default:
            goto L3A;
        }
        p[1] = v2;
    L3A:;
        i++;
        v++;
    } while (i != 9);
}

NpcFortuneBase::NpcFortuneBase(ActorParam* param)
    : NpcFortuneShopBase(param, cShopKind_Fortune)
{
    mHintMessage = -1;
    mCrystalBallId = 0;
    mIsTopicDone = false;
    initAnim(2, 0, "\220\350\202\242\211\256" /* 占い屋 */, &sNpcFortuneGirlAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFortuneBase::enterWait, &NpcFortuneBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFortuneBase::enterWalk, &NpcFortuneBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFortuneBase::enterEvent, &NpcFortuneBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFortuneBase::enterEventEnd, &NpcFortuneBase::executeEventEnd, &NpcFortuneBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFortuneBase::enterHide, &NpcFortuneBase::executeHide, &NpcFortuneBase::exitHide);
    mStateMachine.registerState(cState_ShopBaseWait, "cState_ShopBaseWait", &NpcFortuneShopBase::enterShopBaseWait, &NpcFortuneBase::executeShopBaseWait, NULL);
    changeState(mFirstState, 0);
    updateModel();
    mNpcFlags |= 16;
    selectHint(-1);
    initTopicFlags();
}

NpcFortuneBase::~NpcFortuneBase()
{

}

bool ObjCrystalBall::endTwinkle()
{
    s32 v;
    s8 state = mStateMachine.mState;
    if (state == 5) {
        v = 1;
    } else {
        if (state == 2) mStateMachine.change(cState_TwinkleEnd);
        v = 0;
    }
    return v;
}

bool ObjCrystalBall::stopTwinkle()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    f32 frame = tracks->mFrame;
    f32 prevFrame = tracks->mPrevFrame;
    f32 x = endFrame - 1.0f;
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(x > prevFrame) || !(x <= endFrame)) && (!(x >= 0.0f) || !(x <= frame))) return false;
        } else if (!(x >= 0.0f) || !(x <= frame)) {
            return false;
        }
    } else if (!(prevFrame < x) || !(frame >= x)) {
        return false;
    }
    mStateMachine.change(cState_Wait);
    return true;
}

void ObjCrystalBall::executeTwinkleEnd()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_TwinkleLow);
}

void ObjCrystalBall::executeTwinkleLow()
{

}

bool ObjCrystalBall::resetTwinkle()
{
    s32 v;
    s8 state = mStateMachine.mState;
    if (state == 0) {
        v = 1;
    } else {
        if (state != 4) mStateMachine.change(cState_TwinkleReset);
        v = 0;
    }
    return v;
}

// These four are asked for by the fortune teller's talk every frame, until they answer true.
bool ObjCrystalBall::startTwinkle()
{
    s32 v;
    s8 state = mStateMachine.mState;
    if (state == 2) {
        v = 1;
    } else {
        if (state == 0) mStateMachine.change(cState_TwinkleStart);
        v = 0;
    }
    return v;
}

bool MessageSet::getLabel(sead::BufferedSafeString* out, s32 index)
{
    if (out->mBufferSize <= 0xFF || mTextNum <= (u32)index) {
        *((char*)out->mStringTop) = 0;
        return false;
    }
    const char* p = out->cstr();
    LMS_GetLabelByTextIndex(mMessage, index, p);
    return true;
}

bool NpcFortuneBase::updateWait(bool looksAtPlayer)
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

void NpcFortuneBase::enterWait()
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

void NpcFortuneBase::executeWait()
{
    updateWait(true);
}

void NpcFortuneBase::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
    NpcFortuneShopBase::updateNpc();
}

void NpcFortuneShopBase::updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental)
{
    s32 b20[1];
    bool v;
    field<s32>(b20, 0x0) = (s32)label;
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState == cShopEventState_GetDemo) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!isRental) {
            v = sPlayerMgr2->startGetDemo((GetItem)getItem, NULL);
        } else {
            v = sPlayerMgr2->startRentalGetDemo((GetItem)getItem, NULL);
        }
        if (v) mShopEventState = cShopEventState_None;
    } else if (shopEventState == cShopEventState_Talk) {
        if (mIsTalkRequested) {
            initTalkOption((u8*)b20);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)b20, label);
            mIsTalkRequested = false;
        }
    } else {
        if (mShopKind != cShopKind_Magic) {
            TalkActor::onEventCalc(event);
            return;
        }
        if (mIsTalkRequested) {
            initTalkOption((u8*)b20);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)b20, NULL);
            mIsTalkRequested = false;
        }
    }
}
