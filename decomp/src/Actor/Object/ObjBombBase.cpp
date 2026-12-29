#include "Actor/Object/ObjBombBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/BombJump.hpp"
#include "Actor/Object/BombKind.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjBombBase.hpp"
#include "Actor/Object/ObjBombContactDelegate.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void ObjBombBase::updateShapes()
{
    CollisionShape* interactShape = mInteractShape;
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(interactShape);
    if (collisionShapeSphere) {
        f32 z = mPosition.z;
        f32 x = mPosition.y + collisionShapeSphere->mRadius;
        collisionShapeSphere->mPosition.x = mPosition.x;
        collisionShapeSphere->mPosition.y = x;
        collisionShapeSphere->mPosition.z = z;
        collisionShapeSphere->update();
    }
    if (!mExplosionShape) return;
    if ((u8)mStateMachine.mState == cState_Explose) {
        u32 timer = mStateMachine.mTimer;
        if ((s32)timer < 4) {
            f32 x6 = (f32)(s32)timer * 0.25f;
            if (x6 < 0.0f) {
                x6 = 0.0f;
            } else if (x6 > 1.0f) {
                x6 = 1.0f;
            }
            setExplosionRadius(x6 * 3.0f * mExplosionScale * 0.5f);
        } else {
            setExplosionRadius(mExplosionScale * 1.5f);
        }
    } else {
        setExplosionRadius(mExplosionScale * 0.5f);
    }
    mExplosionShape->update();
}

void ObjBombBase::executeLifted()
{
    f32 x;
    s32 playerAngle;
    updateScale();
    Actor* actor = sActorMgr->mTable.findById(mCarrierId);
    EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
    if (!enemyShadowLink) {
        sPlayerMgr->getHandsPosition(&mPosition);
        sead::Vector3f* safePosition = sPlayerMgr->getSafePosition();
        f32 x5 = safePosition->x;
        f32 y = safePosition->y;
        mSafePosition.z = safePosition->z;
        mSafePosition.x = x5;
        mSafePosition.y = y;
        playerAngle = *sPlayerMgr->mPlayerAngle;
    } else {
        enemyShadowLink->getHandsPosition(&mPosition);
        mSafePosition = enemyShadowLink->mSafePosition;
        playerAngle = enemyShadowLink->mAngle;
    }
    mAngle = playerAngle;
}

void ObjBombBase::executeThrown()
{
    sead::Vector3f pushDirection2;
    f32 y5;
    f32 y;
    f32 x41;
    f32 y6;
    f32 z2;
    s32 actorId3;
    f32 z;
    u32 time = mThrowTimer.mTime;
    u32 v = mThrowTimer.mDuration;
    if (time < v) mThrowTimer.mTime = (s32)time + 1;
    s32 isThrowOver = time < v ? 0 : 1;
    f32 fallSpeed = mVelocity.y - 0.0125f;
    f32 x2 = -0.8f;
    if (x2 < fallSpeed) x2 = fallSpeed;
    mVelocity.y = x2;
    BombKind throwerKind = mThrowerKind;
    if (throwerKind == cBombKind_Player) {
        sead::Vector3f* prevCarryMove = sPlayerMgr->getPrevCarryMove();
        y = prevCarryMove->y;
        mPosition.y += y;
        mThrowBaseY += y;
    } else if (throwerKind == cBombKind_ShadowLink) {
        Actor* actor = sActorMgr->mTable.findById(mCarrierId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
        if (enemyShadowLink) {
            f32 y2 = enemyShadowLink->mCarryMove.y;
            mPosition.y += y2;
            mThrowBaseY += y2;
        }
    }
    mPosition.setAdd(mPosition, mVelocity);
    updateScale();
    if ((s32)mStateMachine.mTimer > 0xF) {
        mCollider.mIsEnabled = true;
        mExplosionCollider.mIsEnabled = false;
    }
    if (isThrowOver != 0) {
        EasedValue* decelerationRate = mDecelerationRate;
        decelerationRate->mValue = stepEaseOut(&decelerationRate->mProgress, decelerationRate->mFrom, decelerationRate->mTo, decelerationRate->mStep);
        f32 x14 = mDeceleration.x;
        f32 y3 = mDeceleration.y;
        z = mDeceleration.z;
        f32 value = mDecelerationRate->mValue;
        f32 x15 = __builtin_sqrtf(x14 * x14 + y3 * y3 + z * z);
        if (x15 > 0.0f) {
            f32 x16 = value / x15;
            f32 x17 = mDeceleration.y * x16;
            mDeceleration.x = x14 * x16;
            mDeceleration.y = x17;
            mDeceleration.z = z * x16;
        }
        mVelocity.setSub(mVelocity, mDeceleration);
    }
    s32 isColliding = resolveCollision();
    if (isColliding != 0) {
        mThrowGuide.mMode = 1;
        mThrowGuide.mState = 0;
        bool v8 = touchesValley();
        if (v8) {
            mStateMachine.change(cState_FallValley);
            return;
        }
        bool v9 = touchesWater();
        if (!v9) {
            bool v10 = isOnWall();
            if (!v10) {
                bool v11 = isOnGround();
                if (!v11 || !(mVelocity.y <= 0.0f)) goto L118;
                s32 actorId = getActorId();
                if (actorId != cActorId_ObjBombIce) {
                    f32 y4 = mVelocity.y;
                    s32 v12 = y4 > 0.0f ? bits(y4) : bits(-y4);
                    if (v12 >= 0x3DCCCCCD) {
                        f32 x26 = mVelocity.x;
                        if (!(0.0f < y4)) y4 = -y4;
                        f32 x27 = mVelocity.z * 0.3f;
                        mVelocity.y = y4 * 0.3f;
                        mVelocity.x = x26 * 0.3f;
                        mVelocity.z = x27;
                    } else {
                        mVelocity.x = 0.0f;
                        mVelocity.y = 0.0f;
                        mVelocity.z = 0.0f;
                        mStateMachine.change(cState_Wait);
                        if (mHasLanded) goto L118;
                    }
                    playSE(sead::SafeString("SE_OBJ_LAND"), NULL);
                    mHasLanded = true;
                    goto L118;
                }
            } else {
                s32 actorId2 = getActorId();
                if (actorId2 != cActorId_ObjBombIce) {
                    bool v17 = isOnGround();
                    if (!v17) {
                        y5 = mVelocity.y;
                    } else {
                        y5 = -0.0125f;
                        mVelocity.y = y5;
                    }
                    if (y5 > 0.0f) mVelocity.y = y5 * 0.1f;
                    pushDirection2 = mWallNormal;
                    pushDirection2.y = 0.0f;
                    pushDirection2.normalize();
                    f32 x40 = pushDirection2.z * 0.01f;
                    mVelocity.x = pushDirection2.x * 0.01f;
                    mVelocity.z = x40;
                    EasedValue* decelerationRate2 = mDecelerationRate;
                    decelerationRate2->mValue = decelerationRate2->mTo;
                    decelerationRate2->mProgress = 1.0f;
                    goto L118;
                }
            }
        } else {
            s32 actorId4 = getActorId();
            if (actorId4 != cActorId_ObjBombIce) {
                bool v20 = isInWater();
                if (!v20) playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), NULL);
                fallInWater();
                return;
            }
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        goto L12A;
    }
L118:;
    x41 = mVelocity.x;
    y6 = mVelocity.y;
    z2 = mVelocity.z;
    if (x41 * x41 + y6 * y6 + z2 * z2 >= 0.0001f) return;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    actorId3 = getActorId();
    if (actorId3 != cActorId_ObjBombIce) {
        mStateMachine.change(cState_Wait);
        return;
    }
L12A:;
    mStateMachine.change(cState_Explose);
    return;
}

s32 ObjBombBase::resolveCollision()
{
    sead::Vector3f offset;
    s32 v3;
    s32 state = (u8)mStateMachine.mState;
    f32 y = mPosition.y;
    f32 radius = field<f32>(mBodyShape, 0x58);
    if (state == 2) {
        y = y + ((u8)state == 2 && (s32)mStateMachine.mTimer < 0xF && !mIsUnderCeiling ? 0.7f : 0.0f);
        f32 x2 = mThrowBaseY + 2.0f;
        if (y > x2) y = x2;
    }
    f32 y2 = mPosition.y;
    offset.x = 0.0f;
    offset.y = radius - (y2 - y);
    offset.z = 0.0f;
    if ((u8)mStateMachine.mState == cState_Thrown && (s32)mStateMachine.mTimer < 2) offset.z = 0.2f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mFloorMove.x = 0.0f;
    mFloorMove.y = 0.0f;
    mFloorMove.z = 0.0f;
    f32 oldY = mPosition.y;
    mIsOnMovingFloor = false;
    BombKind v = mKind;
    s32 v2 = 0;
    if (v != v2) {
        v = mThrowerKind;
        v2 = 0;
    }
    if (v == v2) {
        v3 = moveWithCollision(&offset, 0xD9F, radius);
    } else {
        v3 = moveAndCollide(&offset, 0xD9F, radius);
    }
    s32 isColliding = v3;
    f32 rise = mPosition.y - oldY;
    f32 throwBaseY = mThrowBaseY;
    if (rise < 0.0f) rise = 0.0f;
    mThrowBaseY = rise + throwBaseY;
    mPosition.setAdd(mPosition, mFloorMove);
    return isColliding;
}

void ObjBombBase::postCalc(s32 result)
{
    if (result == 0 && (sPlayerMgr->isChangingRoom() || sPlayerMgr->isChangingRoomNextStage() || sPlayerMgr->isChangingRoomNext() || sPlayerMgr->isChangingRoomFloor())) {
        mPrevPosition = mPosition;
        s8 state = mStateMachine.mState;
        if (state == 3) {
            executeJumpThrown();
        } else if (state == 2) {
            executeThrown();
        } else {
            resolveCollision();
        }
        updateShapes();
        updateModel();
    }
    CarryObject::postCalc(result);
}

void ObjBombBase::executeExplose()
{
    if ((s32)mStateMachine.mTimer > 5) mStateMachine.change(cState_Erase);
}

void ObjBombBase::executeScaleUp()
{
    u32 timer = mStateMachine.mTimer;
    s32 scaleUpFrames = mScaleUpFrames;
    f32 x = (f32)(s32)timer / (f32)scaleUpFrames;
    if (x < 0.01f) {
        x = 0.01f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    mScaleRate = x;
    if ((s32)timer >= scaleUpFrames) {
        mScaleRate = 1.0f;
        mStateMachine.change(cState_Wait);
    }
}

// Fire and lava light it, and so does an attack that burns or explodes.
bool ObjBombBase::tryExplode(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState != cState_Explose) {
        s32 surface = (u32)(contact->mAttribute & 0x7E0) >> 5;
        if (surface != 0xD && surface != 0xB) {
            HitAttr* queryAttr = contact->mQueryAttr;
            if ((!queryAttr || queryAttr == mHitAttr || (u16)queryAttr->mDamageAttr != 1) && (contact->mOtherFlags & 0x2000) == 0) return false;
        }
        mStateMachine.change(cState_Explose);
        return true;
    }
    return false;
}

void ObjBombBase::enterWait()
{
    mBombModel->setVisible(true);
    mShadow->setVisible(true);
    mCollider.mIsEnabled = true;
}

void ObjBombBase::executeOnGround()
{
    if (resolveCollision() != 0) {
        if (isOnGround()) mVelocity.y = -0.0125f;
        if (!touchesValley()) {
            if (touchesWater()) {
                SoundHandle sound;
                playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &sound);
                sound.setVolume(0, 0.5f);
                fallInWater();
            }
        } else {
            mStateMachine.change(cState_FallValley);
        }
    }
}

void spawnEnemyBomb(sead::Vector3f* position, s32 angle, s32 parentId)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombS);
    ((ActorParam*)param)->mArgs[0] = 2;
    ((ActorParam*)param)->mArgs[1] = 2;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mArgs[2] = 4;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition.z = z;
    Actor* actor = sActorMgr->mTable.findById(parentId);
    if (!actor) {
        s32 currentRoom = sMapMgr->getCurrentRoom();
        ((ActorParam*)param)->mPlacedRoom = currentRoom;
        ((ActorParam*)param)->mRoom = currentRoom;
    } else {
        s32 placedRoom = (u16)actor->mPlacedRoom;
        ((ActorParam*)param)->mPlacedRoom = placedRoom;
        ((ActorParam*)param)->mRoom = placedRoom;
    }
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjBombBase::enterErase()
{
    mIsDead = true;
}

// Only surfaces that face straight down.
bool ObjBombBase::isCeiling(ContactInfo* contact)
{
    return (contact->mAttribute & 0x1F) == 4 && contact->mNormal.y <= -0.9f ? 1 : 0;
}

// Looks from half a unit below the bomb to three above it.
bool ObjBombBase::isUnderCeiling()
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 x = bits(mPosition.x);
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(start, 0x0) = x;
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = z;
    f32 x2 = flt(y) - 0.5f;
    field<f32>(start, 0x4) = x2;
    field<s32>(end, 0x0) = x;
    field<f32>(end, 0x4) = x2;
    field<s32>(end, 0x8) = z;
    field<f32>(end, 0x4) = x2 + 3.5f;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x4) = (s32)&mCeilingFilter;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x14) = 16;
    bool isHit = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (isHit) isHit = true;
    return isHit;
}

void ObjBombBase::exitThrown(s32 next)
{

}

void ObjBombBase::executeFallValley()
{
    u32 timer = mStateMachine.mTimer;
    f32 x = mVelocity.y - 0.0125f;
    f32 x2 = -0.8f;
    if (x2 < x) x2 = x;
    mVelocity.y = x2;
    if ((s32)timer < 0x1E) {
        f32 scale = (f32)(s32)(0x1E - timer) * 0.033333335f;
        mScaleRate = scale;
        if (!touchesWater() && mAnimator) {
            SoundHandle sound;
            playSE2(sead::SafeString("SE_BombS_FUSE"), &sound);
            sound.setVolume(0, scale);
        }
    } else {
        if (!touchesWater()) ((EventPlayerHost&)*this).playValley();
        mIsDead = true;
    }
}

void ObjBombBase::enterLifted()
{
    mBombModel->setVisible(true);
    mShadow->setVisible(true);
    mHasLanded = false;
    sSoundMgr->playLiftSound(true);
    Actor* actor = sActorMgr->mTable.findById(mCarrierId);
    EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
    mCarrierY = flt(!enemyShadowLink ? bits(sPlayerMgr->mPlayerPosition->y) : bits(enemyShadowLink->mPosition.y));
    mIsInWaterfall = false;
}

void ObjBombBase::enterThrown()
{
    mThrowerKind = mKind;
    if ((u8)mStateMachine.mPrevState == cState_Lifted) {
        Actor* actor = sActorMgr->mTable.findById(mCarrierId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
        mThrowDistance = -1.0f;
        if (enemyShadowLink) {
            mThrowerKind = cBombKind_ShadowLink;
        } else {
            mThrowerKind = cBombKind_Player;
        }
    }
    mBombModel->setVisible(true);
    mShadow->setVisible(true);
    mThrowTimer.mDuration = 0xD;
    mThrowTimer.mRate = 0.07692308f;
    mThrowTimer.mTime = 0;
    EasedValue* decelerationRate = mDecelerationRate;
    decelerationRate->mValue = decelerationRate->mFrom;
    decelerationRate->mProgress = 0.0f;
    mThrowBaseY = mPosition.y;
    f32 throwDistance = mThrowDistance;
    if (!(throwDistance < 0.0f)) {
        f32 distance = 2.0f + throwDistance * 0.6f;
        if (distance < 3.0f) {
            distance = 3.0f;
        } else if (distance > 6.0f) {
            distance = 6.0f;
        }
        makeVector(&mVelocity, mAngle, distance * 0.0328f);
        f32 upSpeed = distance * 0.051999997f;
        mVelocity.y = upSpeed;
        if (upSpeed < 0.13f) {
            upSpeed = 0.13f;
        } else if (upSpeed > 0.26f) {
            upSpeed = 0.26f;
        }
        mVelocity.y = upSpeed;
    } else {
        makeVector(&mVelocity, mAngle, 0.164f);
        mVelocity.y = 0.26f;
    }
    f32 z = mVelocity.z;
    mDeceleration.x = mVelocity.x;
    mDeceleration.y = 0.0f;
    mDeceleration.z = z;
    mCollider.mIsEnabled = false;
    mExplosionCollider.mIsEnabled = false;
    BombKind throwerKind = mThrowerKind;
    if (throwerKind == cBombKind_Player) {
        sSoundMgr->playThrowSound(this, true);
    } else if (throwerKind == cBombKind_ShadowLink) {
        playSE(sead::SafeString("SE_OBJ_PL_THROW"), NULL);
    } else {
        playSE(sead::SafeString("SE_Bomb_EN_THROW"), NULL);
    }
    BombKind throwerKind2 = mThrowerKind;
    mIsUnderCeiling = false;
    if (throwerKind2 == cBombKind_Player && isUnderCeiling()) mIsUnderCeiling = true;
}

void ObjBombBase::executeJumpThrown()
{
    sead::Vector3f pushDirection3;
    f32 y3;
    f32 x2;
    f32 fallSpeed = -0.8f;
    u32 time = mThrowTimer.mTime;
    u32 v = mThrowTimer.mDuration;
    if (time < v) mThrowTimer.mTime = (s32)time + 1;
    BombJump jumpKind = mJumpKind;
    s32 isThrowOver = time < v ? 0 : 1;
    f32 y = mVelocity.y;
    if (jumpKind == cBombJump_Rebound) {
        x2 = y - 0.0125f;
        if (!(fallSpeed < x2)) goto L1C;
    } else {
        x2 = y - 0.025f;
        if (!(x2 > fallSpeed)) goto L1C;
    }
    fallSpeed = x2;
L1C:;
    mVelocity.y = fallSpeed;
    mPosition.setAdd(mPosition, mVelocity);
    updateScale();
    if ((s32)mStateMachine.mTimer > 0xF) {
        mCollider.mIsEnabled = true;
        mExplosionCollider.mIsEnabled = false;
    }
    f32 x11 = mVelocity.x;
    mVelocity.x = x11 + -x11 * 0.02f;
    f32 z = mVelocity.z;
    mVelocity.z = z + -z * 0.02f;
    if (isThrowOver != 0 && resolveCollision() != 0) {
        bool v4 = touchesValley();
        if (v4) {
            mStateMachine.change(cState_FallValley);
            return;
        }
        bool v5 = touchesWater();
        if (v5) {
            bool v18 = isInWater();
            if (!v18) playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), NULL);
            fallInWater();
            return;
        }
        bool v6 = isOnWall();
        if (!v6) {
            bool v7 = isOnGround();
            if (v7) {
                f32 y2 = mVelocity.y;
                if (y2 <= 0.0f) {
                    s32 v8 = y2 > 0.0f ? bits(y2) : bits(-y2);
                    if (v8 >= 0x3DCCCCCD) {
                        f32 x12 = mVelocity.x;
                        if (!(0.0f < y2)) y2 = -y2;
                        f32 x13 = mVelocity.z * 0.3f;
                        mVelocity.x = x12 * 0.3f;
                        mVelocity.y = y2 * 0.3f;
                        mVelocity.z = x13;
                        playSE(sead::SafeString("SE_OBJ_LAND"), NULL);
                        mHasLanded = true;
                    } else {
                        mVelocity.x = 0.0f;
                        mVelocity.y = 0.0f;
                        mVelocity.z = 0.0f;
                        mStateMachine.change(cState_Wait);
                        if (!mHasLanded) {
                            playSE(sead::SafeString("SE_OBJ_LAND"), NULL);
                            mHasLanded = true;
                        }
                    }
                }
            }
        } else {
            bool v15 = isOnGround();
            if (v15) {
                y3 = -0.0125f;
                mVelocity.y = y3;
            } else {
                y3 = mVelocity.y;
            }
            if (y3 > 0.0f) mVelocity.y = y3 * 0.1f;
            pushDirection3 = mWallNormal;
            pushDirection3.y = 0.0f;
            pushDirection3.normalize();
            f32 x30 = pushDirection3.z * 0.01f;
            mVelocity.x = pushDirection3.x * 0.01f;
            mVelocity.z = x30;
            EasedValue* decelerationRate = mDecelerationRate;
            decelerationRate->mValue = decelerationRate->mTo;
            decelerationRate->mProgress = 1.0f;
        }
    }
    f32 x31 = mVelocity.x;
    f32 y4 = mVelocity.y;
    f32 z2 = mVelocity.z;
    if (x31 * x31 + y4 * y4 + z2 * z2 < 1.0000001e-6f) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mStateMachine.change(cState_Wait);
    }
}

void ObjBombBase::executeSandValley()
{
    mPosition.setAdd(mPosition, mVelocity);
    if ((s32)mStateMachine.mTimer > 0x50) mIsDead = true;
}

// A throw distance below 0 throws as the player does.
void spawnBomb(sead::Vector3f* position, s32 angle, s16 kind, s32 parentId, f32 throwDistance)
{
    s32 param[177];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    if (kind == 5) {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombIce);
    } else {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombS);
    }
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mArgs[0] = 1;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mArgs[1] = 2;
    ((ActorParam*)param)->mArgs[2] = kind;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mFloatArg = throwDistance;
    ((ActorParam*)param)->mParentId = parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

// The explosion is a capsule from the bomb down to the ground.
void ObjBombBase::setExplosionRadius(f32 radius)
{
    sead::Vector3f center2;
    sead::Vector3f sum;
    sead::Vector3f bottom;
    sead::Vector3f top;
    sead::Vector3f center;
    s8 state = mStateMachine.mState;
    f32 height = 0.0f;
    if (state == 6 || state == 7) {
        height = 2.2f;
    } else if (state == 2 || state == 3) {
        height = 3.0f;
    }
    f32 length = height - radius * 0.5f * 2.0f;
    f32 x3 = mPosition.x;
    if (length < 0.1f) length = 0.1f;
    f32 y = mPosition.y;
    bottom.x = x3;
    bottom.y = y;
    f32 z = mPosition.z;
    bottom.z = z;
    top.x = x3;
    top.z = z;
    top.y = y;
    bottom.y = y - length;
    s32 v = (s32)((u8*)mExplosionShape + 0x58);
    f32 z2 = bottom.z;
    f32 y2 = top.y;
    f32 z3 = top.z;
    field<f32>(v, 0x0) = bottom.x;
    field<f32>(v, 0x4) = y - length;
    field<f32>(v, 0x8) = z2;
    field<f32>(v, 0xC) = x3;
    field<f32>(v, 0x10) = y2;
    field<f32>(v, 0x14) = z3;
    field<f32>(v, 0x18) = radius;
    CollisionShape* explosionShape = mExplosionShape;
    center.setAdd(bottom, top);
    sum = center;
    center2.setDiv(sum, 2.0f);
    explosionShape->mPosition = center2;
}

void ObjBombBase::enterExplose()
{
    mCollider.mIsEnabled = true;
    mExplosionCollider.mIsEnabled = true;
    mBombModel->setVisible(false);
    mShadow->setVisible(false);
    mIsCarried = false;
    s32 actorId = getActorId();
    if (actorId != cActorId_ObjBombIce) {
        if (mLevel == 3) {
            playSE(sead::SafeString("SE_BombS_EXPLOSION_Lv2"), NULL);
        } else {
            playSE(sead::SafeString("SE_BombS_EXPLOSION"), NULL);
        }
    } else {
        playSE(sead::SafeString("SE_BombIce_EXPLOSION"), NULL);
    }
    mFlags |= 2;
}

void ObjBombBase::enterScaleUp()
{
    mBombModel->setVisible(true);
    mShadow->setVisible(true);
}

void ObjBombBase::updateScale()
{
    f32 y;
    f32 maxScale;
    f32 scale;
    s8 state = mStateMachine.mState;
    if (state == 1) {
        maxScale = 1.1f;
        scale = 0.100000024f * (mPosition.y - mCarrierY - 1.0f) / 0.25f + 1.0f;
        mScaleRate = scale;
        if (scale < 1.0f) goto L18;
        if (!(scale > maxScale)) goto L2D;
    } else {
        if (state != 2 && state != 3 && state != 0) return;
        y = mVelocity.y;
        maxScale = 1.3f;
        f32 x3 = !(y > 0.0f) ? mScaleRate - -y * 0.4f : mScaleRate + y * 0.18f;
        mScaleRate = x3;
        scale = x3;
        if (scale < 1.0f) goto L18;
        if (!(scale > maxScale)) goto L2D;
    }
    scale = maxScale;
    goto L2D;
L18:;
    scale = 1.0f;
L2D:;
    mScaleRate = scale;
}

void ObjBombBase::updateModel()
{
    sead::Vector3f position;
    sead::Vector3f shadowScale;
    f32 x;
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mBombModel, 0);
    }
    f32 sinkOffset = mSinkOffset;
    f32 offset = (u8)mStateMachine.mState == cState_WaterFloor ? sinkOffset - 0.05f : sinkOffset + 0.05f;
    mSinkOffset = offset;
    if (offset < -0.3f) {
        offset = -0.3f;
    } else if (offset > 0.0f) {
        offset = 0.0f;
    }
    mSinkOffset = offset;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    position.x = mPosition.x;
    position.y = y;
    position.z = z;
    position.y = y + mSinkOffset;
    ActorModel* bombModel = mBombModel;
    bombModel->mFlags |= 0x40000000;
    makeMatrix(&bombModel->mMatrix, mModelAngleX, 0, &position);
    ActorModel* bombModel2 = mBombModel;
    f32 targetScale = mBaseScale.y * mScaleRate;
    f32 y2 = bombModel2->mScale.y;
    bombModel2->mFlags |= 0x40000000;
    f32 scale = y2 + (targetScale - y2) * 0.2f;
    bombModel2->mScale.x = scale;
    bombModel2->mScale.y = scale;
    bombModel2->mScale.z = scale;
    mBombModel->updateMatrix();
    shadowScale.x = scale;
    shadowScale.y = scale;
    shadowScale.z = scale;
    mShadow->setPosition(&mShadowPosition);
    mShadow->setScale(&shadowScale);
}

void ObjBombBase::enterOnGround()
{
    mCollider.mIsEnabled = true;
}

void ObjBombBase::executeWaterFloor()
{
    fallInWater();
}

// In shallow water it only sinks a little, in deep water it goes out.
void ObjBombBase::fallInWater()
{
    if ((mContactFlags.mFlags & 128) == 0) {
        mStateMachine.change(cState_WaterFloor);
        return;
    }
    if ((u8)mStateMachine.mState != cState_FallValley) {
        playSE(sead::SafeString("SE_OBJ_FALL_WATER"), NULL);
        playSE(sead::SafeString("SE_BombS_FUSE_BURN_OUT"), NULL);
    }
    mStateMachine.change(cState_DeepWaterErase);
}

void ObjBombBase::executeDeepWaterErase()
{
    if ((s32)mStateMachine.mTimer == 1) mIsDead = true;
}

void ObjBombBase::enterJumpThrown()
{
    mBombModel->setVisible(true);
    mShadow->setVisible(true);
    mThrowTimer.mDuration = 0xD;
    mThrowTimer.mRate = 0.07692308f;
    mThrowTimer.mTime = 0;
    BombJump jumpKind = mJumpKind;
    if (jumpKind == cBombJump_Rebound) {
        makeVector(&mVelocity, mAngle, mReboundPower * 0.15f);
        mVelocity.y = mReboundPower * 0.15f;
        playSE(sead::SafeString("SE_Bomb_REBOUND"), NULL);
    } else {
        mThrowBaseY = mPosition.y;
        s32 angle = mAngle;
        if (jumpKind == cBombJump_Big) {
            makeVector(&mVelocity, angle, 0.125f);
            mVelocity.y = 0.7f;
            playSE(sead::SafeString("SE_Bomb_JUMP_L"), NULL);
        } else {
            makeVector(&mVelocity, angle, 0.05f);
            mVelocity.y = 0.55f;
            playSE(sead::SafeString("SE_Bomb_JUMP"), NULL);
        }
    }
    mCollider.mIsEnabled = false;
    mExplosionCollider.mIsEnabled = false;
}

void ObjBombBase::enterSandValley()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.0125f;
}

void ObjBombBase::enterWaterFloor()
{

}

bool ObjBombBase::isInRange()
{
    bool v = Actor::isInRange();
    if (!v) mIsDead = true;
    return v;
}

void ObjBombBase::enterDeepWaterErase()
{

}

// The bomb grows to its size within the given frames.
void spawnGrowingBomb(sead::Vector3f* position, s32 angle, s16 frames, s32 parentId)
{
    s32 param[177];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombS);
    ((ActorParam*)param)->mArgs[0] = 3;
    ((ActorParam*)param)->mArgs[1] = 2;
    ((ActorParam*)param)->mArgs[2] = 4;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mArgs[3] = frames;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition.z = z;
    Actor* actor = sActorMgr->mTable.findById(parentId);
    if (!actor) {
        s32 currentRoom = sMapMgr->getCurrentRoom();
        ((ActorParam*)param)->mPlacedRoom = currentRoom;
        ((ActorParam*)param)->mRoom = currentRoom;
    } else {
        s32 placedRoom = (u16)actor->mPlacedRoom;
        ((ActorParam*)param)->mPlacedRoom = placedRoom;
        ((ActorParam*)param)->mRoom = placedRoom;
    }
    sActorMgr->requestSpawn(((ActorParam*)param));
}

// The bombs that the player and Shadow Link put down, with their sound; the level 3 is the big bomb.
Actor* setBomb(sead::Vector3f* position, s32 angle, s16 kind, s32* ownerId, s16 level)
{
    s32 param[178];
    s32 currentRoom;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombS);
    ((ActorParam*)param)->mParentId = *ownerId;
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[0] = 0;
    ((ActorParam*)param)->mArgs[1] = level;
    ((ActorParam*)param)->mArgs[2] = kind;
    if (kind == 0) {
        currentRoom = -1;
    } else {
        currentRoom = sMapMgr->getCurrentRoom();
    }
    ((ActorParam*)param)->mRoom = currentRoom;
    field<s32>(((ActorParam*)param), 0x2C0) |= 1;
    if (level == 3) {
        sSoundMgr->playSEAt("SE_BombS_SET_Lv2", position);
    } else {
        sSoundMgr->playSEAt("SE_BombS_SET", position);
    }
    return (Actor*)sActorMgr->spawn(((ActorParam*)param), 0);
}

bool ObjBombBase::onMoveContact(ContactInfo* contact)
{
    s32 effect[2];
    f32 x;
    s32 v7;
    F3 q1;
    u16 attribute = contact->mAttribute;
    s32 surface = (u32)(attribute & 0x7E0) >> 5;
    if (surface != 0x13 && surface != 0x14 && surface != 0x12) {
        if ((attribute & 0x1F) == 7) {
            if ((attribute & 0x7E0) == 0xC0) {
                if (contact->mNormal.y <= 0.9f) goto L2C;
                mStateMachine.change(cState_SandValley);
                goto L2C;
            }
            if (surface == 0xC && contact->mNormal.y < 0.65f) {
                if (mIsInWaterfall) goto L2C;
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "PlopWaterFall");
                mIsInWaterfall = true;
                goto L2C;
            }
        }
        if (tryExplode(contact)) {
            v7 = 1;
            return v7;
        }
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_MapFloatRoom) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_MapFloatFloor) {
                    s32 actorId3 = actor->getActorId();
                    if (actorId3 != cActorId_MapFloatAlways) {
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 != cActorId_MapPartsMove) {
                            s32 actorId5 = actor->getActorId();
                            if (actorId5 != cActorId_MojLiftJumpStandL) {
                                s32 actorId6 = actor->getActorId();
                                if (actorId6 != cActorId_MojLiftJumpStandCave) {
                                    s32 actorId7 = actor->getActorId();
                                    if (actorId7 != cActorId_NpcTurtleMother) {
                                        s32 actorId8 = actor->getActorId();
                                        if (actorId8 != cActorId_MojLiftIce) {
                                            s32 actorId9 = actor->getActorId();
                                            if (actorId9 != cActorId_MojBeltConveyor) goto L81;
                                            mIsOnMovingFloor = true;
                                            q1 = ((MojBeltConveyor*)actor)->getMove();
                                            f32 move3 = q1.v[0];
                                            f32 move4 = q1.v[1];
                                            f32 move5 = q1.v[2];
                                            mFloorMove.x = move3;
                                            mFloorMove.y = move4;
                                            mFloorMove.z = move5;
                                            goto L81;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            mIsOnMovingFloor = true;
            actor->getMove(&mFloorMove, &mPosition);
        }
    L81:;
        mContactNormal.setAdd(mContactNormal, contact->mNormal);
        mWallNormal = contact->mNormal;
        onContact(contact);
        return true;
    }
L2C:;
    v7 = 0;
    return v7;
}

void ObjBombBase::calc()
{
    BombKind kind;
    BombKind v12;
    s32 v13;
    CollisionShape* bodyShape;
    f32 x;
    s8 state2;
    u32 duration = mFuseTimer.mDuration;
    if (!sEventMgr->mCurrent) {
        u32 time = mFuseTimer.mTime;
        if (time < duration) mFuseTimer.mTime = (s32)time + 1;
    }
    if ((s32)(duration - mFuseTimer.mTime) <= 0x3C) {
        Animator* animator = mAnimator;
        if (animator) animator->mTracks->mSpeed = 1.0f;
    }
    s8 state = mStateMachine.mState;
    if (mFuseTimer.mTime < mFuseTimer.mDuration) {
        if (state != 6 && state != 8 && state != 7 && mAnimator) playSE2(sead::SafeString("SE_BombS_FUSE"), NULL);
    } else if (state != 6 && state != 8 && state != 7 && state != 0xB) {
        mStateMachine.change(cState_Explose);
    }
    mStateMachine.execute();
    if (mIsJumpRequested) {
        if ((u8)mStateMachine.mState == cState_JumpThrown) goto L65;
        mIsJumpRequested = false;
        mStateMachine.change(cState_JumpThrown);
    }
    state2 = mStateMachine.mState;
    if (state2 == 6 || state2 == 7) goto L72;
L65:;
    kind = mKind;
    v12 = kind;
    v13 = 0;
    if (v12 != v13) kind = mThrowerKind;
    if (v12 != v13) {
        v12 = kind;
        v13 = 0;
    }
    bodyShape = mBodyShape;
    if (v12 == v13) {
        checkHit(bodyShape, (ContactDelegate*)&mBodyDelegate, 0x100C, NULL, NULL);
    } else {
        checkHitInRoom(bodyShape, (ContactDelegate*)&mBodyDelegate, 0x100C, NULL, NULL);
    }
L72:;
    s32 v18 = sMapMgr->getCurrentRoom();
    if (mCurrentRoom != v18) {
        mCurrentRoom = v18;
        if (sMapMgr->getRoomAt(&mPosition) != v18) {
            mIsCheckingRoom = true;
            mRoomCheckFrames = 0;
            mRoomChangePosition = mPosition;
        }
    }
    if (mIsCheckingRoom) {
        f32 x26 = mRoomChangePosition.x - mPosition.x;
        f32 x27 = mRoomChangePosition.z - mPosition.z;
        s32 stillFrames = mStillFrames;
        if (x26 * x26 + x27 * x27 < 0.001f) {
            stillFrames++;
            mStillFrames = stillFrames;
        }
        if (stillFrames <= 6) {
            s32 roomCheckFrames = mRoomCheckFrames;
            if (roomCheckFrames >= 0xA) mIsCheckingRoom = false;
            mRoomCheckFrames = roomCheckFrames + 1;
        } else {
            mStateMachine.change(cState_Erase);
        }
    }
    updateShapes();
    updateModel();
}

bool ObjBombBase::onColliderHit(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState != cState_Erase) {
        if (!tryExplode(contact)) {
            s8 state = mStateMachine.mState;
            if (state == 2) {
                HitAttr* queryAttr = contact->mQueryAttr;
                if (!queryAttr || (u8)queryAttr->mLayer != 2) return false;
                if ((contact->mAttribute & 0x1F) != 7) mStateMachine.change(cState_Explose);
            } else if (state != 6) {
                Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
                if (!actor) return false;
                s32 actorId = actor->getActorId();
                if (actorId != cActorId_EnemyDegTail) {
                    s32 actorId2 = actor->getActorId();
                    if (actorId2 != cActorId_EnemyDegTail2) return false;
                }
                mStateMachine.change(cState_Explose);
                return true;
            }
        }
        return true;
    }
    return false;
}

bool ObjBombBase::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    f32 x;
    bool v = CarryObject::onThrow(throwerId, velocity);
    if (v) {
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 7) mStateMachine.change(velocity->x == 0.0f && velocity->y == 0.0f && velocity->z == 0.0f ? 0 : 2);
        v = true;
    }
    return v;
}

bool ObjBombBase::onLift(s32 carrierId)
{
    bool v = CarryObject::onLift(carrierId);
    if (v) {
        mStateMachine.change(cState_Lifted);
        v = true;
    }
    return v;
}

void ObjBombBase::executeWait()
{
    f32 x11;
    mSafePosition = mPosition;
    updateScale();
    f32 x5 = -0.8f;
    f32 x6 = mVelocity.y - 0.0125f;
    if (x5 < x6) x5 = x6;
    mVelocity.y = x5;
    s32 v3 = resolveCollision();
    if ((s32)mStateMachine.mTimer == 0 && v3 != 0) mPosition.y += 0.1f;
    Actor::getPlayerPosition();
    if (v3 != 0) {
        bool v4 = isOnGround();
        bool isOnMovingFloor = mIsOnMovingFloor;
        if (!v4) {
            if (!isOnMovingFloor) goto L32;
        } else if (!isOnMovingFloor) {
            x11 = 0.0f;
            goto L31;
        }
        x11 = -0.0125f;
    L31:;
        mVelocity.y = x11;
    L32:;
        if (touchesValley()) {
            mStateMachine.change(cState_FallValley);
            return;
        }
        if (touchesWater()) {
            SoundHandle soundHandle;
            playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &soundHandle);
            soundHandle.setVolume(0, 0.5f);
            s32 actorId = getActorId();
            if (actorId != cActorId_ObjBombIce) {
                fallInWater();
                return;
            }
            mStateMachine.change(cState_Explose);
            return;
        }
    }
    mPosition.setAdd(mPosition, mVelocity);
}

static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

static CollisionShapeCapsule* createCapsule()
{
    CollisionShapeCapsule* capsule = new CollisionShapeCapsule;
    if (capsule == NULL) return NULL;
    const f32 cMax = 3.40282347e38f;
    set(&capsule->mPosition, 0.0f, 0.0f, 0.0f);
    set(&capsule->mPrevPosition, 0.0f, 0.0f, 0.0f);
    set(&capsule->mLastPosition, 0.0f, 0.0f, 0.0f);
    capsule->mAttribute = 0;
    capsule->mFlags = 0;
    capsule->mIsPlaced = false;
    set(&capsule->mMin, cMax, cMax, cMax);
    set(&capsule->mMax, -cMax, -cMax, -cMax);
    capsule->unk4C = 0;
    capsule->unk50 = 0;
    capsule->mType = cCollisionShapeType_Capsule;
    capsule->mStart = sead::Vector3f::zero;
    capsule->mEnd = (sead::Vector3f&)sead::Vector3f::ex;
    capsule->mRadius = 0.0f;
    return capsule;
}

static EasedValue* createEasedValue(f32 from, f32 to, f32 step)
{
    EasedValue* value = new EasedValue;
    if (value == NULL) return NULL;
    value->mFrom = from;
    value->mTo = to;
    value->mStep = step;
    value->mProgress = 0.0f;
    value->mValue = from;
    value->unk14 = 0;
    value->unk18 = 0;
    return value;
}

ObjBombBase::ObjBombBase(ActorParam* param)
    : CarryObject(param, false),
      mBombModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      unk530(0),
      mSafePosition(param->mPosition),
      mBaseScale(param->mScale),
      mContactNormal(sead::Vector3f::zero),
      mFloorMove(sead::Vector3f::zero),
      mCarrierY(param->mPosition.y),
      mScaleRate(1.0f),
      mBodyShape(NULL),
      mExplosionShape(NULL),
      mMoveDelegate(this, &ObjBombBase::onMoveContact),
      mColliderDelegate(NULL, NULL),
      mExplosionDelegate(NULL, NULL),
      mBodyDelegate(NULL, NULL),
      unk67C(0),
      mHasLanded(false),
      mWallNormal(sead::Vector3f::zero),
      mDeceleration(sead::Vector3f::zero),
      mFuseTimer(180, 1.0f),
      mModelAngleX(0),
      mDecelerationRate(NULL),
      mThrowBaseY(mPosition.y),
      mSinkOffset(0.0f),
      mKind((BombKind)param->mArgs[2]),
      mThrowerKind((BombKind)param->mArgs[2]),
      mIsJumpRequested(false),
      mHit(new HitInfo()),
      mThrowDistance(-1.0f),
      mReboundPower(0.0f),
      mJumpKind(cBombJump_Big),
      mExplosionScale(1.0f),
      mLevel(2),
      mScaleUpFrames(1),
      mIsUnderCeiling(false),
      mIsOnMovingFloor(false),
      mIsInWaterfall(false)
{

    mLevel = param->mArgs[1];
    mCurrentRoom = sMapMgr->getCurrentRoom();
    mRoomCheckFrames = 10;
    set(&mRoomChangePosition, 0.0f, 0.0f, 0.0f);
    mIsCheckingRoom = false;
    mStillFrames = 0;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mCeilingFilter = ObjBombContactDelegate(this, &ObjBombBase::isCeiling);

    if (mKind == cBombKind_Player || mKind == cBombKind_ShadowLink) {
        if (mLevel == 1) {
            mBombModel = createModel(1, 1, 0, true, 0, 0);
        } else if (mLevel == 3) {
            mBombModel = createModel(1, 3, 0, true, 0, 0);
        } else {
            mBombModel = createModel(1, 0, 0, true, 0, 0);
        }
        if (mLevel == 3) mExplosionScale *= 1.7f;
    } else if (getActorId() == cActorId_ObjBombIce) {
        mBombModel = createModel(1, 0, 0, true, 0, 0);
    } else {
        mBombModel = createModel(1, 2, 0, true, 0, 0);
    }
    mModel = mBombModel;
    mModel->mFlags |= 0x40000000;
    set(&mModel->mScale, mBaseScale.y, mBaseScale.y, mBaseScale.y);
    mShadow->setVisible(true);

    if (getActorId() != cActorId_ObjBombIce) {
        mAnimator = new Animator(1, sEmptyString, 1);
        if (mLevel == 1) {
            mAnimator->loadResource(0, "BombR", mProfile->mModelResources[1]);
        } else if (mLevel == 3) {
            mAnimator->loadResource(0, "BombM", mProfile->mModelResources[3]);
        } else {
            mAnimator->loadResource(0, "BombS", mProfile->mModelResources[0]);
        }
        mAnimator->createBuffers(-1, -1, NULL);

        AnimRequest request;
        request.mTrackNumMax = 3;
        request.mTracks = request.mTrackBuffer;
        request.mBlendFrames = 10;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mAnimator->mTracks->mSpeed = 0.0f;
    }
    updateModel();

    createInteractShape(0);
    mBodyShape = mInteractShape;
    mBodyShape->mAttribute = 0x240;
    mBodyShape->mFlags = (mBodyShape->mFlags & ~0x700) | 0x500;
    mBodyShape->mPosition = mPosition;
    mBodyShape->update();
    registerInteractCollider();
    if (getActorId() == cActorId_ObjBombIce) removeInteractCollider();

    mStateMachine.initialize(this, 12);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 12;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjBombBase::enterWait, &ObjBombBase::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjBombBase::enterLifted, &ObjBombBase::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjBombBase::enterThrown, &ObjBombBase::executeThrown, &ObjBombBase::exitThrown);
    mStateMachine.registerState(cState_JumpThrown, "cState_JumpThrown", &ObjBombBase::enterJumpThrown, &ObjBombBase::executeJumpThrown, NULL);
    mStateMachine.registerState(cState_OnGround, "cState_OnGround", &ObjBombBase::enterOnGround, &ObjBombBase::executeOnGround, NULL);
    mStateMachine.registerState(cState_WaterFloor, "cState_WaterFloor", &ObjBombBase::enterWaterFloor, &ObjBombBase::executeWaterFloor, NULL);
    mStateMachine.registerState(cState_Explose, "cState_Explose", &ObjBombBase::enterExplose, &ObjBombBase::executeExplose, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjBombBase::enterErase, &ObjBombBase::executeErase, NULL);
    mStateMachine.registerState(cState_FallValley, "cState_FallValley", &ObjBombBase::enterFallValley, &ObjBombBase::executeFallValley, NULL);
    mStateMachine.registerState(cState_ScaleUp, "cState_ScaleUp", &ObjBombBase::enterScaleUp, &ObjBombBase::executeScaleUp, NULL);
    mStateMachine.registerState(cState_DeepWaterErase, "cState_DeepWaterErase", &ObjBombBase::enterDeepWaterErase, &ObjBombBase::executeDeepWaterErase, NULL);
    mStateMachine.registerState(cState_SandValley, "cState_SandValley", &ObjBombBase::enterSandValley, &ObjBombBase::executeSandValley, NULL);

    EventPlayerArg eventArg(Actor::getEventPlayerName()->cstr(), this);
    eventArg.mVariation = mLevel == 2 || mLevel == 1 ? 0 : 1;
    createEventPlayerFromArg(&eventArg, NULL);
    if (mKind == cBombKind_ShortFuse) mFuseTimer.start(40);

    HitAttr* hitAttr = getHitAttr(0);
    HitAttr* explosionAttr = getHitAttr(1);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    mExplosionShape = createCapsule();
    mExplosionShape->mAttribute = 0xE0;
    mExplosionShape->mFlags |= 0x8000;
    setExplosionRadius(mExplosionScale * 0.5f);
    mExplosionShape->update();

    mColliderDelegate = ObjBombContactDelegate(this, &ObjBombBase::onColliderHit);
    s32 ownerId = mId;
    initCollider(&mCollider, mExplosionShape, hitAttr, &ownerId, mRoom, (ContactDelegate*)&mColliderDelegate, 0xFFFF);
    mCollider.mIsEnabled = false;
    mExplosionDelegate = ObjBombContactDelegate(this, &ObjBombBase::onColliderHit);
    ownerId = mId;
    initCollider(&mExplosionCollider, mExplosionShape, explosionAttr, &ownerId, mRoom, (ContactDelegate*)&mExplosionDelegate, 0xFFFF);
    mExplosionCollider.mIsEnabled = false;

    if (mKind != cBombKind_Player) mExplosionCollider.mAttr.mDamage *= 2;
    const Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        const s16 damage = mLevel == 3 ? 8 : 4;
        mCollider.mAttr.mDamage = damage;
        mExplosionCollider.mAttr.mDamage = damage;
    } else if (mKind == cBombKind_Player && mLevel == 3) {
        mCollider.mAttr.mDamage = 24;
    }

    mBodyDelegate = ObjBombContactDelegate(this, &ObjBombBase::onBodyHit);
    mDecelerationRate = createEasedValue(0.012f, 0.0f, 0.04f);

    switch (param->mArgs[0]) {
    case 1:
        mThrowDistance = param->mFloatArg;
        mStateMachine.change(cState_Thrown);
        break;
    case 3:
        mScaleUpFrames = param->mArgs[3] < 1 ? 1 : param->mArgs[3];
        mStateMachine.change(cState_ScaleUp);
        break;
    default:
        mStateMachine.change(cState_Wait);
        break;
    }
}

f32 ObjBombBase::getCarrySpeedRate()
{
    return 0.5f;
}

void EnemyShadowLink::getHandsPosition(sead::Vector3f* position)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    f32 z;
    s32 rightHandJoint = mLinkModel.mRightHandJoint;
    s32 leftHandJoint = mLinkModel.mLeftHandJoint;
    sead::Matrix34f* matrices = mLinkModel.mModel->mSkeletonState->mMatrices;
    sead::Matrix34f* matrix34f = &matrices[rightHandJoint];
    sead::Matrix34f* matrix34f2 = &matrices[leftHandJoint];
    vector4.x = matrix34f->m[0][3];
    vector4.y = matrix34f->m[1][3];
    vector4.z = matrix34f->m[2][3];
    vector3.x = matrix34f2->m[0][3];
    vector3.y = matrix34f2->m[1][3];
    vector3.z = matrix34f2->m[2][3];
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    vector.setAdd(vector4, vector3);
    vector5 = vector;
    vector7.setDiv(vector5, 2.0f);
    vector6 = vector7;
    vector8.setAdd(vector6, vector2);
    y = vector8.y;
    z = vector8.z;
    position->x = vector8.x;
    position->y = y;
    position->z = z;
}
