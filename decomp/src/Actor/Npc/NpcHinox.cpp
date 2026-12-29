#include "Actor/Npc/NpcHinox.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcHinoxStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool NpcHinox::updateTalkAction(s32 action)
{
    if (mTalkAction != action) {
        mTalkActionFrame = 0;
        mTalkAction = action;
    }
    if (action == 0) return updateJump();
    if (action == 1) return updateBattleStart();
    if (action == 2) {
        mIsScared = false;
    } else if (action == 3) {
        playAnim(7, -1);
        mShowsAnger = true;
        playAnim(6, -1);
    }
    return true;
}

void NpcHinox::updateNpc()
{
    AnimRequest request;
    u16 angerFrame;
    s32 isScared;
    if (mAnim == 6 && isAnimEnd()) {
        playAnim(7, -1);
        mIsScared = false;
        mIsAngry = true;
    }
    if (!mIsAngry && !isFlagOn(0)) {
        isScared = 1;
    } else {
        isScared = 0;
    }
    mIsScared = isScared;
    mStateMachine.execute();
    applyVelocity();
    updateModel();
    if (mShowsAnger && mAnim == 6) {
        if (mAngerFrame == 0x50) {
            request.mTracks = &request.mTrackBuffer[0];
            request.mTrackNumMax = 3;
            request.mBlendFrames = 0xA;
            request.mKeepsPrevMoving = false;
            request.mTrackBuffer[0].mAnim = 0;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mColorAnimator->play(&request);
            if (mAngerFrame == 0x50) {
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (!effects) goto L6E;
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&request, effects, "Drive");
            }
        }
        angerFrame = mAngerFrame;
        if (angerFrame < 0x50) goto L77;
    L6E:;
        mColorAnimator->update();
        mColorAnimator->apply(mModel, 1);
        angerFrame = mAngerFrame;
        if (angerFrame > 0x50) return;
    L77:;
        mAngerFrame = (u16)angerFrame + 1;
    }
}

void NpcHinox::enterMain()
{
    mTalkPhase = 0;
}

void NpcHinox::playAnim(u8 anim, s32 blendFrames)
{
    s32 a3;                                                 // the declaration lacks this one
    s32 effect[2];
    xlink::LocatorELink locator;
    xlink::EventELink* event;
    s32 shownAnim = anim;
    if (mIsScared) {
        if (shownAnim == 0) {
            shownAnim = 4;
            goto L2D;
        }
        if (shownAnim == 1) {
            shownAnim = 5;
            goto L2D;
        }
    }
    if (shownAnim == 6) {
        mIsAngry = true;
    } else if (shownAnim == 7 && mShowsAnger) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) effects->searchAsset(&locator, "Angry");
        xlink::UserInstanceELink* effects2 = mEventPlayer.mEffects;
        if (!effects2) {
            event = NULL;
        } else {
            xlink::UserInstanceELink::emit(((xlink::HandleELink*)effect), effects2, &locator, effects2->mConditions[0], effects2->mConditions[1], effects2->mConditions[2]);
            event = ((xlink::HandleELink*)effect)->mEvent;
            a3 = ((xlink::HandleELink*)effect)->mId;
        }
        mAngryEffect.mEvent = event;
        mAngryEffect.mId = a3;
    }
L2D:;
    NpcBase::playAnim(shownAnim, blendFrames);
}

void NpcHinox::initJoints()
{
    mHeadJoint = mModel->findJoint("head");
    mSpineJoint = mModel->findJoint("chest");
}

// Tells the Hinox of the fight to get ready.
bool NpcHinox::updateBattleStart()
{
    f32 x;
    s32 isDone;
    if (mTalkActionFrame == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** found = sActorMgr2->findNextActor(sEnemyHinoxChargeActorId, sActorMgr2->mTable.mActors);
        ActorBase* fighter = *found;
        if (fighter) {
            Actor* actor = sead::DynamicCast<Actor>(fighter);
            if (actor) {
                s32 isSamePlace = actor->mPosition.x == mPosition.x && actor->mPosition.y == mPosition.y && actor->mPosition.z == mPosition.z ? 1 : 0;
                if ((isSamePlace ^ 1) != 0) {
                    ActorBase* p3 = *found;
                    p3->onSignal(0);
                }
            }
        }
        playAnim(0, 0xA);
    }
    s32 frame = mTalkActionFrame + 1;
    mTalkActionFrame = frame;
    if ((u32)frame > 0xA) {
        isDone = 1;
        mStartsBattle = isDone;
    } else {
        isDone = 0;
    }
    return isDone;
}

// Jumps to where the Hinox of the fight stands.
bool NpcHinox::updateJump()
{
    sead::Vector3f velocity;
    sead::Vector3f startSlope;
    sead::Vector3f down;
    sead::Vector3f position;
    sead::Vector3f endSlope;
    f32 x;
    if (mTalkActionFrame == 0) {
        mJumpStart = mPosition;
        mJumpEnd = mJumpStart;
        s32 angle = mAngle;
        mJumpStartAngle = angle;
        mJumpEndAngle = angle;
        playAnim(8, -1);
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** found = sActorMgr2->findNextActor(sEnemyHinoxChargeActorId, sActorMgr2->mTable.mActors);
        ActorBase* fighter = *found;
        if (fighter) {
            mJumpEnd = fighter->mStartPosition;
            mJumpEndAngle = (*found)->mStartAngleY;
        }
    }
    if (mAnim == 8 && isAnimEnd()) {
        playAnim(9, -1);
        xlink::EventELink* event = mAngryEffect.mEvent;
        if (event && event->mId == mAngryEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
    if (mAnim == 9 && mTalkActionFrame == 0x5F) playAnim(0xA, -1);
    s32 jumpFrame = mTalkActionFrame - 0xA;
    if ((u32)jumpFrame <= 0x5A) {
        f32 rate = ((f32)(u32)jumpFrame - 0.0f) / 90.0f;
        startSlope.setMul(sead::Vector3f::ey, 30.0f);
        f32 x23 = startSlope.x;
        f32 y = startSlope.y;
        f32 z = startSlope.z;
        f32 x24 = -flt((s32)data_007A9244);
        f32 x25 = -flt((s32)data_007A9240);
        down.x = -sead::Vector3f::ey.x;
        down.y = x25;
        down.z = x24;
        endSlope.setMul(down, 30.0f);
        f32 x29 = mJumpStart.x;
        f32 y2 = endSlope.y;
        f32 z2 = endSlope.z;
        f32 time = (rate - 0.0f) / 1.0f;
        f32 x31 = time * time - time;
        f32 x32 = time * time - x31 * time * 2.0f;
        position.x = x29 - x32 * x29 + x32 * mJumpEnd.x + (x31 * time - x31) * x23 + x31 * time * endSlope.x;
        f32 y3 = mJumpStart.y;
        f32 x33 = time * time - x31 * time * 2.0f;
        f32 x34 = time * time - x31 * time * 2.0f;
        position.y = y3 - x33 * y3 + x33 * mJumpEnd.y + (x31 * time - x31) * y + x31 * time * y2;
        f32 z3 = mJumpStart.z;
        position.z = z3 - x34 * z3 + x34 * mJumpEnd.z + (x31 * time - x31) * z + x31 * time * z2;
        lerpAngle(&mAngle, mJumpStartAngle, mJumpEndAngle, rate);
        velocity.setSub(position, mPosition);
        mVelocity = velocity;
    }
    if ((u32)mTalkActionFrame < 0x64 || !isAnimEnd()) {
        mTalkActionFrame++;
        return false;
    }
    playAnim(6, -1);
    mIsScared = false;
    return true;
}

void NpcHinox::executeMain()
{
    if (mStartsBattle) {
        if (mTalkPhase == 0) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** found = sActorMgr2->findNextActor(sEnemyHinoxChargeActorId, sActorMgr2->mTable.mActors);
            ActorBase* fighter = *found;
            if (fighter) fighter->onSignal(toInt(mAnimator->mTracks->mFrame) + 1);
        }
        u8 talkPhase = mTalkPhase;
        if (talkPhase == 1) mIsDead = true;
        mTalkPhase = talkPhase + 1;
    }
}

NpcHinox::NpcHinox(ActorParam* param)
    : NpcHinoxStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    f32 x;
    mTalkAction = 4;
    mTalkActionFrame = 0;
    mJumpStart.x = 0.0f;
    mJumpStart.y = 0.0f;
    mJumpStart.z = 0.0f;
    mJumpStartAngle = 0;
    mJumpEnd.x = 0.0f;
    mJumpEnd.y = 0.0f;
    mJumpEnd.z = 0.0f;
    mJumpEndAngle = 0;
    mStartsBattle = false;
    mIsScared = true;
    mIsAngry = false;
    mShowsAnger = false;
    mAngerFrame = 0;
    mColorAnimator = NULL;
    mAngryEffect.mEvent = NULL;
    mIsScared = isFlagOn(0) ^ 1;
    void* animator_ = operator new(0xA8);
    void* animatorMemory = animator_;
    if (animatorMemory) {
        new (animatorMemory) Animator(1, sEmptyString.cstr(), 1);
        animator_ = animatorMemory;
    }
    mColorAnimator = (Animator*)animator_;
    mColorAnimator->loadResource(0, sNpcHinoxMaterialAnimNames[0], mProfile->mModelResources[0]);
    mColorAnimator->createBuffers(-1, -1, NULL);
    initAnim(0xB, 0, "NPC\203\161\203\155\203\142\203\116\203\130" /* NPCヒノックス */, &sNpcHinoxAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcHinox::enterWait, &NpcHinox::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcHinox::enterWalk, &NpcHinox::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcHinox::enterEvent, &NpcHinox::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcHinox::enterEventEnd, &NpcHinox::executeEventEnd, &NpcHinox::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcHinox::enterHide, &NpcHinox::executeHide, &NpcHinox::exitHide);
    mStateMachine.registerState(cState_Main, "cState_Main", &NpcHinox::enterMain, &NpcHinox::executeMain, NULL);
    changeState(mFirstState, 0);
    mNpcFlags |= 4;
    setParam(&sNpcHinoxParam);
    updateModel();
}

NpcHinox::~NpcHinox()
{

}

void NpcHinox::onTalkEnd()
{
    NpcHinoxStateBase::onTalkEnd();
    u8 anim = mAnim;
    if (anim == 1 || anim == 5) playAnim(0, -1);
    changeState(mFirstState, 0);
}

bool NpcHinox::updateWait(bool looksAtPlayer)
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
                    s32 framesLeft = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)framesLeft >> 16;
                    if ((s32)((u32)framesLeft >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcHinox::enterWait()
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

void NpcHinox::executeWait()
{
    updateWait(true);
}
