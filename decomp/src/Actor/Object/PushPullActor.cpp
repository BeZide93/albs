#include "Actor/Object/PushPullActorParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_00694048;
extern f32 data_0069404C;

s32 PushPullActor::startAction(ActionInfo* info)
{
    return getAction(info);
}

// One field on in the direction the player faces, or the other way if the player pulls.
void PushPullActor::setTargetFromPlayer()
{
    f32 nextZ;
    f32 nextX;
    mPrevTargetPosition = mTargetPosition;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 direction = (u32)(*sPlayerMgr2->mPlayerAngle + 0x20000000) >> 0x1E;
    bool isPullStart = sPlayerMgr2->isPullStarting();
    if (isPullStart) direction = (u32)direction < 4 ? direction + 2 & 3 : -1;
    mMoveDirection = direction;
    sead::Vector3f* movePosition = getMovePosition();
    f32 x = movePosition->x;
    f32 y = movePosition->y;
    f32 z = movePosition->z;
    mTargetPosition.z = z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    if (direction != 0) {
        if (direction == 1) {
            nextX = x + 1.0f;
        } else {
            if (direction == 2) {
                nextZ = z - 1.0f;
                goto L35;
            }
            if (direction != 3) return;
            nextX = x - 1.0f;
        }
        mTargetPosition.x = nextX;
        return;
    }
    nextZ = z + 1.0f;
L35:;
    mTargetPosition.z = nextZ;
}

void PushPullActor::createCollisionBody()
{
    s32 ownerId;
    CollisionBody* body = new CollisionBody();
    mCollisionBody = body;
    field<s32>(body, 0x18) = (s32)mBodyShape;
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->update();
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
    mCollisionBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
}

// Crushes or pushes away an enemy in the way of the move, or notes that the player walks into it.
void PushPullActor::onTouch(s32* actorId, bool isTouching)
{
    sead::Vector3f playerOffset;
    sead::Vector3f pushedPosition;
    sead::Vector3f difference;
    sead::Vector3f enemyOffset;
    s32 angleDiff;
    f32 y;
    f32 x;
    bool isPlayer = isPlayerId(actorId);
    if (!isPlayer) {
        bool isPushed2 = isPushed();
        if (!isPushed2 || (mVelocity.x == 0.0f && mVelocity.y == 0.0f && mVelocity.z == 0.0f)) {
            sead::Vector3f* movePosition = getMovePosition();
            s32 isUnmoved = movePosition->x == mPosition.x && movePosition->y == mPosition.y && movePosition->z == mPosition.z ? 1 : 0;
            if ((isUnmoved ^ 1) == 0) return;
            sead::Vector3f* vector3f = getMovePosition();
            sead::Vector3f* prevMovePosition = getPrevMovePosition();
            s32 wasUnmoved = vector3f->x == prevMovePosition->x && vector3f->y == prevMovePosition->y && vector3f->z == prevMovePosition->z ? 1 : 0;
            if ((wasUnmoved ^ 1) == 0) return;
        }
        Actor* actor = sActorMgr->mTable.findById(*actorId);
        if (actor && actor->mIsReady && mMoveDirection != -1) {
            HitAttr* hitAttr = actor->mHitAttr;
            if (hitAttr && (u8)hitAttr->mLayer == 2) {
                EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
                if (enemyBase) {
                    difference.setSub(enemyBase->mPosition, *getMovePosition());
                    enemyOffset = difference;
                    s32 enemyAngle = angleOf(enemyOffset);
                    s8 moveDirection = mMoveDirection;
                    if (moveDirection == (s32)((u32)(enemyAngle + 0x20000000) >> 0x1E)) {
                        angleDiff = enemyAngle - (moveDirection << 0x1E);
                        s32 absAngleDiff = absAngle(&angleDiff);
                        if ((u32)absAngleDiff < 0x20000000) {
                            makeVector(&pushedPosition, moveDirection << 0x1E, enemyBase->mCollisionRadius + 0.1f);
                            pushedPosition.y = 0.0f;
                            pushedPosition.setAdd(pushedPosition, enemyBase->mPosition);
                            f32 groundHeight_ = getGroundHeight(&pushedPosition, -1);
                            y = enemyBase->mPosition.y;
                            if (y + mCrushHeight < groundHeight_) {
                                enemyBase->kill(1, 4);
                                return;
                            }
                            if (y > groundHeight_) enemyBase->requestFall(&pushedPosition);
                        }
                    }
                }
            }
        }
    } else {
        s32 id = mId;
        s32 heldActorId = sPlayerMgr->getHeldActorId();
        if (id != heldActorId) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            sead::Vector3f* playerVelocity = sPlayerMgr2->mPlayerVelocity;
            if (playerVelocity->x != 0.0f || playerVelocity->z != 0.0f) {
                s32 playerDirection = (u32)(*sPlayerMgr2->mPlayerAngle + 0x20000000) >> 0x1E;
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                playerOffset.setSub(*playerPosition, *getMovePosition());
                s32 playerSide = (u32)(angleOf(playerOffset) + 0x20000000) >> 0x1E;
                s32 pushDirection = (u32)playerSide < 4 ? playerSide + 2 & 3 : -1;
                if (pushDirection == playerDirection) mIsPlayerWalkingInto = true;
            }
        }
    }
}

void PushPullActor::createShapes(s32 shapeIndex)
{
    f32 x;
    createInteractShape(shapeIndex);
    registerInteractCollider();
    mBodyShape = mInteractShape;
    f32 halfHeight = getShapeHalfSize(shapeIndex, 1);
    mBodyHeight = halfHeight;
    mInteractHeight = halfHeight;
    f32 radius = getShapeHalfSize(shapeIndex, 0);
    mSweepRadius = radius;
    mSweepOffset.x = 0.0f;
    mSweepOffset.y = radius;
    mSweepOffset.z = 0.0f;
}

bool PushPullActor::canMove(s32 direction)
{
    sead::Vector3f nextPosition;
    f32 nextZ;
    f32 nextX;
    sead::Vector3f* movePosition = getMovePosition();
    f32 x = movePosition->x;
    f32 y = movePosition->y;
    f32 z = movePosition->z;
    nextPosition.z = z;
    nextPosition.x = x;
    nextPosition.y = y;
    if (direction != 0) {
        if (direction == 1) {
            nextX = x + 1.0f;
        } else {
            if (direction == 2) {
                nextZ = z - 1.0f;
                goto L1E;
            }
            if (direction != 3) goto L21;
            nextX = x - 1.0f;
        }
        nextPosition.x = nextX;
        goto L21;
    }
    nextZ = z + 1.0f;
L1E:;
    nextPosition.z = nextZ;
L21:;
    s32 playerDirection = (u32)(*sPlayerMgr->mPlayerAngle + 0x20000000) >> 0x1E;
    if (playerDirection == direction) {
        mTestsPush = true;
    } else {
        s32 pullDirection = (u32)playerDirection < 4 ? playerDirection + 2 & 3 : -1;
        if (pullDirection == direction) mTestsPull = true;
    }
    return canMoveTo(&nextPosition);
}

bool PushPullActor::canMoveTo(sead::Vector3f* position)
{
    sead::Vector3f playerTarget;
    sead::Vector3f moveOffset;
    sead::Vector3f difference;
    f32 offsetZ;
    f32 offsetX;
    ActorBase** p6;
    ActorBase** p3;
    f32 x;
    if ((mCanPush || (!isPushed() && !mTestsPush)) && (mCanPull || (!isPulled() && !mTestsPull))) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 y = playerPosition->y;
        sead::Vector3f* movePosition = getMovePosition();
        f32 ownY = movePosition->y;
        f32 heightTolerance = mHeightTolerance;
        if (!(ownY + heightTolerance < y) && !(ownY - heightTolerance > y)) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjEyeBall, sActorMgr2->mTable.mActors);
            ActorBase** eyeBall = p;
            ActorBase** end = sActorMgr->mTable.mEnd;
            if (p != end) {
                do {
                    ActorBase* eyeBallActor = *eyeBall;
                    if (eyeBallActor) {
                        f32 distanceX = position->x - field<f32>(eyeBallActor, 0x3D0);
                        f32 distanceZ = position->z - field<f32>(eyeBallActor, 0x3D8);
                        if (distanceX * distanceX + distanceZ * distanceZ <= 0.25f) return false;
                    }
                    p3 = sActorMgr->findNextActor(cActorId_ObjEyeBall, &eyeBall[1]);
                    eyeBall = p3;
                } while (p3 != end);
            }
            if ((mTestsPull || !isPushed()) && !mTestsPush) {
                if (isPulled() || mTestsPull) {
                    mTestsPull = false;
                    playerTarget = *&sead::Vector3f::zero;
                    difference.setSub(*position, *getMovePosition());
                    moveOffset = difference;
                    s32 moveAngle = angleOf(moveOffset) + 0x20000000;
                    if ((s32)((u32)moveAngle >> 0x1E) != 0) {
                        if ((s32)((u32)moveAngle >> 0x1E) == 1) {
                            offsetX = playerTarget.x + 1.0f;
                        } else {
                            if ((s32)((u32)moveAngle >> 0x1E) == 2) {
                                offsetZ = playerTarget.z - 1.0f;
                                goto LAB;
                            }
                            if ((s32)((u32)moveAngle >> 0x1E) != 3) goto LAE;
                            offsetX = playerTarget.x - 1.0f;
                        }
                        playerTarget.x = offsetX;
                        goto LAE;
                    }
                    offsetZ = playerTarget.z + 1.0f;
                LAB:;
                    playerTarget.z = offsetZ;
                LAE:;
                    playerTarget.setAdd(playerTarget, *position);
                    ActorMgr* sActorMgr3 = sActorMgr;
                    ActorBase** p4 = sActorMgr3->findNextActor(cActorId_ObjEyeBall, sActorMgr3->mTable.mActors);
                    ActorBase** eyeBall2 = p4;
                    ActorBase** end2 = sActorMgr->mTable.mEnd;
                    if (p4 != end2) {
                        do {
                            ActorBase* eyeBallActor2 = *eyeBall2;
                            if (eyeBallActor2) {
                                f32 playerDistanceX = playerTarget.x - field<f32>(eyeBallActor2, 0x3D0);
                                f32 playerDistanceZ = playerTarget.z - field<f32>(eyeBallActor2, 0x3D8);
                                if (playerDistanceX * playerDistanceX + playerDistanceZ * playerDistanceZ <= 0.25f) return false;
                            }
                            p6 = sActorMgr->findNextActor(cActorId_ObjEyeBall, &eyeBall2[1]);
                            eyeBall2 = p6;
                        } while (p6 != end2);
                    }
                    sead::Vector3f* movePosition12 = getMovePosition();
                    f32 y3 = movePosition12->y;
                    if (isPullHeightWrong(getGroundHeight(&playerTarget, mGroundMask), y3, mHeightTolerance) || isBlocked(&playerTarget, position, getPullCodeMask())) return false;
                }
            } else {
                mTestsPush = false;
                sead::Vector3f* movePosition18 = getMovePosition();
                f32 y4 = movePosition18->y;
                if (isPushHeightWrong(getGroundHeight(position, mGroundMask), y4, mHeightTolerance)) return false;
                s32 codeMask = getPushCodeMask();
                if (isBlocked(position, getMovePosition(), codeMask)) return false;
            }
            return true;
        }
    }
    return false;
}

PushPullActor::PushPullActor(ActorParam* param)
    : InteractActor(param)
{
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    mTargetPosition.z = z;
    mPrevTargetPosition.x = x;
    mPrevTargetPosition.y = y;
    mPrevTargetPosition.z = z;
    mMoveDirection = 0xFF;
    mCollisionBody = NULL;
    mBodyShape = NULL;
    mSweepOffset.x = 0.0f;
    mSweepOffset.y = 0.5f;
    mSweepOffset.z = 0.0f;
    mMoveSpeed = 0.04f;
    mSweepRadius = 0.5f;
    mMinFacingDot = 0.7f;
    mMaxAxisAngle = 0x20000000;
    mWaitFrames = 0x1E;
    mInteractHeight = 0.0f;
    mBodyHeight = 0.0f;
    mHeightTolerance = 0.01f;
    mCrushHeight = 1.0f;
    mReleasesPlayer = false;
    mMovesFreely = false;
    mSweepDelegate = NULL;
    f32 x2 = data_00694048;
    f32 x3 = data_0069404C;
    mTouchDelegate.mOwner = this;
    (f32&)mTouchDelegate.mFunction[0] = x2;
    (f32&)mTouchDelegate.mFunction[1] = x3;
    mGroundMask = 0xF;
    mCanPush = true;
    mCanPull = true;
    mCanPushByWalking = true;
    mTestsPush = false;
    mTestsPull = false;
    mIsPlayerWalkingInto = false;
}

void EnemyBase::requestFall(sead::Vector3f* position)
{
    f32 x;
    s32 status;
    u8 moveKind = mMoveKind;
    if (moveKind == 0 || moveKind == 5) {
        EnemyReaction* reaction = mReaction;
        if ((u8)reaction->mStateMachine.mState == 0) {
            s32 v = mStatus | 0x10000000;
            mStatus = v;
            status = v | 0x20000000;
            mFallPosition.x = position->x;
            mFallPosition.y = position->y;
            mFallPosition.z = position->z;
        } else {
            if (!reaction->tryFall(1, position, false, 0)) return;
            status = mStatus | 0x10000000;
        }
        mStatus = status;
    }
}

bool PushPullActor::sweep(sead::Vector3f* correction, sead::Vector3f* to, sead::Vector3f* from, f32 radius, sead::Vector3f* offset, s32 codeMask, bool usesContactDelegate)
{
    sead::Vector3f vector;
    s32 ba8[11];
    s32 b7c[15];
    f32 x;
    field<s32>(ba8, 0x0) = 0;
    field<s32>(ba8, 0x14) = 0xFF;
    field<s32>(ba8, 0x4) = 0;
    field<s32>(ba8, 0x8) = 0;
    field<s32>(ba8, 0xC) = 0;
    field<s16>(ba8, 0x10) = -1;
    field<s32>(ba8, 0x18) = 0;
    field<s32>(ba8, 0x1C) = 0;
    field<s32>(ba8, 0x20) = 0;
    field<f32>(ba8, 0x24) = 0.0f;
    field<u8>(ba8, 0x28) = 0;
    field<u8>(ba8, 0x29) = 1;
    memcpy(b7c, ba8, 0x2A);
    field<f32>(b7c, 0x2C) = 0.0f;
    vector = *&sead::Vector3f::zero;
    ContactDelegate* contactDelegate = !usesContactDelegate ? NULL : mSweepDelegate;
    field<s32>(b7c, 0x1C) = (s32)to;
    field<s32>(b7c, 0x20) = (s32)from;
    field<s32>(b7c, 0x0) = (s32)correction;
    field<s32>(b7c, 0x4) = (s32)contactDelegate;
    field<f32>(b7c, 0x2C) = radius;
    field<s32>(b7c, 0x30) = bits(offset->x);
    field<s32>(b7c, 0x34) = bits(offset->y);
    field<s32>(b7c, 0x38) = bits(offset->z);
    field<s32>(b7c, 0xC) = mId;
    field<s32>(b7c, 0x14) = codeMask;
    return sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)b7c, 0xFF, 2.0f, 4.0f);
}

sead::Vector3f* PushPullActor::getMovePosition()
{
    return &mPosition;
}

bool PushPullActor::isHeldByPlayer()
{
    s32 v;
    s32 id = mId;
    if (id == sPlayerMgr->getHeldActorId()) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool PushPullActor::isPulled()
{
    sead::Vector3f playerOffset;
    sead::Vector3f vector;
    s32 result;
    sead::Vector3f* vector3f = Actor::getPlayerPosition();
    vector.setSub(*vector3f, *getMovePosition());
    playerOffset = vector;
    s32 playerAngle = angleOf(playerOffset);
    if (mMoveDirection == (s32)((u32)(playerAngle + 0x20000000) >> 0x1E)) {
        s32 id = mId;
        if (id == sPlayerMgr->getHeldActorId()) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

bool PushPullActor::isPushed()
{
    sead::Vector3f offset;
    sead::Vector3f vector;
    f32 x;
    s32 id = mId;
    if (id != sPlayerMgr->getHeldActorId()) {
        if ((mCanPushByWalking && mWaitFrames <= 0) || mVelocity.x != 0.0f || mVelocity.z != 0.0f) return true;
    } else {
        sead::Vector3f* vector3f = getMovePosition();
        vector.setSub(*vector3f, *Actor::getPlayerPosition());
        offset = vector;
        s32 angle = angleOf(offset);
        if (mMoveDirection == (s32)((u32)(angle + 0x20000000) >> 0x1E)) {
            s32 id2 = mId;
            if (id2 == sPlayerMgr->getHeldActorId()) return true;
        }
    }
    return false;
}

void PushPullActor::getMoveDelta(sead::Vector3f* delta)
{
    f32 x;
    delta->x = 0.0f;
    delta->y = 0.0f;
    delta->z = 0.0f;
    delta->setSub(*getMovePosition(), mPrevPosition);
}

bool PushPullActor::isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance)
{
    return isHeightDifferent(groundHeight, height, tolerance);
}

s32 PushPullActor::getAction(ActionInfo* info)
{
    s32 b1020;
    sead::Vector3f directionToObject;
    sead::Vector3f directionFromObject;
    sead::Vector3f playerDirection;
    sead::Vector3f offset;
    sead::Vector3f angleDiff;
    f32 x;
    s32 action;
    makeVector(&playerDirection, *sPlayerMgr->mPlayerAngle, 1.0f);
    sead::Vector3f* vector3f = getMovePosition();
    angleDiff.setSub(*vector3f, *Actor::getPlayerPosition());
    offset = angleDiff;
    makeVector(&directionToObject, angleOf(offset), 1.0f);
    directionToObject.y = 0.0f;
    f32 x16 = directionToObject.x;
    f32 z = directionToObject.z;
    if (playerDirection.x * x16 + 0.0f * 0.0f + playerDirection.z * z > mMinFacingDot) {
        directionFromObject.x = -x16;
        directionFromObject.y = -0.0f;
        directionFromObject.z = -z;
        s32 angle = angleOf(directionFromObject);
        b1020 = angle - ((u32)(angle + 0x20000000) >> 0x1E << 0x1E);
        s32 absAngleDiff = absAngle(&b1020);
        if ((u32)absAngleDiff < (u32)mMaxAxisAngle) {
            action = 0xF;
            return action;
        }
    }
    action = 0;
    return action;
}

sead::Vector3f* PushPullActor::getPrevMovePosition()
{
    return &mPrevPosition;
}

bool PushPullActor::releasesPlayer()
{
    return mReleasesPlayer;
}

bool PushPullActor::isAtTarget()
{
    s32 v;
    sead::Vector3f* movePosition = getMovePosition();
    if (movePosition->x == mTargetPosition.x) {
        sead::Vector3f* movePosition7 = getMovePosition();
        if (movePosition7->z == mTargetPosition.z) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}

// How long the player has to push or pull before it moves.
s32 PushPullActor::getHoldFrames()
{
    return 0xA;
}

f32 PushPullActor::getGroundHeight(sead::Vector3f* position, s32 mask)
{
    sead::Vector3f lowerStart;
    sead::Vector3f lowerEnd;
    sead::Vector3f start;
    sead::Vector3f end;
    f32 groundHeight_;
    f32 z;
    s32 step = 0;
    for (;;) {
        MapMgr* sMapMgr2 = sMapMgr;
        f32 upper = (f32)(step + 1) * 2.5f - (step == 3 ? -0.05f : 0.05f);
        f32 lower = (f32)step * 2.5f - (step == 0 ? 0.0f : 0.05f);
        if (!sMapMgr2) {
            groundHeight_ = position->y;
        } else {
            f32 y2 = position->y;
            z = position->z;
            start.x = position->x;
            start.y = y2;
            start.z = z;
            start.y = y2 + upper;
            f32 y3 = position->y;
            f32 z2 = position->z;
            end.x = position->x;
            end.y = y3;
            end.z = z2;
            end.y = y3 - -lower;
            groundHeight_ = sMapMgr2->getGroundHeight(&start, &end, mask);
        }
        f32 height = position->y;
        if (-lower <= groundHeight_ - height && groundHeight_ - height <= upper) break;
        MapMgr* sMapMgr3 = sMapMgr;
        if (!sMapMgr3) {
            groundHeight_ = height;
        } else {
            f32 z3 = position->z;
            lowerStart.x = position->x;
            lowerStart.y = height;
            lowerStart.z = z3;
            lowerStart.y = height + -lower;
            f32 y5 = position->y;
            f32 z4 = position->z;
            lowerEnd.x = position->x;
            lowerEnd.y = y5;
            lowerEnd.z = z4;
            lowerEnd.y = y5 - upper;
            groundHeight_ = sMapMgr3->getGroundHeight(&lowerStart, &lowerEnd, mask);
        }
        f32 heightDiff = groundHeight_ - position->y;
        if ((-upper <= heightDiff && lower >= heightDiff) || step == 3) break;
        step++;
        if (step >= 4) {
            groundHeight_ = position->y;
            break;
        }
    }
    return groundHeight_;
}

bool PushPullActor::isPullHeightWrong(f32 groundHeight, f32 height, f32 tolerance)
{
    return isHeightDifferent(groundHeight, height, tolerance);
}

bool isHeightDifferent(f32 height, f32 otherHeight, f32 tolerance)
{
    return !(otherHeight + tolerance < height) && !(otherHeight - tolerance > height) ? 0 : 1;
}

s32 PushPullActor::getPullCodeMask()
{
    return 0xD9F;
}

s32 PushPullActor::getPushCodeMask()
{
    return 0xD9F;
}

s32 PushPullActor::findAppearDirection(f32 playerDistance)
{
    sead::Vector3f position;
    s32 result;
    s32 i;
    f32 z;
    f32 nextZ;
    f32 nextX;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 distanceX = mStartPosition.x - playerPosition->x;
    f32 distanceZ = mStartPosition.z - playerPosition->z;
    if (playerDistance * playerDistance > distanceX * distanceX + distanceZ * distanceZ) {
        result = -1;
    } else if (!isBlocked(&mStartPosition, getMovePosition(), 0xDDF)) {
        result = 4;
    } else {
        s32 freeDirection = -1;
        for (i = 0; i < 4; i++) {
            s32 direction = (s8)i;
            f32 x7 = mStartPosition.x;
            f32 y = mStartPosition.y;
            z = mStartPosition.z;
            position.x = x7;
            position.y = y;
            position.z = z;
            if (direction != 0) {
                if (direction == 1) {
                    nextX = x7 + 1.0f;
                } else {
                    if (direction == 2) {
                        nextZ = z - 1.0f;
                        goto L3A;
                    }
                    if (direction != 3) goto L40;
                    nextX = x7 - 1.0f;
                }
                position.x = nextX;
                goto L40;
            }
            nextZ = z + 1.0f;
        L3A:;
            position.z = nextZ;
        L40:;
            if (!isBlocked(&position, &mStartPosition, 0xDDF)) {
                freeDirection = (s8)i;
                break;
            }
        }
        result = freeDirection;
    }
    return result;
}

bool PushPullActor::isBlocked(sead::Vector3f* to, sead::Vector3f* from, s32 codeMask)
{
    sead::Vector3f correction;
    f32 x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    correction.x = sead::Vector3f::zero.x;
    correction.y = y;
    correction.z = z;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    if (sweep(&correction, to, from, mSweepRadius, &mSweepOffset, codeMask, false)) {
        f32 absX = correction.x;
        if (!(absX > 0.0f)) absX = -absX;
        if (absX <= 0.00001f) {
            f32 absY = correction.y;
            f32 heightTolerance = mHeightTolerance;
            if (!(absY > 0.0f)) absY = -absY;
            if (!(absY > heightTolerance)) {
                f32 absZ = correction.z;
                if (!(absZ > 0.0f)) absZ = -absZ;
                if (absZ <= 0.00001f) return false;
            }
        }
        return true;
    }
    return false;
}
