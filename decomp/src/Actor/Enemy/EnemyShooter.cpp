#include "Actor/Enemy/EnemyShooter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyShooterStateBase.hpp"
#include "Actor/Enemy/EnemySoldierBase2.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "Types.hpp"

extern u8 data_0069A544[];
extern u8 data_0069A54C[];
extern u8 data_0069A554[];
extern s32 data_0069A55C;
extern f32 data_0069A560;
extern f32 data_0069A564;
extern f32 data_0069A568;
extern f32 data_0069A56C;
extern f32 data_0069A570;
extern f32 data_0069A574;
extern f32 data_0069A578;
extern f32 data_0069A57C;
extern f32 data_0069A580;
extern f32 data_0069A584;
extern f32 data_0069A588;
extern u8 data_0069A58C[];
extern s32 data_0069A594;
extern s32 data_0069A598;
extern s32 data_0069A59C;
extern s32 data_0069A5A0;
extern EnemyShooterSpeeds sEnemyShooterArrowSpeeds;
extern EnemyShooterSpeeds sEnemyShooterSpearSpeeds;
extern EnemyShooterSpeeds sEnemyMoriblinShooterSpeeds;
extern EnemyShooterSpeeds sEnemyShooterGreatSpeeds;

void EnemyShooter::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

void EnemyShooter::exitMove(s32 next)
{
    if (next != 0xA && next != 4 && mBow) mWeaponScaleSpeed = -mSpeeds->mWeaponScaleSpeed;
    Collider* weaponCollider = mWeaponCollider;
    if (weaponCollider) weaponCollider->mIsEnabled = false;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWatchesForPlayer = true;
}

void EnemyShooter::enterMove()
{
    f32 x;
    if (((u8)mStateMachine.mPrevState == 3 && getAnim() == 3) || !mIsWeaponVisible) {
        setAnim(4, -1, false);
        mIsFindAnim = true;
    } else {
        setAnim(2, -1, true);
        playWeaponAnim(2, mDefaultAnimBlend);
        Collider* weaponCollider = mWeaponCollider;
        if (weaponCollider) weaponCollider->mIsEnabled = true;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWatchesForPlayer = false;
    mSwayAngle = 0;
    mShootWaitFrames = 0x3C;
    mLostFrames = 0;
}

void EnemyShooter::playWeaponAnim(s32 anim, s32 blendFrames)
{
    s32 request[23];
    AnimTrack* tracks;
    f32 endFrame;
    EnemyJointModel* bow = mBow;
    if (!bow) return;
    Animator* animator = bow->mAnimator;
    if (animator) {
        if (blendFrames < 0) blendFrames = mDefaultAnimBlend;
        if (anim != 2) {
            if (anim == 4) {
                AnimRequest request2(0, blendFrames, false);
                animator->play(&request2);
                AnimTrack* tracks2 = animator->mTracks;
                if (tracks2->mFrame != 0.0f) {
                    tracks2->mFrame = 0.0f;
                    tracks2->mIsFrameSet = true;
                }
            } else {
                if (anim != 0xC) {
                    AnimRequest request4(0, 0, false);
                    animator->play(&request4);
                    AnimTrack* tracks3 = animator->mTracks;
                    if (tracks3->mFrame != 0.0f) {
                        tracks3->mFrame = 0.0f;
                        tracks3->mIsFrameSet = true;
                    }
                    goto L52;
                }
                AnimRequest request3(1, blendFrames, false);
                animator->play(&request3);
            }
            animator->mTracks->mSpeed = 1.0f;
            return;
        }
        new (((AnimRequest*)request)) AnimRequest(0, 0, false);
        animator->play(((AnimRequest*)request));
        tracks = animator->mTracks;
        endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
    L52:;
        animator->mTracks->mSpeed = 0.0f;
    }
}

void EnemyShooter::exitShoot(s32 next)
{
    mWatchesForPlayer = true;
}

void EnemyShooter::exitThrow(s32 next)
{
    Collider* weaponCollider = mWeaponCollider;
    mWatchesForPlayer = true;
    mIsWeaponVisible = true;
    if (weaponCollider) weaponCollider->mIsEnabled = false;
}

void EnemyShooter::enterShoot()
{
    f32 x;
    setAnim(0xC, -1, false);
    mWatchesForPlayer = false;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyShooter::enterThrow()
{
    f32 x;
    setAnim(0xC, -1, false);
    mWatchesForPlayer = false;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWeaponCollider->mIsEnabled = true;
}

// The spear can be parried like the body.
bool EnemyShooter::onWeaponContact(ContactInfo* contact)
{
    s32 isHit;
    if (onGuardContact(contact) && checkReaction(0, NULL)) {
        isHit = 1;
    } else {
        isHit = 0;
    }
    return isHit;
}

void EnemyShooter::onFound()
{
    mStateMachine.change(9);
    mLostFrames = 0;
}

void EnemyShooter::onReactionEnd()
{
    if (mIsAlert) {
        mStateMachine.change(9);
        return;
    }
    s32 prevState = (u8)mReaction->mStateMachine.mPrevState;
    if (prevState != 0x16) {
        if (prevState > 0x16) {
            if (prevState == 0x17 || prevState == 0x18) goto L1E;
        } else if (prevState == 0 || prevState == 0x15) {
            goto L1E;
        }
        mIsAlert = true;
        mStateMachine.change(9);
        mLostFrames = 0;
        return;
    }
L1E:;
    mStateMachine.change(2);
}

void EnemyShooter::calc()
{
    sead::Vector3f position;
    sead::Vector3f handPosition;
    f32 x;
    EnemyShooterStateBase::calc();
    if (mIsUpdated) {
        EnemyJointModel* weapon = mWeapon;
        if (weapon) {
            if (mIsWeaponVisible) {
                f32 scale = mWeaponScale + mWeaponScaleSpeed;
                mWeaponScale = scale;
                if (scale > 0.001f) {
                    if (scale > 1.0f) scale = 1.0f;
                    mWeaponScale = scale;
                    ActorModel* model = weapon->mModel;
                    model->mFlags |= 0x40000000;
                    model->mScale.x = scale;
                    model->mScale.y = scale;
                    model->mScale.z = scale;
                } else {
                    mIsWeaponVisible = false;
                    mWeaponScale = 0.0f;
                }
            }
            mWeapon->mModel->setVisible(mIsWeaponVisible);
            mWeapon->update(NULL, NULL, NULL);
            if (mWeaponCollider) {
                position = mWeaponOffset;
                rotateY(&position, mAngle);
                sead::Matrix34f* handMatrix = getHandMatrix();
                handPosition.x = handMatrix->m[0][3];
                handPosition.y = handMatrix->m[1][3];
                handPosition.z = handMatrix->m[2][3];
                position.setAdd(position, handPosition);
                f32 x18 = mPosition.y + 0.4f;
                CollisionShape* weaponShape = mWeaponShape;
                weaponShape->mPosition.x = position.x;
                weaponShape->mPosition.y = x18;
                weaponShape->mPosition.z = position.z;
                mWeaponShape->update();
            }
        }
        EnemyJointModel* bow = mBow;
        if (bow) bow->update(NULL, NULL, NULL);
    }
}

void EnemyShooter::executeMove()
{
    s32 bf4[48];
    f32 x;
    if (mIsFindAnim) {
        if (mBow && isAnimFrame(18.0f)) {
            mIsWeaponVisible = true;
            mWeaponScale = 0.0f;
            mWeaponScaleSpeed = mSpeeds->mWeaponScaleSpeed;
        }
        bool v = isAnimEnd();
        if (v) {
            setAnim(2, -1, false);
            Collider* weaponCollider = mWeaponCollider;
            mIsFindAnim = false;
            if (weaponCollider) weaponCollider->mIsEnabled = true;
        }
    }
    s32 shootWaitFrames = mShootWaitFrames;
    if (shootWaitFrames != 0) mShootWaitFrames = shootWaitFrames - 1;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    field<s32>(bf4, 0x50) = (s32)playerPosition;
    s32 x7 = bits(playerPosition->x);
    s32 y = bits(playerPosition->y);
    field<s32>(bf4, 0x8) = bits(playerPosition->z);
    field<s32>(bf4, 0x0) = x7;
    field<s32>(bf4, 0x4) = y;
    ((sead::Vector3f*)((s32)bf4 + 0x64))->setSub(*(sead::Vector3f*)bf4, mPosition);
    s32 roundedAngle = angleOf(*(sead::Vector3f*)((s32)bf4 + 0x64)) + 0x20000000;
    s32 newSwayAngle = mSwayAngle + 0x8888888;
    mSwayAngle = newSwayAngle;
    f32* p = &sSinCosTable[((u32)newSwayAngle >> 0x18) * 4];
    f32 sway = *p + p[1] * ((f32)(u32)(newSwayAngle & 0xFFFFFF) * 5.9604645e-8f);
    if ((s32)((u32)roundedAngle >> 0x1E) == 0) {
        field<f32>(bf4, 0x8) = field<f32>(bf4, 0x8) + (sway * 0.15f - 4.0f);
    } else if ((s32)((u32)roundedAngle >> 0x1E) == 1) {
        field<f32>(bf4, 0x0) = field<f32>(bf4, 0x0) + (sway * 0.15f - 6.0f);
    } else if ((s32)((u32)roundedAngle >> 0x1E) == 2) {
        field<f32>(bf4, 0x8) = field<f32>(bf4, 0x8) + (4.0f + sway * 0.15f);
    } else if ((s32)((u32)roundedAngle >> 0x1E) == 3) {
        field<f32>(bf4, 0x0) = field<f32>(bf4, 0x0) + (6.0f + sway * 0.15f);
    }
    s32 actorId = getActorId();
    s32 angle = mAngle;
    s32 isArcher = actorId == cActorId_EnemyShooterArrow ? 1 : 0;
    s32 hasTurned = chaseRate(&mAngle, (u32)roundedAngle >> 0x1E << 0x1E, 0xB60B60, 0x4444444, 1.0f);
    if (mJointCallback.mAngle != 0) {
        field<s32>(bf4, 0x18) = mAngle - angle;
        s32 absTurn = absAngle((s32*)((s32)bf4 + 0x18));
        chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, absTurn < 0xB60B60 ? 0xB60B60 : absTurn, 1.0f);
    }
    ((sead::Vector3f*)((s32)bf4 + 0x54))->setSub(*(sead::Vector3f*)bf4, mPosition);
    f32 playerX = field<f32>(bf4, 0x64);
    f32 playerZ = field<f32>(bf4, 0x6C);
    f32 moveSpeed = mSpeeds->mMoveSpeed;
    f32 moveZ = field<f32>(bf4, 0x5C);
    f32 moveX = field<f32>(bf4, 0x54);
    if (playerX * playerX + playerZ * playerZ < 4.0f) moveSpeed *= 2.0f;
    if (!(moveX * moveX + moveZ * moveZ < moveSpeed * moveSpeed)) {
        setVelocity(angleOf(*(sead::Vector3f*)((s32)bf4 + 0x54)), moveSpeed);
    } else {
        mVelocity.x = moveX;
        mVelocity.y = field<f32>(bf4, 0x58);
        mVelocity.z = field<f32>(bf4, 0x5C);
        mVelocity.y = getGroundVelocityY();
    }
    if (mShootWaitFrames == 0 && hasTurned != 0) {
        field<s16>(bf4, 0x8C) = -1;
        field<s32>(bf4, 0x7C) = 0;
        field<s32>(bf4, 0x80) = 0;
        field<s32>(bf4, 0x84) = 0;
        field<s32>(bf4, 0x88) = 0;
        field<s32>(bf4, 0x90) = 0xFF;
        field<s32>(bf4, 0x94) = 0;
        field<s32>(bf4, 0x98) = 0;
        field<s32>(bf4, 0x9C) = 0;
        field<f32>(bf4, 0xA0) = 0.0f;
        field<u8>(bf4, 0xA4) = 0;
        field<u8>(bf4, 0xA5) = 1;
        memcpy((void*)((s32)bf4 + 0xC), (void*)((s32)bf4 + 0x7C), 0x2A);
        field<f32>(bf4, 0x38) = 0.4f;
        copy<3>((void*)((s32)bf4 + 0x3C), (void*)&sead::Vector3f::zero);
        field<f32>(bf4, 0x70) = 0.0f;
        field<f32>(bf4, 0x74) = 0.91f;
        field<f32>(bf4, 0x78) = 0.4f;
        rotateY((sead::Vector3f*)((s32)bf4 + 0x70), mAngle);
        field<s32>(bf4, 0x3C) = bits(sead::Vector3f::zero.x);
        field<s32>(bf4, 0x40) = bits(sead::Vector3f::zero.y);
        field<s32>(bf4, 0x44) = bits(sead::Vector3f::zero.z);
        ((sead::Vector3f*)((s32)bf4 + 0x70))->setAdd(*(sead::Vector3f*)((s32)bf4 + 0x70), mPosition);
        copy<3>((void*)((s32)bf4 + 0xAC), &mPosition);
        s32 v20 = field<s32>(bf4, 0x74);
        field<s32>(bf4, 0xC) = 0;
        field<s32>(bf4, 0xB0) = v20;
        field<s32>(bf4, 0x2C) = (s32)bf4 + 0xAC;
        field<s32>(bf4, 0x28) = (s32)bf4 + 0x70;
        field<s32>(bf4, 0x10) = 0;
        field<s32>(bf4, 0x18) = mId;
        field<s32>(bf4, 0x20) = 0xD9F;
        field<u16>(bf4, 0x1C) = (u16)mRoom;
        bool isBlocked = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)((s32)bf4 + 0xC), 0xFF, 2.0f, 4.0f);
        if (!isBlocked) {
            if (isArcher == 0) {
                mStateMachine.change(0xB);
                return;
            }
            mStateMachine.change(0xA);
            return;
        }
    }
    s32 sight = checkPlayer(NULL);
    if (sight == 1) {
        s32 lostFrames = mLostFrames;
        if ((u32)lostFrames < 0x28) {
            mLostFrames = lostFrames + 1;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            walkToward((sead::Vector3f*)field<s32>(bf4, 0x50), 0x16C16C1, 0.0f);
            return;
        }
    } else if (sight != 2) {
        mLostFrames = 0;
        return;
    }
    mStateMachine.change(2);
}

EnemyShooter::EnemyShooter(ActorParam* param)
    : EnemyShooterStateBase(param, 0xC, this)
{
    s32 bb0;
    s32 b50[3];
    s32 ownerId;
    f32 x;
    mWeapon = NULL;
    field<s32>(b50, 0x8) = (s32)&mBow;
    mBow = NULL;
    mWeaponCollider = NULL;
    mWeaponShape = NULL;
    mWeaponHitAttr = NULL;
    mWeaponOffset.x = 0.0f;
    mWeaponOffset.y = 0.0f;
    mWeaponOffset.z = 0.0f;
    copy<2>((void*)mWeaponDelegate.mFunction, (void*)data_0069A544);
    mWeaponDelegate.mOwner = this;
    mSwayAngle = 0;
    mShootWaitFrames = 0;
    mProjectileModel = 0;
    mLostFrames = 0;
    mWeaponScale = 1.0f;
    mWeaponScaleSpeed = 0.0f;
    mIsWeaponVisible = true;
    copy<2>((void*)mOnFound, (void*)data_0069A54C);
    copy<2>((void*)mOnReactionEnd, (void*)data_0069A554);
    s32 actorId = getActorId();
    sead::FixedSafeString<30> weaponName;
    sead::FixedSafeString<30> modelName;
    if (actorId != cActorId_EnemyShooterArrow) {
        createEnemySoldierAnims(this, 0xD);
        startAnim();
        if (actorId != cActorId_EnemyMoriblinShooterSpear) {
            if (actorId != cActorId_EnemyShooterGreat) {
                copyText_00689894(&modelName, "Heishi", -1);
                mSpeeds = &sEnemyShooterSpearSpeeds;
                setMaterialAnimFrame(2.0f);
                copyText_00689894(&weaponName, "Heishi_spear_throw", -1);
                mWeaponOffset.x = 0.0f;
                mWeaponOffset.y = 0.0f;
                mWeaponOffset.z = 0.55f;
            } else {
                copyText_00689894(&modelName, "Heishi_great0", -1);
                mSpeeds = &sEnemyShooterGreatSpeeds;
                copyText_00689894(&weaponName, "Heishi_great_spear_throw", -1);
                mModelScale.x = 1.085f;
                mModelScale.y = 1.085f;
                mModelScale.z = 1.085f;
                mWeaponOffset.x = 0.0f;
                mWeaponOffset.y = 0.0f;
                mWeaponOffset.z = 0.7f;
            }
        } else {
            copyText_00689894(&modelName, "Moriblin", -1);
            mSpeeds = &sEnemyMoriblinShooterSpeeds;
            copyText_00689894(&weaponName, "Moriblin_spear_throw", -1);
            mWeaponOffset.x = 0.0f;
            mWeaponOffset.y = 0.0f;
            mWeaponOffset.z = 0.7f;
        }
        mWeaponCollider = new Collider();
        bb0 = 6;
        mWeaponShape = createCollisionShape(&bb0);
        mWeaponHitAttr = getHitAttr(1);
        Collider* weaponCollider = mWeaponCollider;
        weaponCollider->mAttr.unk12 &= ~0xC;
        CollisionShape* weaponShape = mWeaponShape;
        weaponShape->mPosition = mWeaponOffset;
        field<f32>(weaponShape, 0x58) = 0.25f;
        mWeaponShape->update();
        ownerId = mId;
        initCollider(mWeaponCollider, mWeaponShape, mWeaponHitAttr, &ownerId, mRoom, (ContactDelegate*)&mWeaponDelegate, 0xFFF3);
        mWeaponCollider->mIsEnabled = false;
        CollisionShape* weaponShape2 = mWeaponShape;
        weaponShape2->mFlags |= 8;
    } else {
        mAppearAnim = 0xD;
        createAnim(0xF);
        for (s32 i = 0; i < 0xF; i++) {
            addAnim(i, sEnemyShooterAnimNames[i]);
            bindAnim(i, mModel);
        }
        startAnim();
        copyText_00689894(&weaponName, "Heishi_arrow", -1);
        copyText_00689894(&modelName, "Heishi_archer", -1);
        setMaterialAnimFrame(1.0f);
        mSpeeds = &sEnemyShooterArrowSpeeds;
    }
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    mSpeed = mSpeeds->mWalkSpeed;
    ModelResource* resource = mResource;
    mProjectileModel = resource->findModelIndex(weaponName);
    EnemyJointModel* newWeapon = new EnemyJointModel(this, "Rhand", 0, mProjectileModel, NULL, 0, NULL, 0, 0xB);
    mWeapon = newWeapon;
    if (newWeapon) {
        s32 v46 = field<s32>(newWeapon, 0x18);
        if (v46 != 0) {
            field<f32>(v46, 0x134) = 0.0f;
            if (actorId == cActorId_EnemyShooterArrow) {
                s32 bowModel = resource->findModelIndex("Heishi_bow");
                EnemyJointModel* newBow = new EnemyJointModel(this, "Lhand", 0, bowModel, &sEnemyShooterBowAnimNames[0], 2, NULL, 0, 0xB);
                mBow = newBow;
                if (!newBow) goto L1A8;
                s32 v50 = field<s32>(newBow, 0x18);
                if (v50 == 0) goto L1A8;
                field<f32>(v50, 0x134) = 0.0f;
                ((EnemySubModel*)field<s32>(field<s32>(b50, 0x8), 0x0))->playAnim(0, 0);
                mIsWeaponVisible = false;
                mWeaponScale = 0.0f;
                mWeaponScaleSpeed = 0.0f;
            }
            ((u32)field<s32>(this, 0x914) > 9 ? (sead::BufferedSafeString*)(field<s32>(this, 0x918) + 0x144) : (sead::BufferedSafeString*)field<s32>(this, 0x918))->copy("cState_Move");
            StateMachine<EnemyShooter>::Enter* enter = mStateMachine.mEnter;
            f32 x92 = data_0069A560;
            f32 x93 = data_0069A564;
            f32 x94 = data_0069A568;
            f32 x95 = data_0069A56C;
            f32 x96 = data_0069A570;
            field<s32>(enter, 0x48) = data_0069A55C;
            field<f32>(enter, 0x4C) = x92;
            StateMachine<EnemyShooter>::Execute* execute = mStateMachine.mExecute;
            field<f32>(execute, 0x48) = x93;
            field<f32>(execute, 0x4C) = x94;
            StateMachine<EnemyShooter>::Exit* exit = mStateMachine.mExit;
            field<f32>(exit, 0x48) = x95;
            field<f32>(exit, 0x4C) = x96;
            ((u32)field<s32>(this, 0x914) > 0xA ? (sead::BufferedSafeString*)(field<s32>(this, 0x918) + 0x168) : (sead::BufferedSafeString*)field<s32>(this, 0x918))->copy("cState_Shoot");
            StateMachine<EnemyShooter>::Enter* enter2 = mStateMachine.mEnter;
            f32 x97 = data_0069A578;
            f32 x98 = data_0069A57C;
            f32 x99 = data_0069A580;
            f32 x100 = data_0069A584;
            f32 x101 = data_0069A588;
            field<f32>(enter2, 0x50) = data_0069A574;
            field<f32>(enter2, 0x54) = x97;
            StateMachine<EnemyShooter>::Execute* execute2 = mStateMachine.mExecute;
            field<f32>(execute2, 0x50) = x98;
            field<f32>(execute2, 0x54) = x99;
            StateMachine<EnemyShooter>::Exit* exit2 = mStateMachine.mExit;
            field<f32>(exit2, 0x50) = x100;
            field<f32>(exit2, 0x54) = x101;
            s32 v53 = field<s32>(this, 0x914);
            s32 v54 = v53;
            if ((u32)v54 > 0xB) v53 = field<s32>(this, 0x918);
            ((u32)v54 <= 0xB ? (sead::BufferedSafeString*)field<s32>(this, 0x918) : (sead::BufferedSafeString*)(v53 + 0x18C))->copy("cState_Throw");
            s32 v55 = data_0069A594;
            s32 v56 = data_0069A598;
            s32 v57 = data_0069A59C;
            s32 v58 = data_0069A5A0;
            copy<2>(&mStateMachine.mEnter[11], (void*)data_0069A58C);
            StateMachine<EnemyShooter>::Execute* execute3 = mStateMachine.mExecute;
            field<s32>(execute3, 0x58) = v55;
            field<s32>(execute3, 0x5C) = v56;
            StateMachine<EnemyShooter>::Exit* exit3 = mStateMachine.mExit;
            field<s32>(exit3, 0x58) = v57;
            field<s32>(exit3, 0x5C) = v58;
            s16 args = param->mArgs[2];
            if (args != 1) {
                if (args == 2) {
                    mStateMachine.change(7);
                    goto L24D;
                }
                if (args != 3) {
                    mStateMachine.change(1);
                    goto L24D;
                }
            }
            mStateMachine.change(6);
        L24D:;
            updateModel(NULL, 0);
            EnemyJointModel* weapon = mWeapon;
            if (weapon) weapon->update(NULL, NULL, NULL);
            EnemyJointModel* bow = mBow;
            if (bow) bow->update(NULL, NULL, NULL);
            return;
        }
    }
L1A8:;
    mIsDead = true;
}

EnemyShooter::~EnemyShooter()
{

}

sead::Matrix34f* EnemyShooter::getHandMatrix()
{
    s32 rightHandJoint = mRightHandJoint;
    return &mModel->mSkeletonState->mMatrices[rightHandJoint];
}
