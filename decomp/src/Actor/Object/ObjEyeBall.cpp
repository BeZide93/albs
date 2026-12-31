#include "Actor/Object/ObjEyeBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/PickupItem.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojEyeStand.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ThrowGuide.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A1204;
extern s32 data_006A1208;
extern s32 data_006A120C;
extern s32 data_006A1210;

bool ObjEyeBall::onHit(ContactInfo* contact)
{
    Actor* actor;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (mHookShotId == 0 && hitKind == cHitKind_HookShot) {
            s32 otherId = contact->mOtherId;
            actor = sActorMgr->mTable.findById(otherId);
            Actor* actor2 = actor;
            if (!actor2) return (s32)actor;
            ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor2);
            if (objHookShot && objHookShot->startReturn()) {
                mHookShotId = otherId;
                mStateMachine.change(cState_Carry);
            }
            return true;
        }
    }
    actor = NULL;
    return (s32)actor;
}

void ObjEyeBall::executeCarry()
{
    sead::Vector3f vector4;
    sead::Vector3f step2;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f hookTip;
    sead::Vector3f vector;
    sead::Vector3f step;
    f32 z;
    u32 time = mMoveTimer.mTime;
    if (time < mMoveTimer.mDuration) mMoveTimer.mTime = (s32)time + 1;
    Actor* actor = sActorMgr->mTable.findById(mHookShotId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjHookShot && ((ObjHookShot*)actor)->getTipPosition(&hookTip, 0.0f)) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 distanceX = hookTip.x - playerPosition->x;
            f32 distanceZ = hookTip.z - playerPosition->z;
            if (distanceX * distanceX + distanceZ * distanceZ > 1.0f) {
                s32 framesLeft = mMoveTimer.mDuration - mMoveTimer.mTime;
                if (framesLeft <= 1) framesLeft = 1;
                vector = hookTip;
                step.setSub(vector, mPosition);
                vector2 = step;
                step2.setMul(vector2, 1.0f / (f32)framesLeft);
                vector4 = step2;
                mPosition.setAdd(mPosition, vector4);
                return;
            }
            vector3.setSub(mPosition, hookTip);
            f32 x7 = vector3.x;
            f32 y = vector3.y;
            z = vector3.z;
            f32 x8 = __builtin_sqrtf(x7 * x7 + y * y + z * z);
            if (0.0f < x8) {
                f32 invLength = 1.0f / x8;
                vector3.x = x7 * invLength;
                vector3.y = y * invLength;
                vector3.z = z * invLength;
            }
            mPosition.setAdd(hookTip, vector3);
        }
    }
    getFloorKind(&mPosition, true, NULL, false);
    mStateMachine.change(cState_Thrown);
    mHookShotId = 0;
}

void ObjEyeBall::updateShapes()
{
    f32 z;
    f32 x;
    CollisionShape* interactShape = mInteractShape;
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(interactShape);
    if (collisionShapeSphere) {
        z = mPosition.z;
        x = mPosition.y + collisionShapeSphere->mRadius;
        collisionShapeSphere->mPosition.x = mPosition.x;
        collisionShapeSphere->mPosition.y = x;
        collisionShapeSphere->mPosition.z = z;
        collisionShapeSphere->update();
    }
    CollisionShape* shape = mCollider.mShape;
    if (shape) {
        f32 z2 = mPosition.z;
        f32 colliderY = mPosition.y + mHalfHeight;
        shape->mPosition.x = mPosition.x;
        shape->mPosition.y = colliderY;
        shape->mPosition.z = z2;
        shape->update();
    }
    CollisionShape* hitShape = mHitShape;
    if (hitShape) {
        f32 z3 = mPosition.z;
        f32 hitShapeY = mPosition.y + field<f32>(hitShape, 0x5C) * 0.5f;
        hitShape->mPosition.x = mPosition.x;
        hitShape->mPosition.y = hitShapeY;
        hitShape->mPosition.z = z3;
        mHitShape->update();
        if ((u8)mStateMachine.mState == cState_Wait) checkHit(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    }
}

void ObjEyeBall::executeLifted()
{
    f32 x;
    updateScale();
    sPlayerMgr->getHandsPosition(&mPosition);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    mAngle = *sPlayerMgr2->mPlayerAngle;
    sead::Vector3f* safePosition = sPlayerMgr2->getSafePosition();
    f32 x5 = safePosition->x;
    f32 y = safePosition->y;
    mGoalPosition.z = safePosition->z;
    mGoalPosition.x = x5;
    mGoalPosition.y = y;
}

void ObjEyeBall::executeThrown()
{
    sead::Vector3f shapeOffset;
    f32 z;
    f32 x;
    bool hasFallenOut;
    f32 groundY;
    f32 y;
    s32 contacts;
    u32 time = mMoveTimer.mTime;
    u32 v = mMoveTimer.mDuration;
    if (time < v) mMoveTimer.mTime = (s32)time + 1;
    s32 isMoveOver = time < v ? 0 : 1;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    updateShapes();
    updateScale();
    if (isMoveOver != 0) {
        u32 time2 = mFloorCheckTimer.mTime;
        if (time2 < mFloorCheckTimer.mDuration) {
            mFloorCheckTimer.mTime = (s32)time2 + 1;
        } else {
            mFloorCheckTimer.mDuration = 4;
            mFloorCheckTimer.mRate = 0.25f;
            mFloorCheckTimer.mTime = 0;
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind == cFloorKind_Valley || floorKind == cFloorKind_Water || floorKind == cFloorKind_Lava || floorKind == cFloorKind_None) goto LE1;
        }
        f32 velocityZ = mVelocity.z * 0.875f;
        mVelocity.x *= 0.875f;
        mVelocity.z = velocityZ;
    }
    groundY = mGroundY;
    y = mPosition.y;
    shapeOffset.x = 0.0f;
    shapeOffset.y = !(y > groundY) ? 0.5f : groundY - y + 0.5f + 0.05f;
    shapeOffset.z = 0.0f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mIsOnFixedFloor = true;
    contacts = moveAndCollide(&shapeOffset, 0xD9F, 0.5f);
    if (contacts == 0) {
        bool v9 = touchesLava();
        if (v9 || isInWater() || touchesValley()) goto LE1;
    } else {
        bool v10 = touchesValley();
        if (v10 || touchesLava() || isInWater()) goto LE1;
        mContactNormal.normalize();
        if (mGroundMove.x != 0.0f || mGroundMove.y != 0.0f || mGroundMove.z != 0.0f) mVelocity.setMul(mVelocity, 0.5f);
        f32 normalX = mContactNormal.x;
        if (normalX != 0.0f || mContactNormal.y != 0.0f || mContactNormal.z != 0.0f) {
            f32 velocityX = mVelocity.x;
            z = mVelocity.z;
            f32 oldSpeedSq = velocityX * velocityX + z * z;
            f32 towardWall = normalX * velocityX + mContactNormal.y * mVelocity.y + mContactNormal.z * z;
            if (0.0f > towardWall) {
                mVelocity.setMulAdd(towardWall * -1.25f, mContactNormal, mVelocity);
                if (mVelocity.y > 0.002f) playSE(sead::SafeString("SE_EyeBall_LAND"), NULL);
            }
            f32 newVelocityX = mVelocity.x;
            f32 newVelocityZ = mVelocity.z;
            if (oldSpeedSq > 0.0f) mThrowGuide.scaleSpeed(__builtin_sqrtf((newVelocityX * newVelocityX + newVelocityZ * newVelocityZ) / oldSpeedSq));
        } else {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
        }
        f32 x44 = mVelocity.x;
        f32 y2 = mVelocity.y;
        f32 z3 = mVelocity.z;
        if (x44 * x44 + y2 * y2 + z3 * z3 < 0.0001f) {
            mStateMachine.change(cState_Wait);
            return;
        }
    }
    if (isMoveOver == 0) {
        f32 positionX = mPosition.x;
        f32 positionY = mPosition.y;
        f32 movedX = mStuckCheckPosition.x - positionX;
        f32 movedY = mStuckCheckPosition.y - positionY;
        f32 positionZ = mPosition.z;
        f32 movedZ = mStuckCheckPosition.z - positionZ;
        if (movedX * movedX + movedY * movedY + movedZ * movedZ >= 0.0001f) {
            mStuckCheckPosition.x = positionX;
            mStuckCheckPosition.y = positionY;
            mStuckCheckPosition.z = positionZ;
            mStuckTimer.mDuration = 0x1E;
            mStuckTimer.mRate = 0.033333335f;
            mStuckTimer.mTime = 0;
        } else {
            u32 time3 = mStuckTimer.mTime;
            if (time3 < mStuckTimer.mDuration) {
                mStuckTimer.mTime = (s32)time3 + 1;
            } else {
                mStateMachine.change(cState_Wait);
            }
        }
    }
    hasFallenOut = isFallenOut();
    if (hasFallenOut) mIsDead = true;
    return;
LE1:;
    mStateMachine.change(cState_Revival);
}

void ObjEyeBall::postCalc(s32 result)
{
    s16 links;
    f32 x;
    if (!mIsStandChecked) {
        if (isFlagOn(0)) {
            links = mLinks[0];
        } else {
            if (!isFlagOn(1)) goto L34;
            links = mLinks[3];
        }
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) {
                s32 actorId = ((Actor*)actorBase)->getActorId();
                if (actorId == cActorId_MojEyeStand) {
                    mPosition.x = field<f32>(actorBase, 0x3D0);
                    mPosition.y = field<f32>(actorBase, 0x3D4);
                    mPosition.z = field<f32>(actorBase, 0x3D8);
                    mPosition.y += 0.95f;
                    mStateMachine.change(cState_Idle);
                    mBallModel->mTiltBackRate = 0.0f;
                    updateModel();
                    ((MojEyeStand*)actorBase)->setUnlocked();
                }
            }
        }
    L34:;
        mIsStandChecked = true;
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && sPlayerMgr2->isChangingRoomNext() && mIsCarried) {
        u32 time = mEraseTimer.mTime;
        if (mEraseTimer.mDuration > time) {
            mEraseTimer.mTime = (s32)time + 1;
        } else {
            mIsDead = true;
        }
    }
    CarryObject::postCalc(result);
}

void ObjEyeBall::executeRevival()
{
    s32 isMoveOver;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    if (time < duration) {
        time = (s32)time + 1;
        isMoveOver = 0;
        mMoveTimer.mTime = time;
    } else {
        isMoveOver = 1;
    }
    f32 rate = (s32)duration == 0 || (s32)time == 0 ? 0.0f : (duration <= time ? 1.0f : (f32)(u32)time * mMoveTimer.mRate);
    f32 arc = rate * 2.0f - 1.0f;
    f32 x3 = mStuckCheckPosition.x;
    mPosition.x = x3 + (mGoalPosition.x - x3) * rate;
    f32 y = mStuckCheckPosition.y;
    f32 height = y + (mGoalPosition.y - y) * rate;
    mPosition.y = height;
    f32 z = mStuckCheckPosition.z;
    mPosition.z = z + (mGoalPosition.z - z) * rate;
    mPosition.y = height + (1.0f - arc * arc) * 5.0f;
    if (isMoveOver == 0) return;
    mStateMachine.change(cState_Wait);
}

void ObjEyeBall::enterIdle()
{
    mBallModel->setVisible(true);
    mShadow->setVisible(false);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    removeInteractCollider();
}

void ObjEyeBall::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mBallModel->setVisible(true);
    mShadow->setVisible(true);
}

void ObjEyeBall::updateScale()
{
    f32 scale = 1.0f;
    f32 scaleBits = 0.25f * (mPosition.y - mGroundY - 0.0f) / 2.0f + scale;
    if (scaleBits > 1.0f) scale = scaleBits;
    mHeightScale = scaleBits;
    mHeightScale = scale;
}

void ObjEyeBall::exitToEyeStand(s32 next)
{

}

void ObjEyeBall::enterToEyeStand()
{
    mBallModel->setVisible(true);
    mShadow->setVisible(true);
    mMoveTimer.mDuration = 0x28;
    mMoveTimer.mRate = 0.025f;
    mMoveTimer.mTime = 0;
    mStuckCheckPosition = mPosition;
    unk590 = 0.0f;
    mGroundY = sPlayerMgr->mPlayerPosition->y;
    sSoundMgr->playThrowSound(this, true);
}

void ObjEyeBall::onCarriedRoomLeave()
{
    mIsDead = true;
}

// Looks for a free stand near the ball, in the direction it is thrown.
bool ObjEyeBall::findEyeStand(sead::Vector3f* velocity)
{
    sead::Vector3f toStand;
    sead::Vector3f direction;
    ActorBase* eyeStand;
    f32 z;
    f32 x = velocity->x;
    f32 y = velocity->y;
    direction.z = velocity->z;
    direction.x = x;
    direction.y = y;
    direction.y = 0.0f;
    direction.normalize();
    if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** firstStand = sActorMgr2->findNextActor(cActorId_MojEyeStand, sActorMgr2->mTable.mActors);
        ActorBase** standEntry = firstStand;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        if (firstStand != end) {
            for (;;) {
                eyeStand = *standEntry;
                if (field<u8>(eyeStand, 0x41C) != 2) {
                    toStand.setSub(*(sead::Vector3f*)((u8*)eyeStand + 0x3D0), mPosition);
                    f32 toStandX = toStand.x;
                    f32 toStandY = toStand.y;
                    z = toStand.z;
                    if (toStandX * toStandX + toStandY * toStandY + z * z < 9.0f) {
                        toStand.normalize();
                        if (toStand.x * direction.x + toStand.y * direction.y + toStand.z * direction.z > sSinCosTable[130] + sSinCosTable[131] * 0.0f) break;
                    }
                }
                ActorBase** nextStand = sActorMgr2->findNextActor(cActorId_MojEyeStand, &standEntry[1]);
                standEntry = nextStand;
                if (nextStand == end) return false;
            }
            mGoalPosition.x = field<f32>(eyeStand, 0x3D0);
            f32 standY = field<f32>(eyeStand, 0x3D4);
            mGoalPosition.y = standY;
            mGoalPosition.z = field<f32>(eyeStand, 0x3D8);
            mGoalPosition.y = standY + 0.95f;
            mEyeStandId = eyeStand->mId;
            return true;
        }
    }
    return false;
}

bool ObjEyeBall::onMoveContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapPartsMove || actorId == cActorId_MojLargeRaft) actor->getMove(&mGroundMove, &mPosition);
        if (actorId != cActorId_MapFixed && actorId != cActorId_MapPartsFixed) mIsOnFixedFloor = false;
    }
    mContactNormal.setAdd(mContactNormal, contact->mNormal);
    return onContact(contact);
}

void ObjEyeBall::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

bool ObjEyeBall::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    s32 state;
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        if (findEyeStand(velocity)) {
            state = 3;
        } else {
            state = 2;
        }
        mStateMachine.change(state);
        isThrown = true;
    }
    return isThrown;
}

bool ObjEyeBall::onLift(s32 carrierId)
{
    bool isLifted = CarryObject::onLift(carrierId);
    if (isLifted) {
        mStateMachine.change(cState_Lifted);
        isLifted = true;
    }
    return isLifted;
}

void ObjEyeBall::executeHide()
{

}

void ObjEyeBall::executeIdle()
{

}

void ObjEyeBall::executeWait()
{
    sead::Vector3f shapeOffset;
    f32 x;
    f32 positionY;
    f32 z;
    updateShapes();
    updateScale();
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    mPosition.setAdd(mPosition, mGroundMove);
    shapeOffset.x = 0.0f;
    shapeOffset.y = 0.5f;
    shapeOffset.z = 0.0f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mGroundMove.x = 0.0f;
    mGroundMove.y = 0.0f;
    mGroundMove.z = 0.0f;
    mIsOnFixedFloor = true;
    if (moveAndCollide(&shapeOffset, 0xD9F, 0.5f) == 0) {
        if (!touchesLava() && !isInWater() && !touchesValley()) {
            u32 time = mFloorCheckTimer.mTime;
            if (time < mFloorCheckTimer.mDuration) {
                mFloorCheckTimer.mTime = (s32)time + 1;
                goto L3A;
            }
            mFloorCheckTimer.mDuration = 8;
            mFloorCheckTimer.mRate = 0.125f;
            mFloorCheckTimer.mTime = 0;
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind != cFloorKind_Valley && floorKind != cFloorKind_Water && floorKind != cFloorKind_Lava && floorKind != cFloorKind_None) goto L3A;
        }
        mStateMachine.change(cState_Revival);
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    positionY = mPosition.y - 1.1920929e-7f;
    mPosition.y = positionY;
    if (mIsOnFixedFloor == 1) {
        z = mPosition.z;
        mGoalPosition.x = mPosition.x;
        mGoalPosition.y = positionY;
        mGoalPosition.z = z;
    }
L3A:;
    if (isFallenOut()) mIsDead = true;
}

ObjEyeBall::ObjEyeBall(ActorParam* param)
    : CarryObject(param, true), mShadow(createShadow(0))
{
    s32 ownerId;
    f32 x;
    mBallModel = NULL;
    mStateMachine.mOwner = NULL;
    mMoveTimer.mTime = 0;
    mMoveTimer.mDuration = 0;
    mMoveTimer.mRate = 1.0f;
    mFloorCheckTimer.mTime = 0;
    mFloorCheckTimer.mDuration = 0;
    mFloorCheckTimer.mRate = 1.0f;
    mEraseTimer.mDuration = 0x14;
    mEraseTimer.mTime = 0;
    mEraseTimer.mRate = 1.0f;
    mStuckTimer.mTime = 0;
    mStuckTimer.mDuration = 0;
    mStuckTimer.mRate = 1.0f;
    mEyeStandId = 0;
    mGoalPosition = param->mPosition;
    mBaseScale = param->mScale;
    mContactNormal = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mGroundMove.z = sead::Vector3f::zero.z;
    mGroundMove.x = x5;
    mGroundMove.y = y;
    mGroundY = param->mPosition.y;
    mHalfHeight = 0.0f;
    mHeightScale = 1.0f;
    mHitShape = NULL;
    s32 v2 = data_006A1204;
    s32 v3 = data_006A1208;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v2;
    mMoveDelegate.mFunction[1] = v3;
    s32 v4 = data_006A120C;
    s32 v5 = data_006A1210;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mFunction[1] = v5;
    mHookShotId = 0;
    unk62C = 0;
    mIsStandChecked = false;
    mIsOnFixedFloor = false;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mBallModel = actorModel;
    mModel = actorModel;
    mThrowFrames = 0x11;
    mThrowStartRate = 1.6f;
    mThrowEndRate = 0.25f;
    mShadow->setVisible(true);
    createInteractShape(0);
    mHitShape = createShape(1);
    registerInteractCollider();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjEyeBall::enterWait, &ObjEyeBall::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjEyeBall::enterLifted, &ObjEyeBall::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjEyeBall::enterThrown, &ObjEyeBall::executeThrown, &ObjEyeBall::exitThrown);
    mStateMachine.registerState(cState_ToEyeStand, "cState_ToEyeStand", &ObjEyeBall::enterToEyeStand, &ObjEyeBall::executeToEyeStand, &ObjEyeBall::exitToEyeStand);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjEyeBall::enterHide, &ObjEyeBall::executeHide, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ObjEyeBall::enterIdle, &ObjEyeBall::executeIdle, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjEyeBall::enterCarry, &ObjEyeBall::executeCarry, NULL);
    mStateMachine.registerState(cState_Revival, "cState_Revival", &ObjEyeBall::enterRevival, &ObjEyeBall::executeRevival, &ObjEyeBall::exitRevival);
    s32 parentId = param->mParentId;
    if (parentId == 0) {
        mStateMachine.change(cState_Wait);
    } else {
        Actor* actor = sActorMgr->mTable.findById(parentId);
        if (actor) {
            mGoalPosition = actor->mPosition;
            mGoalPosition.y += 0.95f;
            mEyeStandId = actor->mId;
            mPosition = mGoalPosition;
            mStateMachine.change(cState_Idle);
        }
    }
    updateModel();
    CollisionShape* collisionShape = createShape(1);
    mHalfHeight = getShapeHalfSize(1, 1);
    ownerId = mId;
    initCollider(&mCollider, collisionShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    mCollider.mIsEnabled = false;
}

ObjEyeBall::~ObjEyeBall()
{

}

void Shadow::setVisible(bool isVisible)
{
    mVolume->setVisible(isVisible);
}

void Shadow::setScale(sead::Vector3f* scale)
{
    ShadowVolume* volume = mVolume;
    volume->mIsScaleChanged = true;
    multiplyComponents(&volume->mScale, scale, &mScale);
}

void ObjEyeBall::updateModel()
{
    f32 x;
    ActorModel* ballModel = mBallModel;
    ballModel->mFlags |= 0x40000000;
    makeMatrixY(&ballModel->mMatrix, mAngle, &mPosition);
    ActorModel* ballModel2 = mBallModel;
    f32 scale = mBaseScale.y * mHeightScale;
    ballModel2->mFlags |= 0x40000000;
    ballModel2->mScale.x = scale;
    ballModel2->mScale.y = scale;
    ballModel2->mScale.z = scale;
    mBallModel->updateMatrix();
    mShadow->setPosition(&mShadowPosition);
    mShadow->updateScale();
}

bool MojEyeStand::setUnlocked()
{
    s32 isChanged;
    if ((u8)mStateMachine.mState != cState_Wait) {
        isChanged = 0;
    } else {
        mStateMachine.change(cState_Unlocked);
        isChanged = 1;
    }
    return isChanged;
}

void ShadowVolume::setVisible(bool isVisible)
{
    s32 isVisible2 = mIsVisible;
    if (isVisible2 != isVisible) {
        s8 listKind = mListKind;
        sead::OffsetListHead* offsetListHead = &sShadowMgr->mVolumeLists[0];
        if (!isVisible) {
            if ((u32)listKind < 2) offsetListHead = &offsetListHead[listKind];
            ((sead::ListNode*)((u8*)this + offsetListHead->mOffset))->erase();
            isVisible2 = offsetListHead->mCount - 1;
        } else {
            if ((u32)listKind < 2) offsetListHead = &offsetListHead[listKind];
            offsetListHead->mStartEnd.insertFront((sead::ListNode*)((u8*)this + offsetListHead->mOffset));
            isVisible2 = offsetListHead->mCount + 1;
        }
        offsetListHead->mCount = isVisible2;
        mIsVisible = isVisible;
    }
}

void ThrowGuide::scaleSpeed(f32 rate)
{
    if (mState != 0) {
        f32 startSpeed = mStartSpeed * rate;
        f32 endSpeed = mEndSpeed * rate;
        mMode = 1;
        mState = 2;
        mStartSpeed = startSpeed;
        mEndSpeed = endSpeed;
    }
}

f32 ObjEyeBall::getCarrySpeedRate()
{
    return 0.5f;
}
