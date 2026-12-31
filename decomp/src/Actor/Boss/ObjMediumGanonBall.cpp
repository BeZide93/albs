#include "Actor/Boss/ObjMediumGanonBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_006A2068;
extern f32 data_006A206C;
extern f32 data_006A2070;
extern f32 data_006A2074;

// The ball hit a wall: it breaks into five small ones that fly toward the middle of the arena, and the rally is over.
void EnemyMediumGanon::onBallBreak(ObjMediumGanonBall* ball)
{
    s32 childAngle[2];
    sead::Vector3f ballPosition;
    sead::Vector3f toCenter;
    ballPosition = ball->mPosition;
    toCenter.setSub(mWallRing.mCenter, ballPosition);
    s32 centerAngle = angleOf(toCenter);
    s32 i = 0;
    s32 v3 = i;
    s32 maxAngle = data_0070AD50;
    do {
        field<s32>(childAngle, 0x0) = v3;
        lerpAngle((s32*)childAngle, -maxAngle, maxAngle, (f32)i * 0.25f);
        s32 v7 = field<s32>(childAngle, 0x0) + centerAngle;
        field<s32>(childAngle, 0x0) = v7;
        spawnMediumGanonBallChild(ball, v7);
        i++;
    } while (i < 5);
    s8 state = mStateMachine.mState;
    if (state == 0xE || state == 0xF || state == 16) {
        mStateMachine.change(cState_WarpAway2nd);
        return;
    }
    if (state != 0x11 && state != 0x12) {
        if (state != 0x21) return;
        s8 prevState = mStateMachine.mPrevState;
        if (prevState != 0x11 && prevState != 0x12) return;
    }
    mIsDodging = true;
}

void ObjMediumGanonBall::calc()
{
    u32 time = mMoveSoundTimer.mTime;
    if (time < mMoveSoundTimer.mDuration) {
        mMoveSoundTimer.mTime = (s32)time + 1;
        if ((u8)mStateMachine.mState != cState_Parent) {
            SoundHandle sound;
            playSE2(sead::SafeString("SE_MediumGanonBall_MOVE"), &sound);
            if (sound.isAttached()) sound.setPitch_0025B824(0.9f + (f32)mRallyNum * 0.025f);
        }
    }
    mStateMachine.execute();
    mPosition.setAdd(mPosition, mVelocity);
    if ((u8)mStateMachine.mState == cState_Parent) sActorMgr->mTable.findById(mParentId);
    mShadow->setPosition(&mPosition);
    updateShapes();
    xlink::EventELink* event = mEffect.mEvent;
    if (event) {
        if ((u8)mStateMachine.mState == cState_Delete) return;
        if (!mHitsGanon) {
            if (event->mId == mEffect.mId) event->setPosition(&mPosition);
        } else if (event->mId == mEffect.mId) {
            event->setPositionAndScale(&mPosition, 1.2f);
        }
    }
    if ((u8)mStateMachine.mState == cState_MoveToPlayer && !checkHitInRoom(mSwordShape, (ContactDelegate*)&mSwordDelegate, 0x1F00, NULL, NULL) && !mIsPair) checkHitInRoom(mEarlySwingShape, (ContactDelegate*)&mEarlySwingDelegate, 0x1F00, NULL, NULL);
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 6 && moveAndCollide(&mCollisionOffset, 0xDDF, 0.5f) != 0 && (isOnWall() || (u8)mStateMachine.mState == cState_ReflectFail)) {
        Actor* ganon = sActorMgr->mTable.findById(mParentId);
        if (ganon) ((EnemyMediumGanon*)ganon)->onBallBreak(this);
        mStateMachine.change(cState_Delete);
    }
}

bool ObjMediumGanonBall::onAttackContact(ContactInfo* contact)
{
    if ((contact->mOtherFlags & 0x400000) == 0) {
        s32 otherId = contact->mOtherId;
        if (otherId != mParentId) {
            sActorMgr->mTable.findById(otherId);
            s32 playerId = sPlayerMgr->getPlayerId();
            HitAttr* queryAttr = contact->mQueryAttr;
            s32 isPlayer = contact->mOtherId == playerId ? 1 : 0;
            s32 v2 = queryAttr && (u16)queryAttr->mWeapon == 4 ? 1 : 0;
            sead::Vector3f* attackDirection = &mCollider->mAttr.mAttackDirection;
            if (isPlayer != 0) {
                if (v2 != 0 || mGuardTimer.mDuration > mGuardTimer.mTime) return false;
                bool isGuarded = sPlayerMgr->isGuarded(attackDirection, &contact->mPosition, mAttackShape->mFlags, NULL);
                if (isGuarded) {
                    mGuardTimer.mDuration = 5;
                    mGuardTimer.mRate = 0.2f;
                    mGuardTimer.mTime = 0;
                    mStateMachine.change(cState_ReflectFail);
                    return false;
                }
                s8 state = mStateMachine.mState;
                if (state == 2 || (contact->mOtherFlags & 0x400000) != 0) return false;
                if (state != 6) mStateMachine.change(cState_Delete);
            }
            return true;
        }
        if ((u8)mStateMachine.mState == cState_MoveToGanon && mHitsGanon) {
            mStateMachine.change(cState_HitGanon);
            return true;
        }
    }
    return false;
}

bool ObjMediumGanonBall::shoot()
{
    s32 hasShot;
    if ((u8)mStateMachine.mState != cState_Parent) {
        hasShot = 0;
    } else {
        playSE(sead::SafeString("SE_MediumGanonBall_SHOT"), NULL);
        mStateMachine.change(cState_MoveToPlayer);
        hasShot = 1;
    }
    return hasShot;
}

void ObjMediumGanonBall::executeIdle()
{

}

void ObjMediumGanonBall::updateShapes()
{
    s32 b28[8];
    f32 x;
    copy<3>(b28, &mPosition);
    if ((u8)mStateMachine.mState == cState_MoveToPlayer) {
        x = (f32)mLevel;
        if (x > 3.0f) x = 3.0f;
        f32 x2 = data_006A206C;
        f32 x3 = data_006A2070;
        f32 x4 = data_006A2074;
        field<f32>(b28, 0x10) = data_006A2068;
        field<f32>(b28, 0x14) = x2;
        field<f32>(b28, 0x18) = x3;
        field<f32>(b28, 0x1C) = x4;
        ((sead::Vector3f*)b28)->setMulAdd(-field<f32>(b28, toInt(x) * 4 + 0x10), mVelocity, *(sead::Vector3f*)b28);
    }
    CollisionShape* attackShape = mAttackShape;
    attackShape->mPosition.x = field<f32>(b28, 0x0);
    attackShape->mPosition.y = field<f32>(b28, 0x4);
    attackShape->mPosition.z = field<f32>(b28, 0x8);
    mAttackShape->update();
    CollisionShape* swordShape = mSwordShape;
    swordShape->mPosition = mPosition;
    mSwordShape->update();
    CollisionShape* earlySwingShape = mEarlySwingShape;
    earlySwingShape->mPosition = mPosition;
    CollisionShape* earlySwingShape2 = mEarlySwingShape;
    field<f32>(earlySwingShape2, 0x64) = 2.0f;
    field<f32>(earlySwingShape2, 0x60) = 4.0f;
    field<f32>(earlySwingShape2, 0x58) = 4.0f;
    mEarlySwingShape->update();
    if (!mCanReflect) {
        u32 time = mEarlySwingTimer.mTime;
        if (time < mEarlySwingTimer.mDuration) mEarlySwingTimer.mTime = (s32)time + 1;
    }
}

static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

ObjMediumGanonBall::ObjMediumGanonBall(ActorParam* param)
    : Actor(param),
      mShadow(createShadow(0)),
      mSwordDelegate(this, &ObjMediumGanonBall::onSwordContact),
      mEarlySwingDelegate(this, &ObjMediumGanonBall::onEarlySwing),
      mAttackDelegate(this, &ObjMediumGanonBall::onAttackContact),
      mAcceleration(sead::Vector3f::zero),
      mMoveStart(sead::Vector3f::zero),
      mRallyNum(0),
      mLevel((u16)mArgs[2] == 1 ? 3 : mArgs[0]),
      mColorLevel(0),
      mHitChance(0),
      mCanReflect(true),
      mHitsGanon(false),
      mIsPair((u16)mArgs[2] == 1),
      mIsConstructing(true),
      mSpeed(0.0f),
      mSpeedTimer(0, 1.0f),
      mGuardTimer(0, 1.0f),
      unk49C(0xFFFF, 1.0f / 65535.0f),
      mEarlySwingTimer(0, 1.0f),
      unk4B4(0, 1.0f),
      mMoveSoundTimer(20, 1.0f)
{
    mEffect.mEvent = NULL;
    set(&mCollisionOffset, 0.0f, 0.5f, 0.0f);
    mColor.r = 0.4f;
    mColor.g = 0.2f;
    mColor.b = 0.8f;
    mColor.a = 1.0f;

    if ((u8)mStateMachine.mState == cState_Parent) sActorMgr->mTable.findById(mParentId);
    mShadow->setPosition(&mPosition);

    mAttackShape = createShape(0);
    mAttackShape->mFlags |= 0x70008;
    mSwordShape = createShape(0);
    mCollider = new Collider();
    mEarlySwingShape = createShape(1);
    mEarlySwingShape->mFlags |= 0x70;
    updateShapes();
    s32 ownerId = mId;
    initCollider(mCollider, mAttackShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(cState_Parent, "cState_Parent", &ObjMediumGanonBall::enterParent, &ObjMediumGanonBall::executeParent, NULL);
    mStateMachine.registerState(cState_MoveToPlayer, "cState_MoveToPlayer", &ObjMediumGanonBall::enterMoveToPlayer, &ObjMediumGanonBall::executeMoveToPlayer, NULL);
    mStateMachine.registerState(cState_MoveToGanon, "cState_MoveToGanon", &ObjMediumGanonBall::enterMoveToGanon, &ObjMediumGanonBall::executeMoveToGanon, NULL);
    mStateMachine.registerState(cState_ReflectFail, "cState_ReflectFail", &ObjMediumGanonBall::enterReflectFail, &ObjMediumGanonBall::executeReflectFail, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ObjMediumGanonBall::enterIdle, &ObjMediumGanonBall::executeIdle, &ObjMediumGanonBall::exitIdle);
    mStateMachine.registerState(cState_HitGanon, "cState_HitGanon", &ObjMediumGanonBall::enterHitGanon, &ObjMediumGanonBall::executeHitGanon, &ObjMediumGanonBall::exitHitGanon);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjMediumGanonBall::enterDelete, &ObjMediumGanonBall::executeDelete, &ObjMediumGanonBall::exitDelete);
    mStateMachine.change(cState_Parent);

    EnemyMediumGanon* ganon = (EnemyMediumGanon*)sActorMgr->mTable.findById(mParentId);
    if (ganon != NULL) {
        s32 index = mArgs[1];
        if (index == 0) {
            ganon->mBallIds[0] = mId;
        } else if (index == 1) {
            ganon->mBallIds[1] = mId;
        }
    }
    if ((u8)mStateMachine.mState == cState_Parent) sActorMgr->mTable.findById(mParentId);
    mShadow->setPosition(&mPosition);
    mIsConstructing = false;
}

ObjMediumGanonBall::~ObjMediumGanonBall()
{

}

void spawnMediumGanonBallChild(ObjMediumGanonBall* ball, s32 angle)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonBallChild);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition = ball->mPosition;
    ((ActorParam*)param)->mPosition.setMulAdd(2.0f, ball->mVelocity, ((ActorParam*)param)->mPosition);
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mParentId = ball->mId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}
