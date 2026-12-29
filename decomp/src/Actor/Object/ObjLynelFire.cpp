#include "Actor/Object/ObjLynelFire.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A1DCC;
extern s32 data_006A1DD0;
extern s32 data_006A1DD4;
extern s32 data_006A1DD8;
extern s32 data_006A1DDC;
extern s32 data_006A1DE0;
extern u8 data_006A1E04[];
extern s32 data_006A1E08;

bool ObjLynelFire::onMagicContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Rod || hitKind == cHitKind_Fire || hitKind == cHitKind_Ice || hitKind == cHitKind_Lantern) mIsDead = true;
    }
    return false;
}

bool ObjLynelFire::onHit(ContactInfo* contact)
{
    mHitInfo->add(mHitAttr, contact);
    return false;
}

void ObjLynelFire::enterMove()
{
    s32 b30[9];
    f32 speed;
    s32 lifeFrames;
    f32 lifeRate;
    new (b30) EventPlayerArg(getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(b30, 0x18) = 1;
    if (!mIsFromBoss) {
        mLifeTimer.mDuration = 0x1E;
        mLifeTimer.mRate = 0.033333335f;
        mLifeTimer.mTime = 0;
        speed = 0.15f;
        field<s32>(b30, 0x18) = 0;
    } else {
        speed = 0.3f;
        if ((u16)mArgs[1] == 1) {
            lifeFrames = 0x14;
            lifeRate = 0.05f;
        } else {
            lifeFrames = 8;
            lifeRate = 0.125f;
        }
        mLifeTimer.mDuration = lifeFrames;
        mLifeTimer.mRate = lifeRate;
        mLifeTimer.mTime = 0;
    }
    mSpeed = speed;
    field<s32>(b30, 0xC) = (s32)&mPosition;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b30, NULL);
}

// Damage 0 keeps the one of the hit data. Kind 0 comes from a Lynel, 1 and 2 from a boss: 1 lives for 20 frames, 2 for 8.
void ObjLynelFire::create(sead::Vector3f* position, s32 angle, s32* ownerId, s32 pitch, s16 damage, s16 kind)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjLynelFire);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleX = pitch;
    ((ActorParam*)param)->mAngleY = angle;
    s32 parentId = *ownerId;
    ((ActorParam*)param)->mArgs[0] = damage;
    ((ActorParam*)param)->mArgs[1] = kind;
    ((ActorParam*)param)->mParentId = parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjLynelFire::calc()
{
    Actor* lynel;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    makeVector(&mVelocity, mPitch, mAngle, mSpeed);
    mPosition.setAdd(mPosition, mVelocity);
    if (!mIsFromBoss) {
        mShape->mPosition = mPosition;
    } else {
        f32 x14 = mPosition.x;
        f32 z = mPosition.z;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 y = playerPosition->y;
        sead::Vector3f* shapePosition = &mShape->mPosition;
        shapePosition->x = x14;
        shapePosition->y = y;
        shapePosition->z = z;
    }
    mShape->update();
    if (!mIsFromBoss) {
        Actor* parent = sActorMgr->mTable.findById(mParentId);
        if (parent && sead::IsDerivedFrom<EnemyLynel>(parent)) {
            if (!mIsFromBoss) {
                lynel = sActorMgr->mTable.findById(mParentId);
                if (lynel) {
                    if (sead::IsDerivedFrom<EnemyLynel>(lynel)) goto L84;
                    lynel = NULL;
                    goto L84;
                }
            }
            lynel = NULL;
        L84:;
            if (field<u8>(lynel, 0x97B) != 0) setHitAttr(mCollider);
        }
    }
    checkHit(mShape, (ContactDelegate*)&mHitDelegate, 0x1800, NULL, NULL);
}

bool ObjLynelFire::onGuardContact(ContactInfo* contact)
{
    GuardContact* guardContact = mGuardContact;
    if (!guardContact) return (s32)guardContact;
    return guardContact->add(contact);
}

void ObjLynelFire::executeMove()
{
    sead::Vector3f offset;
    sead::Vector3f correction;
    f32 x;
    u32 time = mLifeTimer.mTime;
    if (time < mLifeTimer.mDuration) {
        mLifeTimer.mTime = (s32)time + 1;
        if (!mIsFromBoss) {
            Course course = sStageMgr->mLocation.mCourse;
            if ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) {
                correction = *&sead::Vector3f::zero;
                offset.x = 0.0f;
                offset.y = 0.3f;
                offset.z = 0.0f;
                if (moveAndCollide(&correction, &offset, 0xDDF, 0.3f) != 0) goto L26;
            }
        }
        GuardContact* guardContact = mGuardContact;
        if (!guardContact || guardContact->mActorId == 0) return;
    }
L26:;
    mIsDead = true;
}

ObjLynelFire::ObjLynelFire(ActorParam* param)
    : Actor(param)
{
    s32 b40[1];
    mHitInfo = new HitInfo();
    unk410 = 0;
    mGuardDelegate.mOwner = NULL;
    copy<2>((void*)mGuardDelegate.mFunction, (void*)data_006A1E04);
    s32 v2 = data_006A1DCC;
    s32 v3 = data_006A1DD0;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v2;
    mHitDelegate.mFunction[1] = v3;
    mShape = createShape(0);
    mMagicDelegate.mOwner = NULL;
    s32 v5 = (s32&)data_006A1E04;
    s32 v6 = data_006A1E08;
    mMagicDelegate.mFunction[0] = v5;
    mMagicDelegate.mFunction[1] = v6;
    mCollider = new Collider();
    mGuardContact = new GuardContact();
    mStateMachine.mOwner = NULL;
    mSpeed = 0.0f;
    mLifeTimer.mTime = 0;
    mLifeTimer.mDuration = 0;
    mLifeTimer.mRate = 1.0f;
    mPitch = 0;
    unk48C = 0;
    s32 isFromBoss = (u16)param->mArgs[1];
    if (isFromBoss != 0) isFromBoss = 1;
    mIsFromBoss = isFromBoss;
    mShape->mPosition = mPosition;
    mShape->update();
    mPitch = param->mAngleX;
    s32 v11 = data_006A1DD4;
    s32 v12 = data_006A1DD8;
    mGuardDelegate.mOwner = this;
    mGuardDelegate.mFunction[0] = v11;
    mGuardDelegate.mFunction[1] = v12;
    CollisionShape* shape = mShape;
    field<u16>(b40, 0x0) = 0x1A0;
    shape->mAttribute = 0x1A0;
    initCollider(mCollider, mShape, mHitAttr, &mParentId, mRoom, (ContactDelegate*)&mGuardDelegate, 0xFFFF);
    CollisionShape* shape2 = mShape;
    shape2->mFlags |= 0x60000;
    s32 v15 = data_006A1DDC;
    s32 v16 = data_006A1DE0;
    mMagicDelegate.mOwner = this;
    mMagicDelegate.mFunction[0] = v15;
    mMagicDelegate.mFunction[1] = v16;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Move, "cState_Move", &ObjLynelFire::enterMove, &ObjLynelFire::executeMove, NULL);
    if ((u16)param->mArgs[0] != 0) mCollider->mAttr.mDamage = (u16)param->mArgs[0];
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjLynelFire>::Exit* exit = mStateMachine.mExit;
        s32 v17 = field<s32>(exit, state * 8);
        if (v17 == 0) {
            s32 v18 = field<s32>(exit, state * 8 + 0x4);
            if ((v18 & 1) == 0 || v18 == 0) goto L108;
        }
        s32 v19 = field<s32>(exit, state * 8 + 0x4);
        s32 v20 = (s32)((u8*)mStateMachine.mOwner + (v19 >> 1));
        if ((v19 & 1) != 0) v17 = field<s32>(v17, field<s32>(v20, 0x0));
        ((void (*)(s32, s32))v17)(v20, 0);
    }
L108:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v23 = field<s32>(this, 0x460);
        vcall<void>(v23, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v23, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjLynelFire>::Enter* enter = mStateMachine.mEnter;
    s32 v28 = field<s32>(enter, state3 * 8);
    if (v28 == 0) {
        s32 v29 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v29 & 1) == 0 || v29 == 0) return;
    }
    s32 v30 = (state3 << 3) + 4;
    s32 v31 = field<s32>(enter, v30);
    s32 v32 = (s32)((u8*)mStateMachine.mOwner + (v31 >> 1));
    if ((v31 & 1) != 0) {
        v30 = field<s32>(v32, 0x0);
        v28 = field<s32>(v28, v30);
    }
    ((void (*)(s32, s32))v28)(v32, v30);
}

ObjLynelFire::~ObjLynelFire()
{

}
