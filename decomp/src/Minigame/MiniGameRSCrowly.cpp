#include "Minigame/MiniGameRSCrowly.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MiniGameRSCrowly::executeAttack()
{
    playSE2(sead::SafeString("SE_Crowly_HOVERING_LEV"), NULL);
    u32 time = mLifeTimer.mTime;
    if (time < mLifeTimer.mDuration) {
        mLifeTimer.mTime = (s32)time + 1;
    } else {
        mIsDead = true;
    }
}

void MiniGameRSCrowly::enterDie()
{
    s32 effect[2];
    die(-1);
    ((xlink::HandleELink*)effect)->mEvent = (xlink::EventELink*)-1;
    spawnRupee(&mPosition, 2, 5, (sead::Vector3f*)&sead::Vector3f::zero, (s32)((xlink::HandleELink*)effect)->mEvent);
    if (!mEventPlayer.mEffects) {
        mPointsEffect.mEvent = NULL;
        mPointsEffect.mId = 0;
    } else {
        xlink::EventELink* event = mPointsEffect.mEvent;
        if (event && event->mId == mPointsEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Points");
        mPointsEffect = (*(xlink::HandleELink*)effect);
    }
    xlink::EventELink* event2 = mPointsEffect.mEvent;
    if (event2 && event2->mId == mPointsEffect.mId) event2->setPosition(&mPosition);
    s32 rupeeValue = getRupeeValue(2);
    sMiniGameMgr->addScore(rupeeValue);
    sSoundMgr->playSE(sead::SafeString("SE_PL_RUPEE_GET"), NULL);
}

void MiniGameRSCrowly::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Attack) return;
    mStateMachine.change(mLife <= 0 ? 2 : 0);
}

void MiniGameRSCrowly::enterAttack()
{
    AnimRequest request;
    makeVector(&mVelocity, mAngle, 0.075f);
    mVelocity.y = 0.0f;
    mLifeTimer.mDuration = 0x258;
    mLifeTimer.mRate = 0.0016666667f;
    mLifeTimer.mTime = 0;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = true;
    request.mTrackNum = 1;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = 2;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnim->play(&request);
    mAnim->mTracks->mSpeed = 0.3f;
    playSE(sead::SafeString("SE_Crowly_V_ATTACK"), NULL);
}

void MiniGameRSCrowly::enterReaction()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (mLife > 0) {
        playSE(sead::SafeString("SE_Crowly_V_DAMAGE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Crowly_V_DIE"), NULL);
}

EnemyReactionKind MiniGameRSCrowly::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    Actor* actor = sActorMgr->mTable.findById(damage->mAttackerId);
    MiniGameRSObj* miniGameRSObj = sead::DynamicCast<MiniGameRSObj>(actor);
    if (miniGameRSObj) miniGameRSObj->mIsDead = true;
    mStatus |= 128;
    return reaction;
}

void MiniGameRSCrowly::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void MiniGameRSCrowly::executeDie()
{
    sead::Vector3f fromCamera;
    f32 x;
    xlink::EventELink* event = mPointsEffect.mEvent;
    if (event && event->mId == mPointsEffect.mId) {
        s32 flags = event->mFlags;
        nw::eft::EmitterSet* emitterSet = NULL;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
            if (!emitterSet2 || event->mEffect.mCreateId != emitterSet2->mCreateId || emitterSet2->mEmitterNum <= 0) goto L43;
        }
        fromCamera.setSub(mPosition, *sCameraMgr->getPosition());
        f32 x5 = fromCamera.x;
        f32 y = fromCamera.y;
        f32 z = fromCamera.z;
        xlink::EventELink* event2 = mPointsEffect.mEvent;
        f32 scale = __builtin_sqrtf(x5 * x5 + y * y + z * z) * 0.1f;
        if (event2 && event2->mId == mPointsEffect.mId) {
            s32 flags2 = event2->mFlags;
            if ((flags2 & 4) == 0 && (flags2 & 64) == 0) {
                nw::eft::EmitterSet* emitterSet3 = event2->mEffect.mEmitterSet;
                if (!emitterSet3 || event2->mEffect.mCreateId != emitterSet3->mCreateId) goto L3E;
                if (emitterSet3->mEmitterNum <= 0) return;
            }
            emitterSet = event2->mEffect.mEmitterSet;
        }
    L3E:;
        if (emitterSet) {
            emitterSet->mEmissionScale.y = scale;
            emitterSet->mEmissionScale.x = scale;
        }
        return;
    }
L43:;
    mEnemyFlags |= 0x2000;
}

MiniGameRSCrowly::MiniGameRSCrowly(ActorParam* param)
    : EnemyBase(param, &sMiniGameRSCrowlyParam)
{
    mStateMachine.mOwner = NULL;
    mLifeTimer.mDuration = 0xFFFF;
    mLifeTimer.mRate = 0.000015259022f;
    mLifeTimer.mTime = 0;
    mPointsEffect.mEvent = NULL;
    createAnim(6);
    for (s32 i = 0; i < 6; i++) {
        addAnim(i, sMiniGameRSCrowlyAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &MiniGameRSCrowly::enterAttack, &MiniGameRSCrowly::executeAttack, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &MiniGameRSCrowly::enterReaction, &MiniGameRSCrowly::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &MiniGameRSCrowly::enterDie, &MiniGameRSCrowly::executeDie, NULL);
    mStateMachine.change(cState_Attack);
    setMoveKind(2);
    disableCodes5And6();
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieKnockBack(4, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    setKnockBackAnim(3, -1, (u32)-1 >> 0x11);
}

MiniGameRSCrowly::~MiniGameRSCrowly()
{

}
