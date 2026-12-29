#include "Actor/Enemy/EnemySoldier.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierBase2.hpp"
#include "Actor/Enemy/EnemySoldierSpeeds.hpp"
#include "Actor/Enemy/EnemySoldierStateBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/SoldierBaseState.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

bool ObjHookShot::letGoOfEnemy()
{
    f32 sin;
    f32 cos;
    s32 v;
    f32 x;
    if ((u8)mStateMachine.mState != cState_HookedEnemy) {
        v = 0;
    } else {
        sinCos(&sin, &cos, mAngle);
        f32 speed = mIsLv2 ? 0.7f : 0.4f;
        f32 x6 = cos * speed;
        mVelocity.x = sin * speed;
        mVelocity.y = 0.0f;
        mVelocity.z = x6;
        mStateMachine.change(cState_Return);
        v = 1;
        mIsReturning = v;
    }
    return v;
}

bool ObjHookShot::startHookedEnemy(s32 enemyId)
{
    if (enemyId == mHookedEnemyId) {
        Actor* enemy = sActorMgr->mTable.findById(enemyId);
        EnemySoldier* enemySoldier = sead::DynamicCast<EnemySoldier>(enemy);
        if (enemySoldier) {
            mStateMachine.change(cState_HookedEnemy);
            return true;
        }
    }
    return false;
}

// The shield flies to the one who pulled it off with the hookshot.
void EnemySoldier::dropShield()
{
    s32 param[177];
    f32 x;
    mHasShield = false;
    ActorModel* shieldModel = mShield->mModel;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMoriblinShield);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = shieldModel->mMatrix.m[0][3];
    ((ActorParam*)param)->mPosition.y = shieldModel->mMatrix.m[1][3];
    ((ActorParam*)param)->mPosition.z = shieldModel->mMatrix.m[2][3];
    ((ActorParam*)param)->mArgs[1] = 1;
    s32 actorId = getActorId();
    ((ActorParam*)param)->mArgs[2] = actorId == cActorId_EnemySoldierGreat ? 1 : 0;
    ((ActorParam*)param)->mParentId = mShieldHookShotId;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    if (actorBase) {
        copyMatrix((sead::Matrix34f*)((u8*)actorBase + 0x438), &shieldModel->mMatrix);
        ((Actor*)actorBase)->playSE(sead::SafeString("SE_MoriblinShield_STOLEN"), NULL);
        playSE(sead::SafeString("SE_Moriblin_SHOCK"), NULL);
    }
    mShield->hide();
}

void EnemySoldier::executeCharge()
{
    s32 angleToPlayer;
    s32 b24;
    if (mIsDashAnim && isAnimEnd()) {
        setAnim(2, -1, false);
        mIsDashAnim = false;
    }
    s32 waitFrames = mWaitFrames;
    if (waitFrames != 0 && waitFrames == 1) mSpeed = mSpeeds->mChargeSpeed;
    bool turnsFast = mTurnsFast;
    angleToPlayer = 0;
    s32 turnStep = turnsFast ? 0x4444440 : 0x1B4E81A;
    s32 sight = checkPlayer(&angleToPlayer);
    if (sight == 1) {
        searchPlayer();
        return;
    }
    if (sight == 2) {
        mStateMachine.change(2);
        return;
    }
    s32 angleToPlayer2 = angleToPlayer;
    f32 slowRate = 0.0f;
    f32 speed = mSpeed;
    if ((u32)angleToPlayer2 >= 0x40000000) {
        speed = slowRate;
        if ((mContactFlags.mFlags & 0x78) != 0) goto L4A;
    } else if ((u32)angleToPlayer2 < 0x20000000) {
        mTurnsFast = false;
        if ((mContactFlags.mFlags & 0x78) != 0) goto L4A;
    } else {
        if (!((f32)(u32)angleToPlayer2 <= 536870912.0f)) slowRate = (f32)(u32)angleToPlayer2 >= 1073741824.0f ? 1.0f : 1.0f * ((f32)(u32)angleToPlayer2 - 536870912.0f) / 536870912.0f + slowRate;
        speed = (1.0f - slowRate) * speed;
        if ((mContactFlags.mFlags & 0x78) != 0) goto L4A;
    }
    walkToward(Actor::getPlayerPosition(), turnStep, speed);
    mLostFrames = 0;
    return;
L4A:;
    walkToward(Actor::getPlayerPosition(), turnStep, speed);
    s32 wallAngle = angleOf(mHitWallNormal);
    b24 = mAngle - wallAngle;
    s32 turn = absAngle(&b24);
    if ((u32)turn > 0x78E38E38) mStateMachine.change(cState_AvoidWall);
}

void EnemySoldier::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

bool EnemySoldier::checkShieldHit()
{
    sead::Vector3f center;
    HitQuery query;
    f32 y;
    f32 x;
    CollisionShape* shieldShape = mShieldShape;
    if (shieldShape) {
        if (mLife <= 0 || (u8)mStateMachine.mState == 5) {
            shieldShape = NULL;
        } else {
            mIsShieldHit = false;
            mIsShieldChecked = true;
            mShieldHitKind = 0x1F;
            shieldShape = (CollisionShape*)mHasShield;
            if (shieldShape) {
                s32 actorId = getActorId();
                if (actorId != cActorId_EnemySoldierGreat) {
                    x = sEnemySoldierShieldOffset.x;
                    f32 safeString = flt((s32)data_0074B5E8);
                    center.z = data_0074B5EC;
                    center.x = x;
                    center.y = safeString;
                } else {
                    f32 x2 = sEnemySoldierGreatShieldOffset.x;
                    y = sEnemySoldierGreatShieldOffset.y;
                    center.z = sEnemySoldierGreatShieldOffset.z;
                    center.x = x2;
                    center.y = y;
                }
                rotateY(&center, mAngle);
                s32 tilt = mTilt;
                f32* p = &sSinCosTable[((u32)tilt >> 0x18) * 4];
                center.z = center.z - (*p + p[1] * ((f32)(u32)(tilt & 0xFFFFFF) * 5.9604645e-8f)) * 0.5f;
                center.setAdd(center, mPosition);
                CollisionShape* shieldShape2 = mShieldShape;
                shieldShape2->mPosition = center;
                mShieldShape->update();
                query.mRoom = -1;
                query.mCorrection = NULL;
                query.mOwnerId = 0;
                query.mCodeMask = 0xFF;
                query.mHitAttr = NULL;
                query.mShape = NULL;
                query.mContactDelegate = (ContactDelegate*)&mShieldDelegate;
                query.mFilterDelegate = (ContactDelegate*)&mShieldFilterDelegate;
                query.unk20 = 0;
                query.mShape = mShieldShape;
                query.mOwnerId = mId;
                query.mCodeMask = 1;
                query.mHitAttr = mShieldHitAttr;
                bool hasHit = sCollisionMgr->checkHitInRoom(&query, 0x160A);
                if (hasHit) hasHit = true;
                return hasHit;
            }
        }
    }
    return (s32)shieldShape;
}

void EnemySoldier::exitShieldHook(s32 next)
{
    if (next != 4) return;
    dropShield();
    Actor* actor = sActorMgr->mTable.findById(mShieldHookShotId);
    ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
    if (!objHookShot) return;
    objHookShot->letGoOfEnemy();
}

void EnemySoldier::enterShieldHook()
{
    f32 x;
    setAnim(0xE, 0, false);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Actor* actor = sActorMgr->mTable.findById(mShieldHookShotId);
    ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
    if (!objHookShot || !objHookShot->startHookedEnemy(mId)) mStateMachine.change(cState_Charge);
}

void EnemySoldier::onReactionEnd()
{
    f32 x;
    setKnockBackTurn(0, 0x7FFF);
    s32 prevState = (u8)mReaction->mStateMachine.mPrevState;
    if (mIsAlert) {
        mStateMachine.change(cState_Charge);
        if (prevState == 0x1E || (u32)(prevState - 0xE) <= 3 || prevState == 3) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mSpeed = 0.0f;
            mWaitFrames = 0x14;
        }
        return;
    }
    if (prevState != 0x16) {
        if (prevState > 0x16) {
            if (prevState == 0x17 || prevState == 0x18) goto L2D;
        } else if (prevState == 0 || prevState == 0x15) {
            goto L2D;
        }
        mIsAlert = true;
        mStateMachine.change(cState_Charge);
        mLostFrames = 0x1E;
        return;
    }
L2D:;
    mStateMachine.change(2);
}

void EnemySoldier::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemySoldierStateBase::onReactionStart(reaction, damage);
    if (!mHasGuarded) return;
    setKnockBackTurn(-1, 0x7FFF);
    func_004FB134();
    mHasGuarded = false;
    if (mHasShield) {
        setAnim(0xE, 0, false);
    } else {
        setAnim(0xD, 0, false);
    }
    if (reaction != cRT_SmallKnockBack) return;
    switch (mShieldHitKind) {
    case 5: sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f); break;
    case 8: sPlayerMgr->startHammerRecoil(&mPosition, 0.3f); break;
    case 14: sPlayerMgr->startNetRecoil(&mPosition, 0.3f); break;
    }
}

EnemyReactionKind EnemySoldier::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mStateMachine.mState == 11) return cRT_None;        // caught by the Hookshot
    return EnemySoldierStateBase::selectReaction(reaction, damage);
}

// How far it leans at this angle.
static f32 getLean(f32 rate, s32 angle)
{
    f32 distance = (f32)angle;
    if (!(distance > 0.0f)) distance = -distance;
    return (0.0f - rate) * (distance - 0.0f) / 2147483648.0f + rate;
}

static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static void initQuery(HitQuery* query)
{
    query->mCorrection = NULL;
    query->mFilterDelegate = NULL;
    query->mRoom = -1;
    query->mOwnerId = 0;
    query->mCodeMask = 0xFF;
    query->mHitAttr = NULL;
    query->mShape = NULL;
    query->unk20 = 0;
}

void EnemySoldier::calc()
{
    mIsShieldChecked = false;
    if (mIsUpdated) {
        const f32 degrees30 = 357913952.0f;
        f32 tiltFrontRate = mModel->mTiltFrontRate;
        f32 lean = getLean(mModel->mTiltBackRate, mAngle);
        if (mAngle >= 0) {
            mTilt = (s32)(lean * degrees30 * tiltFrontRate);
        } else {
            mTilt = (s32)(lean * degrees30 * lean * lean * tiltFrontRate);
        }
    }
    EnemySoldierStateBase::calc();
    mShieldHit->clear();
    if (!mIsUpdated) return;

    bool isHit = false;
    if (mWeapon != NULL) {
        mWeapon->update(NULL, NULL, NULL);
        if (mStateMachine.mState == 9 || mStateMachine.mState == 10) {        // it charges or goes around a wall
            sead::Vector3f position = mWeaponOffset;
            rotateY(&position, mAngle);
            position.z -= sinOf(mTilt) * 0.8f;
            position.setAdd(position, mPosition);
            mGuardShape->mPosition = position;
            mGuardShape->update();

            HitQuery query;
            initQuery(&query);
            query.mContactDelegate = (ContactDelegate*)&mSwordDelegate;
            query.mShape = mGuardShape;
            query.mOwnerId = mId;
            query.mCodeMask = 1;
            mShieldHitKind = 0x1F;
            if (getActorId() != cActorId_EnemySoldierDagger && sCollisionMgr->checkHitInRoom(&query, 0x200)) {
                isHit = true;
                mHasGuarded = true;
                if (mShieldHitAttr != NULL) {
                    startReaction(cRT_SmallKnockBack);
                } else {
                    startReaction(cRT_AttackBack);
                }
            }
        }
    }
    if (mShield != NULL) mShield->update(NULL, NULL, NULL);
    if (!mIsShieldChecked && !isHit && checkShieldHit()) {
        mHasGuarded = true;
        startReaction(cRT_SmallKnockBack);
    }
}

static CollisionShape* createSphere()
{
    s32 type = cCollisionShapeType_Sphere;
    return createCollisionShape(&type);
}

static void setSphere(CollisionShape* shape, const sead::Vector3f& position, f32 radius)
{
    shape->mPosition = position;
    ((CollisionShapeSphere*)shape)->mRadius = radius;
}

EnemySoldier::EnemySoldier(ActorParam* param)
    : EnemySoldierStateBase(param, 12, this),
      mWeapon(NULL),
      mShield(NULL),
      mWeaponCollider(NULL),
      mWeaponShape(NULL),
      mGuardShape(NULL),
      mShieldShape(NULL),
      mSpeeds(NULL),
      mWeaponHitAttr(NULL),
      mShieldHitAttr(NULL),
      mBodyHitDelegate(this, &EnemySoldier::onHit),
      mWeaponDelegate(this, &EnemySoldier::onWeaponContact),
      mSwordDelegate(this, &EnemySoldier::onSwordContact),
      mShieldDelegate(this, &EnemySoldier::onShieldContact),
      mShieldFilterDelegate(this, &EnemySoldier::filterShieldContact),
      mShieldHit(new HitInfo()),
      mShieldHookShotId(0),
      mLostFrames(0),
      mAvoidSide(0),
      mTilt(0),
      mWallAngle(0),
      mIsDashAnim(false),
      mIsShieldChecked(false),
      mHasGuarded(false),
      mIsShieldHit(false),
      mHasShield(false)
{
    mWeaponOffset.x = 0.0f;
    mWeaponOffset.y = 0.0f;
    mWeaponOffset.z = 0.0f;

    sead::FixedSafeString<24> shieldName;
    sead::FixedSafeString<24> modelName;
    sead::FixedSafeString<24> weaponName;
    copyText_00689894(&shieldName, "Heishi_shield", -1);
    copyText_00689894(&modelName, "Heishi", -1);
    s32 id = getActorId();
    s32 animNum = 15;
    s32 kind;    // of the speeds
    mAppearAnim = 14;
    if (id == cActorId_EnemySoldierDagger) {
        copyText_00689894(&weaponName, "Heishi_dagger", -1);
        kind = 2;
    } else if (id == cActorId_EnemyTarosBlue || id == cActorId_EnemyTarosRed) {
        mAppearAnim = -1;
        animNum = 14;
        copyText_00689894(&modelName, "Taros", -1);
        if (id == cActorId_EnemyTarosBlue) {
            copyText_00689894(&weaponName, "Taros_spear00", -1);
            kind = 7;
        } else {
            copyText_00689894(&weaponName, "Taros_spear01", -1);
            kind = 8;
        }
    } else if (id == cActorId_EnemyMoriblinSword || id == cActorId_EnemyMoriblinSpear) {
        mAppearAnim = -1;
        copyText_00689894(&modelName, "Moriblin", -1);
        copyText_00689894(&shieldName, "Moriblin_shield", -1);
        if (id == cActorId_EnemyMoriblinSword) {
            copyText_00689894(&weaponName, "Moriblin_sword", -1);
            kind = 5;
        } else {
            copyText_00689894(&weaponName, "Moriblin_spear", -1);
            kind = 6;
        }
    } else if (id == cActorId_EnemySoldierGreat) {
        mAppearAnim = -1;
        copyText_00689894(&modelName, "Heishi_great", -1);
        copyText_00689894(&shieldName, "Heishi_great_shield", -1);
        copyText_00689894(&weaponName, "Heishi_great_sword", -1);
        kind = 9;
        mModelScale.x = 1.085f;
        mModelScale.y = 1.085f;
        mModelScale.z = 1.085f;
        mNoticeDistance = 5.0f;
    } else if (id == cActorId_EnemySoldierGreenSpear || id == cActorId_EnemySoldierRedSpear) {
        copyText_00689894(&weaponName, "Heishi_spear", -1);
        kind = id == cActorId_EnemySoldierGreenSpear ? 3 : 4;
    } else {
        copyText_00689894(&weaponName, "Heishi_sword", -1);
        kind = id == cActorId_EnemySoldierBlue ? 1 : 0;
    }

    createEnemySoldierAnims(this, animNum);
    if (kind == 5 || kind == 6) {
        addAnim(14, "guard_shield00");
        bindAnim(14, mModel);
    } else if (kind < 5) {
        addAnim(14, "kusa_appear00");
        bindAnim(14, mModel);
    }
    addAnim(13, "guard00");
    bindAnim(13, mModel);
    startAnim();
    mSpeeds = &sEnemySoldierSpeeds[kind];
    mWeaponOffset = mSpeeds->mWeaponOffset;
    mSpeed = mSpeeds->mWalkSpeed;

    ModelResource* resource = mProfile->findModelResource_00527934(modelName.cstr());
    s32 modelIndex = resource->findModelIndex(weaponName);
    mWeapon = new EnemyJointModel(this, "Rhand", 0, modelIndex, NULL, 0, NULL, 0, 11);
    if (mWeapon == NULL || mWeapon->mModel == NULL) {
        mIsDead = true;
        return;
    }
    mWeapon->mModel->mTiltBackRate = 0.0f;
    if (id != cActorId_EnemySoldierDagger && id != cActorId_EnemyTarosBlue && id != cActorId_EnemyTarosRed) {
        modelIndex = resource->findModelIndex(shieldName.cstr());
        mShield = new EnemyJointModel(this, "Lhand", 0, modelIndex, NULL, 0, NULL, 0, 11);
        if (mShield == NULL || mShield->mModel == NULL) {
            mIsDead = true;
            return;
        }
        mShield->mModel->mTiltBackRate = 0.0f;
    }
    (void (EnemySoldier::*&)())mOnFound = &EnemySoldier::onFound;
    (void (EnemySoldier::*&)())mOnReactionEnd = &EnemySoldier::onReactionEnd;

    mWeaponShape = mGuardShape = createSphere();
    mWeaponCollider = new Collider();
    mWeaponHitAttr = getHitAttr(1);
    mWeaponCollider->mAttr.unk12 &= ~0xC;
    setSphere(mWeaponShape, mSpeeds->mWeaponOffset, 0.25f);
    mWeaponShape->update();
    setSphere(mGuardShape, mSpeeds->mWeaponOffset, 0.25f);
    mGuardShape->mFlags |= 1;
    mGuardShape->mAttribute = 0xE0;
    mGuardShape->update();
    if (kind == 5 || kind == 6) {
        mShieldHitAttr = getHitAttr(2);
        mShieldShape = createSphere();
        setSphere(mShieldShape, sEnemySoldierShieldOffset, 0.6f);
        mShieldShape->mAttribute = 0xE0;
        mShieldShape->mFlags |= 1;
        mShieldShape->update();
        mHitCallback = (EnemyBaseDelegate*)&mBodyHitDelegate;
        mHasShield = true;
    }
    s32 ownerId = mId;
    initCollider(mWeaponCollider, mWeaponShape, mWeaponHitAttr, &ownerId, mRoom, (ContactDelegate*)&mWeaponDelegate, 0xFFF3);
    mWeaponShape->mFlags |= 8;
    mParts.addBody(mWeaponCollider);
    mEnemyFlags &= ~8;

    if (id == cActorId_EnemySoldierBlue || id == cActorId_EnemyTarosRed || id == cActorId_EnemyMoriblinSpear) {
        setMaterialAnimFrame(1.0f);
    } else if (id == cActorId_EnemySoldierRedSpear) {
        setMaterialAnimFrame(2.0f);
    } else {
        setMaterialAnimFrame(0.0f);
    }
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);

    mStateMachine.registerState(9, "cState_Charge", &EnemySoldier::enterCharge, &EnemySoldier::executeCharge, &EnemySoldier::exitCharge);
    mStateMachine.registerState(10, "cState_AvoidWall", &EnemySoldier::enterAvoidWall, &EnemySoldier::executeAvoidWall, &EnemySoldier::exitAvoidWall);
    mStateMachine.registerState(11, "cState_ShieldHook", &EnemySoldier::enterShieldHook, &EnemySoldier::executeShieldHook, &EnemySoldier::exitShieldHook);
    if (param->mArgs[2] == 1 || param->mArgs[2] == 3) {
        mStateMachine.change(cSoldierBaseState_Appear);
    } else if (param->mArgs[2] == 2) {
        mStateMachine.change(cSoldierBaseState_GrassAppear);
    } else {
        mStateMachine.change(cSoldierBaseState_Walk);
    }
    updateModel(NULL, 0);
    if (mWeapon != NULL) mWeapon->update(NULL, NULL, NULL);
    if (mShield != NULL) mShield->update(NULL, NULL, NULL);
}

EnemySoldier::~EnemySoldier()
{

}

void EnemySoldier::func_004FB134()
{
    EnemyReaction* reaction = mReaction;
    reaction->mFlags |= 32;
}
