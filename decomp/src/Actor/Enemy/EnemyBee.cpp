#include "Actor/Enemy/EnemyBee.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBeeDelegate.hpp"
#include "Actor/Enemy/EnemyBeeKind.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Enemy/EnemyPoe.hpp"
#include "Actor/Enemy/EnemyPoeStates.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00725B44.hpp"
#include "Actor/S_00725B50.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/Emitter.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MapMgr.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void EnemyBee::updateFlySound()
{
    f32 x;
    SoundHandle sound;
    playSE2(sead::SafeString("SE_Bee_FLY"), &sound);
    if (sound.isAttached()) {
        f32 velocityX = mVelocity.x;
        f32 y = mVelocity.y;
        f32 z = mVelocity.z;
        f32 speed = __builtin_sqrtf(velocityX * velocityX + y * y + z * z);
        f32 volume = 0.3f + speed * 7.0f;
        f32 pitch = speed + 1.0f;
        if (volume > 1.0f) volume = 1.0f;
        if (pitch > 1.5f) pitch = 1.5f;
        sound.setVolume(0, volume);
        sound.setPitch_0025B824(pitch);
    }
}

void EnemyBee::startFirstState(EnemyBeeKind kind)
{
    mKind = kind;
    if (kind == cEnemyBeeKind_Drop) {
        mAttackDelayTimer.mDuration = 0x3C;
        mAttackDelayTimer.mRate = 0.016666668f;
        mAttackDelayTimer.mTime = 0;
    } else if (kind == cEnemyBeeKind_ShadowLink || kind == cEnemyBeeKind_Tree || kind == cEnemyBeeKind_LetGo) {
        goto LC;
    }
    if (mHasPlayerBadge) kind = cEnemyBeeKind_Bottle;
LC:;
    switch (kind) {
    case cEnemyBeeKind_Drop: case cEnemyBeeKind_ShadowLink:
        if (!mHasPlayerBadge) {
            if (!mIsCrossBattle) {
                mStateMachine.change(cState_Swarm);
                return;
            }
            attackNearest();
            return;
        }
        break;
    case cEnemyBeeKind_Bottle:
        break;
    case cEnemyBeeKind_LetGo:
        if (mIsGolden == 1) {
            mStateMachine.change(cState_ChaseGoldBee);
            return;
        }
        mStateMachine.change(cState_Escape);
        return;
    case cEnemyBeeKind_Tree: default:
        mStateMachine.change(cState_Tree);
        return;
    }
    startHelping();
}

void EnemyBee::executeChase()
{
    followPlayer();
    if (findTargetEnemy() != 0) mStateMachine.change(cState_AttackEnemy);
}

void EnemyBee::executeErase()
{

}

void EnemyBee::executeSwarm()
{
    sead::Vector3f toCenter;
    sead::Vector3f hoverPosition;
    sead::Vector3f toPlayer;
    f32 x;
    s32 nextStep;
    f32 y;
    updateFlySound();
    bool isDiving = sPlayerMgr->isDiving();
    if (isDiving) {
        mStateMachine.change(cState_Escape);
        return;
    }
    s32 firePillarId = findFirePillar();
    if (firePillarId != 0) {
        mStateMachine.change(cState_TurnFirePillar);
        return;
    }
    s32 step = mStep;
    if (step == 0) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x9 = playerPosition->x;
        y = playerPosition->y;
        hoverPosition.z = playerPosition->z;
        hoverPosition.x = x9;
        hoverPosition.y = y;
        hoverPosition.y = y + 3.0f;
        chaseRate(&mPosition, hoverPosition, 0.1f, 0.02f, 0.11f);
        f32 playerDistanceSq2 = getPlayerDistanceSq();
        if (playerDistanceSq2 < 3.2399998f) {
            mStep = 1;
            mCircleSpeed = 0.0f;
            mCircleAngle = mAngle;
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 playerAngle = angleOf(toPlayer);
            bool isLeft = checkChance(0x32);
            s32 sEnemyBeeCircleStartAngle2 = sEnemyBeeCircleStartAngle;
            mCircleAngle = isLeft ? sEnemyBeeCircleStartAngle2 + playerAngle : playerAngle - sEnemyBeeCircleStartAngle2;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            mGoalPosition.x = playerPosition2->x;
            mGoalPosition.y = playerPosition2->y;
            mGoalPosition.z = playerPosition2->z;
            mGoalPosition.y += 1.0f;
            mVelocity.y = 0.0f;
            s32 circleFrames = (s32)getRandom()->getU32(0x3C) + 0x82;
            mCircleTimer.mDuration = circleFrames;
            if (circleFrames == 0) {
                mCircleTimer.mRate = 0.0f;
            } else {
                mCircleTimer.mRate = 1.0f / (f32)(u32)circleFrames;
            }
            mCircleTimer.mTime = 0;
        }
    } else {
        if (step == 1) {
            u32 time = mCircleTimer.mTime;
            if (time >= mCircleTimer.mDuration) {
                mStateMachine.change(cState_AttackPlayer);
                goto LCD;
            }
            mCircleTimer.mTime = (s32)time + 1;
            f32 velocityY = mVelocity.y;
            f32 circleSpeed = mCircleSpeed;
            mCircleSpeed = circleSpeed + (0.1f - circleSpeed) * 0.1f;
            toCenter.setSub(mGoalPosition, mPosition);
            s32 centerAngle = angleOf(toCenter);
            chaseRate(&mCircleAngle, centerAngle, sEnemyBeeCircleTurnMin, sEnemyBeeCircleTurnMax, 0.1f);
            chaseRate(&mAngle, mCircleAngle, 0x5B05B0, sEnemyBeeSwarmTurnSpeed, 0.01f);
            setVelocity(mCircleAngle, mCircleSpeed);
            mVelocity.y = velocityY;
            f32 playerDistanceSq7 = getPlayerDistanceSq();
            if (playerDistanceSq7 <= 6.4799995f) goto LCD;
            nextStep = 2;
        } else {
            if (step != 2) goto LCD;
            f32 velocityX = mVelocity.x * 0.93f;
            f32 velocityZ = mVelocity.z * 0.93f;
            mVelocity.x = velocityX;
            mVelocity.z = velocityZ;
            if (!(velocityX > 0.0f)) velocityX = -velocityX;
            if (velocityX > 0.01f) goto LCD;
            if (!(velocityZ > 0.0f)) velocityZ = -velocityZ;
            if (velocityZ > 0.01f) goto LCD;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            nextStep = 0;
        }
        mStep = nextStep;
    }
LCD:;
    turnTo(Actor::getPlayerPosition());
}

void EnemyBee::findWanderTarget(s32 actorKind)
{
    ActorBase* actor;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorTable* id = &sActorMgr2->mTable;
    mIsWanderTargetInHeight = true;
    mWanderTargetId = 0;
    ActorBase** actors = id->mActors;
    if (actors != end) {
        for (;;) {
            actor = *actors;
            S_00725B44* s_00725B44 = data_00725B44;
            actor = sead::DynamicCast<Actor>(actor);
            if (actor) {
                s_00725B44 = (S_00725B44*)((Actor*)*actors)->getActorId();
                if ((u32)(s32)s_00725B44 == (u32)actorKind) break;
            }
            actors = &actors[1];
            if (actors == end) return;
        }
        if (!isInHeight(field<f32>(actor, 0x3D4), -3.0f)) mIsWanderTargetInHeight = false;
        id = (ActorTable*)(*actors)->mId;
        mWanderTargetId = (s32)id;
    }
}

void EnemyBee::executeEscape()
{
    updateFlySound();
    if (!isInView(2.0f)) mIsDead = true;
}

void EnemyBee::executeWander()
{
    sead::Vector3f move;
    f32 x;
    s32 nextStep;
    s32 nextTime;
    f32 randomX;
    f32 randomZ;
    f32 frameNum;
    s32 moveFrames;
    f32 x19;
    f32 z;
    f32 moveY;
    updateFlySound();
    s32 enemyId = findTargetEnemy();
    if (enemyId != 0) {
        startHelping();
        return;
    }
    Actor* actor = findActor(mWanderTargetId);
    s32 step = mStep;
    Actor* target = actor;
    if (step != 0) {
        if (step == 1) {
            u32 time = mMoveTimer.mTime;
            if (time >= mMoveTimer.mDuration) {
                mVelocity.y = 0.0f;
                mMoveTimer.mDuration = 5;
                mMoveTimer.mRate = 0.2f;
                mMoveTimer.mTime = 0;
                mStep = 2;
                goto L7D;
            }
            nextTime = (s32)time + 1;
        } else {
            if (step != 2) goto L7D;
            f32 velocityZ = mVelocity.z * 0.96f;
            mVelocity.x *= 0.96f;
            mVelocity.z = velocityZ;
            u32 time2 = mMoveTimer.mTime;
            if (time2 >= mMoveTimer.mDuration) {
                mVelocity.x = 0.0f;
                mVelocity.y = 0.0f;
                mVelocity.z = 0.0f;
                u32 time3 = mWanderCounter.mTime;
                if (time3 >= mWanderCounter.mDuration) goto LBC;
                mWanderCounter.mTime = (s32)time3 + 1;
                s32 cActorId_PlayerObject2 = cActorId_PlayerObject;
                s32 nextActorKind = mWanderActorKind == cActorId_PlayerObject2 ? cActorId_EnemyShadowLink : cActorId_PlayerObject2;
                mWanderActorKind = nextActorKind;
                findWanderTarget(nextActorKind);
                Actor* nextTarget = findActor(mWanderTargetId);
                if (!nextTarget) goto LBC;
                nextStep = 0;
                goto L7C;
            }
            nextTime = (s32)time2 + 1;
        }
        mMoveTimer.mTime = nextTime;
        goto L7D;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (!target) goto LBC;
    randomX = sPadMgr->mRandom.getF32();
    mTargetPosition.x = randomX * 2.0f + -1.0f + target->mPosition.x;
    randomZ = sPadMgr->mRandom.getF32();
    mTargetPosition.z = randomZ * 2.0f + -1.0f + target->mPosition.z;
    if (!mIsWanderTargetInHeight) {
        mTargetPosition.y = mPosition.y;
    } else {
        mTargetPosition.y = target->mPosition.y + 3.0f;
    }
    move.setSub(mTargetPosition, mPosition);
    x19 = move.x;
    z = move.z;
    frameNum = __builtin_sqrtf(x19 * x19 + z * z) * 14.285714f;
    moveFrames = toInt(frameNum);
    if ((f32)moveFrames != frameNum && 0.0f <= frameNum) moveFrames++;
    moveY = move.y;
    move.y = 0.0f;
    move.normalize();
    mVelocity.x = move.x * 0.07f;
    mVelocity.z = move.z * 0.07f;
    mVelocity.y = moveY / (f32)moveFrames;
    mMoveTimer.mDuration = moveFrames;
    if (moveFrames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)moveFrames;
    }
    mMoveTimer.mTime = 0;
    nextStep = 1;
L7C:;
    mStep = nextStep;
    goto L7D;
LBC:;
    mStateMachine.change(cState_Escape);
L7D:;
    turnTo(&mTargetPosition);
}

bool EnemyBee::turnTo(sead::Vector3f* position)
{
    sead::Vector3f direction;
    direction.setSub(*position, mPosition);
    direction.y = 0.0f;
    direction.normalize();
    s32 angle = angleOf(direction);
    f32 rate = 0.06f;
    s32 state = (u8)mStateMachine.mState;
    s32 targetAngle = angle;
    s32 maxTurn = state == 9 ? sEnemyBeeFirePillarTurnSpeed : sEnemyBeeTurnSpeed;
    if (state == 9) rate = 1.0f;
    return chaseRate(&mAngle, targetAngle, 0x5B05B0, maxTurn, rate);
}

s32 EnemyBee::findTargetEnemy()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 nearestDistanceSq = 3.40282347e38f;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    mTargetEnemyId = 0;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    while (actors != end) {
        ActorBase* enemy = *actors;
        enemy = sead::DynamicCast<EnemyBase>(enemy);
        if (enemy && (*actors)->mId != mId) {
            s32 actorId = ((Actor*)*actors)->getActorId();
            if (actorId != cActorId_EnemyBee && field<s16>(enemy, 0x508) > 0 && (field<s32>(enemy, 0x59C) & 128) != 0) {
                s32 id = (*actors)->mId;
                if (id != 0) {
                    Actor* actor = sActorMgr->mTable.findById(id);
                    if (actor) {
                        s32 actorId2 = actor->getActorId();
                        if (actorId2 == cActorId_EnemyWirtShield) goto LCA;
                        s32 actorId3 = actor->getActorId();
                        if (actorId3 == cActorId_EnemyUraWirtShield) goto LCA;
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 == cActorId_EnemyHagureHead) goto LCA;
                        s32 actorId5 = actor->getActorId();
                        if (actorId5 == cActorId_EnemySandBossChild) goto LCA;
                        s32 actorId6 = actor->getActorId();
                        if (actorId6 == cActorId_EnemyTogegoma) goto LCA;
                        Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyBase::getRuntimeTypeInfoStatic());
                        if (actor2) actor2 = actor;
                        if (actor2 && field<u8>(actor2, 0x848) != 0) goto LCA;
                    }
                }
                s32 actorId7 = ((Actor*)*actors)->getActorId();
                if (actorId7 != cActorId_EnemyFireMoldworm) {
                    s32 actorId8 = ((Actor*)*actors)->getActorId();
                    if (actorId8 != cActorId_EnemyBigIceGimos && !((EnemyBase*)enemy)->isBeeTarget()) goto LCA;
                }
                s32 actorId9 = ((Actor*)*actors)->getActorId();
                if ((actorId9 != cActorId_EnemyShadowLink || (mKind != cEnemyBeeKind_ShadowLink && !mHasShadowLinkBadge)) && ((EnemyBase*)enemy)->isInView(0.0f)) {
                    if (!isInHeight(field<f32>(enemy, 0x3D4), -3.0f)) {
                        s32 actorId10 = ((Actor*)*actors)->getActorId();
                        if (actorId10 != cActorId_EnemyShadowLink || ((EnemyBase*)enemy)->hasFallenAlive()) goto LCA;
                    }
                    f32 diffX = field<f32>(enemy, 0x3D0) - mPosition.x;
                    f32 diffZ = field<f32>(enemy, 0x3D8) - mPosition.z;
                    f32 distanceSq = diffX * diffX + diffZ * diffZ;
                    if (nearestDistanceSq > distanceSq) {
                        nearestDistanceSq = distanceSq;
                        mTargetEnemyId = (*actors)->mId;
                    }
                }
            }
        }
    LCA:;
        actors = &actors[1];
    }
    return mTargetEnemyId;
}

void EnemyBee::enterDie()
{
    die(-1);
}

void EnemyBee::enterTree()
{
    f32 x;
    playAnim(0, -1, 0);
    setAnimSpeed(1.0f);
    mGoalPosition.x = 0.0f;
    mGoalPosition.y = 0.0f;
    mGoalPosition.z = 0.0f;
    makeVector(&mGoalPosition, getRandom()->getU32((s32)(s32)0xFF49F49F), 4.0f);
    mGoalPosition.setAdd(mGoalPosition, mPosition);
    f32 randomX = getRandom()->getF32();
    mGoalPosition.x = randomX * 1.0f + -0.5f + mGoalPosition.x;
    f32 randomZ = getRandom()->getF32();
    mGoalPosition.z = randomZ * 1.0f + -0.5f + mGoalPosition.z;
}

void EnemyBee::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Tree) {
        if (mLife > 0) {
            playAnim(0, -1, 0);
            if (mKind == cEnemyBeeKind_Bottle) {
                if (findTargetEnemy() == 0) {
                    mStateMachine.change(cState_Chase);
                    return;
                }
                mStateMachine.change(cState_AttackEnemy);
                return;
            }
            if (mHasPlayerBadge) {
                startHelping();
                return;
            }
            if (!mIsCrossBattle) {
                mStateMachine.change(cState_Swarm);
                return;
            }
            attackNearest();
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyBee::enterChase()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyBee::enterErase()
{
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    mIsDead = true;
}

void EnemyBee::enterSwarm()
{
    unk8F4 = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = 0;
}

// Stings the nearest enemy, or stays with the player if there is none.
void EnemyBee::startHelping()
{
    HitAttr* hitAttr = getHitAttr(1);
    mCurrentHitAttr = hitAttr;
    changeHitAttr(hitAttr);
    if (mIsCrossBattle) {
        switch (mKind) {
        case cEnemyBeeKind_Drop: case cEnemyBeeKind_Tree: case cEnemyBeeKind_LetGo: case cEnemyBeeKind_ShadowLink:
            if (!mHasPlayerBadge) {
                attackNearest();
                return;
            }
            findTargetEnemy();
            if (findActor(mTargetEnemyId)) goto L1F;
            break;
        case cEnemyBeeKind_Bottle:
            findTargetEnemy();
            if (findActor(mTargetEnemyId)) goto L1F;
            break;
        default:
            return;
        }
        mEnemyFlags &= ~4;
        mParts.enableAttacks(0);
        mEnemyFlags &= ~128;
        disableAttack();
        mIsAttackDelayOver = true;
        mStateMachine.change(cState_Wander);
        return;
    }
    if (findTargetEnemy() == 0) {
        mStateMachine.change(cState_Chase);
        return;
    }
L1F:;
    mStateMachine.change(cState_AttackEnemy);
}

void EnemyBee::enterEscape()
{
    sead::Vector3f direction;
    f32 x;
    f32 y;
    f32 z;
    direction.setSub(*Actor::getPlayerPosition(), mPosition);
    direction.y = 0.0f;
    if (direction.x == 0.0f && direction.z == 0.0f) {
        direction.x = sPadMgr->mRandom.getF32() * 0.2f + -0.1f;
        direction.z = sPadMgr->mRandom.getF32() * 0.2f + -0.1f;
    }
    f32 x5 = direction.x;
    y = direction.y;
    z = direction.z;
    f32 length = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if (length > 0.0f) {
        f32 scale = -0.1f / length;
        direction.x = x5 * scale;
        direction.y = y * scale;
        direction.z = z * scale;
    }
    mVelocity = direction;
    mAngle = angleOf(mVelocity);
    mEnemyFlags &= ~16;
}

void EnemyBee::enterWander()
{
    s32 actorKind = field<s32>(mKind == cEnemyBeeKind_ShadowLink ? (void*)&cActorId_PlayerObject : (void*)&cActorId_EnemyShadowLink, 0x0);
    mWanderActorKind = actorKind;
    findWanderTarget(actorKind);
    Actor* target = findActor(mWanderTargetId);
    if (!target) {
        mStateMachine.change(cState_Escape);
    } else {
        mWanderCounter.mDuration = 6;
        mWanderCounter.mRate = 0.16666667f;
        mWanderCounter.mTime = 0;
        mStep = 0;
    }
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~128;
    disableAttack();
}

void EnemyBee::escapeIfTooMany()
{
    s32 oldestId = 0;
    s32 oldestAge = oldestId;
    s32 beeNum = oldestId;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    if (actors != end) {
        do {
            ActorBase* bee = *actors;
            if (bee && !bee->mIsDead) {
                bee = sead::DynamicCast<EnemyBee>(bee);
                if (bee) {
                    s32 age = field<s32>(bee, 0x9A0);
                    if ((u32)age > (u32)oldestAge) {
                        oldestAge = age;
                        oldestId = (*actors)->mId;
                    }
                    beeNum++;
                }
            }
            actors = &actors[1];
        } while (actors != end);
        if ((u32)beeNum > 8 && oldestId == mId) mStateMachine.change(cState_Escape);
    }
}

void EnemyBee::executeAttackEnemy()
{
    f32 x;
    playSE2(sead::SafeString("SE_Bee_FLY_ATTACK"), NULL);
    if (findFirePillar() != 0) {
        mStateMachine.change(cState_TurnFirePillar);
        return;
    }
    s32 step = mStep;
    if (step == 0) {
        u32 time = mMoveTimer.mTime;
        if (time < mMoveTimer.mDuration) {
            mMoveTimer.mTime = (s32)time + 1;
        } else {
            mVelocity.y = 0.0f;
            mMoveTimer.mDuration = 5;
            mMoveTimer.mRate = 0.2f;
            mMoveTimer.mTime = 0;
            mStep = 1;
        }
    } else if (step == 1) {
        f32 velocityZ = mVelocity.z * 0.96f;
        mVelocity.x *= 0.96f;
        mVelocity.z = velocityZ;
        u32 time2 = mMoveTimer.mTime;
        if (time2 < mMoveTimer.mDuration) {
            mMoveTimer.mTime = (s32)time2 + 1;
            if (mHitCooldown != 0x2C) goto L44;
        }
        startHelping();
    }
L44:;
    turnTo(&mTargetPosition);
}

// The actor's head is above the bee, or a floor lies between them.
bool EnemyBee::isOutOfReach(s32 actorId, f32 height)
{
    s32 floorHeight[2];
    sead::Vector3f position;
    f32 y;
    f32 x;
    s32 result = 1;
    Actor* actor = sActorMgr->mTable.findById(actorId);
    Actor* target = sead::DynamicCast<Actor>(actor);
    if (target) {
        Actor* actor3 = sActorMgr->mTable.findById(actorId);
        Actor* enemy = actor3;
        if (!enemy) {
            if ((data_007278F0 & 1) != 0) goto L67;
        } else {
            x = (f32)actor3->getActorId();
            if (x == (f32)cActorId_EnemyGraveyardPoe || x == (f32)cActorId_EnemyForestPoe || x == (f32)cActorId_EnemyHyu || x == (f32)cActorId_EnemyGhini || x == (f32)cActorId_EnemyLightGhini || x == (f32)cActorId_EnemyGueldMan) return false;
            if ((data_007278F0 & 1) != 0) goto L67;
        }
        if (__cxa_guard_acquire((s32*)&data_007278F0) != 0) data_007278F4 = (S_00725B50*)data_006F5D5C;
    L67:;
        if (!enemy || !enemy->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007278F4)) enemy = NULL;
        f32 top = target->mPosition.y + height;
        if (enemy) top = field<f32>(enemy, 0x4C4) + top;
        y = mPosition.y;
        f32 z = mPosition.z;
        position.x = mPosition.x;
        position.y = y;
        position.z = z;
        f32 beeHeight = y + mCollisionRadius;
        position.y = beeHeight;
        if (beeHeight >= top) {
            field<f32>(floorHeight, 0x0) = 0.0f;
            if (getFloorKind(&position, false, (f32*)floorHeight, false) != cFloorKind_Normal || top >= field<f32>(floorHeight, 0x0)) result = 0;
        }
    }
    return result;
}

s32 EnemyBee::findFirePillar()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 nearestDistance = 12.0f;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    mFirePillarId = 0;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    while (actors != end) {
        ActorBase* actor = *actors;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            f32 diffX = field<f32>(actor, 0x3D0) - mPosition.x;
            f32 diffZ = field<f32>(actor, 0x3D8) - mPosition.z;
            f32 distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
            s32 actorId = ((Actor*)*actors)->getActorId();
            if (actorId == cActorId_ObjFirePillar && distance < 12.0f && distance < nearestDistance) {
                nearestDistance = distance;
                mFirePillarId = (*actors)->mId;
            }
        }
        actors = &actors[1];
    }
    return mFirePillarId;
}

void EnemyBee::executeAttackPlayer()
{
    playSE2(sead::SafeString("SE_Bee_FLY_ATTACK"), NULL);
    if (findFirePillar() != 0) {
        mStateMachine.change(cState_TurnFirePillar);
        return;
    }
    u32 time = mMoveTimer.mTime;
    if (time < mMoveTimer.mDuration) {
        mMoveTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Swarm);
    }
    turnTo(Actor::getPlayerPosition());
}

void EnemyBee::enterReaction()
{

}

void EnemyBee::executeChaseGoldBee()
{
    updateFlySound();
    if (mStateMachine.mTimer < 0x12C) {
        followPlayer();
        return;
    }
    mStateMachine.change(cState_Escape);
}

void EnemyBee::followPlayer()
{
    sead::Vector3f hoverPosition;
    f32 x;
    updateFlySound();
    if (findFirePillar() != 0) {
        mStateMachine.change(cState_TurnFirePillar);
        return;
    }
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x9 = playerPosition->x;
    f32 y = playerPosition->y;
    hoverPosition.z = playerPosition->z;
    hoverPosition.x = x9;
    hoverPosition.y = y;
    if (getPlayerDistanceSq() >= 2.25f) {
        hoverPosition.y += 3.0f;
        chaseRate(&mPosition, hoverPosition, 0.1f, 0.02f, 0.11f);
    } else {
        u32 time = mHoverTimer.mTime;
        if (time < mHoverTimer.mDuration) {
            mHoverTimer.mTime = (s32)time + 1;
        } else {
            mHoverOffset.x = getRandom()->getF32() * 2.0f + -1.0f;
            mHoverOffset.z = getRandom()->getF32() * 2.0f + -1.0f;
            mHoverOffset.y = 3.0f;
            mHoverTimer.mDuration = 0x46;
            mHoverTimer.mRate = 0.014285714f;
            mHoverTimer.mTime = 0;
        }
        hoverPosition.setAdd(hoverPosition, mHoverOffset);
        chaseRate(&mPosition, hoverPosition, 0.002f, 0.02f, 0.06f);
    }
    turnTo(Actor::getPlayerPosition());
}

void EnemyBee::onEventCalc(Event* event)
{
    if (mIsCaught) {
        s32 content = 6;
        s32 id = mId;
        if (mIsGolden == 1) content = 7;
        if (sPlayerMgr->startCatchInsect((BottleContent)content, id)) {
            mIsCaught = false;
            mIsDead = true;
        }
    }
}

Actor* EnemyBee::findActor(s32 actorId)
{
    EnemyBee* self = this;
    if (actorId == 0) self = NULL;
    if (actorId != 0) {
        Actor* actor = sActorMgr->mTable.findById(actorId);
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        self = (EnemyBee*)actor2;
    }
    return self;
}

void EnemyBee::executeTurnFirePillar()
{
    f32 x;
    s32 nextStep;
    playSE2(sead::SafeString("SE_Bee_FLY_ATTACK"), NULL);
    s32 prevFirePillarId = mFirePillarId;
    findFirePillar();
    Actor* firePillar = findActor(mFirePillarId);
    if (!firePillar) {
        s32 stateBeforeFirePillar = mStateBeforeFirePillar;
        if (stateBeforeFirePillar != 7) {
            mStateMachine.change(stateBeforeFirePillar);
            return;
        }
        if (findTargetEnemy() == 0) {
            mStateMachine.change(cState_Chase);
            return;
        }
        mStateMachine.change(cState_AttackEnemy);
        return;
    }
    mTargetPosition = firePillar->mPosition;
    if (prevFirePillarId != mFirePillarId) mTurnStep = 0;
    u8 turnStep = mTurnStep;
    if (turnStep == 0) {
        f32 velocityX = mVelocity.x * 0.8f;
        f32 velocityZ = mVelocity.z * 0.8f;
        mVelocity.x = velocityX;
        mVelocity.z = velocityZ;
        if (!(velocityX > 0.0f)) velocityX = -velocityX;
        if (velocityX > 0.01f) return;
        if (!(velocityZ > 0.0f)) velocityZ = -velocityZ;
        if (velocityZ > 0.01f) return;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        nextStep = 1;
    } else {
        if (turnStep != 1) {
            if (turnStep != 2) return;
            u32 time = mChargeWaitTimer.mTime;
            u32 duration = mChargeWaitTimer.mDuration;
            if (time < duration) {
                time = (s32)time + 1;
                mChargeWaitTimer.mTime = time;
            }
            if (time < duration) return;
            mStateMachine.change(cState_ChargeFirePillar);
            return;
        }
        if (!turnTo(&mTargetPosition)) return;
        nextStep = 2;
    }
    mTurnStep = nextStep;
    return;
}

void EnemyBee::enterAttackEnemy()
{
    sead::Vector3f move;
    f32 x;
    f32 y;
    f32 z;
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
    mEnemyFlags |= 128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Actor* enemy = findActor(mTargetEnemyId);
    if (!enemy) {
        mStateMachine.change(cState_Escape);
        return;
    }
    mTargetPosition.setSub(mPosition, enemy->mPosition);
    f32 x13 = mTargetPosition.x;
    y = mTargetPosition.y;
    z = mTargetPosition.z;
    if (__builtin_sqrtf(x13 * x13 + y * y + z * z) <= 4.0f) {
        mTargetPosition.setMul(mTargetPosition, 1.5f);
    } else {
        mTargetPosition.setMul(mTargetPosition, 0.45f);
    }
    mTargetPosition.setSub(enemy->mPosition, mTargetPosition);
    mTargetPosition.y = enemy->mPosition.y + 3.0f;
    move.setSub(mTargetPosition, mPosition);
    f32 x28 = move.x;
    f32 z2 = move.z;
    f32 frameNum = __builtin_sqrtf(x28 * x28 + z2 * z2) * 5.0f;
    s32 moveFrames = toInt(frameNum);
    if ((f32)moveFrames != frameNum && 0.0f <= frameNum) moveFrames++;
    f32 moveY = move.y;
    move.y = 0.0f;
    move.normalize();
    mVelocity.x = move.x * 0.2f;
    mVelocity.z = move.z * 0.2f;
    mVelocity.y = moveY / (f32)moveFrames;
    mMoveTimer.mDuration = moveFrames;
    if (moveFrames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)moveFrames;
    }
    mMoveTimer.mTime = 0;
    mStep = 0;
}

void EnemyBee::executeChargeFirePillar()
{
    playSE2(sead::SafeString("SE_Bee_FLY_ATTACK"), NULL);
    findFirePillar();
    Actor* firePillar = findActor(mFirePillarId);
    if (firePillar) {
        mTargetPosition = firePillar->mPosition;
        chaseRate(&mPosition, mTargetPosition, 0.1f, 0.04f, 0.2f);
        turnTo(&mTargetPosition);
        return;
    }
    s32 stateBeforeFirePillar = mStateBeforeFirePillar;
    if (stateBeforeFirePillar != 7) {
        mStateMachine.change(stateBeforeFirePillar);
        return;
    }
    if (findTargetEnemy() == 0) {
        mStateMachine.change(cState_Chase);
        return;
    }
    mStateMachine.change(cState_AttackEnemy);
}

void EnemyBee::enterAttackPlayer()
{
    sead::Vector3f move;
    f32 z;
    f32 x;
    HitAttr* hitAttr = getHitAttr(0);
    mCurrentHitAttr = hitAttr;
    changeHitAttr(hitAttr);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetPosition.setSub(mPosition, *Actor::getPlayerPosition());
    mTargetPosition.setMul(mTargetPosition, 0.5f);
    mTargetPosition.setSub(*Actor::getPlayerPosition(), mTargetPosition);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mTargetPosition.y = playerPosition->y + 3.0f;
    move.setSub(mTargetPosition, mPosition);
    f32 x20 = move.x;
    z = move.z;
    f32 frameNum = __builtin_sqrtf(x20 * x20 + z * z) * 5.0f;
    s32 moveFrames = toInt(frameNum);
    if ((f32)moveFrames != frameNum && 0.0f <= frameNum) moveFrames++;
    f32 moveY = move.y;
    move.y = 0.0f;
    move.normalize();
    mVelocity.x = move.x * 0.2f;
    mVelocity.z = move.z * 0.2f;
    mVelocity.y = moveY / (f32)moveFrames;
    mMoveTimer.mDuration = moveFrames;
    if (moveFrames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)moveFrames;
    }
    mMoveTimer.mTime = 0;
}

void EnemyBee::enterChaseGoldBee()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

// For a StreetPass battle: the player or an enemy, whoever is closer.
void EnemyBee::attackNearest()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 diffX = mPosition.x - playerPosition->x;
    f32 diffZ = mPosition.z - playerPosition->z;
    findTargetEnemy();
    Actor* enemy = findActor(mTargetEnemyId);
    f32 enemyDistanceSq = 3.40282347e38f;
    if (enemy) {
        f32 enemyDiffX = mPosition.x - enemy->mPosition.x;
        f32 enemyDiffZ = mPosition.z - enemy->mPosition.z;
        enemyDistanceSq = enemyDiffX * enemyDiffX + enemyDiffZ * enemyDiffZ;
    }
    mStateMachine.change(diffX * diffX + diffZ * diffZ > enemyDistanceSq ? 7 : 0xB);
}

void EnemyBee::executeAttackPlayerBattle()
{
    f32 x;
    playSE2(sead::SafeString("SE_Bee_FLY_ATTACK"), NULL);
    if (findFirePillar() != 0) {
        mStateMachine.change(cState_TurnFirePillar);
        return;
    }
    s32 step = mStep;
    if (step == 0) {
        u32 time = mMoveTimer.mTime;
        if (time < mMoveTimer.mDuration) {
            mMoveTimer.mTime = (s32)time + 1;
        } else {
            mVelocity.y = 0.0f;
            mMoveTimer.mDuration = 5;
            mMoveTimer.mRate = 0.2f;
            mMoveTimer.mTime = 0;
            mStep = 1;
        }
    } else if (step == 1) {
        f32 velocityZ = mVelocity.z * 0.96f;
        mVelocity.x *= 0.96f;
        mVelocity.z = velocityZ;
        u32 time2 = mMoveTimer.mTime;
        if (time2 < mMoveTimer.mDuration) {
            mMoveTimer.mTime = (s32)time2 + 1;
            if (mHitCooldown != 0x2C) goto L44;
        }
        attackNearest();
    }
L44:;
    turnTo(&mTargetPosition);
}

void EnemyBee::enterTurnFirePillar()
{
    mStateBeforeFirePillar = mStateMachine.mPrevState;
    mChargeWaitTimer.mDuration = 0;
    mChargeWaitTimer.mRate = 0.0f;
    mChargeWaitTimer.mTime = 0;
    Actor* firePillar = findActor(mFirePillarId);
    if (!firePillar) {
        mStateMachine.change(mStateBeforeFirePillar);
        return;
    }
    mTargetPosition = firePillar->mPosition;
    unk938 = 0;
    mTurnStep = 0;
}

void EnemyBee::enterChargeFirePillar()
{
    Actor* firePillar = findActor(mFirePillarId);
    if (!firePillar) {
        mStateMachine.change(mStateBeforeFirePillar);
        return;
    }
    mTargetPosition = firePillar->mPosition;
}

void EnemyBee::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) || damage->mDamage == 0) return;
    playAnim(1, -1, 0);
}

void EnemyBee::enterAttackPlayerBattle()
{
    sead::Vector3f move;
    f32 y;
    f32 z;
    f32 x;
    HitAttr* hitAttr = getHitAttr(0);
    mCurrentHitAttr = hitAttr;
    changeHitAttr(hitAttr);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetPosition.setSub(mPosition, *Actor::getPlayerPosition());
    f32 x9 = mTargetPosition.x;
    y = mTargetPosition.y;
    z = mTargetPosition.z;
    if (__builtin_sqrtf(x9 * x9 + y * y + z * z) <= 4.0f) {
        mTargetPosition.setMul(mTargetPosition, 1.5f);
    } else {
        mTargetPosition.setMul(mTargetPosition, 0.45f);
    }
    mTargetPosition.setSub(*Actor::getPlayerPosition(), mTargetPosition);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mTargetPosition.y = playerPosition->y + 3.0f;
    move.setSub(mTargetPosition, mPosition);
    f32 x24 = move.x;
    f32 z2 = move.z;
    f32 frameNum = __builtin_sqrtf(x24 * x24 + z2 * z2) * 5.0f;
    s32 moveFrames = toInt(frameNum);
    if ((f32)moveFrames != frameNum && 0.0f <= frameNum) moveFrames++;
    f32 moveY = move.y;
    move.y = 0.0f;
    move.normalize();
    mVelocity.x = move.x * 0.2f;
    mVelocity.z = move.z * 0.2f;
    mVelocity.y = moveY / (f32)moveFrames;
    mMoveTimer.mDuration = moveFrames;
    if (moveFrames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)moveFrames;
    }
    mMoveTimer.mTime = 0;
    mStep = 0;
}

EnemyReactionKind EnemyBee::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result;
    if ((u8)damage->mKind != 0xE) {
        result = reaction;
    } else {
        bool isSafe = isOutOfReach(damage->mAttackerId, 0.5f);
        if (!isSafe) {
            if (!mIsCrossBattle) {
                mIsCaught = true;
            } else {
                bool isFilled = sShadowLinkMgr->fillBottle(damage->mAttackerId, (ShadowLinkItem)(mIsGolden == 1 ? 0x14 : 0x13));
                if (!isFilled) goto L32;
                mIsDead = true;
            }
            s32 attackerId = damage->mAttackerId;
            s32 playerId = sPlayerMgr->getPlayerId();
            SoundMgr* sSoundMgr2 = sSoundMgr;
            if (attackerId != playerId) {
                sSoundMgr2->playShadowLinkSE("SE_PL_Net_GET", NULL);
            } else {
                sSoundMgr2->playSystemSE("SE_PL_Net_GET", NULL);
            }
        }
    L32:;
        result = cRT_None;
    }
    return result;
}

void EnemyBee::spawn(sead::Vector3f* position, s16 kind, s32 isGolden, s16 hasShadowLinkBadge)
{
    s32 param[177];
    f32 x;
    if ((u32)kind > 4 || (u32)isGolden > 1) return;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    s32 golden = isGolden;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    if (kind == 0 && sEventMgr->isFlagOn(0x38F) && sPadMgr->mRandom.getU32(0x64) < 3) golden = 1;
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyBee);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mArgs[2] = kind;
    ((ActorParam*)param)->mArgs[1] = golden;
    ((ActorParam*)param)->mArgs[3] = hasShadowLinkBadge;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool EnemyBee::onCollision(ContactInfo* contact)
{
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x1F) == 6 && (attribute & 0x7E0) == 0x1E0) return false;
    return onCollide(contact);
}

// Shields, bosses and parts of enemies.
bool EnemyBee::isEnemyIgnored(s32 actorId)
{
    bool isIgnored;
    if (actorId != 0) {
        Actor* actor = sActorMgr->mTable.findById(actorId);
        if (actor) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_EnemyWirtShield) {
                s32 actorId3 = actor->getActorId();
                if (actorId3 != cActorId_EnemyUraWirtShield) {
                    s32 actorId4 = actor->getActorId();
                    if (actorId4 != cActorId_EnemyHagureHead) {
                        s32 actorId5 = actor->getActorId();
                        if (actorId5 != cActorId_EnemySandBossChild) {
                            s32 actorId6 = actor->getActorId();
                            if (actorId6 != cActorId_EnemyTogegoma) {
                                EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
                                if (!enemyBase) return false;
                                isIgnored = enemyBase->mIsBoss;
                                return isIgnored;
                            }
                        }
                    }
                }
            }
            isIgnored = true;
            return isIgnored;
        }
    }
    return false;
}

void EnemyBee::calc()
{
    s32 effect[3];
    StateMachine<EnemyBee>::Execute* execution;
    s32 owner;
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (currentRoom != mRoom) mStateMachine.change(cState_Escape);
    mAge = (s32)mAge + 1;
    escapeIfTooMany();
    u8 hitCooldown = mHitCooldown;
    if (hitCooldown != 0) mHitCooldown = hitCooldown - 1;
    if (!mIsAttackDelayOver) {
        u32 time = mAttackDelayTimer.mTime;
        u32 duration = mAttackDelayTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mAttackDelayTimer.mTime = time;
        }
        if (time >= duration) {
            mEnemyFlags |= 4;
            mParts.enableAttacks(1);
            mEnemyFlags |= 128;
            mIsAttackDelayOver = true;
        }
    }
    if (mNeedsTwinkle) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Twinkle");
        mNeedsTwinkle = false;
    }
    bool isActive = updateDamage();
    if (isActive) {
        s8 state = mStateMachine.mState;
        if (state != 1) {
            if (state == 2) {
                s8 state2 = mStateMachine.mState;
                StateMachine<EnemyBee>::Execute* execute = mStateMachine.mExecute;
                execution = &execute[state2];
                s32 v8 = field<s32>(execute, state2 * 8 + 0x4);
                owner = (s32)((u8*)mStateMachine.mOwner + (v8 >> 1));
                if ((v8 & 1) == 0) goto L76;
            } else if (isTouchingPlayer()) {
                s8 state3 = mStateMachine.mState;
                StateMachine<EnemyBee>::Execute* execute2 = mStateMachine.mExecute;
                execution = &execute2[state3];
                s32 v11 = field<s32>(execute2, state3 * 8 + 0x4);
                owner = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
                if ((v11 & 1) == 0) goto L76;
            } else {
                HitInfo* hit = mHit;
                if (hit) {
                    Actor* actor = sActorMgr->mTable.findById(hit->mAttackerId);
                    if (actor) {
                        s32 actorId = actor->getActorId();
                        if (actorId == cActorId_EnemyShadowLink) {
                            HitKind kind = hit->mKind;
                            if (kind == (HitKind)-1) {
                                s8 state7 = mStateMachine.mState;
                                StateMachine<EnemyBee>::Execute* execute6 = mStateMachine.mExecute;
                                execution = &execute6[state7];
                                s32 v18 = field<s32>(execute6, state7 * 8 + 0x4);
                                owner = (s32)((u8*)mStateMachine.mOwner + (v18 >> 1));
                                if ((v18 & 1) == 0) goto L76;
                                goto L73;
                            }
                            if (kind == (HitKind)31) {
                                s8 state4 = mStateMachine.mState;
                                StateMachine<EnemyBee>::Execute* execute3 = mStateMachine.mExecute;
                                execution = &execute3[state4];
                                s32 v12 = field<s32>(execute3, state4 * 8 + 0x4);
                                owner = (s32)((u8*)mStateMachine.mOwner + (v12 >> 1));
                                if ((v12 & 1) == 0) goto L76;
                                goto L73;
                            }
                        }
                    }
                }
                if (!checkReaction(0, NULL)) {
                    s8 state5 = mStateMachine.mState;
                    StateMachine<EnemyBee>::Execute* execute4 = mStateMachine.mExecute;
                    execution = &execute4[state5];
                    s32 v14 = field<s32>(execute4, state5 * 8 + 0x4);
                    owner = (s32)((u8*)mStateMachine.mOwner + (v14 >> 1));
                    if ((v14 & 1) == 0) goto L76;
                } else {
                    mStateMachine.change(cState_Reaction);
                    s8 state6 = mStateMachine.mState;
                    StateMachine<EnemyBee>::Execute* execute5 = mStateMachine.mExecute;
                    execution = &execute5[state6];
                    s32 v17 = field<s32>(execute5, state6 * 8 + 0x4);
                    owner = (s32)((u8*)mStateMachine.mOwner + (v17 >> 1));
                    if ((v17 & 1) == 0) goto L76;
                }
            }
        } else {
            s8 state8 = mStateMachine.mState;
            StateMachine<EnemyBee>::Execute* execute7 = mStateMachine.mExecute;
            execution = &execute7[state8];
            s32 v19 = field<s32>(execute7, state8 * 8 + 0x4);
            owner = (s32)((u8*)mStateMachine.mOwner + (v19 >> 1));
            if ((v19 & 1) == 0) goto L76;
        }
    L73:;
        execution = (StateMachine<EnemyBee>::Execute*)(field<s32>(execution, 0x0) + field<s32>(owner, 0x0));
    L76:;
        ((void (*)(s32))field<s32>(execution, 0x0))(owner);
        EventPlayer* events = mStateMachine.mEvents;
        s32 timer = (s32)mStateMachine.mTimer + 1;
        mStateMachine.mTimer = timer;
        if (events) events->update(true, (f32)(u32)timer);
        move();
        updateCollision();
        updateModel(NULL, 0);
        isActive = mIsCrossBattle;
        if (!isActive) setPlayerLook(2, 3.0f);
    }
}

void EnemyBee::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyBee::onAttackContact(ContactInfo* contact)
{
    u32 time;
    s32 life;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 0xD && !EnemyBee::isEnemyIgnored(contact->mOtherId) && mHitCooldown == 0) {
        if (mDefaultHitAttr == mCurrentHitAttr) {
            if (isOutOfReach(sPlayerMgr->getPlayerId(), 0.3f)) goto L57;
            if (!mIsCrossBattle) return onGuardContact(contact);
            life = sPlayerMgr->getLife();
            if (life == 0) return life;
            mHitCooldown = 0x2D;
            time = mHitCounter.mTime;
            if (mHitCounter.mDuration <= time) goto L47;
        } else {
            s32 otherId = contact->mOtherId;
            Actor* actor = sActorMgr->mTable.findById(otherId);
            EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
            if (!enemyBase || enemyBase->mLife <= 0 || isOutOfReach(otherId, 0.0f)) goto L57;
            mHitCooldown = 0x2D;
            time = mHitCounter.mTime;
            if (time >= mHitCounter.mDuration) goto L47;
        }
        mHitCounter.mTime = (s32)time + 1;
        return onGuardContact(contact);
    L47:;
        mStateMachine.change(cState_Escape);
        return onGuardContact(contact);
    }
L57:;
    life = 0;
    return life;
}

bool EnemyBee::filterOwnHit(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState != cState_Escape) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mHitKind != cHitKind_Net) {
            if ((u32)(otherAttr->mLayer - 8) > 4) {
                s32 otherId = contact->mOtherId;
                if (otherId != 0) {
                    Actor* attacker = sActorMgr->mTable.findById(otherId);
                    if (attacker) {
                        s32 actorId = attacker->getActorId();
                        if (actorId != cActorId_EnemyShadowLink) {
                            Actor* parent = sActorMgr->mTable.findById(attacker->mParentId);
                            if (!parent) return filterHit(contact);
                            s32 actorId2 = parent->getActorId();
                            if (actorId2 != cActorId_EnemyShadowLink) return filterHit(contact);
                        }
                        if (mHasShadowLinkBadge || mKind == cEnemyBeeKind_ShadowLink) return false;
                    }
                }
            } else if (mHasPlayerBadge || mKind == cEnemyBeeKind_Bottle) {
                return false;
            }
        }
        return filterHit(contact);
    }
    return false;
}

void EnemyBee::executeTree()
{
    updateFlySound();
    if (chaseRate(&mPosition, mGoalPosition, 0.1f, 0.02f, 0.1f)) {
        mEnemyFlags |= 16;
        if (mHasPlayerBadge) {
            startHelping();
            return;
        }
        if (mIsCrossBattle) {
            attackNearest();
            return;
        }
        mStateMachine.change(cState_Swarm);
    }
}

static EnemyShadowLink* findShadowLink()
{
    ActorBase** end = sActorMgr->mTable.mEnd;
    for (ActorBase** actor = sActorMgr->mTable.mActors; actor != end; actor++) {
        EnemyShadowLink* shadowLink = sead::DynamicCast<EnemyShadowLink>(*actor);
        if (shadowLink && shadowLink->getActorId() == cActorId_EnemyShadowLink) return shadowLink;
    }
    return NULL;
}

EnemyBee::EnemyBee(ActorParam* param)
    : EnemyBase(param, &sEnemyBeeParam),
      mStartHeight(param->mPosition.y + 3.0f),
      mIsGolden(false),
      mKind(cEnemyBeeKind_Drop),
      unk8F4(0),
      mOwnCollisionDelegate(this, &EnemyBee::onCollision),
      mNeedsTwinkle(false),
      mIsAttackDelayOver(false),
      mIsCaught(false),
      mTargetEnemyId(0),
      mFirePillarId(0),
      mWanderTargetId(0),
      mStateBeforeFirePillar(0),
      unk938(0),
      mHoverTimer(70, 1.0f),
      mStep(0),
      mCircleTimer(130, 1.0f),
      mCircleAngle(0),
      mWanderCounter(0xFFFF),
      mHasShadowLinkBadge(false),
      mIsWanderTargetInHeight(false),
      mHitCooldown(10),
      mAge(0),
      mCurrentHitAttr(NULL),
      mAttackDelegate(NULL, NULL),
      mOwnHitFilterDelegate(NULL, NULL),
      mMoveTimer(0xFFFF)
{
    mStateMachine.mOwner = NULL;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mHoverOffset.x = 0.0f;
    mHoverOffset.y = 0.0f;
    mHoverOffset.z = 0.0f;
    Course course = sStageMgr->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle;
    mHasPlayerBadge = sPlayerMgr->getItemLevel(0x21) != 0;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mPosition.y = mStartHeight;

    createAnim(2);
    for (s32 i = 0; i < 2; i++) addAnim(i, sEnemyBeeAnimNames[i]);
    startAnim();
    setAnimFrame(getRandom()->getU32(60));
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyBeeMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    updateModel(NULL, 0);
    mMinHeightDiff = -1.0f;
    mMaxHeightDiff = 2.4f;

    u8 isGolden = param->mArgs[1];
    (u8&)mIsGolden = isGolden;
    if (isGolden == 0) {
        setMaterialAnimFrame(0.0f);
    } else if (isGolden == 1) {
        setMaterialAnimFrame(1.0f);
        mNeedsTwinkle = true;
    }
    if (mIsCrossBattle) {
        EnemyShadowLink* shadowLink = findShadowLink();
        if (shadowLink && shadowLink->mEntry->mHasBadgeBee) mHasShadowLinkBadge = true;
    }

    mCurrentHitAttr = mDefaultHitAttr;
    mEnemyFlags &= ~0x20;
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~0x80;
    disableAttack();

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 14;
    mStateMachine.initialize(this, 14);
    mStateMachine.registerState(cState_Tree, "cState_Tree", &EnemyBee::enterTree, &EnemyBee::executeTree, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBee::enterReaction, &EnemyBee::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBee::enterDie, &EnemyBee::executeDie, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyBee::enterChase, &EnemyBee::executeChase, NULL);
    mStateMachine.registerState(cState_Swarm, "cState_Swarm", &EnemyBee::enterSwarm, &EnemyBee::executeSwarm, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyBee::enterEscape, &EnemyBee::executeEscape, NULL);
    mStateMachine.registerState(cState_AttackPlayer, "cState_AttackPlayer", &EnemyBee::enterAttackPlayer, &EnemyBee::executeAttackPlayer, NULL);
    mStateMachine.registerState(cState_AttackEnemy, "cState_AttackEnemy", &EnemyBee::enterAttackEnemy, &EnemyBee::executeAttackEnemy, NULL);
    mStateMachine.registerState(cState_ChargeFirePillar, "cState_ChargeFirePillar", &EnemyBee::enterChargeFirePillar, &EnemyBee::executeChargeFirePillar, NULL);
    mStateMachine.registerState(cState_TurnFirePillar, "cState_TurnFirePillar", &EnemyBee::enterTurnFirePillar, &EnemyBee::executeTurnFirePillar, NULL);
    mStateMachine.registerState(cState_Wander, "cState_Wander", &EnemyBee::enterWander, &EnemyBee::executeWander, NULL);
    mStateMachine.registerState(cState_AttackPlayerBattle, "cState_AttackPlayerBattle", &EnemyBee::enterAttackPlayerBattle, &EnemyBee::executeAttackPlayerBattle, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &EnemyBee::enterErase, &EnemyBee::executeErase, NULL);
    mStateMachine.registerState(cState_ChaseGoldBee, "cState_ChaseGoldBee", &EnemyBee::enterChaseGoldBee, &EnemyBee::executeChaseGoldBee, NULL);

    if (!sEventMgr->isFlagOn(0x6B) && param->mArgs[2] == 0 && !mIsCrossBattle) {
        mStateMachine.change(cState_Erase);
    } else {
        startFirstState((EnemyBeeKind)param->mArgs[2]);
    }
    mEnemyFlags |= 0x8000;
    if (mStateMachine.mState == cState_Tree || mStateMachine.mState == cState_Escape) {
        mEnemyFlags &= ~0x10;
    } else {
        mEnemyFlags |= 0x10;
    }
    disableCodes5And6();
    mIgnoresSameKind = true;
    mHitCounter.start(9);
    mBodyOffset.y = -1.5f;
    mAttackOffset.y = -1.5f;
    registerEventReceiver();
    mAttackDelegate = EnemyBeeDelegate(this, &EnemyBee::onAttackContact);
    setAttackDelegate((ContactDelegate*)&mAttackDelegate);
    mOwnHitFilterDelegate = EnemyBeeDelegate(this, &EnemyBee::filterOwnHit);
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    setMoveKind(2);
    mEnemyFlags |= 0x20000000;
    mBodyShape->mFlags |= 0x200000;
}

EnemyBee::~EnemyBee()
{

}

bool PlayerMgr::isDiving()
{
    return (u16)mStateMgr->mState == 0x42 ? 1 : 0;
}

f32 EnemyBee::getAttackRate(bool isFirst)
{
    return mIsGolden == 1 ? 3.0f : 1.0f;
}

bool EnemyBase::isBeeTarget()
{
    CollisionShape* bodyShape;
    s32 isTarget;
    s32 material;
    if (mHitBody == 0) {
        bodyShape = mBodyShape;
        if (!bodyShape) goto LD;
    } else {
        bodyShape = mBody2Shape;
        if (!bodyShape) goto LD;
    }
    material = (u32)(bodyShape->mAttribute & 0x7E0) >> 5;
    if (material == 5 || material == 7 || material == 9) goto L21;
LD:;
    if ((mEnemyFlags & 1) != 0 && !mIsBoss && mLife > 0 && mIsBeeTarget) {
        isTarget = 1;
        return isTarget;
    }
L21:;
    isTarget = 0;
    return isTarget;
}

// True if it fell into a hole, water, lava or quicksand and not because it was beaten.
bool EnemyBase::hasFallenAlive()
{
    u8 deathKind = mDeathKind;
    return (deathKind == 0 || deathKind == 2 || deathKind == 3 || deathKind == 1) && (s16)mLifeBeforeFall > 0 ? 1 : 0;
}

// True when the player touched it without hitting it in the same frame.
bool EnemyBase::isTouchingPlayer()
{
    s32 isTouching;
    if (mHit->mDamage == 0 && mGuardContact->mActorId != 0) {
        Collider* attack = mAttack;
        if (attack && attack->mAttr.mDamage != 0 && !sPlayerMgr->isBlinking()) {
            GuardContact* guardContact = mGuardContact;
            s32 playerId = sPlayerMgr->getPlayerId();
            if (guardContact->mActorId == playerId && (mStatus & 0x2000000) == 0) {
                isTouching = 1;
                return isTouching;
            }
        }
    }
    isTouching = 0;
    return isTouching;
}
