#include "Actor/Object/ObjEnemyFireBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern u8 data_006A115C[];
extern s32 data_006A1164;
extern s32 data_006A1168;
extern s32 data_006A116C;
extern s32 data_006A1170;
extern s32 data_006A1174;
extern s32 data_006A1178;
extern s32 data_006A11BC;
extern s32 data_006A11C0;

// Fire, ice, the rods and the lantern destroy it.
bool ObjEnemyFireBall::onHit(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState != cState_Delete) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind == cHitKind_Rod || hitKind == cHitKind_Fire || hitKind == cHitKind_Ice || hitKind == cHitKind_Lantern) mStateMachine.change(cState_Delete);
        }
    }
    return false;
}

void ObjEnemyFireBall::executeDelete()
{

}

void ObjEnemyFireBall::exitShot(s32 next)
{

}

void ObjEnemyFireBall::enterShot()
{
    EnemyShotKind kind = mKind;
    f32 speed = 0.17f;
    EnemyShotKind v = kind;
    s32 v2 = 1;
    if (v != v2) {
        v = kind;
        v2 = 2;
    }
    if (v == v2 || kind == cEnemyShotKind_WizIceBall || kind == cEnemyShotKind_MedusaFireBall) speed = 0.085f;
    makeVector(&mVelocity, mAngleX, mAngle, speed);
    mCollider->mIsEnabled = false;
    mTimer.mDuration = 0x12C;
    mTimer.mRate = 0.0033333334f;
    mTimer.mTime = 0;
    switch (mKind) {
    case cEnemyShotKind_FireBall: case cEnemyShotKind_WizFireBall: case cEnemyShotKind_MedusaFireBall:
        playSE(sead::SafeString("SE_EnemyFireBall_SHOT"), NULL);
        break;
    case cEnemyShotKind_MedusaBall: case cEnemyShotKind_WizIceBall:
        playSE(sead::SafeString("SE_EnemyIceBall_SHOT"), NULL);
        return;
    default:
        break;
    }
}

void ObjEnemyFireBall::exitDelete(s32 next)
{

}

void ObjEnemyFireBall::enterDelete()
{
    mCollider->mIsEnabled = false;
    mIsDead = true;
    switch (mKind) {
    case cEnemyShotKind_FireBall: case cEnemyShotKind_WizFireBall: case cEnemyShotKind_MedusaFireBall:
        playSE(sead::SafeString("SE_EnemyFireBall_DISAPPEAR"), NULL);
        break;
    case cEnemyShotKind_MedusaBall: case cEnemyShotKind_WizIceBall:
        playSE(sead::SafeString("SE_EnemyIceBall_DISAPPEAR"), NULL);
        return;
    default:
        break;
    }
}

void createEnemyShot(sead::Vector3f* position, s32 angle, s32* parentId, EnemyShotKind kind, s32 angleX)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(sEnemyShotActorIds[kind]);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mAngleX = angleX;
    s32 parentId2 = *parentId;
    ((ActorParam*)param)->mArgs[0] = kind;
    ((ActorParam*)param)->mParentId = parentId2;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjEnemyFireBall::onMoveContact(ContactInfo* contact)
{
    u16 attribute = contact->mAttribute;
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    if ((attribute & 0x1F) == 6) {
        if (material != 0xF && material != 0x18) return false;
    } else if (material == 0x11 || material == 0x12 || material == 0x13) {
        return false;
    }
    if (mKind != cEnemyShotKind_FireBall) {
        s32 materialAgain = (u32)(field<s32>(contact, 0x20) & 0x7E0) >> 5;
        if (materialAgain == 0x11) return false;
        if (materialAgain > 0x11) {
            if (materialAgain == 0x12 || materialAgain == 0x13 || materialAgain == 0x14) return false;
        } else if (materialAgain != 0 && (materialAgain == 0xC || materialAgain == 0xE || materialAgain == 16)) {
            return false;
        }
    }
    return onContact(contact);
}

void ObjEnemyFireBall::calc()
{
    s32 angles[3];
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    checkHit(mShape, (ContactDelegate*)&mHitDelegate, 0x1800, NULL, NULL);
    s32 angle = mAngle;
    angles[0] = 0;
    angles[1] = angle;
    angles[2] = 0;
    makeMatrixXYZ(&mMatrix, (s32*)angles, &mPosition);
}

bool ObjEnemyFireBall::onAttackContact(ContactInfo* contact)
{
    GuardContact* guardContact = mGuardContact;
    if (guardContact) {
        if (contact->mOtherId != mParentId) {
            mStateMachine.change(cState_Delete);
            return mGuardContact->add(contact);
        }
        guardContact = NULL;
    }
    return (s32)guardContact;
}

void ObjEnemyFireBall::executeShot()
{
    s32 iceSoundName[2];
    s32 fireSoundName[2];
    sead::Vector3f offset;
    sead::Vector3f movedPosition;
    sead::Matrix33f rotation;
    u32 time2;
    EnemyShotKind kind2;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) {
        time2 = (s32)time + 1;
        mTimer.mTime = time2;
    } else {
        time2 = mTimer.mTime;
    }
    if (time2 < duration) {
        Collider* collider = mCollider;
        if (collider && !collider->mIsEnabled) {
            f32 distanceX = mPosition.x - mStartPosition.x;
            EnemyShotKind kind = mKind;
            f32 distanceZ = mPosition.z - mStartPosition.z;
            EnemyShotKind v = kind;
            s32 v2 = 1;
            if (v != v2) {
                v = kind;
                v2 = 4;
            }
            f32 safeDistance = v == v2 ? 0.7f : 1.4f;
            if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) > safeDistance) collider->mIsEnabled = true;
        }
        GuardContact* guardContact = mGuardContact;
        if (guardContact && guardContact->mActorId != 0) {
            s32 playerId = sPlayerMgr->getPlayerId();
            if (guardContact->mActorId != playerId) goto L58;
        }
        mPosition.setAdd(mPosition, mVelocity);
        movedPosition = *&sead::Vector3f::zero;
        offset.x = 0.0f;
        offset.y = 0.5f;
        offset.z = 0.0f;
        s32 hitWall = moveAndCollide(&movedPosition, &offset, 0xDDF, 0.3f);
        if (hitWall == 0) {
            CollisionShape* shape = mShape;
            shape->mPosition = mPosition;
            mShape->update();
            makeRotationXYZ(&rotation, 0, mAngle, 0);
            mShadow->setPosition(&mPosition);
            mShadow->setRotation(&rotation);
            kind2 = (EnemyShotKind)7297416;
            switch (mKind) {
            case cEnemyShotKind_FireBall: case cEnemyShotKind_WizFireBall: case cEnemyShotKind_MedusaFireBall:
                field<s32>(((sead::SafeString*)fireSoundName), 0x0) = kind2;
                ((sead::SafeString*)fireSoundName)->mStringTop = "SE_EnemyFireBall_FLY";
                playSE2((*(sead::SafeString*)fireSoundName), NULL);
                return;
            case cEnemyShotKind_MedusaBall: case cEnemyShotKind_WizIceBall:
                field<s32>(((sead::SafeString*)iceSoundName), 0x0) = kind2;
                ((sead::SafeString*)iceSoundName)->mStringTop = "SE_EnemyIceBall_FLY";
                playSE2((*(sead::SafeString*)iceSoundName), NULL);
                return;
            default:
                return;
            }
        } else {
            kind2 = mKind;
            if (kind2 == cEnemyShotKind_MedusaBall || kind2 == cEnemyShotKind_MedusaFireBall) {
                f32 hitDistanceX = mPosition.x - mStartPosition.x;
                f32 hitDistanceZ = mPosition.z - mStartPosition.z;
                if (!(__builtin_sqrtf(hitDistanceX * hitDistanceX + hitDistanceZ * hitDistanceZ) > 1.4f)) return;
            }
        }
    }
L58:;
    mStateMachine.change(cState_Delete);
}

ObjEnemyFireBall::ObjEnemyFireBall(ActorParam* param)
    : Actor(param)
{
    s32 b8c[9];
    s32 eventPlayerArg[9];
    s32 ownerId[8];
    s32 angles[6];
    f32 x;
    mStateMachine.mOwner = NULL;
    mShape = createShape(0);
    mCollider = new Collider();
    mShadow = createShadow(0);
    unk43C = 0;
    copy<2>((void*)mMoveDelegate.mFunction, (void*)data_006A115C);
    mMoveDelegate.mOwner = this;
    mAttackDelegate.mOwner = NULL;
    s32 v4 = data_006A11BC;
    s32 v5 = data_006A11C0;
    mAttackDelegate.mFunction[0] = v4;
    mAttackDelegate.mFunction[1] = v5;
    mHitDelegate.mOwner = NULL;
    s32 v6 = data_006A11C0;
    s32 v7 = data_006A11BC;
    mHitDelegate.mFunction[0] = v7;
    mHitDelegate.mFunction[1] = v6;
    mGuardContact = new GuardContact();
    mRadius = 1.0f;
    mKind = cEnemyShotKind_FireBall;
    f32 x17 = sead::Vector3f::ones.x;
    f32 vector3f = flt((s32)data_007A9258);
    mScale.z = flt((s32)data_007A925C);
    mScale.x = x17;
    mScale.y = vector3f;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mAngleX = 0;
    mShadow->setVisible(true);
    f32 kindArg = (f32)param->mArgs[0];
    if (kindArg < 0.0f) {
        kindArg = 0.0f;
    } else if (kindArg > 4.0f) {
        kindArg = 4.0f;
    }
    mKind = (EnemyShotKind)toInt(kindArg);
    mAngleX = param->mAngleX;
    s32 v11 = data_006A1164;
    s32 v12 = data_006A1168;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v11;
    mMoveDelegate.mFunction[1] = v12;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    s32 v13 = data_006A116C;
    s32 v14 = data_006A1170;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v13;
    mAttackDelegate.mFunction[1] = v14;
    CollisionShape* shape = mShape;
    s32 v15 = (mKind & 1) == 0 ? 0x1A0 : 0x120;
    field<u16>(b8c, 0x4) = v15;
    shape->mAttribute = v15;
    field<s32>(ownerId, 0x0) = mId;
    s16 room = param->mRoom;
    field<s32>(b8c, 0x4) = 0xFFFF;
    field<s32>(b8c, 0x0) = (s32)&mAttackDelegate;
    initCollider(mCollider, mShape, mHitAttr, (s32*)ownerId, room, (ContactDelegate*)field<s32>(b8c, 0x0), field<s32>(b8c, 0x4));
    sead::Vector3f* vector3f2 = &mCollider->mAttr.mAttackDirection;
    makeVector(vector3f2, mAngle, 1.0f);
    vector3f2->y = 0.0f;
    CollisionShape* shape2 = mShape;
    shape2->mFlags |= 0x60000;
    mCollider->mIsEnabled = false;
    mRadius = getShapeHalfSize(0, 1);
    s32 v20 = data_006A1174;
    s32 v21 = data_006A1178;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v20;
    mHitDelegate.mFunction[1] = v21;
    field<s32>(b8c, 0x10) = (s32)&mStateMachine;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Shot, "cState_Shot", &ObjEnemyFireBall::enterShot, &ObjEnemyFireBall::executeShot, &ObjEnemyFireBall::exitShot);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjEnemyFireBall::enterDelete, &ObjEnemyFireBall::executeDelete, &ObjEnemyFireBall::exitDelete);
    f32 x24 = sead::Vector3f::ones.x;
    f32 vector3f3 = flt((s32)data_007A9258);
    mScale.z = flt((s32)data_007A925C);
    mScale.x = x24;
    mScale.y = vector3f3;
    s32 angle = mAngle;
    angles[0] = 0;
    angles[1] = angle;
    angles[2] = 0;
    makeMatrixXYZ(&mMatrix, (s32*)angles, &mPosition);
    new (eventPlayerArg) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventPlayerArg, NULL);
    ((StateMachine<ObjEnemyFireBall>*)field<s32>(b8c, 0x10))->change(cState_Shot);
    if (mKind == cEnemyShotKind_MedusaFireBall) mCollider->mAttr.mDamage = 4;
    CollisionShape* shape3 = mShape;
    shape3->mPosition = mPosition;
    mShape->update();
    makeRotationXYZ((sead::Matrix33f*)b8c, 0, mAngle, 0);
    mShadow->setPosition(&mPosition);
    mShadow->setRotation((sead::Matrix33f*)b8c);
}
