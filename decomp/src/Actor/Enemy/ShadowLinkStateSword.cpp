#include "Actor/Enemy/ShadowLinkStateSword.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShadowLinkAim.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyShadowLink::chasePosition(sead::Vector3f* position, f32 rate, f32 speed)
{
    chaseRate(&mPosition, *position, rate, speed, 3.40282347e38f);
}

void EnemyShadowLink::judgeMedals()
{
    if ((mHitFlags & 32) != 0 && (u32)sPlayerMgr->getSwordLevel() >= 3) sShadowLinkMgr->setMedalCondition(0x2B);
    if ((mHitFlags & 0x400000) != 0) sShadowLinkMgr->setMedalCondition(0x28);
    if ((mHitFlags & 0x800000) != 0) sShadowLinkMgr->setMedalCondition(0x29);
    if ((mHitFlags & 64) != 0) sShadowLinkMgr->setMedalCondition(0x2A);
    if ((mHitFlags & 0x2000) != 0) {
        s32 itemLevel = sPlayerMgr->getItemLevel(0xC);
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if ((u32)itemLevel < 3) {
            sShadowLinkMgr2->setMedalCondition(4);
        } else {
            sShadowLinkMgr2->setMedalCondition(4);
            sShadowLinkMgr->setMedalCondition(5);
        }
    }
    if ((mHitFlags & 128) != 0) {
        s32 itemLevel2 = sPlayerMgr->getItemLevel(4);
        ShadowLinkMgr* sShadowLinkMgr3 = sShadowLinkMgr;
        if ((u32)itemLevel2 < 3) {
            sShadowLinkMgr3->setMedalCondition(6);
        } else {
            sShadowLinkMgr3->setMedalCondition(6);
            sShadowLinkMgr->setMedalCondition(7);
        }
    }
    if ((mHitFlags & 0x100) != 0) {
        s32 itemLevel3 = sPlayerMgr->getItemLevel(6);
        ShadowLinkMgr* sShadowLinkMgr4 = sShadowLinkMgr;
        if ((u32)itemLevel3 < 3) {
            sShadowLinkMgr4->setMedalCondition(0xC);
        } else {
            sShadowLinkMgr4->setMedalCondition(0xC);
            sShadowLinkMgr->setMedalCondition(0xD);
        }
    }
    if ((mHitFlags & 0x8000) != 0) {
        s32 playerId = sPlayerMgr->getPlayerId();
        if (mAttackerParentId != playerId) {
            if ((mWeapons.isBomb(mWeapons.mItemX) && mWeapons.mItemLevelX >= 2) || (mWeapons.isBomb(mWeapons.mItemY) && mWeapons.mItemLevelY >= 2)) goto L6C;
        } else if ((u32)sPlayerMgr->getItemLevel(2) >= 3) {
            goto L6C;
        }
        sShadowLinkMgr->setMedalCondition(0xE);
        goto L78;
    L6C:;
        sShadowLinkMgr->setMedalCondition(0xE);
        sShadowLinkMgr->setMedalCondition(0xF);
    }
L78:;
    if ((mHitFlags & 2) != 0) {
        s32 playerId2 = sPlayerMgr->getPlayerId();
        if (mAttackerParentId != playerId2) {
            if ((mWeapons.mItemX == cShadowLinkItem_FireRod && mWeapons.mItemLevelX >= 2) || (mWeapons.mItemY == cShadowLinkItem_FireRod && mWeapons.mItemLevelY >= 2)) goto L86;
        } else if ((u32)sPlayerMgr->getItemLevel(8) >= 3) {
            goto L86;
        }
        sShadowLinkMgr->setMedalCondition(16);
        goto LA7;
    L86:;
        sShadowLinkMgr->setMedalCondition(16);
        sShadowLinkMgr->setMedalCondition(0x11);
    }
LA7:;
    if ((mHitFlags & 4) != 0) {
        s32 itemLevel4 = sPlayerMgr->getItemLevel(9);
        ShadowLinkMgr* sShadowLinkMgr5 = sShadowLinkMgr;
        if ((u32)itemLevel4 < 3) {
            sShadowLinkMgr5->setMedalCondition(0x12);
        } else {
            sShadowLinkMgr5->setMedalCondition(0x12);
            sShadowLinkMgr->setMedalCondition(0x13);
        }
    }
    if ((mHitFlags & 0x800) != 0 && (u32)sPlayerMgr->getItemLevel(0xA) >= 3) sShadowLinkMgr->setMedalCondition(0x15);
    if ((mHitFlags & 0x4000) != 0) {
        s32 itemLevel5 = sPlayerMgr->getItemLevel(0xD);
        ShadowLinkMgr* sShadowLinkMgr6 = sShadowLinkMgr;
        if ((u32)itemLevel5 < 3) {
            sShadowLinkMgr6->setMedalCondition(0x18);
        } else {
            sShadowLinkMgr6->setMedalCondition(0x18);
            sShadowLinkMgr->setMedalCondition(0x19);
        }
    }
    if ((mHitFlags & 0x10000) != 0) sShadowLinkMgr->setMedalCondition(0x1E);
    if ((mHitFlags & 0x100000) != 0) sShadowLinkMgr->setMedalCondition(0x21);
    if ((mHitFlags & 0x200000) != 0) sShadowLinkMgr->setMedalCondition(0x22);
    if ((mHitFlags & 0x200) == 0 || (u32)sPlayerMgr->getItemLevel(0xB) < 3) return;
    sShadowLinkMgr->setMedalCondition(0xB);
}

void EnemyShadowLink::takeDamage(s32 damage)
{
    if (mIsInvincible) return;
    reduceLife(damage);
}

void ShadowLinkSword::startTerritoryEffect()
{
    s32 newEffect[2];
    const char* effectName;
    xlink::HandleELink* handleELink;
    xlink::EventELink* event;
    u8 swordIndex = mSwordIndex;
    mOwner->mEventPlayer.setVariation(swordIndex == 4 ? 1 : (swordIndex == 5 ? 2 : (swordIndex != 6 ? 0 : 3)));
    EnemyShadowLink* owner = mOwner;
    if (!owner->mEntry->mHasPowerUpSword) {
        effectName = "ChargreTerritory";
        handleELink = &mTerritoryEffect;
        if (owner->mEventPlayer.mEffects) {
            event = handleELink->mEvent;
            if (!event || event->mId != handleELink->mId) goto L24;
            goto L3C;
        }
    } else {
        effectName = "ChargreTerritoryEX";
        handleELink = &mTerritoryEffect;
        if (owner->mEventPlayer.mEffects) {
            event = handleELink->mEvent;
            if (event && event->mId == handleELink->mId) goto L3C;
            goto L24;
        }
    }
    handleELink->mEvent = NULL;
    handleELink->mId = 0;
    return;
L3C:;
    event->fade();
L24:;
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), owner->mEventPlayer.mEffects, effectName);
    *handleELink = (*(xlink::HandleELink*)newEffect);
}

bool ShadowLinkAI::isPlayerClose()
{
    return mOwner->mPlayerDistance < 3.5f ? 1 : 0;
}

bool ShadowLinkAI::isPlayerAtMidRange()
{
    s32 playerDistance = bits(mOwner->mPlayerDistance);
    return playerDistance < 0x40600000 || 0x40C00000 <= playerDistance ? 0 : 1;
}

bool ShadowLinkStateSword::approachInsteadOfAway(u16* state)
{
    if ((s32)getRandom()->getU32(0x65) <= 0x50 || *state != 2) return false;
    *state = 1;
    return true;
}

void ShadowLinkStateSword::exitWait()
{
    ShadowLinkState::exitWait();
}

bool ShadowLinkStateSword::changeToNextWeapon()
{
    sead::Random* random = getRandom();
    ShadowLinkAI* shadowLinkAI = &mOwner->mAI;
    f32 chance = random->getF32();
    if (chance * shadowLinkAI->mChanceRate <= 0.1f) return false;
    EnemyShadowLink* owner = mOwner;
    return owner->changeWeapon(owner->mAI.mNextWeapon, 0);
}

void ShadowLinkStateSword::onBeeNear()
{
    if (!isState(0) && !isState(2) && !isState(1)) return;
    returnToWait(5, 0);
}

void ShadowLinkStateSword::onDanger()
{
    if (mOwner->mStance != cShadowLinkStance_Brace) return;
    returnToWait(0xA, 0);
}

void ShadowLinkStateSword::init()
{
    ShadowLinkState::init();
    changeState(0, 1);
}

void ShadowLinkStateSword::executeSword()
{
    AnimTrack* tracks2;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    EnemyShadowLink* owner = mOwner;
    Animator* upperAnimator = owner->mLinkModel.mUpperAnimator;
    AnimTrack* tracks = upperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (tracks->mFrame <= 0.0f) goto L23;
        } else if (tracks->mFrame == tracks->mEndFrame) {
            goto L23;
        }
    }
    tracks2 = upperAnimator->mTracks;
    if (tracks2->mEndFrame - tracks2->mFrame > mNextCutFrames) return;
L23:;
    if (owner->isInvincible() || !owner->mIsInDanger) {
        mCutCount++;
        ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
        if (mainWeapon->canUse() && mCutNum > mCutCount) {
            mNextCutFrames = (f32)(s32)getRandom()->getU32(3);
            startCut();
            return;
        }
        mOwner->mStance = cShadowLinkStance_Normal;
        mChargeTimer = 0;
        if (mOwner->mWeapons.mSword.mHasClashed || (s32)getRandom()->getU32(0x65) <= 0x32 || isInAttackRange()) {
            changeState(2, 1);
            return;
        }
    }
    changeState(1, 1);
}

bool ShadowLinkStateSword::changeState(s8 state, s32 isForced)
{
    s32 b30[4];
    s32 newState[1];
    field<s32>(b30, 0xC) = (s32)this;
    field<s32>(newState, 0x0) = state;
    bool isChanged = canChangeState(field<s16>(newState, 0x0), isForced);
    if (isChanged) {
        if (field<u16>(newState, 0x0) == 5) field<u16>(newState, 0x0) = 0xA;
        bool v3 = mOwner->isInvincible();
        if (v3) {
            s16 v4 = field<s16>(newState, 0x0);
            if (v4 == 0 || v4 == 2) field<u16>(newState, 0x0) = 1;
        }
        s16 v5 = field<s16>(newState, 0x0);
        if (v5 == 0xA) {
            EnemyShadowLink* owner = mOwner;
            if (owner->mStance == cShadowLinkStance_Brace && mChargeTimer == 0) {
                field<u16>(newState, 0x0) = 0xB;
                changeState(owner->mEntry->mHasPowerUpSword ? 0xD : 0xB, 1);
                approachInsteadOfAway((u16*)newState);
                isChanged = true;
                return isChanged;
            }
        }
        if (v5 == 0 && mOwner->mIsOnCrackedIce) {
            u32 random = getRandom()->getU32(0x65);
            if ((s32)random <= 0x32) {
                field<u16>(newState, 0x0) = 2;
            } else {
                field<u16>(newState, 0x0) = 1;
            }
        }
        mIsHelpless = false;
        approachInsteadOfAway((u16*)newState);
        s16 nextState = field<s16>(newState, 0x0);
        s8 state2 = mStateMachine.mState;
        if (state2 != -1) {
            StateMachine<ShadowLinkStateSword>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 v14 = field<s32>(exit, state2 * 8 + 0x4);
                if ((v14 & 1) == 0 || v14 == 0) goto L62;
            }
            (mStateMachine.mOwner->*exit[state2])(nextState);
        }
    L62:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state3 = (u8)mStateMachine.mState;
        mStateMachine.mState = nextState;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state3;
        if (events) {
            s8 state4 = mStateMachine.mState;
            const char* p = ((u32)field<s32>(this, 0x74) <= (u32)state4 ? (sead::SafeString*)field<s32>(this, 0x78) : (sead::SafeString*)(field<s32>(this, 0x78) + state4 * 0x24))->cstr();
            mStateMachine.mEvents->start(p);
        }
        s8 state5 = mStateMachine.mState;
        StateMachine<ShadowLinkStateSword>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state5 * 8) == 0) {
            s32 v19 = field<s32>(enter, state5 * 8 + 0x4);
            if ((v19 & 1) == 0 || v19 == 0) return true;
        }
        (mStateMachine.mOwner->*enter[state5])();
        return true;
    }
    return isChanged;
}

void ShadowLinkStateSword::executePiyori()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    EnemyShadowLink* owner = mOwner;
    if ((u8)owner->mReaction->mStateMachine.mState == cState_Wait) {
        owner->mLinkModel.startBlink(0x3C, 0);
        if (!changeToNextWeapon()) changeState(2, 1);
    }
}

void ShadowLinkStateSword::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ShadowLinkStateSword::exitDie()
{

}

void ShadowLinkStateSword::enterDie()
{
    f32 x;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mIsHelpless = true;
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->die(-1);
    mOwner->playSE(sead::SafeString("SE_ShadowLink_DEAD"), NULL);
    EnemyShadowLink* owner = mOwner;
    owner->mEnemyFlags |= 0x2000;
    mOwner->judgeMedals();
}

bool ShadowLinkStateSword::playMoveOrPreRollCut()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance != cShadowLinkStance_Brace) {
        if ((owner->isInvincible() || !owner->mIsInDanger) && !mOwner->mIsOnCrackedIce && !sPlayerMgr->isPlayerState(0x2B) && !sPlayerMgr->isPlayerState(0x2C) && !sPlayerMgr->isPlayerState(0x2F) && !sPlayerMgr->isPlayerState(0x2E)) {
            EnemyShadowLink* owner2 = mOwner;
            if (!owner2->mEntry->mHasPowerUpSword) {
                if (owner2->mPlayerDistance >= 5.0f || getRandom()->getU32(0x65) > 0x1E) goto L4F;
            } else if (owner2->mPlayerDistance >= 9.0f || getRandom()->getU32(0x65) > 0x28) {
                goto L4F;
            }
            changeState(0xC, 1);
            return false;
        }
    L4F:;
        if (!mOwner->mLinkModel.isAnim(0xA)) mOwner->mLinkModel.playAnim(0xA, 0xA, 1);
    }
    return true;
}

void ShadowLinkStateSword::executeApproach()
{
    StateMachineBase* stateMachine;
    mOwner->walk();
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) {
        if (owner->mIsOnCrackedIce) goto L4A;
    } else {
        if (owner->mAvoidsSandPillar) {
            owner->mMove = cShadowLinkMove_Toward;
            return;
        }
        if (!owner->isInvincible() && owner->mIsInDanger) mOwner->mMove = cShadowLinkMove_Toward;
    }
    stateMachine = getStateMachine();
    if (stateMachine->mTimer >= 0x3C && !isInAttackRange() && !mOwner->isPlayerOpen()) {
        StateMachineBase* stateMachine7 = getStateMachine();
        if (mWaitTime <= (s32)stateMachine7->mTimer) {
            EnemyShadowLink* owner2 = mOwner;
            if (((owner2->isInvincible() || !owner2->mIsInDanger) && mOwner->canShootSwordBeam() && hasPlayerSword()) || (mOwner->mStance == cShadowLinkStance_Brace && mChargeTimer == 0)) goto L4A;
            u32 random = getRandom()->getU32(0x65);
            if ((s32)random <= 0x46) {
                changeState(1, 1);
                return;
            }
            if ((s32)random > 0x5A) {
                changeState(0, 1);
                return;
            }
            changeState(2, 1);
            return;
        }
    }
    return;
L4A:;
    changeState(0xA, 1);
}

void ShadowLinkStateSword::enterWait()
{
    f32 x;
    ShadowLinkState::enterWait();
    EnemyShadowLink* owner = mOwner;
    f32 x5 = owner->mVelocity.x;
    f32 z = owner->mVelocity.z;
    if (!isShadowLinkIceStage() || __builtin_sqrtf(x5 * x5 + z * z) < 0.001f) return;
    mOwner->mLinkModel.playAnim(0xF, 0xA, 1);
}

void ShadowLinkStateSword::executeReaction()
{
    f32 x;
    f32 y;
    f32 z;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mOwner->mLinkModel.mCanLookAt = false;
    mOwner->mVelocity.y = 0.0f;
    EnemyShadowLink* owner = mOwner;
    EnemyReaction* reaction = owner->mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_Wait) {
        s32 prevState = (u8)reaction->mStateMachine.mPrevState;
        s32 hasFallen = 0;
        if (prevState == 0xC || prevState == 0xD || ((u32)prevState >= 0x15 && (u32)prevState <= 0x1C)) {
            owner->takeDamage(2);
            EnemyShadowLink* owner2 = mOwner;
            if (owner2->mLife <= 0) {
                if (owner2->mWeapons.mItemX != cShadowLinkItem_Fairy && owner2->mWeapons.mItemY != cShadowLinkItem_Fairy) {
                    changeState(4, 1);
                    return;
                }
                owner2->mWeapons.useFairy();
            }
            mOwner->resetReaction();
            hasFallen = 1;
            sead::Vector3f* vector3f = &mOwner->mVelocity;
            vector3f->x = 0.0f;
            vector3f->y = 0.0f;
            vector3f->z = 0.0f;
            mOwner->mLinkModel.resetAnim(0);
            mOwner->updateSafePosition();
            mOwner->mLinkModel.setSilhouetteVisible(true);
            if (!mOwner->isInvincible()) mOwner->mMagic.fillUp();
            EnemyShadowLink* owner3 = mOwner;
            owner3->mStance = cShadowLinkStance_Normal;
            z = owner3->mSafePosition.z;
            f32 x21 = owner3->mSafePosition.y + 10.0f;
            owner3->mPrevPosition.x = owner3->mSafePosition.x;
            owner3->mPrevPosition.y = x21;
            owner3->mPrevPosition.z = z;
            f32 x22 = owner3->mSafePosition.x;
            y = owner3->mSafePosition.y;
            owner3->mPosition.z = owner3->mSafePosition.z;
            owner3->mPosition.x = x22;
            owner3->mPosition.y = y;
            mOwner->mLinkModel.startBlink(0x3C, 0);
            sead::Vector3f* vector3f2 = &mOwner->mReaction->mScale;
            vector3f2->x = 1.0f;
            vector3f2->y = 1.0f;
            vector3f2->z = 1.0f;
            sead::Vector3f* vector3f3 = &mOwner->mModelScale;
            vector3f3->x = 1.0f;
            vector3f3->y = 1.0f;
            vector3f3->z = 1.0f;
            sead::Vector3f* vector3f4 = &mOwner->mMoveInput;
            vector3f4->x = 0.0f;
            vector3f4->y = 0.0f;
            vector3f4->z = 0.0f;
            mOwner->mStopsMove = true;
            EnemyShadowLink* owner4 = mOwner;
            owner4->mVelocity.x = 0.0f;
            owner4->mVelocity.y = 0.0f;
            owner4->mVelocity.z = 0.0f;
            owner4->mMoveInput.x = 0.0f;
            owner4->mMoveInput.y = 0.0f;
            owner4->mMoveInput.z = 0.0f;
            mOwner->mRespawnTimer = 0x3C;
            changeState(2, 1);
            EnemyShadowLink* owner5 = mOwner;
            owner5->mMove = cShadowLinkMove_CircleOutward;
            owner5->chooseCircle();
        }
        EnemyShadowLink* owner6 = mOwner;
        s32 prevState2 = (u8)owner6->mReaction->mStateMachine.mPrevState;
        if (prevState2 == 6) {
            changeState(7, 1);
            return;
        }
        if ((prevState2 == 2 || ((u32)prevState2 >= 5 && (u32)prevState2 <= 9) || prevState2 == 0xA || ((u32)prevState2 >= 0xE && (u32)prevState2 <= 0x11) || prevState2 == 0x13 || prevState2 == 0x1F) && prevState2 != 5) {
            if (((u32)prevState2 >= 5 && (u32)prevState2 <= 9) || prevState2 == 0xA) {
                owner6->mLinkModel.startBlink(0x3C, 0);
            } else {
                owner6->mLinkModel.startBlink(0x3C, 1);
            }
        }
        if (hasFallen == 0 && ((s32)getRandom()->getU32(0x65) >= 0x1E || !changeToNextWeapon())) {
            EnemyShadowLink* owner7 = mOwner;
            if ((owner7->mHitFlags & 64) == 0) {
                if (!owner7->mAI.isPlayerClose()) {
                    changeState(1, 1);
                } else {
                    changeState(2, 1);
                    mWaitTime = 0;
                    EnemyShadowLink* owner8 = mOwner;
                    owner8->mMove = cShadowLinkMove_CircleOutward;
                    owner8->chooseCircle();
                }
            } else {
                changeState(1, 1);
                mWaitTime = 0x78;
                mOwner->mMove = cShadowLinkMove_Toward;
            }
        }
        mOwner->mStopsMove = true;
    }
}

void ShadowLinkStateSword::exitSword(s32 next)
{
    EnemyShadowLink* owner = mOwner;
    owner->mWeapons.mSword.onPutAway();
    if (next == 2) mAttackDelay = getRandom()->getU32(0xB);
}

void ShadowLinkStateSword::enterSword()
{
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mLinkModel.mCanLookAt = false;
    if (getRandom()->getU32(0x65) > 0x1E) {
        mCutNum = 1;
    } else {
        mCutNum = (s32)getRandom()->getU32(3) + 2;
    }
    startCut();
    mCutCount = 0;
    mNextCutFrames = (f32)(s32)getRandom()->getU32(3);
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
}

void ShadowLinkStateSword::executeSwordRoll()
{
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    EnemyShadowLink* owner = mOwner;
    if (owner->mClashTimer != 0) {
        owner->mAngle += 0xCC3B2A1;
        EnemyShadowLink* owner2 = mOwner;
        if (owner2->mClashTimer == 4) {
            xlink::EventELink* event = owner2->mWeapons.mSword.mRollCutEffect.mEvent;
            if (event && event->mId == owner2->mWeapons.mSword.mRollCutEffect.mId) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
            }
        }
    }
    EnemyShadowLink* owner3 = mOwner;
    AnimTrack* tracks = owner3->mLinkModel.mUpperAnimator->mTracks;
    if (tracks->mEndFrame - tracks->mFrame <= 20.0f) {
        xlink::EventELink* event2 = owner3->mWeapons.mSword.mRollCutEffect.mEvent;
        if (event2 && event2->mId == owner3->mWeapons.mSword.mRollCutEffect.mId) {
            nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
            if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
            event2->mFlags = event2->mFlags & ~4 | 8;
        }
    }
    AnimTrack* tracks2 = mOwner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks2->mIsLoop) {
        if (!(tracks2->mSpeed >= 0.0f)) {
            if (!(tracks2->mFrame <= 0.0f)) return;
        } else if (tracks2->mFrame != tracks2->mEndFrame) {
            return;
        }
        if ((s32)getRandom()->getU32(0x65) > 0x32) {
            changeState(1, 1);
            return;
        }
        changeState(2, 1);
    }
}

void ShadowLinkStateSword::startCut()
{
    f32 x;
    mOwner->mLinkModel.playAnim(0x16, 1, 0);
    sSoundMgr->playShadowLinkCut();
    EnemyShadowLink* owner = mOwner;
    s32 angleTo = getAngleTo(&owner->mPosition, sPlayerMgr->mPlayerPosition, owner->mAngle);
    owner->mAngle = angleTo;
    owner->mMoveAngle = angleTo;
    mOwner->mWeapons.use(0);
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
}

void ShadowLinkStateSword::startEventResult()
{
    changeState(9, 1);
}

bool ShadowLinkStateSword::reactToSwordBeam()
{
    bool canChangeWeapon = mCanChangeWeapon;
    if (canChangeWeapon) {
        if (!mOwner->canShootSwordBeam() || (!isState(0) && !isState(2) && !isState(1))) {
            EnemyShadowLink* owner = mOwner;
            if (owner->mStance != cShadowLinkStance_Brace) {
                if (owner->mWeapons.mShield.mModelIndex != 0xD && (s32)getRandom()->getU32(0x65) >= 0x32 && mOwner->changeWeapon(cShadowLinkWeapon_Shield, 0)) {
                    EnemyShadowLink* owner6 = mOwner;
                    owner6->mStance = cShadowLinkStance_Normal;
                    ShadowLinkState* currentState = owner6->mStateMgr->mCurrentState;
                    currentState->changeState(1, 1);
                    goto L44;
                }
                if (mOwner->mAI.isPlayerInFront(0.8f)) {
                    if (mOwner->changeWeapon(cShadowLinkWeapon_Bow, 0)) goto L44;
                    EnemyShadowLink* owner2 = mOwner;
                    if (owner2->mWeapons.mFireRod.mLevel >= 2 && owner2->changeWeapon(cShadowLinkWeapon_FireRod, 0)) goto L44;
                    if (mOwner->mAI.isPlayerAtMidRange()) {
                        if (mOwner->changeWeapon(cShadowLinkWeapon_HookShot, 0) || mOwner->changeWeapon(cShadowLinkWeapon_Boomerang, 0)) goto L44;
                        EnemyShadowLink* owner3 = mOwner;
                        if (owner3->mWeapons.mFireRod.mLevel >= 2 && owner3->changeWeapon(cShadowLinkWeapon_FireRod, 0)) goto L44;
                        EnemyShadowLink* owner4 = mOwner;
                        if (owner4->mWeapons.mIceRod.mLevel >= 2 && owner4->changeWeapon(cShadowLinkWeapon_IceRod, 0)) goto L44;
                        EnemyShadowLink* owner5 = mOwner;
                        if (owner5->mWeapons.mSandRod.mLevel >= 2 && owner5->changeWeapon(cShadowLinkWeapon_SandRod, 0)) goto L44;
                    }
                }
            }
            return false;
        }
        returnToWait(5, 0);
    L44:;
        canChangeWeapon = true;
    }
    return canChangeWeapon;
}

s32 ShadowLinkStateSword::preExecute()
{
    AnimRequest request;
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) mCanChangeWeapon = false;
    if ((u8)mStateMachine.mState != cState_Sword && owner->mStance == cShadowLinkStance_Brace) {
        s32 animIndex = owner->mLinkModel.getAnimIndex(0x18);
        if (owner->mLinkModel.mUpperAnimator->mTracks->mAnim != animIndex) {
            ShadowLinkModel* shadowLinkModel = &mOwner->mLinkModel;
            s32 animIndex3 = shadowLinkModel->getAnimIndex(0x18);
            if (!shadowLinkModel->isAnim(animIndex3)) {
                request.mTrackNumMax = 3;
                request.mTracks = &request.mTrackBuffer[0];
                request.mBlendFrames = 0xA;
                request.mKeepsPrevMoving = false;
                request.mTrackNum = 1;
                request.mTrackBuffer[0].mAnim = animIndex3;
                request.mTrackBuffer[0].mStartFrame = 0.0f;
                request.mTrackBuffer[0].mSpeed = 1.0f;
                request.mTrackBuffer[0].mEndFrame = -1.0f;
                request.mTrackBuffer[0].mWeight = 1.0f;
                request.mTrackBuffer[0].mLoops = -1;
                shadowLinkModel->mUpperAnimator->play(&request);
            }
        }
    }
    return 1;
}

void ShadowLinkStateSword::exitPiyori()
{

}

void ShadowLinkStateSword::enterPiyori()
{
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    mOwner->mLinkModel.resetAnim(0);
    EnemyShadowLink* owner = mOwner;
    owner->mNoHitTimer = 0;
    owner->mLinkModel.startBlink(0, 1);
    mOwner->startReaction(cRT_ShadowLinkFaint);
    mIsHelpless = true;
    mCanChangeWeapon = false;
    mCanChangeState = false;
}

void ShadowLinkStateSword::executePreRollCut()
{
    s32 step = (s16)mStep;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    if (step == 0) {
        EnemyShadowLink* owner = mOwner;
        AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            owner->mLinkModel.playAnim(0x18, 0xA, 1);
            mStep++;
        }
    } else if (step == 1) {
        EnemyShadowLink* owner2 = mOwner;
        AnimTrack* tracks2 = owner2->mLinkModel.mUpperAnimator->mTracks;
        if (!tracks2->mIsLoop) {
            if (!(tracks2->mSpeed >= 0.0f)) {
                if (!(tracks2->mFrame <= 0.0f)) return;
            } else if (tracks2->mFrame != tracks2->mEndFrame) {
                return;
            }
            mChargeTimer = 0x2D;
            owner2->startBrace(0x1E, 0);
            mOwner->mWeapons.use(1);
            changeState(1, 1);
        }
    }
}

void ShadowLinkStateSword::postExecute()
{
    EnemyShadowLink* owner = mOwner;
    if (!owner->isInvincible() && owner->mIsInDanger && (u8)mStateMachine.mState == cState_Wait) returnToWait(2, 0);
    u16 chargeTimer = mChargeTimer;
    if (chargeTimer != 0) {
        s32 newChargeTimer = (u16)(chargeTimer - 1);
        mChargeTimer = newChargeTimer;
        if (newChargeTimer == 1) {
            EnemyShadowLink* owner2 = mOwner;
            if (owner2->mStance == cShadowLinkStance_Brace) {
                owner2->mWeapons.mSword.startTerritoryEffect();
                if (!mOwner->mEntry->mHasPowerUpSword) {
                    sSoundMgr->playShadowLinkSE("SE_PL_Sword_POWER_CHARGE_FIN", NULL);
                } else {
                    sSoundMgr->playShadowLinkSE("SE_PL_Sword_POWER_CHARGE_FIN_Lv2", NULL);
                }
            }
        }
    }
    if (!mIsHelpless) {
        if ((!sPlayerMgr->isPlayerState(0x16) && !mOwner->isPlayerOpen()) || mOwner->mPlayerDistance > 2.0f || isState(0xA)) {
            EnemyShadowLink* owner3 = mOwner;
            if (owner3->isInvincible() || !owner3->mIsInDanger) {
                EnemyShadowLink* owner4 = mOwner;
                if (!owner4->mAvoidsSandPillar) {
                    if (owner4->mStance == cShadowLinkStance_Brace && mChargeTimer == 0 && (isState(1) || isState(0) || isState(2))) {
                        EnemyShadowLink* owner5 = mOwner;
                        s32 playerDistance = bits(owner5->mPlayerDistance);
                        if (!owner5->mEntry->mHasPowerUpSword) {
                            if (playerDistance > 0x40000000) goto LBA;
                        } else if (playerDistance <= 0x40900000 || 0x40D00000 <= playerDistance || (u32)sPlayerMgr->getItemLevel(0x2C) < 3 || (!sPlayerMgr->isPlayerState(0x2B) && !sPlayerMgr->isPlayerState(0x2C) && !sPlayerMgr->isPlayerState(0x2F) && !sPlayerMgr->isPlayerState(0x2E)) || mOwner->mPlayerDistance > 2.0f) {
                            goto LBA;
                        }
                        returnToWait(0xA, 0);
                    LBA:;
                        if (isInAttackRange() && mChargeTimer == 0) goto LED;
                        return;
                    }
                    if ((!isState(1) && !isState(0)) || mOwner->mRespawnTimer != 0) {
                        if (!isState(2) || mAttackDelay != 0 || !isInAttackRange() || mOwner->mRespawnTimer != 0) return;
                        goto LED;
                    }
                    if (isInAttackRange()) goto LED;
                    EnemyShadowLink* owner6 = mOwner;
                    if (owner6->mStance != cShadowLinkStance_Brace || owner6->mEntry->mHasPowerUpSword) return;
                    if (owner6->mPlayerDistance >= 4.5f) goto LED;
                    return;
                }
            }
            if (mOwner->mPlayerDistance > 2.5f || isState(0xA)) return;
        }
    LED:;
        returnToWait(0xA, 0);
    }
}

void ShadowLinkStateSword::executeEventResult()
{
    s32 effect[2];
    mOwner->mNoHitTimer = 2;
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    if (mOwner->mLinkModel.isAnim(0x89) || mOwner->mLinkModel.isAnim(0x93) || mOwner->mLinkModel.isAnim(0x94)) {
        mOwner->turnToCamera();
        if (mOwner->mLinkModel.isAnim(0x89)) {
            EnemyShadowLink* owner = mOwner;
            f32* p = &owner->mLinkModel.mUpperAnimator->mTracks->mFrame;
            f32 p2 = *p;
            f32 p3 = p[1];
            f32 p4 = p[3];
            if (!(p3 <= p2)) {
                if (!(p4 <= p3)) {
                    if ((!(43.0f > p3) || !(43.0f <= p4)) && !(43.0f <= p2)) return;
                } else if (!(43.0f <= p2)) {
                    return;
                }
            } else if (!(p3 < 43.0f) || !(p2 >= 43.0f)) {
                return;
            }
            xlink::UserInstanceELink* effects = owner->mEventPlayer.mEffects;
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Kime2");
        }
    }
}

void ShadowLinkStateSword::executeSpSwordRoll()
{
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        if ((s32)getRandom()->getU32(0x65) > 0x32) {
            changeState(1, 1);
            return;
        }
        changeState(2, 1);
    }
}

void ShadowLinkStateSword::exitApproach()
{

}

void ShadowLinkStateSword::exitReaction()
{

}

void ShadowLinkStateSword::enterApproach()
{
    mWaitTime = (s32)getRandom()->getU32(0x3D) + 0x3C;
    bool canShoot = mOwner->canShootSwordBeam();
    if (canShoot && hasPlayerSword()) mWaitTime = 0x3C;
    bool isMoving = playMoveOrPreRollCut();
    if (isMoving) chooseAttackDistance();
    if (mOwner->mStance == cShadowLinkStance_Brace) {
        mWaitTime = (s32)getRandom()->getU32(0x1F) + 0x1E;
        mAttackDistance = mOwner->mEntry->mHasPowerUpSword ? 4.5f : 2.0f;
    }
}

void ShadowLinkStateSword::enterReaction()
{
    sead::Vector3f fromPlayer;
    f32 x;
    s32 angle;
    f32 z;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
    EnemyShadowLink* owner = mOwner;
    if ((owner->mHitFlags & 64) == 0) {
        owner->mLinkModel.playAnim(0, 0xA, 1);
        return;
    }
    fromPlayer.setSub(owner->mPosition, *sPlayerMgr->mPlayerPosition);
    z = fromPlayer.z;
    f32 x13 = fromPlayer.x;
    EnemyShadowLink* owner2 = mOwner;
    if (z == 0.0f && x13 == 0.0f) {
        angle = 0;
    } else if (!(z >= 0.0f)) {
        if (!(x13 >= 0.0f)) {
            if (!(z <= x13)) {
                angle = (s32)(s32)0xC0000000 - atanTable(z / x13);
            } else {
                angle = atanTable(x13 / z) + (s32)(s32)0x80000000;
            }
        } else if (!(-z >= x13)) {
            angle = atanTable(-z / x13) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(x13 / -z);
        }
    } else if (!(x13 >= 0.0f)) {
        if (!(z >= -x13)) {
            angle = atanTable(z / -x13) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-x13 / z);
        }
    } else if (!(z >= x13)) {
        angle = 0x40000000 - atanTable(z / x13);
    } else {
        angle = atanTable(x13 / z);
    }
    owner2->mTargetAngle = angle;
    EnemyShadowLink* owner3 = mOwner;
    if (!(x13 * owner3->mFaceDirection.x + 0.0f * owner3->mFaceDirection.y + z * owner3->mFaceDirection.z > 0.0f)) {
        owner3->mLinkModel.playAnim(0x3A, 0xA, 1);
        return;
    }
    owner3->mLinkModel.playAnim(0x3B, 0xA, 1);
}

void ShadowLinkStateSword::executeBoomerangPull()
{
    sead::Vector3f goal;
    EnemyShadowLink* owner;
    f32 x;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    Actor* actor = sActorMgr->mTable.findById(mOwner->mBoomerangId);
    Actor* boomerang = sead::DynamicCast<Actor>(actor);
    if (!boomerang) {
        owner = mOwner;
    } else {
        goal = boomerang->mPosition;
        goal.y = mOwner->mPosition.y;
        mOwner->chasePosition(&goal, 0.5f, 0.01f);
        owner = mOwner;
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 dx = owner->mPosition.x - playerPosition->x;
        f32 dz = owner->mPosition.z - playerPosition->z;
        if (dx * dx + dz * dz > 0.8f) return;
    }
    owner->mBoomerangId = 0;
    changeState(6, 1);
}

void ShadowLinkStateSword::exitSwordRoll(s32 next)
{
    EnemyShadowLink* owner = mOwner;
    xlink::EventELink* event = owner->mWeapons.mSword.mRollCutEffect.mEvent;
    if (event && event->mId == owner->mWeapons.mSword.mRollCutEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (!mainWeapon) return;
    mainWeapon->onPutAway();
}

void ShadowLinkStateSword::enterSwordRoll()
{
    f32 x;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mLinkModel.playAnim(0x1E, 0, 0);
    sSoundMgr->playShadowLinkSE("SE_PL_Sword_SWING_360", NULL);
    mOwner->mWeapons.use(2);
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
}

void ShadowLinkStateSword::executeTornadoPiyori()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    StateMachineBase* stateMachine = getStateMachine();
    if (stateMachine->mTimer < 0x28) return;
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    EnemyShadowLink* owner = mOwner;
    owner->mStance = cShadowLinkStance_Normal;
    ShadowLinkState* currentState = owner->mStateMgr->mCurrentState;
    currentState->changeState(2, 1);
}

void ShadowLinkStateSword::changeAfterHold()
{
    s32 v2;
    ShadowLinkStateMgr* stateMgr;
    if (mCanChangeWeapon) {
        EnemyShadowLink* owner = mOwner;
        if (!owner->mIsOnCrackedIce && (owner->isInvincible() || !owner->mIsInDanger)) {
            if (changeToNextWeapon()) return;
            EnemyShadowLink* owner2 = mOwner;
            if (owner2->mPlayerDistance >= 4.0f) {
                if ((s32)getRandom()->getU32(0x65) > 0x14) return;
                mOwner->changeWeapon(cShadowLinkWeapon_Shield, 1);
                return;
            }
            stateMgr = owner2->mStateMgr;
            v2 = 1;
            if (!stateMgr->changeWeapon((ShadowLinkWeaponKind)v2, v2)) return;
        } else {
            v2 = 1;
            stateMgr = mOwner->mStateMgr;
            if (!stateMgr->changeWeapon((ShadowLinkWeaponKind)v2, v2)) return;
        }
        stateMgr->mCurrentState->returnToWait(v2, 1);
    }
}

void ShadowLinkStateSword::exitPreRollCut(s32 next)
{

}

void ShadowLinkStateSword::enterPreRollCut()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    startCut();
    mStep = 0;
    mCanChangeWeapon = false;
    mCanChangeState = false;
}

void ShadowLinkStateSword::chooseAttackDistance()
{
    if (!hasPlayerSword() && mOwner->mEntry->mSwordLevel <= 0) {
        mAttackDistance = getRandom()->getF32() * 2.0f + 2.0f;
        if (!mOwner->isInvincible()) return;
    } else {
        mAttackDistance = getRandom()->getF32() * 1.8499999f + 2.15f;
        if (!mOwner->isInvincible()) return;
    }
    mAttackDistance *= 0.5f;
}

void ShadowLinkStateSword::exitEventResult()
{

}

void ShadowLinkStateSword::exitSpSwordRoll(s32 next)
{
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (!mainWeapon) return;
    mainWeapon->onPutAway();
}

void ShadowLinkStateSword::enterEventResult()
{
    f32 x;
    mOwner->mIsInvincible = false;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mOwner->mNoHitTimer = 2;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mIsHelpless = true;
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    sead::Vector3f* vector3f2 = &mOwner->mVelocity;
    vector3f2->x = 0.0f;
    vector3f2->y = 0.0f;
    vector3f2->z = 0.0f;
    mOwner->mLinkModel.playAnim(0, 0xA, 1);
}

void ShadowLinkStateSword::enterSpSwordRoll()
{
    f32 x;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mLinkModel.playAnim(32, 0, 0);
    sSoundMgr->playShadowLinkSE("SE_PL_Sword_SWING_360_Lv2", NULL);
    if (mOwner->mEntry->mIsPractice) mOwner->playSE(sead::SafeString("SE_CrossOldMan_V_Sword_SWING_360"), NULL);
    mOwner->mWeapons.use(3);
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
}

void ShadowLinkStateSword::exitBoomerangPull()
{

}

void ShadowLinkStateSword::exitTornadoPiyori()
{

}

void ShadowLinkStateSword::enterBoomerangPull()
{
    s32 itemLevel = sPlayerMgr->getItemLevel(3);
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if ((u32)itemLevel < 3) {
        sShadowLinkMgr2->setMedalCondition(8);
    } else {
        sShadowLinkMgr2->setMedalCondition(8);
        sShadowLinkMgr->setMedalCondition(9);
    }
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mOwner->mLinkModel.resetAnim(0);
    mCanChangeWeapon = false;
    mCanChangeState = false;
    playWaitAnim();
    mIsHelpless = true;
}

void ShadowLinkStateSword::enterTornadoPiyori()
{
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    EnemyShadowLink* owner = mOwner;
    owner->mNoHitTimer = 0;
    owner->mLinkModel.startBlink(0, 1);
    mOwner->mLinkModel.playAnim(0x44, 0xA, 1);
    mIsHelpless = true;
}

void ShadowLinkStateSword::start()
{
    resetHoldTimer();
    mOwner->mStance = cShadowLinkStance_Normal;
    mChargeTimer = 0;
    mWaitTime = 5;
}

void ShadowLinkStateSword::end()
{
    changeState(0, 1);
}

StateMachineBase* ShadowLinkStateSword::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateSword::executeDie()
{
    mCanChangeWeapon = false;
    mCanChangeState = false;
}

void ShadowLinkStateSword::executeWait()
{
    if (isShadowLinkIceStage()) {
        AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L21;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L21;
            }
            playWaitAnim();
        }
    }
L21:;
    if (mOwner->mLinkModel.isAnim(0xF)) sSoundMgr->playShadowLinkSE2("SE_PL_SLIDE", NULL);
    ShadowLinkState::executeWait();
}

ShadowLinkStateSword::ShadowLinkStateSword(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateSword")
{
    mChargeTimer = 0;
    mAttackDelay = 0;
    mNextCutFrames = 0.0f;
    mIsHelpless = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 14);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkStateSword::enterWait, &ShadowLinkStateSword::executeWait, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateSword::enterApproach, &ShadowLinkStateSword::executeApproach, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &ShadowLinkStateSword::enterReaction, &ShadowLinkStateSword::executeReaction, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &ShadowLinkStateSword::enterDie, &ShadowLinkStateSword::executeDie, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitDie);
    mStateMachine.registerState(5, "cState_Attack", &ShadowLinkState::enterAttack, &ShadowLinkState::executeAttack, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkState::exitAttack);
    mStateMachine.registerState(cState_Piyori, "cState_Piyori", &ShadowLinkStateSword::enterPiyori, &ShadowLinkStateSword::executePiyori, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitPiyori);
    mStateMachine.registerState(cState_TornadoPiyori, "cState_TornadoPiyori", &ShadowLinkStateSword::enterTornadoPiyori, &ShadowLinkStateSword::executeTornadoPiyori, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitTornadoPiyori);
    mStateMachine.registerState(cState_BoomerangPull, "cState_BoomerangPull", &ShadowLinkStateSword::enterBoomerangPull, &ShadowLinkStateSword::executeBoomerangPull, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitBoomerangPull);
    mStateMachine.registerState(cState_EventResult, "cState_EventResult", &ShadowLinkStateSword::enterEventResult, &ShadowLinkStateSword::executeEventResult, (void (ShadowLinkStateSword::*)(s32))&ShadowLinkStateSword::exitEventResult);
    mStateMachine.registerState(cState_Sword, "cState_Sword", &ShadowLinkStateSword::enterSword, &ShadowLinkStateSword::executeSword, &ShadowLinkStateSword::exitSword);
    mStateMachine.registerState(cState_SwordRoll, "cState_SwordRoll", &ShadowLinkStateSword::enterSwordRoll, &ShadowLinkStateSword::executeSwordRoll, &ShadowLinkStateSword::exitSwordRoll);
    mStateMachine.registerState(cState_SpSwordRoll, "cState_SpSwordRoll", &ShadowLinkStateSword::enterSpSwordRoll, &ShadowLinkStateSword::executeSpSwordRoll, &ShadowLinkStateSword::exitSpSwordRoll);
    mStateMachine.registerState(cState_PreRollCut, "cState_PreRollCut", &ShadowLinkStateSword::enterPreRollCut, &ShadowLinkStateSword::executePreRollCut, &ShadowLinkStateSword::exitPreRollCut);
}

void SoundMgr::playShadowLinkCut()
{
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_PL_Sword_SWING"))->cstr();
        s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
        EnemyShadowLink* shadowLink2 = mShadowLink;
        s32 v = 0;
        s32 v2 = shadowLink2->mEntry->mSwordLevel + itemId;
        if (shadowLink2) {
            SoundHandle soundHandle;
            soundHandle.setPlayerId(0x4000008);
            v = mShadowLink->playSE(v2, &soundHandle);
        }
        shadowLink = (EnemyShadowLink*)v;
    }
}

bool hasPlayerSword()
{
    s32 swordLevel = sPlayerMgr->getSwordLevel();
    if (swordLevel != 0) swordLevel = 1;
    return swordLevel;
}

bool ShadowLinkStateSword::canRespawn()
{
    if (!isState(3) && !isState(4) && !isState(9)) return ShadowLinkState::canRespawn();
    return false;
}

bool ShadowLinkStateSword::canChangeState(s32 state, s32 isForced)
{
    bool v2;
    s32 v = 5;
    if (state != v) v = 0xA;
    if (state == v) {
        if (!sEventMgr->mCurrent) {
            EnemyShadowLink* owner = mOwner;
            if (owner->mStance != cShadowLinkStance_Brace) {
                f32 x = sPlayerMgr->mPlayerPosition->y - owner->mPosition.y;
                if (!(x > 0.0f)) x = -x;
                if (x > 3.0f) goto L1E;
            }
            ShadowLinkWeapon* mainWeapon = owner->mWeapons.mMainWeapon;
            v2 = mainWeapon->canUse();
            if (!v2) return v2;
            return ShadowLinkState::canChangeState(state, isForced);
        }
    L1E:;
        v2 = false;
        return v2;
    }
    return ShadowLinkState::canChangeState(state, isForced);
}

bool ShadowLinkStateSword::isInAttackRange()
{
    EnemyShadowLink* owner = mOwner;
    return owner->mIsOnGround && owner->mPlayerDistance <= mAttackDistance ? 1 : 0;
}

bool ShadowLinkStateSword::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
