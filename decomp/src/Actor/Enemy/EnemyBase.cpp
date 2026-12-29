#include "Actor/Enemy/EnemyBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockMask.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/C_0070A57C.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBeeKind.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyBubble.hpp"
#include "Actor/Enemy/EnemyCoppi.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyLeever.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyPamet.hpp"
#include "Actor/Enemy/EnemyPart.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/EnemyStalfosBone.hpp"
#include "Actor/Enemy/S_0070AEEC.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/Kokko.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Actor/Object/MojFloorBreakBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitChecker.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/PackedColor.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_00695144;
extern s32 data_00695148;
extern s32 data_0069514C;
extern s32 data_00695150;
extern s32 data_00695154;
extern s32 data_00695158;
extern s32 data_0069515C;
extern s32 data_00695160;
extern s32 data_0070A570;
extern PackedColor sFlashColor;
extern u8 data_0070A57C[];
extern s32 data_0070A580;
extern u8 data_0070A584;
extern u8 data_0070A585;
extern u8 data_0070A586;
extern u8 data_0070A587;
extern s32 data_0070A588;
extern s32 data_0070A594;
extern u8 data_0070A598;
extern u8 data_0070A599;
extern u8 data_0070A59A;
extern u8 data_0070A59B;
extern s32 data_0070AEE0;
extern const char* sSoldierModelFileNames[14];
extern const char* sSoldierModelNames[14];
extern s32 data_007368C8;
extern s32 data_007368CC;
extern s32 data_007368D0;
extern f32 data_00745614;
extern f32 data_00745618;
extern f32 data_0074561C;
extern f32 data_00745620;
extern f32 data_00745624;
extern f32 data_00745628;

void EnemyBase::changeHitAttr(Collider* collider, HitAttr* hitAttr)
{
    if (!hitAttr) return;
    mHitAttr = hitAttr;
    if (collider && collider->mList) {
        u8 layer = collider->mAttr.mLayer;
        collider->mAttr.set(hitAttr);
        s32 v2 = (u8)hitAttr->mLayer;
        if (layer != v2) {
            collider->mAttr.mLayer = v2;
            sCollisionMgr->removeCollider(collider);
            sCollisionMgr->addCollider(collider, v2);
        }
    }
}

// The same code as Actor::moveAndCollide, for fast moves.
s32 Actor::moveAndCollide2(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    ContactQuery contactQuery;
    SphereSweepQuery query(&contactQuery);
    sead::Vector3f start = mPrevPosition;
    query.mCorrection = position;
    query.mContactDelegate = mContactDelegate;
    query.mEnd = &mPosition;
    query.mStart = &start;
    query.mRadius = radius;
    query.mOrigin = *offset;
    query.mCodeMask = codeMask;
    query.mOwnerId = mId;
    query.mRoom = mRoom;
    query.mHitAttr = mHitAttr;
    clearContacts();
    s32 isHit = sCollisionMgr->checkSphereInSteps(&query, mCollisionMask, 2.0f, 4.0f);

    if ((mContactOptions & 1) != 0 && (mTouchedCodes & 0x80) != 0) {
        if (mTouchesWater) {
            playWaterFall();
        } else if (mTouchesLava) {
            playLavaFall();
        }
        mContactOptions &= ~1;
    }
    if ((mContactOptions & 2) == 0) mEventPlayer.setMaterial((mContactOptions & 4) != 0 ? mWallMaterial : mGroundMaterial);
    if (mProfile && mProfile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return isHit;
}

void createSwordReboundLight(sead::Vector3f* position, s32 variant)
{
    EffectLight** p = &sLightMgr->mEffectLight;
    if (variant == 0) {
        (*p)->start(cEffectLightKind_ReboundSwordA, position);
        return;
    }
    if (variant != 1) return;
    (*p)->start(cEffectLightKind_ReboundSwordB, position);
}

// Like moveAndCollide, but the contacts of the move before are kept.
s32 Actor::moveAndCollideMore(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    ContactQuery contactQuery;
    SphereSweepQuery query(&contactQuery);
    sead::Vector3f start = mPrevPosition;
    query.mCorrection = position;
    query.mContactDelegate = mContactDelegate;
    query.mEnd = &mPosition;
    query.mStart = &start;
    query.mRadius = radius;
    query.mOrigin = *offset;
    query.mCodeMask = codeMask;
    query.mOwnerId = mId;
    query.mRoom = mRoom;
    query.mHitAttr = mHitAttr;
    s32 isHit = sCollisionMgr->checkSphereInSteps(&query, mCollisionMask, 2.0f, 4.0f);

    if ((mContactOptions & 1) != 0 && (mTouchedCodes & 0x80) != 0) {
        if (mTouchesWater) {
            playWaterFall();
        } else if (mTouchesLava) {
            playLavaFall();
        }
        mContactOptions &= ~1;
    }
    if ((mContactOptions & 2) == 0) mEventPlayer.setMaterial((mContactOptions & 4) != 0 ? mWallMaterial : mGroundMaterial);
    if (mProfile && mProfile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return isHit;
}

// The same code as moveAndCollideMore, for fast moves.
s32 Actor::moveAndCollideMore2(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    ContactQuery contactQuery;
    SphereSweepQuery query(&contactQuery);
    sead::Vector3f start = mPrevPosition;
    query.mCorrection = position;
    query.mContactDelegate = mContactDelegate;
    query.mEnd = &mPosition;
    query.mStart = &start;
    query.mRadius = radius;
    query.mOrigin = *offset;
    query.mCodeMask = codeMask;
    query.mOwnerId = mId;
    query.mRoom = mRoom;
    query.mHitAttr = mHitAttr;
    s32 isHit = sCollisionMgr->checkSphereInSteps(&query, mCollisionMask, 2.0f, 4.0f);

    if ((mContactOptions & 1) != 0 && (mTouchedCodes & 0x80) != 0) {
        if (mTouchesWater) {
            playWaterFall();
        } else if (mTouchesLava) {
            playLavaFall();
        }
        mContactOptions &= ~1;
    }
    if ((mContactOptions & 2) == 0) mEventPlayer.setMaterial((mContactOptions & 4) != 0 ? mWallMaterial : mGroundMaterial);
    if (mProfile && mProfile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return isHit;
}

s32 EnemyBase::func_00150DEC(const sead::SafeString& a1, s32 a2)
{
    SoundHandle* soundHandle2 = (SoundHandle*)a2;
    SoundHandle soundHandle;
    if (!soundHandle2) soundHandle2 = &soundHandle;
    s32 v2 = playSE(a1, soundHandle2);
    if (v2 != 0) func_0025B644(soundHandle2);
    return v2;
}

void SndObj::suspendStart()
{
    if (!mIsStarted) mIsStartSuspended = true;
}

void func_0025B644(SoundHandle* a0)
{
    SndObj* sndObj = a0->mSndObj;
    if (!sndObj) return;
    sndObj->suspendStart();
}

void EnemyReaction::executeLaunch()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    sead::Vector3f* vector3f;
    mFrame++;
    f32 x = mVelocity.y - 0.028f;
    mVelocity.y = x;
    if (!mIsFallChecked) {
        f32 fallCheckHeight = mFallCheckHeight;
        y = mEnemy->mPrevPosition.y;
        if (y > fallCheckHeight && y + x <= fallCheckHeight) {
            mIsFallChecked = true;
            bool v = tryFall(1, NULL, false, 0);
            if (v) return;
        }
    }
    f32 y2 = mVelocity.y;
    EnemyBase* enemy = mEnemy;
    if (!(y2 <= 0.0f)) {
        if ((enemy->mStatus & 0x800000) == 0) goto L65;
        mVelocity.y = 0.0f;
    } else {
        bool v3 = enemy->isOnGround();
        if (v3) {
            if (mStep < 2) {
                mFlags |= 2;
                mVelocity.y = y2 * -0.22f;
                if (mStep == 0) {
                    EnemyBase* enemy2 = mEnemy;
                    enemy2->onBound();
                }
            } else {
                mVelocity.y = getGroundVelocityY();
            }
            s32 v6 = (u8)(mStep + 1);
            mStep = v6;
            if (v6 == 1) {
                mLaunchLandTimer.mDuration = 6;
                mLaunchLandTimer.mRate = 0.16666667f;
                mLaunchLandTimer.mTime = 0;
            }
            if ((mFlags & 64) == 0 && (mEnemy->mEnemyFlags & 0x80000) != 0) goto L65;
            goto LEE;
        }
        u32 time = mLaunchEndTimer.mTime;
        u32 duration = mLaunchEndTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mLaunchEndTimer.mTime = time;
        }
        if (time < duration) goto L65;
    }
    if ((u8)mStateMachine.mState == 0xC || mEnemy->mLife <= 0) goto LEE;
L65:;
    if (mStep == 0) {
        f32 launchHeight = mLaunchHeight;
        EnemyBase* enemy3 = mEnemy;
        f32 x10 = launchHeight + 0.5f;
        f32 x11 = launchHeight + 5.0f;
        f32 y3 = enemy3->mPosition.y;
        s32 enemyFlags = enemy3->mEnemyFlags;
        if (y3 < x10) y3 = x10;
        if (y3 > x11) y3 = x11;
        f32 x12 = (y3 - x10) / (x11 - x10);
        if ((enemyFlags & 0x10000) != 0) {
            s32 launchRotation = mLaunchRotation;
            if (launchRotation < 0) launchRotation = 0x1E;
            lerpAngle(&enemy3->mPitch, mLaunchPitch, -(launchRotation * 0xB60B60), x12);
        }
        makeVector(&vector, mEnemy->mAngle, x12 * 0.3f);
        vector3f = &mOffset;
        mOffset.x = vector.x;
        mOffset.y = 0.0f;
        z = vector.z;
    } else {
        u32 duration2 = mLaunchLandTimer.mDuration;
        u32 time2 = mLaunchLandTimer.mTime;
        u32 v11 = time2;
        if (duration2 > v11) time2 = (s32)time2 + 1;
        s32 v12 = duration2 - time2;
        if (duration2 > v11) mLaunchLandTimer.mTime = time2;
        approachIn(&mEnemy->mPitch, mLaunchPitch, v12);
        if (v12 > 0) {
            vector2.setSub(sead::Vector3f::zero, mOffset);
            f32 x28 = vector2.y / (f32)v12 + mOffset.y;
            f32 x29 = vector2.x / (f32)v12 + mOffset.x;
            mOffset.z = vector2.z / (f32)v12 + mOffset.z;
            mOffset.x = x29;
            mOffset.y = x28;
            goto LC3;
        }
        vector3f = &mOffset;
        mOffset.x = sead::Vector3f::zero.x;
        mOffset.y = sead::Vector3f::zero.y;
        z = sead::Vector3f::zero.z;
    }
    vector3f->z = z;
LC3:;
    if (mStep < 2) {
        s32 actorId = mEnemy->getActorId();
        EnemyBase* enemy4 = mEnemy;
        if (actorId != cActorId_EnemyPamet) {
            enemy4->setFireInvincible((enemy4->mEnemyFlags & 0x80000) == 0 ? 0x8E : 0x7C);
        } else {
            enemy4->setFireInvincible(2);
        }
    } else {
        u32 time3 = mTimer.mTime;
        if (time3 < mTimer.mDuration) mTimer.mTime = (s32)time3 + 1;
    }
    if (mTimer.mTime >= mTimer.mDuration) {
        EnemyBase* enemy5 = mEnemy;
        if (enemy5->mLife <= 0) goto LEE;
        if ((enemy5->mEnemyFlags & 0x80000) != 0 && enemy5->mMoveKind != 5) {
            ((StateMachine<EnemyReaction>*)this)->change(2);
            return;
        }
    }
    finishFrame(0, (mEnemy->mEnemyFlags & 0x80000) != 0 ? 1 : 0);
    return;
LEE:;
    mDamage.clear();
    ((StateMachine<EnemyReaction>*)this)->change(0);
}

// Makes a knock back bigger or smaller by some sizes.
EnemyReactionKind shiftKnockBack(EnemyReactionKind reaction, s32 steps, s32 allowsZero)
{
    if (steps != 0 && reaction != cRT_SpecialDieKnockBack && (u32)(reaction - 0xE) <= 3) {
        f32 x = (f32)(reaction + steps + 1);
        if (x > 17.0f) x = 17.0f;
        f32 x2 = (f32)(u32)((allowsZero ^ 1) + 0xE);
        f32 x3 = (f32)(toInt(x) - 1);
        if (x3 < x2) x3 = x2;
        reaction = (EnemyReactionKind)(u8)toInt(x3);
    }
    return reaction;
}

// What is below: 0 a pit, 1 water, 2 lava, 3 sinking sand, 4 ground.
s32 getGroundKind(sead::Vector3f* position, f32* height, bool a2)
{
    f32 b10;
    b10 = 0.0f;
    FloorKind floorKind = getFloorKind(position, false, &b10, a2);
    if ((u32)floorKind >= 5) {
        if (height) *height = b10 - position->y;
        return 4;
    }
    if (height) *height = b10 - position->y;
    return floorKind;
}

void EnemyReaction::executeBoyoyon()
{
    updateKnockBack(0, 0, 0, 0.8f, 0);
}

// The masks for turning have an order of their own for the kinds of attack.
bool isKindInMask(u16* mask, s32 kind)
{
    u16 mask2 = *mask;
    if ((mask2 & 1) == 0) {
        if ((mask2 & 2) == 0) {
            if ((mask2 & 128) != 0) goto LB;
            if ((mask2 & 32) == 0) goto L11;
            goto LF;
        }
    } else {
        if (kind == 5) return true;
        if ((mask2 & 2) == 0) {
            if ((mask2 & 128) != 0) goto LB;
            if ((mask2 & 32) == 0) goto L11;
            goto LF;
        }
    }
    if (kind == 6) return true;
    if ((mask2 & 128) == 0) {
        if ((mask2 & 32) == 0) goto L11;
        goto LF;
    }
LB:;
    if (kind == 0xD) return true;
    if ((mask2 & 32) == 0) goto L11;
LF:;
    if (kind == 8) return true;
L11:;
    if ((mask2 & 0x1000) == 0) {
        if ((mask2 & 4) == 0) {
            if ((mask2 & 16) == 0) goto L1D;
            goto L1B;
        }
    } else {
        if (kind == 0xA) return true;
        if ((mask2 & 4) == 0) {
            if ((mask2 & 16) == 0) goto L1D;
            goto L1B;
        }
    }
    if (kind == 7) return true;
    if ((mask2 & 16) == 0) goto L1D;
L1B:;
    if (kind == 0) return true;
L1D:;
    if (((mask2 & 0x100) == 0 || kind != 3) && ((mask2 & 0x200) == 0 || kind != 1)) {
        if ((mask2 & 0x400) == 0) {
            if ((mask2 & 64) == 0) {
                if ((mask2 & 8) == 0) goto L31;
                goto L2F;
            }
        } else {
            if (kind == 0xE) return true;
            if ((mask2 & 64) == 0) {
                if ((mask2 & 8) == 0) goto L31;
                goto L2F;
            }
        }
        if (kind == 0xB) return true;
        if ((mask2 & 8) == 0) goto L31;
    L2F:;
        if (kind == 9) return true;
    L31:;
        if (((mask2 & 0x800) == 0 || kind != 0xF) && ((mask2 & 0x2000) == 0 || kind != 16) && ((mask2 & 0x4000) == 0 || kind != 0x1F)) return false;
    }
    return true;
}

void EnemyReaction::executeNone()
{
    updateStun();
}

void EnemyReaction::updateStun()
{
    f32 x;
    if (mStunTimer.mTime < mStunTimer.mDuration && !tryFallWhileStunned()) {
        u32 duration = mStunTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time = mStunTimer.mTime;
            if ((s32)time != 0) {
                x = duration <= time ? 1.0f : (f32)(u32)time * mStunTimer.mRate;
                goto L1B;
            }
        }
        x = 0.0f;
    L1B:;
        s8 stunSwing = mEnemy->mStunSwing;
        if (x >= 0.15f) {
            if (x <= 0.7f) {
                mStunSwingRate = 1.0f;
            } else {
                s32 v = toInt((1.0f - x) * (f32)(u32)duration);
                if (v <= 1) v = 1;
                f32 stunSwingRate = mStunSwingRate;
                mStunSwingRate = stunSwingRate + (0.0f - stunSwingRate) * (1.0f / (f32)v);
            }
        } else {
            s32 v2 = toInt((0.15f - x) * (f32)(u32)duration);
            if (v2 <= 1) v2 = 1;
            f32 stunSwingRate2 = mStunSwingRate;
            mStunSwingRate = stunSwingRate2 + (1.0f - stunSwingRate2) * (1.0f / (f32)v2);
        }
        mStunSwingAngle = mStunSwingAngle - toInt(mStunSwingRate * 71582784.0f);
        mStunSwingSize = toInt(mStunSwingRate * (f32)(stunSwing >= 0 ? stunSwing * 0xB60B60 : 0x71C71C0));
        u32 time2 = mStunTimer.mTime;
        if (time2 < mStunTimer.mDuration) mStunTimer.mTime = (s32)time2 + 1;
        EnemyBase* enemy = mEnemy;
        if (enemy->mMoveKind != 2 && (enemy->mEnemyFlags & 16) != 0 && !enemy->mFloatsWhileStunned) {
            applyGravity(&mVelocity.y, true, getGravity());
            mEnemy->stopFall(&mVelocity.y);
        }
        if (mStunTimer.mTime >= mStunTimer.mDuration) {
            clearStun(0);
            return;
        }
        mEnemy->playSE2(sead::SafeString("SE_EN_FAINT"), NULL);
    }
}

void EnemyReaction::executeComeback()
{
    f32 x;
    f32 x5;
    mFrame++;
    bool v = tryFallWhileStunned();
    if (v) return;
    u32 duration = mTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mTimer.mTime;
        if ((s32)time != 0) {
            x5 = duration <= time ? 1.0f : (f32)(u32)time * mTimer.mRate;
            goto L1B;
        }
    }
    x5 = 0.0f;
L1B:;
    if (x5 >= 0.15f) {
        if (x5 <= 0.7f) {
            mShakeRate = 1.0f;
            mEnemy->playSE2(sead::SafeString("SE_EN_PRE_RETURN_FAINT"), NULL);
        } else {
            s32 v5 = toInt((1.0f - x5) * (f32)(u32)duration);
            if (v5 <= 1) v5 = 1;
            f32 shakeRate = mShakeRate;
            mShakeRate = shakeRate + (0.0f - shakeRate) * (1.0f / (f32)v5);
        }
    } else {
        s32 v6 = toInt((0.15f - x5) * (f32)(u32)duration);
        if (v6 <= 1) v6 = 1;
        f32 shakeRate2 = mShakeRate;
        mShakeRate = shakeRate2 + (1.0f - shakeRate2) * (1.0f / (f32)v6);
    }
    s32 shakeAngle = mShakeAngle;
    f32* p = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
    f32 x10 = (*p + p[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.048f * mShakeRate;
    mOffset.z = x10;
    mOffset.x = x10;
    mOffset.y = 0.0f;
    mShakeAngle = shakeAngle + 0x35555520;
    u32 time2 = mTimer.mTime;
    if (time2 < mTimer.mDuration) mTimer.mTime = (s32)time2 + 1;
    finishFrame(0, 0);
}

void EnemyReaction::exitFall(EnemyReactionKind next)
{
    f32 x = mScale.x;
    f32 y = mScale.y;
    f32 z = mScale.z;
    end(next);
    mScale.x = x;
    mScale.y = y;
    mScale.z = z;
    mFallPitch = 0;
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind != 5) enemy->setLife(0);
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus &= ~0x2000;
    u8 fallKind = mFallKind;
    if (fallKind == 1) {
        notifyEnd(cRT_FallToWater, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
        return;
    }
    if (fallKind == 2) {
        notifyEnd(cRT_FallToLava, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
        return;
    }
    if (fallKind == 3) {
        notifyEnd(cRT_FallToSinkingSand, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
        return;
    }
    notifyEnd(cRT_Fall, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
}

void EnemyReaction::exitNone(EnemyReactionKind next)
{
    EnemyBase* enemy = mEnemy;
    enemy->onReactionEnd(cRT_None, &mDamage);
}

void EnemyReaction::executeIceBreak()
{
    mFrame++;
    mDamage.clear();
    ((StateMachine<EnemyReaction>*)this)->change(0);
}

static f32 abs(f32 value)
{
    return value > 0.0f ? value : -value;
}

void EnemyReaction::enterFall()
{
    enum { cFallKind_Valley, cFallKind_Water, cFallKind_Lava, cFallKind_SinkingSand };

    begin();
    mFlags = (mFlags & ~8) | 1;
    mEnemy->mStatus &= ~1;
    switch (mStateMachine.mState) {
    case cRT_FallToWater:
    case cRT_FallToWaterNoStruggle:
        mFallKind = cFallKind_Water;
        break;
    case cRT_FallToLava:
    case cRT_FallToLavaNoStruggle:
        mFallKind = cFallKind_Lava;
        break;
    case cRT_FallToSinkingSand:
    case cRT_FallToSinkingSandNoStruggle:
        mFallKind = cFallKind_SinkingSand;
        break;
    default:
        mFallKind = cFallKind_Valley;
        break;
    }
    mEnemy->mDeathKind = mFallKind;
    mEnemy->mViewDistanceSq = -1.0f;
    mTimer.start(30);
    mFallPitch = (mEnemy->mEnemyFlags & 0x800) != 0 ? mEnemy->mPitch : 0;
    mEnemy->mEnemyFlags |= 0x800;
    mEnemy->mPitchSpeed = 0;
    mEnemy->mAngleSpeed = 0;
    mFallStartHeight = mEnemy->mPosition.y;
    mFallFrames = 0;
    mEnemy->mLifeBeforeFall = mEnemy->mLife;
    if (mEnemy->mMoveKind != 5) mEnemy->disablePush();

    if (mFallKind == cFallKind_Water && abs(mFallGroundHeight) < 0.25f) {
        fallIntoWater(mEnemy);
        mFallShrinkTimer.start(12);
        mTimer.start(30);
        mEnemy->mFlags |= 2;
        mStep = 2;
        mFallMoveTimer.start(10);
    } else if (mStateMachine.mState == cRT_Fall || mStateMachine.mState == cRT_FallToWater) {
        mStep = 0;
        mFallMoveTimer.start(30);
    } else {
        mStep = 1;
        mTimer.start(45);
        mFallMoveTimer.start(10);
        if (mFallKind == cFallKind_Valley || (mFallKind != cFallKind_Lava && abs(mFallGroundHeight) > 2.5f)) mEnemy->playSE("SE_EN_FALL", NULL);
    }

    s32 frames = mFallMoveTimer.mDuration - mFallMoveTimer.mTime;
    mVelocity.x = (mFallPosition.x - mEnemy->mPosition.x) / frames;
    mVelocity.z = (mFallPosition.z - mEnemy->mPosition.z) / frames;

    mEnemy->getAnim();
    mEnemy->getAnimFrame();
    mEnemy->mIsAnimStarted = false;
    mDamage.mDamage = 0;
    switch (mFallKind) {
    case cFallKind_Water:
        notifyStart(cRT_FallToWater, 31, 0, 0);
        break;
    case cFallKind_Lava:
        notifyStart(cRT_FallToLava, 31, 0, 0);
        break;
    case cFallKind_SinkingSand:
        notifyStart(cRT_FallToSinkingSand, 31, 0, 0);
        break;
    default:
        notifyStart(cRT_Fall, 31, 0, 0);
        break;
    }
    if (mFallAnim >= 0) mEnemy->changeAnim(mFallAnim, 10, false);
    mEnemy->getAnim();
    mEnemy->getAnimFrame();
    mEnemy->pauseAttack();
}

void EnemyReaction::enterNone()
{
    EnemyBase* enemy = mEnemy;
    enemy->mStatus |= 1;
    mDamage.mElement = 0;
    if ((mEnemy->mStatus & 128) == 0) {
        mDamage.unk2A = 1;
    } else {
        mDamage.unk2A = 0;
    }
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus |= 128;
    EnemyBase* enemy3 = mEnemy;
    enemy3->onReactionStart(cRT_None, &mDamage);
    mEnemy->mIsDying = false;
}

void EnemyReaction::clearStun(s32 restoresAttack)
{
    mStunTimer.mDuration = 0;
    mStunTimer.mRate = 0.0f;
    mStunTimer.mTime = 0;
    mStunSwingRate = 0.0f;
    mStunSwingAngle = 0;
    mStunSwingSize = 0;
    if (restoresAttack == 0) return;
    mEnemy->resumeAttack();
}

bool EnemyReaction::start(EnemyReactionKind reaction, HitInfo* hit, sead::Vector3f* direction, u8 damage, s32 angle, s32 force)
{
    if (reaction == cRT_None) {
        s32 state = (u8)mStateMachine.mState;
        if (state != 0) {
            ((StateMachine<EnemyReaction>*)this)->change(0);
            state = 1;
        }
        return state;
    }
    if (force == 0) {
        if ((u32)reaction < 0x21) {
            s32 state2 = (u8)mStateMachine.mState;
            if (state2 == 0 || ((u8)state2 < 0x15 && (reaction != cRT_AttackBack || (u8)state2 <= 3))) goto L28;
        }
        return false;
    }
L28:;
    mNextDamage.set(hit, direction, damage, mEnemy->getEffectHeight(hit->mKind), angle);
    ((StateMachine<EnemyReaction>*)this)->change(reaction);
    return true;
}

void playDamageSound(Actor* actor, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    s32 element = (s8)damage->mElement;
    s32 v = kind;
    s32 v2 = 1;
    if (v != v2) {
        v = element;
        v2 = 1;
    }
    if (v == v2) {
        actor->playSEAt("SE_EN_DAMAGE_FIRE", &damage->mPosition, NULL);
        return;
    }
    if (kind == 0xB) {
        actor->playSEAt("SE_EN_DAMAGE_TORNADE", &damage->mPosition, NULL);
        return;
    }
    if (kind == 2) {
        actor->playSEAt("SE_EN_DAMAGE_ICE", &damage->mPosition, NULL);
        return;
    }
    actor->playSEAt("SE_EN_DAMAGE", &damage->mPosition, NULL);
}

void EnemyReaction::executeIceFreeze()
{
    f32 b18;
    EnemyBase* enemy = mEnemy;
    u8 moveKind = enemy->mMoveKind;
    s32 v = (moveKind == 0 || moveKind == 5 || moveKind == 3 || moveKind == 4) && !enemy->mIsBoss && enemy->mLife > 0 ? 0 : 1;
    mFrame++;
    bool v2 = tryFallWhileStunned();
    if (!v2) {
        u8 moveKind2 = mEnemy->mMoveKind;
        if (moveKind2 == 0 || moveKind2 == 5) {
            u16 flags = mFlags;
            if (flags << 0x18 >= 0) {
                mFlags = flags | 128;
                b18 = 0.0f;
                FloorKind floorKind = getFloorKind(&mEnemy->mPosition, false, &b18, false);
                if (floorKind != cFloorKind_None) {
                    if (floorKind == cFloorKind_Normal) {
                        f32 x5 = b18 - mEnemy->mPosition.y;
                        if (!(x5 > 0.0f)) x5 = -x5;
                        if (x5 < 0.05f) goto L4C;
                    }
                    mTimer.mDuration = 0;
                    mTimer.mRate = 0.0f;
                    mTimer.mTime = 0;
                    finishFrame(1, 0);
                    return;
                }
            }
        }
    L4C:;
        if (mIceReactTimer.mTime >= mIceReactTimer.mDuration) mFlags |= 2;
        if (mIceColorTimer.mTime < mIceColorTimer.mDuration) {
            if ((u8)mStateMachine.mPrevState != 0x12) goto L66;
            s32 frame = sSceneMgr->mFrame;
            if (frame << 0x1E < 0) {
                mEnemy->clearIceColor();
                goto L66;
            }
        }
        mEnemy->setIceColor();
    L66:;
        if (v != 0 && mIceBreakTimer.mDuration <= mIceBreakTimer.mTime) {
            mTimer.mDuration = 0;
            mTimer.mRate = 0.0f;
            mTimer.mTime = 0;
            if (mEnemy->mLife <= 0) {
                ((StateMachine<EnemyReaction>*)this)->change(0x1F);
                return;
            }
        }
        u32 time = mIceBreakTimer.mTime;
        if (time < mIceBreakTimer.mDuration) mIceBreakTimer.mTime = (s32)time + 1;
        u32 time2 = mIceReactTimer.mTime;
        if (time2 < mIceReactTimer.mDuration) mIceReactTimer.mTime = (s32)time2 + 1;
        u32 time3 = mIceColorTimer.mTime;
        if (time3 < mIceColorTimer.mDuration) mIceColorTimer.mTime = (s32)time3 + 1;
        u32 time4 = mTimer.mTime;
        if (time4 < mTimer.mDuration) mTimer.mTime = (s32)time4 + 1;
        if (mEnemy->mMoveKind == 5) {
            finishFrame(0, 0);
            return;
        }
        finishFrame(0, 1);
    }
}

void EnemyReaction::executeKnockBack()
{
    if (mEnemy->mLife <= 0) {
        updateDieKnockBack(cRT_KnockBack);
        return;
    }
    if (!mWasStunned) {
        updateKnockBack(0, 0, 0, 0.8f, 0);
        return;
    }
    updateKnockBack(0, 0, 1, 0.8f, 1);
}

void EnemyReaction::endEffects()
{
    if (((xlink::HandleELink*)&mStunEffect)->isAlive()) {
        xlink::EventELink* stunEffect = mStunEffect;
        if (stunEffect && stunEffect->mId == mStunEffectId) {
            stunEffect->mFlags = stunEffect->mFlags & ~0x44 | 8;
            stunEffect->killEmitterSet();
        }
    }
    if (((xlink::HandleELink*)&mFireEffect)->isAlive()) {
        xlink::EventELink* fireEffect = mFireEffect;
        if (fireEffect && fireEffect->mId == mFireEffectId) {
            nw::eft::EmitterSet* emitterSet = fireEffect->mEffect.mEmitterSet;
            if (emitterSet && fireEffect->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            fireEffect->mFlags = fireEffect->mFlags & ~4 | 8;
        }
    }
    if (((xlink::HandleELink*)&mDeathEffect)->isAlive()) {
        xlink::EventELink* deathEffect = mDeathEffect;
        if (deathEffect && deathEffect->mId == mDeathEffectId) {
            nw::eft::EmitterSet* emitterSet2 = deathEffect->mEffect.mEmitterSet;
            if (emitterSet2 && deathEffect->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
            deathEffect->mFlags = deathEffect->mFlags & ~4 | 8;
        }
    }
}

void EnemyReaction::executeAttackBack()
{
    updateKnockBack(0, 0, 0, 0.8f, 0);
}

void EnemyReaction::exitLaunch(EnemyReactionKind next)
{
    s32 v = next == cRT_None && mEnemy->mLife <= 0 ? 1 : 0;
    end(next);
    mEnemy->resumeAttack();
    if (v == 0) {
        mOffset = sead::Vector3f::zero;
        mEnemy->mPitch = mLaunchPitch;
    } else {
        mFlags |= 1;
        EnemyBase* enemy = mEnemy;
        enemy->mStatus &= ~0x1000;
        EnemyBase* enemy2 = mEnemy;
        enemy2->mEnemyFlags &= ~1;
        enemy2->mParts.showModels(false);
    }
    mAngleSpeed = 0;
    notifyEnd(cRT_Launch, (EnemyReactionKind)(u8)next, mDamage.mKind, (s8)mDamage.mElement, 1);
}

void EnemyReaction::enterLaunch()
{
    f32 x7;
    begin();
    f32 x4 = 0.67f;
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy = mEnemy;
    enemy->mStatus |= 1;
    EnemyBase* enemy2 = mEnemy;
    enemy2->mEnemyFlags |= 0x800;
    if ((u32)((u8)mStateMachine.mPrevState - 0x15) <= 7 && func_004F7D10() != 0) x4 = 0.871f;
    mVelocity.y = x4;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    EnemyBase* enemy3 = mEnemy;
    f32 x5 = 0.0f;
    mLaunchPitch = enemy3->mPitch;
    mLaunchHeight = enemy3->mPosition.y;
    unk17C = enemy3->mPosition.y + 0.0f;
    if (x4 != x5) {
        f32 x6 = 0.0f;
        do {
            x4 -= 0.028f;
            if (-2.0f > x4) x4 = -2.0f;
            x6 += x4;
            x7 = x6;
            if (x5 < x6) x5 = x6;
        } while (!(x7 < 0.0f));
    }
    if ((u32)((u8)mStateMachine.mPrevState - 0x15) > 7) {
        mEnemy->playSE(sead::SafeString("SE_EN_DAMAGE_FIRE"), NULL);
    } else {
        mEnemy->playSE(sead::SafeString("SE_EN_DAMAGE_LAVA"), NULL);
    }
    mLaunchEndTimer.mDuration = 0x11;
    mLaunchEndTimer.mRate = 0.05882353f;
    mLaunchEndTimer.mTime = 0;
    notifyStart(cRT_Launch, 1, 1, 1);
    mEnemy->pauseAttack();
    EnemyBase* enemy4 = mEnemy;
    s8 stunAnim = enemy4->mStunAnim;
    if (stunAnim >= 0) enemy4->changeAnim(stunAnim, -1, 1);
    s16 launchAnim = mLaunchAnim;
    if (launchAnim >= 0) mEnemy->playAnim(launchAnim, -1, 0);
    mFallCheckHeight = 0.0f;
    mIsFallChecked = false;
    EnemyBase* enemy5 = mEnemy;
    mFallCheckHeight = enemy5->mPosition.y + 0.1f;
    enemy5->disableCodes5And6();
    EnemyBase* enemy6 = mEnemy;
    enemy6->mStatus |= (s32)0xC0000000;
    mEnemy->playSE(sead::SafeString("SE_EN_FR_LAUNCH"), NULL);
}

EnemyDieKnockBack::EnemyDieKnockBack()
{
    f32 y;
    f32 z;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mTurnTimer.mTime = 0;
    mTurnTimer.mDuration = 0;
    mTurnTimer.mRate = 1.0f;
    mEndVelocity.x = 0.0f;
    mEndVelocity.y = 0.0f;
    mEndVelocity.z = 0.0f;
    mTurnAngle = 0;
    mFlatEndTimer.mTime = 0;
    mFlatEndTimer.mDuration = 0;
    mFlatEndTimer.mRate = 1.0f;
    mIsFlatEnd = false;
    mFlattenTimer.mTime = 0;
    mFlattenTimer.mDuration = 0;
    mFlattenTimer.mRate = 1.0f;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mFlatOffset.x = sead::Vector3f::zero.x;
    mFlatOffset.y = y;
    mFlatOffset.z = z;
    mCurrentAnim = -1;
    mAnim = -1;
    mLandAnim = -1;
    mFrames = 0xC;
    mTurnFrames = 4;
    mAnimBlend = 2;
    mTurnsAway = false;
    unk57 = 1;
    mSpeed = 0.3f;
    mEndSpeed = 0.0f;
    mTurnMask = 0;
}

void EnemyReaction::slowAtWall(f32 rate)
{
    sead::Vector3f vector;
    f32 x;
    f32 z;
    vector = mVelocity;
    vector.y = 0.0f;
    vector.normalize();
    s32* p = &mEnemy->mSoundSources.mCount;
    f32 p2 = flt(p[100]);
    if (vector.x * p2 < 0.0f) {
        f32 x5 = mVelocity.x;
        if (!(p2 > 0.0f)) p2 = -p2;
        mVelocity.x = x5 * (rate + (1.0f - rate) * (1.0f - p2));
    }
    f32 p3 = flt(p[102]);
    if (vector.z * p3 < 0.0f) {
        z = mVelocity.z;
        if (!(p3 > 0.0f)) p3 = -p3;
        mVelocity.z = z * (rate + (1.0f - rate) * (1.0f - p3));
    }
}

void EnemyReaction::executeDalianFaint()
{
    s32 v;
    s32 faintFramesLeft;
    s32 v2;
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind != 5) {
        faintFramesLeft = 0x12C;
    } else {
        if (enemy->mFaintFramesLeft == 0) enemy->mFaintFramesLeft = enemy->mFaintFrames;
        faintFramesLeft = mEnemy->mFaintFramesLeft;
    }
    if (mEnemy->mMoveKind == 2) {
        v = 0;
        faintFramesLeft = v;
        v2 = v;
    } else {
        v = 1;
        v2 = 7;
    }
    updateKnockBack(v2, faintFramesLeft, v, 0.8f, 0);
}

void EnemyReaction::executeDrinkPurple()
{
    if (mEnemy->mLife <= 0) {
        updateDieKnockBack(cRT_SmallKnockBack);
        return;
    }
    if (!mWasStunned) {
        updateKnockBack(0, 0, 0, 0.8f, 0);
        return;
    }
    updateKnockBack(0, 0, 1, 0.8f, 1);
}

void EnemyReaction::executeHammerBreak()
{
    s32 v;
    f32 x;
    s32 v2;
    f32 y;
    mFrame++;
    u32 duration = mTimer.mDuration;
    if ((s32)duration == 0) {
        x = 1.0f;
        v = 1;
        v2 = 0;
    } else {
        u32 time = mTimer.mTime;
        v = 0;
        x = (s32)time == 0 ? 0.0f : (duration <= time ? 1.0f : (f32)(u32)time * mTimer.mRate);
        v2 = duration - time;
    }
    f32* p = &mEnemy->mScale;
    f32 p2 = *p;
    *p = p2 + (1.0f - p2) * (1.0f / (f32)(v2 > 1 ? v2 : 1));
    f32* p3 = &mEnemy->mModelOffset.y;
    f32 p32 = *p3;
    *p3 = p32 + (0.0f - p32) * (1.0f / (f32)(v2 <= 1 ? 1 : v2));
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    EnemyBase* enemy = mEnemy;
    f32 x2 = playerPosition->y + 0.01f;
    y = enemy->mPosition.y;
    if (y > x2) {
        if (v2 <= 1) v2 = 1;
        enemy->mPosition.y = y + (x2 - y) * (1.0f / (f32)v2);
    }
    if (v == 0) {
        EnemyBase* enemy2 = mEnemy;
        enemy2->mParts.setTiltBackRate((1.0f - x) * enemy2->mProfile->mShapeTable.mTiltBackRate);
    }
    u32 time2 = mTimer.mTime;
    if (time2 < mTimer.mDuration) {
        mTimer.mTime = (s32)time2 + 1;
        finishFrame(0, 0);
        return;
    }
    mDamage.clear();
    ((StateMachine<EnemyReaction>*)this)->change(0);
}

void EnemyReaction::enterBoyoyon()
{
    startKnockBack(cRT_Boyoyon, 16, false, 0.28f);
}

void EnemyReaction::executeSinkingSand()
{
    f32 x;
    mFrame++;
    u32 duration = mTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mTimer.mTime;
        if ((s32)time != 0) {
            x = duration <= time ? 1.0f : (f32)(u32)time * mTimer.mRate;
            goto L12;
        }
    }
    x = 0.0f;
L12:;
    mOffset.x = 0.0f;
    mOffset.y = x * -2.0f;
    mOffset.z = 0.0f;
    mEnemy->mPitch = toInt(x * -357913920.0f);
    u32 time2 = mTimer.mTime;
    if (time2 < mTimer.mDuration) mTimer.mTime = (s32)time2 + 1;
    finishFrame(0, 0);
}

bool isWithoutGround(sead::Vector3f* position)
{
    s32 v;
    if (getGroundKind(position, NULL, false) != 4) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void startHitLight(EnemyDamage* damage)
{
    sead::Vector3f vector;
    s32 damage2 = damage->mDamage;
    vector = damage->mPosition;
    s8 kind = damage->mKind;
    if (damage2 != 0) damage2 = 1;
    if (kind != 0) {
        if (kind != 5) {
            if (kind == 8) goto L17;
            if (kind != 16) return;
        }
        u8 swordKind = damage->mSwordKind;
        if (damage2 == 0) {
            createSwordReboundLight(&vector, swordKind);
            return;
        }
        createSwordHitLight(&vector, swordKind);
        return;
    }
L17:;
    if (damage->mElement != 1 && damage2 != 0) createStampHitLight(&vector);
}

void EnemyReaction::finishFrame(s32 checksFall, s32 comesBack)
{
    EnemyBase* enemy = mEnemy;
    s32 v = comesBack;
    u8 moveKind = enemy->mMoveKind;
    if (moveKind == 5) v = 0;
    if ((moveKind == 0 || moveKind == 5) && (u32)((u8)mStateMachine.mState - 0x15) > 7) enemy->stopFall(&mVelocity.y);
    if (mTimer.mTime < mTimer.mDuration) {
        if ((mFlags & 8) != 0) {
            EnemyBase* enemy2 = mEnemy;
            enemy2->mStatus |= 0x4000000;
        }
    } else {
        if (checksFall != 0 && tryFall(1, NULL, false, 0)) return;
        if (v == 0) {
            mDamage.clear();
            ((StateMachine<EnemyReaction>*)this)->change(0);
        } else {
            ((StateMachine<EnemyReaction>*)this)->change(2);
        }
    }
    updateStun();
}

s32 Actor::getFreezeFrames()
{
    return ::getFreezeFrames();
}

s32 getFreezeFrames()
{
    return 0xB4;
}

void EnemyReaction::executeBigKnockBack()
{
    if (mEnemy->mLife <= 0) {
        updateDieKnockBack(cRT_BigKnockBack);
        return;
    }
    if (!mWasStunned) {
        updateKnockBack(0, 0, 0, 0.8f, 0);
        return;
    }
    updateKnockBack(0, 0, 1, 0.8f, 1);
}

void EnemyReaction::exitComeback(EnemyReactionKind next)
{
    end(next);
    mEnemy->resumeAttack();
    mOffset = sead::Vector3f::zero;
    if (next != cRT_IceBreak) mEnemy->clearIceColor();
    notifyEnd(cRT_Comeback, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
}

void EnemyReaction::exitIceBreak(EnemyReactionKind next)
{
    end(next);
    notifyEnd(cRT_IceBreak, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
}

void EnemyReaction::executeIceKnockBack()
{
    updateKnockBack(0, 0, 0, 0.8f, 0);
}

void EnemyReaction::enterComeback()
{
    begin();
    mFlags = mFlags & ~8 | 1;
    if (!mEnemy->isFrozen()) {
        mTimer.mDuration = 0x3C;
        mTimer.mRate = 0.016666668f;
        mTimer.mTime = 0;
    } else {
        u16 comebackFrames = mComebackFrames;
        mTimer.mDuration = comebackFrames;
        if (comebackFrames == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)comebackFrames;
        }
        mTimer.mTime = 0;
    }
    mEnemy->mPitchSpeed = 0;
    mEnemy->mAngleSpeed = 0;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
    mFlags |= 2;
    mDamage.mDamage = 0;
    EnemyBase* enemy = mEnemy;
    enemy->mStatus |= 0x800;
    notifyStart(cRT_Comeback, 0x1F, 0, 0);
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus &= ~0x800;
    mEnemy->pauseAttack();
    Timer* timer = &mEnemy->mInvincibleTimer;
    field<s32>(timer, 0xD0) = 0;
    if (0 == 0) {
        field<f32>(timer, 0xD4) = 0.0f;
    } else {
        field<f32>(timer, 0xD4) = 1.0f / (f32)(u32)0;
    }
    field<s32>(timer, 0xCC) = 0;
}

void EnemyReaction::executeSandRodFaint()
{
    s32 faintFramesLeft;
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind != 5) {
        faintFramesLeft = 0x78;
    } else {
        if (enemy->mFaintFramesLeft == 0) enemy->mFaintFramesLeft = enemy->mFaintFrames;
        faintFramesLeft = mEnemy->mFaintFramesLeft;
    }
    updateKnockBack(7, faintFramesLeft, 1, 0.8f, 0);
}

// Starts the fall that fits the pit, water, lava or sand below; it moves the enemy away from the rim.
bool EnemyReaction::tryFall(s32 struggles, sead::Vector3f* position, bool a3, s32 checksAround)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 ba4[5];
    sead::Vector3f vector;
    s32 enemyDamage[17];
    s32 b3c[2];
    f32 x6;
    f32 z;
    s32 v3;
    s32 v4;
    s32 v8;
    f32 x;
    f32 y;
    s32 v;
    if ((u32)((u8)mStateMachine.mState - 0x15) > 7) {
        u8 moveKind = mEnemy->mMoveKind;
        if (moveKind == 0 || moveKind == 5) {
            field<f32>(b3c, 0x0) = 0.0f;
            if (!position) {
                EnemyBase* enemy = mEnemy;
                x = enemy->mPosition.x;
                y = enemy->mPosition.y;
                vector.z = enemy->mPosition.z;
                vector.x = x;
                vector.y = y;
            } else {
                vector = *position;
            }
            s32 groundKind = getGroundKind(&vector, (f32*)b3c, a3);
            if (groundKind != 4) {
                if (checksAround != 0) {
                    if ((data_0070AEE0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070AEE0) != 0) {
                        data_00745614 = 0.02f;
                        data_00745618 = 0.0f;
                        data_0074561C = 0.01f;
                        data_00745620 = -0.02f;
                        data_00745624 = 0.0f;
                        data_00745628 = -0.01f;
                    }
                    for (s32 i = 0; (u32)i < 2; i++) {
                        ((sead::Vector3f*)((EnemyDamage*)enemyDamage))->setAdd(vector, *(sead::Vector3f*)(i * 0xC + (s32)&data_00745614));
                        copy<3>((void*)((s32)ba4 + 4), ((EnemyDamage*)enemyDamage));
                        field<f32>(ba4, 0x10) = 0.0f;
                        FloorKind floorKind = getFloorKind((sead::Vector3f*)((s32)ba4 + 4), false, (f32*)((s32)ba4 + 16), a3);
                        if ((u32)floorKind >= 5) floorKind = cFloorKind_Normal;
                        if (floorKind != groundKind) return false;
                    }
                }
                if (groundKind == 1) {
                    (s32&)((EnemyDamage*)enemyDamage)->mAttackDirection.y = 1;
                } else {
                    ((EnemyDamage*)enemyDamage)->mAttackDirection.y = 0.0f;
                    if (groundKind == 2) {
                        v = 1;
                        goto L66;
                    }
                }
                v = 0;
                if (groundKind == 3) {
                    x6 = 1e-45f;
                    goto L67;
                }
            L66:;
                x6 = 0.0f;
            L67:;
                EnemyBase* enemy2 = mEnemy;
                s16 life = enemy2->mLife;
                ((EnemyDamage*)enemyDamage)->mAttackDirection.z = x6;
                if (life > 0 || enemy2->mMoveKind == 5) {
                    f32 collisionRadius = enemy2->mCollisionRadius;
                    s32 v2 = bits(((EnemyDamage*)enemyDamage)->mAttackDirection.y);
                    f32 x7 = sead::Vector3f::zero.x;
                    f32 y2 = sead::Vector3f::zero.y;
                    z = sead::Vector3f::zero.z;
                    f32 x8 = collisionRadius * (v2 != 0 ? 0.81f : 0.6f);
                    s32 j = 0;
                    if (v2 != 0) {
                        v3 = 8;
                        v4 = 0x20000000;
                    } else {
                        v3 = 4;
                        v4 = 0x40000000;
                    }
                    ((EnemyDamage*)enemyDamage)->mPosition.x = x7;
                    ((EnemyDamage*)enemyDamage)->mPosition.y = y2;
                    ((EnemyDamage*)enemyDamage)->mPosition.z = z;
                    s32 v5 = j;
                    s32 k = 0;
                    if (v3 != 0) {
                        do {
                            makeVector((sead::Vector3f*)((s32)ba4 + 8), v5, collisionRadius);
                            field<f32>(ba4, 0xC) = 0.0f;
                            vector2.setAdd(vector, *(sead::Vector3f*)((s32)ba4 + 8));
                            f32 x17 = vector2.x;
                            f32 y3 = vector2.y;
                            f32 z2 = vector2.z;
                            field<f32>(ba4, 0x4) = 0.0f;
                            vector3.x = x17;
                            vector3.y = y3;
                            vector3.z = z2;
                            FloorKind floorKind7 = getFloorKind(&vector3, false, (f32*)((s32)ba4 + 4), false);
                            if ((u32)floorKind7 >= 5) floorKind7 = cFloorKind_Normal;
                            if (floorKind7 == groundKind) {
                                j++;
                                ((EnemyDamage*)enemyDamage)->mPosition.x += field<f32>(ba4, 0x8);
                                ((EnemyDamage*)enemyDamage)->mPosition.z += field<f32>(ba4, 0x10);
                            }
                            k++;
                            v5 += v4;
                        } while ((u32)v3 > (u32)k);
                        if (j != 0) {
                            sead::Vector3f average;
                            average.setDiv(*(sead::Vector3f*)((EnemyDamage*)enemyDamage), (f32)(u32)j);
                            field<f32>(ba4, 0x0) = average.x;
                            field<f32>(ba4, 0x8) = average.z;
                            field<f32>(ba4, 0x4) = 0.0f;
                            ((sead::Vector3f*)ba4)->normalize();
                            f32 x25 = field<f32>(ba4, 0x0) * x8;
                            field<f32>(ba4, 0x0) = x25;
                            f32 x26 = field<f32>(ba4, 0x8) * x8;
                            field<f32>(ba4, 0x8) = x26;
                            vector.x += x25;
                            vector.z += x26;
                        }
                    }
                    mFallGroundHeight = field<f32>(b3c, 0x0);
                    mFallPosition = vector;
                    if (bits(((EnemyDamage*)enemyDamage)->mAttackDirection.y) == 0) {
                        v8 = bits(((EnemyDamage*)enemyDamage)->mAttackDirection.z) == 0 ? (v == 0 ? (struggles != 0 ? 0x15 : 0x16) : (struggles != 0 ? 0x19 : 0x1A)) : (struggles != 0 ? 0x1B : 0x1C);
                    } else {
                        v8 = struggles != 0 ? 0x17 : 0x18;
                    }
                    if (mEnemy->mMoveKind == 5 && (u8)mStateMachine.mState == 0) {
                        new (((EnemyDamage*)enemyDamage)) EnemyDamage();
                        EnemyBase* enemy3 = mEnemy;
                        EnemyReactionKind v9 = enemy3->selectReaction((EnemyReactionKind)v8, ((EnemyDamage*)enemyDamage));
                        if ((u32)((u8)v9 - 0x15) > 7) return false;
                        ((StateMachine<EnemyReaction>*)this)->change(v9);
                        return true;
                    }
                    ((StateMachine<EnemyReaction>*)this)->change(v8);
                } else {
                    enemy2->mDeathKind = 9;
                    mDamage.clear();
                    ((StateMachine<EnemyReaction>*)this)->change(0);
                }
                return true;
            }
        }
    }
    return false;
}

void EnemyReaction::startStun(s32 frames, s32 a2)
{
    if (!((xlink::HandleELink*)&mStunEffect)->isAlive()) {
        mEnemy->mEventPlayer.startEffect((xlink::HandleELink*)&mStunEffect, "ReactStun");
        mStunTimer.mDuration = frames;
        if (frames == 0) {
            mStunTimer.mRate = 0.0f;
        } else {
            mStunTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStunTimer.mTime = 0;
        mStunSwingRate = 0.0f;
        mStunSwingAngle = 0;
        mStunSwingSize = 0;
        if (frames != 0) {
            EnemyBase* enemy = mEnemy;
            s8 stunAnim = enemy->mStunAnim;
            if (stunAnim >= 0) enemy->changeAnim(stunAnim, -1, 1);
            mEnemy->pauseAttack();
            mEnemy->disablePush();
        }
        if (a2 != 0) {
            Timer* timer = &mEnemy->mInvincibleTimer;
            field<s32>(timer, 0xD0) = frames;
            if (frames == 0) {
                field<f32>(timer, 0xD4) = 0.0f;
            } else {
                field<f32>(timer, 0xD4) = 1.0f / (f32)(u32)frames;
            }
            field<s32>(timer, 0xCC) = 0;
        }
    }
}

void EnemyReaction::notifyEnd(EnemyReactionKind reaction, EnemyReactionKind next, s8 kind, u8 element, s32 clearColor)
{
    s32 enemyDamage[18];
    memcpy(((EnemyDamage*)enemyDamage), &mDamage, 0x44);
    ((EnemyDamage*)enemyDamage)->mElement = element;
    ((EnemyDamage*)enemyDamage)->mKind = kind;
    EnemyBase* enemy = mEnemy;
    enemy->onReactionEnd(reaction, ((EnemyDamage*)enemyDamage));
    if (clearColor != 0) mEnemy->setColor(1);
}

void EnemyReaction::exitIceFreeze(EnemyReactionKind next)
{
    s32 v = 1;
    end(next);
    mEnemy->resumeAttack();
    if (next == cRT_IceKnockBack || next == cRT_IceFreeze || next == cRT_Comeback || next == cRT_IceBreak) {
        v = 0;
    } else {
        mEnemy->clearIceColor();
    }
    notifyEnd(cRT_IceFreeze, (EnemyReactionKind)(u8)next, mDamage.mKind, (s8)mDamage.mElement, v);
}

void EnemyReaction::exitKnockBack(EnemyReactionKind next)
{
    if (mEnemy->mLife > 0) {
        endKnockBack(cRT_KnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    endDieKnockBack(cRT_KnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterIceFreeze()
{
    s32 v5;
    f32 x5;
    begin();
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy = mEnemy;
    enemy->mStatus &= ~1;
    mEnemy->pauseAttack();
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus |= (s32)0x80000000;
    EnemyBase* enemy3 = mEnemy;
    if (enemy3->mMoveKind == 5) {
        x5 = 0.016666668f;
        v5 = 0;
        mTimer.mDuration = 0x3C;
    } else {
        v5 = 0;
        u16 freezeFrames = mFreezeFrames;
        mTimer.mDuration = freezeFrames;
        if (freezeFrames != 0) {
            mTimer.mRate = 1.0f / (f32)(u32)freezeFrames;
            goto L21;
        }
        x5 = 0.0f;
    }
    mTimer.mRate = x5;
L21:;
    mTimer.mTime = v5;
    enemy3->setIceColor();
    mIceBreakTimer.mDuration = 0x1E;
    mIceBreakTimer.mRate = 0.033333335f;
    mIceBreakTimer.mTime = 0;
    mIceReactTimer.mDuration = 0xF;
    mIceReactTimer.mRate = 0.06666667f;
    mIceReactTimer.mTime = 0;
    mIceColorTimer.mDuration = 3;
    mIceColorTimer.mRate = 0.33333334f;
    mIceColorTimer.mTime = 0;
    EnemyBase* enemy4 = mEnemy;
    enemy4->mStatus |= 0x800;
    notifyStart(cRT_IceFreeze, mDamage.mKind, (s8)mDamage.mElement, 0);
    EnemyBase* enemy5 = mEnemy;
    enemy5->mStatus &= ~0x800;
}

void EnemyReaction::enterKnockBack()
{
    if (mEnemy->mLife <= 0) {
        startDieKnockBack(cRT_KnockBack, 1.0f);
        return;
    }
    checkStunned();
    startKnockBack(cRT_KnockBack, 0xC, mWasStunned, 0.3f);
}

void EnemyReaction::executeTornadoFreeze()
{
    s32 v18;
    s32 v19;
    EnemyBase* enemy = mEnemy;
    u8 moveKind = enemy->mMoveKind;
    if (moveKind != 0 && moveKind != 4 && moveKind != 5) {
        if (!mIsTornadoStun || moveKind == 2) {
            v18 = 0;
            v19 = 0x32;
        } else {
            v18 = 0x96;
            v19 = 1;
        }
        enemy->setTornadoInvincible(v19);
        if (mEnemy->mLife > 0) {
            updateKnockBack(0, v18, 1, 0.8f, 0);
            return;
        }
        updateDieKnockBack(cRT_TornadoFreeze);
        return;
    }
    mFrame++;
    f32 tornadoGravity = mTornadoGravity;
    f32 y = mVelocity.y;
    if (tornadoGravity <= 0.0f) tornadoGravity = 0.022f;
    f32 x = y - tornadoGravity;
    mVelocity.y = x;
    EnemyBase* enemy2 = mEnemy;
    f32 x2 = enemy2->mCurrentCollisionRadius - 0.00001f;
    if (!(x2 > 0.0f)) x2 = -x2;
    f32 x3 = -x2;
    if (x < x3) x = x3;
    mVelocity.y = x;
    if (!mIsFallChecked) {
        f32 y2 = enemy2->mPrevPosition.y;
        f32 fallCheckHeight = mFallCheckHeight;
        if (y2 > fallCheckHeight && y2 + x <= fallCheckHeight) {
            mIsFallChecked = true;
            bool v = tryFall(1, NULL, false, 0);
            if (v) return;
        }
    }
    f32 y3 = mVelocity.y;
    EnemyBase* enemy3 = mEnemy;
    if (!(y3 <= 0.0f)) {
        if ((enemy3->mStatus & 0x800000) == 0) goto LA6;
        mVelocity.y = 0.0f;
    } else {
        bool v3 = enemy3->isOnGround();
        if (v3) {
            EnemyBase* enemy4 = mEnemy;
            if (enemy4->mLife <= 0) goto L9A;
            mAngleSpeed = 0;
            enemy4->mAngle = mStartAngle;
            if (mStep < 2) {
                mFlags |= 2;
                mVelocity.y = y3 * -0.22f;
                if (mStep == 0) {
                    EnemyBase* enemy5 = mEnemy;
                    enemy5->onBound();
                }
            } else {
                mVelocity.y = getGroundVelocityY();
            }
            s32 v6 = (u8)(mStep + 1);
            mStep = v6;
            if (v6 != 2) goto LA6;
            if (mEnemy->mMoveKind == 5) goto L9A;
            if (mIsTornadoStun) {
                startStun(mTimer.mDuration - mTimer.mTime, 1);
                goto LA6;
            }
            mTimer.mDuration = 0;
            mTimer.mRate = 0.0f;
            mTimer.mTime = 0;
            goto LB1;
        }
        u32 time = mTornadoEndTimer.mTime;
        u32 duration = mTornadoEndTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTornadoEndTimer.mTime = time;
        }
        if (time < duration) goto LA6;
    }
    if (mEnemy->mLife > 0) goto LA6;
L9A:;
    mDamage.clear();
    ((StateMachine<EnemyReaction>*)this)->change(0);
    return;
LA6:;
    if (mStep < 2) {
        mEnemy->setTornadoInvincible(0xC);
    } else {
        u32 time2 = mTimer.mTime;
        if (time2 < mTimer.mDuration) mTimer.mTime = (s32)time2 + 1;
    }
LB1:;
    EnemyBase* enemy6 = mEnemy;
    s32 v13 = mAngleSpeed + enemy6->mAngle;
    enemy6->mAngle = v13;
    u16 tornadoFrame = mTornadoFrame;
    u16 tornadoFrames = mTornadoFrames;
    if (tornadoFrame >= tornadoFrames) {
        mOffset = sead::Vector3f::zero;
    } else {
        f32* p = &sSinCosTable[((u32)v13 >> 0x18) * 4];
        s32 angle = mEnemy->mAngle;
        f32* p2 = &sSinCosTable[((u32)angle >> 0x18) * 4 + 2];
        f32 x25 = (f32)(u32)tornadoFrame / (f32)(u32)tornadoFrames;
        f32 x26 = x25 < 0.5f ? x25 * 2.0f * 0.15f : (1.0f - (x25 - 0.5f) * 2.0f) * 0.15f;
        f32 x27 = (*p2 + p2[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * x26;
        mOffset.x = (*p + p[1] * ((f32)(u32)(v13 & 0xFFFFFF) * 5.9604645e-8f)) * x26;
        mOffset.y = 0.0f;
        mOffset.z = x27;
        mTornadoFrame++;
    }
    u32 time3 = mBlinkTimer.mTime;
    u32 duration2 = mBlinkTimer.mDuration;
    if (time3 < duration2) {
        time3 = (s32)time3 + 1;
        mBlinkTimer.mTime = time3;
    }
    if (time3 >= duration2) mFlags &= ~8;
    if (mTimer.mDuration > mTimer.mTime || !mIsTornadoStun || mEnemy->mMoveKind == 5) {
        finishFrame(0, mIsTornadoStun);
        return;
    }
    ((StateMachine<EnemyReaction>*)this)->change(2);
    return;
}

void EnemyReaction::executeZeroKnockBack()
{
    if (mEnemy->mLife <= 0) {
        updateDieKnockBack(cRT_ZeroKnockBack);
        return;
    }
    if (!mWasStunned) {
        updateKnockBack(0, 0, 0, 0.8f, 0);
        return;
    }
    updateKnockBack(0, 0, 1, 0.8f, 1);
}

void EnemyReaction::end(EnemyReactionKind next)
{
    f32 x;
    s32 v;
    if (mEnemy->mLife <= 0 && next == cRT_None) {
        v = 1;
    } else {
        v = 0;
        mScale.z = 1.0f;
        mScale.y = 1.0f;
        mScale.x = 1.0f;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    mAngleOffset = 0;
    if (v == 0) mOffset = sead::Vector3f::zero;
    EnemyBase* enemy = mEnemy;
    if (enemy->mHitEffectTimer.mTime >= enemy->mHitEffectTimer.mDuration) endEffects();
    mFlags = 0;
    if (v == 0) {
        s32 v4 = unk3A & 16;
        EnemyBase* enemy2 = mEnemy;
        s32 enemyFlags = enemy2->mEnemyFlags;
        enemy2->mEnemyFlags = (s32)((u32)v4 >> 4) != 0 ? enemyFlags | 0x800 : enemyFlags & ~0x800;
    }
    EnemyBase* enemy3 = mEnemy;
    if (enemy3->mLife > 0) {
        enemy3->mPushRate = mSavedPushRate;
    } else {
        enemy3->disablePush();
    }
    EnemyBase* enemy4 = mEnemy;
    s32 v6 = enemy4->mStatus & 0x3FFFFFFF;
    enemy4->mStatus = v6;
    mEnemy->mStatus = v6 | 0x2000;
    mEnemy->mCodeMask = mSavedCollisionMask;
    if (v == 0) mEnemy->mScale = mSavedScale;
    clearStun(1);
}

void EnemyReaction::exitAttackBack(EnemyReactionKind next)
{
    endKnockBack(cRT_AttackBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterAttackBack()
{
    startKnockBack(cRT_AttackBack, 8, false, 0.25f);
}

void EnemyReaction::executeSmallKnockBack()
{
    if (mEnemy->mLife <= 0) {
        updateDieKnockBack(cRT_SmallKnockBack);
        return;
    }
    if (!mWasStunned) {
        updateKnockBack(0, 0, 0, 0.8f, 0);
        return;
    }
    updateKnockBack(0, 0, 1, 0.8f, 1);
}

void EnemyReaction::notifyStart(EnemyReactionKind reaction, s8 kind, s32 element, s32 a4)
{
    s32 enemyDamage[18];
    memcpy(((EnemyDamage*)enemyDamage), &mDamage, 0x44);
    ((EnemyDamage*)enemyDamage)->mKind = kind;
    ((EnemyDamage*)enemyDamage)->mElement = element;
    if ((mEnemy->mStatus & 128) != 0) {
        ((EnemyDamage*)enemyDamage)->unk2A = 0;
    } else {
        ((EnemyDamage*)enemyDamage)->unk2A = 1;
    }
    EnemyBase* enemy = mEnemy;
    enemy->mStatus |= 128;
    EnemyBase* enemy2 = mEnemy;
    enemy2->onReactionStart(reaction, ((EnemyDamage*)enemyDamage));
    EnemyBase* enemy3 = mEnemy;
    if (reaction == cRT_None) {
        enemy3->mIsDying = false;
    } else if (enemy3->mLife <= 0) {
        enemy3->mIsDying = true;
    }
    startEffect(((EnemyDamage*)enemyDamage), 1, a4);
    EnemyBase* enemy4 = mEnemy;
    mSavedPushRate = enemy4->mPushRate;
    mSavedCollisionMask = enemy4->mCodeMask;
}

void EnemyReaction::exitDalianFaint(EnemyReactionKind next)
{
    endKnockBack(cRT_DalianFaint, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::exitDrinkPurple(EnemyReactionKind next)
{
    if (mEnemy->mLife > 0) {
        endKnockBack(cRT_SmallKnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    endDieKnockBack(cRT_SmallKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::exitHammerBreak(EnemyReactionKind next)
{
    end(next);
    if (next == cRT_None && mEnemy->mLife <= 0) mFlags |= 1;
    notifyEnd(cRT_HammerBreak, (EnemyReactionKind)(u8)next, 8, 0, 1);
}

void EnemyReaction::exitSinkingSand(EnemyReactionKind next)
{
    end(next);
    mEnemy->resumeAttack();
    mOffset = sead::Vector3f::zero;
    mEnemy->mPitch = mLaunchPitch;
    notifyEnd(cRT_SinkingSand, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
}

void EnemyReaction::enterDalianFaint()
{
    if (mEnemy->mMoveKind == 2) {
        startKnockBack(cRT_DalianFaint, 7, false, 0.22f);
    } else {
        startKnockBack(cRT_DalianFaint, 1, false, 0.22f);
    }
    mFlags |= 8;
}

void EnemyReaction::enterDrinkPurple()
{
    if (mEnemy->mLife <= 0) {
        startDieKnockBack(cRT_SmallKnockBack, 0.65f);
        return;
    }
    checkStunned();
    startKnockBack(cRT_SmallKnockBack, 8, mWasStunned, 0.25f);
}

void EnemyReaction::enterHammerBreak()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    begin();
    mFlags &= ~8;
    EnemyBase* enemy = mEnemy;
    enemy->mEnemyFlags &= ~0xC;
    mEnemy->setLife(0);
    mEnemy->mDeathKind = 6;
    vector.setSub(mDamage.mAttackerPosition, mEnemy->mPosition);
    f32 x8 = vector.x;
    f32 z = vector.z;
    vector2.x = x8;
    vector2.z = z;
    vector2.y = 0.0f;
    if (__builtin_sqrtf(x8 * x8 + z * z) > 0.3f) {
        vector2.normalize();
        vector2.setMul(vector2, 0.3f);
    }
    f32 z2 = vector2.z;
    mOffset.x = vector2.x;
    mOffset.y = 0.0f;
    mOffset.z = z2;
    EnemyBase* enemy2 = mEnemy;
    enemy2->mModelOffset.y = enemy2->mDieModelHeight;
    EnemyBase* enemy3 = mEnemy;
    s32 v4 = enemy3->mEnemyFlags & ~4;
    enemy3->mEnemyFlags = v4;
    mEnemy->mEnemyFlags = v4 & ~8;
    mTimer.mDuration = 0;
    mTimer.mRate = 0.0f;
    mTimer.mTime = 0;
    s32 v5 = mEnemy->getAnim();
    f32 x16 = mEnemy->getAnimFrame();
    mEnemy->mIsAnimStarted = false;
    notifyStart(cRT_HammerBreak, 8, 0, 0);
    s32 v8 = mEnemy->getAnim();
    f32 animFrame5 = mEnemy->getAnimFrame();
    EnemyBase* enemy4 = mEnemy;
    if (enemy4->mIsAnimStarted || v5 != v8 || x16 != animFrame5) {
        s32 v9 = toUInt(enemy4->getAnimFrameMax());
        if ((u32)v9 > mTimer.mDuration) {
            mTimer.mDuration = v9;
            if (v9 == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)v9;
            }
            mTimer.mTime = 0;
            EnemyBase* enemy5 = mEnemy;
            enemy5->startDeathEffect(6, enemy5->mBreakMaterial);
            mEnemy->mDeathKind = 7;
        }
    }
    mEnemy->pauseAttack();
}

void EnemyReaction::enterSinkingSand()
{
    begin();
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy = mEnemy;
    enemy->mStatus &= ~1;
    mEnemy->pauseAttack();
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus |= (s32)0x80000000;
    mTimer.mDuration = 0x8C;
    mTimer.mRate = 0.007142857f;
    mTimer.mTime = 0;
    EnemyBase* enemy3 = mEnemy;
    enemy3->mEnemyFlags |= 0x800;
    s16 launchAnim = mLaunchAnim;
    if (launchAnim >= 0) mEnemy->playAnim(launchAnim, -1, 0);
    notifyStart(cRT_SinkingSand, 0x1F, 0, 0);
    mEnemy->playSE(sead::SafeString("SE_EN_DROWN_SAND"), NULL);
}

void EnemyReaction::executeShadowLinkFaint()
{
    Timer* timer = &mEnemy->mHookShotInvincible;
    if (field<u16>(timer, 0x84) == 0) field<u16>(timer, 0x84) = field<u16>(timer, 0x82);
    updateKnockBack(0, mEnemy->mFaintFramesLeft, 1, 0.0f, 0);
}

void startStabEffect(Actor* actor, EnemyDamage* damage)
{
    s32 b5c[3];
    s32 effect[2];
    sead::Matrix34f matrix;
    f32 x;
    ((xlink::HandleELink*)effect)->mEvent = NULL;
    actor->mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactStab");
    s32 angle = getAngle(damage->mAttackDirection.x, damage->mAttackDirection.z);
    b5c[0] = 0;
    b5c[1] = angle;
    b5c[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)b5c, damage->getPosition());
    xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
    if (event && event->mId == ((xlink::HandleELink*)effect)->mId) ((xlink::HandleELink*)effect)->mEvent->setMatrix(&matrix);
}

void startCutEffect(Actor* actor, EnemyDamage* damage, sead::Vector3f* position)
{
    s32 effect[2];
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b58[3];
    sead::Vector3f vector;
    sead::Matrix34f matrix;
    f32 z;
    ((xlink::HandleELink*)effect)->mEvent = NULL;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    sead::Vector3f* position2 = damage->getPosition();
    f32 x = position2->x;
    f32 y = position2->y;
    vector3.z = position2->z;
    vector3.x = x;
    vector3.y = y;
    if (position) {
        vector3.x = position->x;
        vector3.z = position->z;
    }
    vector.setSub(*playerPosition, vector3);
    z = vector.z;
    vector2.x = vector.x;
    vector2.z = z;
    vector2.y = 0.0f;
    vector2.normalize();
    actor->mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactCut");
    s32 angle = getAngle(vector2.x, vector2.z);
    b58[0] = 0;
    b58[1] = angle;
    b58[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)b58, &vector3);
    xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
    if (event && event->mId == ((xlink::HandleELink*)effect)->mId) ((xlink::HandleELink*)effect)->mEvent->setMatrix(&matrix);
}

void EnemyReaction::begin()
{
    u8* p;
    s32 v;
    mDamage.mPosition = mNextDamage.mPosition;
    mDamage.mDirection = mNextDamage.mDirection;
    mDamage.mAttackDirection = mNextDamage.mAttackDirection;
    mDamage.mKind = (u8)mNextDamage.mKind;
    mDamage.mElement = mNextDamage.mElement;
    mDamage.unk26 = mNextDamage.unk26;
    mDamage.mDamage = mNextDamage.mDamage;
    mDamage.mSwordKind = mNextDamage.mSwordKind;
    mDamage.mSwordLevel = mNextDamage.mSwordLevel;
    mDamage.unk2A = mNextDamage.unk2A;
    mDamage.mEffectHeight = mNextDamage.mEffectHeight;
    mDamage.mAttackerId = mNextDamage.mAttackerId;
    mDamage.mAngle = mNextDamage.mAngle;
    mDamage.mAttackerPosition = mNextDamage.mAttackerPosition;
    mStep = 0;
    if ((u8)mStateMachine.mPrevState != 0 && (u8)mStateMachine.mState == 0x14) {
        p = &unk3A;
        v = unk3A | 1;
    } else {
        p = &unk3A;
        v = unk3A & ~1;
    }
    *p = v;
    mFlags = 0;
    if (mDamage.mDamage != 0) mFlags = 8;
    mAngleSpeed = 0;
    mAngleOffset = 0;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTimer.mDuration = 0;
    mOffset.z = z;
    mTimer.mRate = 0.0f;
    mTimer.mTime = 0;
    mFrame = 0;
    mStartAngle = mEnemy->mAngle;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mStartPlayerPosition.x = playerPosition->x;
    mStartPlayerPosition.y = playerPosition->y;
    mStartPlayerPosition.z = playerPosition->z;
    mSavedScale = mEnemy->mScale;
    checkStunned();
    EnemyBase* enemy = mEnemy;
    enemy->mStatus &= ~0x2000;
    u8 v3 = unk3A;
    unk3A = (mEnemy->mEnemyFlags & 0x800) != 0 ? v3 | 16 : v3 & ~16;
    EnemyBase* enemy2 = mEnemy;
    s32 v4 = enemy2->mStatus | 0x40000000;
    enemy2->mStatus = v4;
    mEnemy->mStatus = v4 & 0x7FFFFFFF;
    if ((u8)mDamage.mKind == 8) {
        Timer* timer = &mEnemy->mInvincibleTimer;
        field<s32>(timer, 0x7C) = 0x5A;
        if (0x5A == 0) {
            field<f32>(timer, 0x80) = 0.0f;
        } else {
            field<f32>(timer, 0x80) = 1.0f / (f32)(u32)0x5A;
        }
        field<s32>(timer, 0x78) = 0;
    }
}

void EnemyReaction::exitBigKnockBack(EnemyReactionKind next)
{
    if (mEnemy->mLife > 0) {
        endKnockBack(cRT_BigKnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    endDieKnockBack(cRT_BigKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::exitIceKnockBack(EnemyReactionKind next)
{
    endKnockBack(cRT_IceKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::exitSandRodFaint(EnemyReactionKind next)
{
    endKnockBack(cRT_SandRodFaint, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterBigKnockBack()
{
    if (mEnemy->mLife <= 0) {
        startDieKnockBack(cRT_BigKnockBack, 1.05f);
        return;
    }
    checkStunned();
    startKnockBack(cRT_BigKnockBack, 0xF, mWasStunned, 0.35f);
}

void EnemyReaction::enterIceKnockBack()
{
    f32 x = 0.3f;
    u8 iceReaction = mEnemy->mIceReaction;
    if (iceReaction != 1) {
        if (iceReaction == 4) {
            x = 0.15f;
            goto LB;
        }
        if (iceReaction != 5) goto LB;
    }
    x = 0.0f;
LB:;
    startKnockBack(cRT_IceKnockBack, 0xC, false, x);
}

void EnemyReaction::enterSandRodFaint()
{
    startKnockBack(cRT_SandRodFaint, 0xA, false, 0.15f);
    mFlags |= 8;
    Timer* timer = &mEnemy->mInvincibleTimer;
    field<s32>(timer, 0xB8) = 0x28;
    if (0x28 == 0) {
        field<f32>(timer, 0xBC) = 0.0f;
    } else {
        field<f32>(timer, 0xBC) = 1.0f / (f32)(u32)0x28;
    }
    field<s32>(timer, 0xB4) = 0;
}

void EnemyReaction::executeSandPillarLiftUp()
{
    f32 x4;
    f32 x6;
    mFrame++;
    f32 x = mSandPillarPosition.x;
    sead::Vector3f* vector3f = &mEnemy->mPosition;
    f32 x2 = vector3f->x;
    f32 x3 = (x - x2) * 0.1f;
    if (!(x3 > 0.0f)) x3 = -x3;
    if (x3 < 0.00001f) {
        x3 = 0.00001f;
    } else if (x3 > 3.40282347e38f) {
        x3 = 3.40282347e38f;
    }
    if (!(x2 < x)) {
        if (!(x2 > x)) goto L34;
        x4 = x2 - x3;
        if (!(x4 <= x) && !(x4 > x2)) goto L33;
    } else {
        x4 = x2 + x3;
        if (!(x <= x4) && !(x2 > x4)) goto L33;
    }
    vector3f->x = x;
    goto L34;
L33:;
    vector3f->x = x4;
L34:;
    f32 z = mSandPillarPosition.z;
    f32* p = &mEnemy->mPosition.z;
    f32 p2 = *p;
    f32 x5 = (z - p2) * 0.1f;
    if (!(x5 > 0.0f)) x5 = -x5;
    if (x5 < 0.00001f) {
        x5 = 0.00001f;
    } else if (x5 > 3.40282347e38f) {
        x5 = 3.40282347e38f;
    }
    if (!(p2 < z)) {
        if (!(p2 > z)) goto L5C;
        x6 = p2 - x5;
        if (!(x6 <= z) && !(x6 > p2)) goto L5B;
    } else {
        x6 = p2 + x5;
        if (!(z <= x6) && !(p2 > x6)) goto L5B;
    }
    *p = z;
    goto L5C;
L5B:;
    *p = x6;
L5C:;
    if (!mIsSandPillarEnd) {
        EnemyBase* enemy = mEnemy;
        if ((enemy->mStatus & 0x200) == 0) {
            mIsSandPillarEnd = true;
            s8 sandPillarEndAnim = mSandPillarEndAnim;
            if (sandPillarEndAnim >= 0) enemy->playAnim(sandPillarEndAnim, -1, 0);
            if (tryFallWhileStunned()) return;
        }
    }
    applyGravity(&mVelocity.y, true, getGravity());
    mEnemy->stopFall(&mVelocity.y);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    finishFrame(0, 0);
}

// A hit during a stun ends in a comeback.
void EnemyReaction::checkStunned()
{
    EnemyBase* enemy = mEnemy;
    if (enemy->mStaysStunned || enemy->mMoveKind == 5) {
        mWasStunned = false;
        return;
    }
    mWasStunned = enemy->mStunTimer.mTime < enemy->mStunTimer.mDuration ? 1 : 0;
}

void EnemyBase::setFallAnim(s16 anim)
{
    mReaction->setFallAnim(anim);
}

void EnemyReaction::setFallAnim(s16 anim)
{
    mFallAnim = anim;
}

void EnemyReaction::exitHammerFlatDie(EnemyReactionKind next)
{
    endDieKnockBack(cRT_HammerFlatDie, (EnemyReactionKind)(u8)next);
    if (next == cRT_None && mEnemy->mLife <= 0) mFlags |= 1;
}

void EnemyReaction::exitTornadoFreeze(EnemyReactionKind next)
{
    EnemyBase* enemy = mEnemy;
    u8 moveKind = enemy->mMoveKind;
    if (moveKind == 0 || moveKind == 4 || moveKind == 5) {
        end(next);
        mTornadoFrame = 0;
        mEnemy->resumeAttack();
        mEnemy->mAngle = mStartAngle;
        notifyEnd(cRT_TornadoFreeze, (EnemyReactionKind)(u8)next, mDamage.mKind, (s8)mDamage.mElement, 1);
        return;
    }
    mAngleSpeed = 0;
    if (enemy->mLife <= 0) {
        endDieKnockBack(cRT_SmallKnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    enemy->resumeAttack();
    endKnockBack(cRT_TornadoFreeze, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::exitZeroKnockBack(EnemyReactionKind next)
{
    if (mEnemy->mLife > 0) {
        endKnockBack(cRT_ZeroKnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    endDieKnockBack(cRT_ZeroKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::executeHammerShockFreeze()
{
    mFrame++;
    f32 hammerShockGravity = mHammerShockGravity;
    f32 y = mVelocity.y;
    if (hammerShockGravity <= 0.0f) hammerShockGravity = 0.03f;
    f32 x = y - hammerShockGravity;
    mVelocity.y = x;
    EnemyBase* enemy = mEnemy;
    f32 x2 = enemy->mCurrentCollisionRadius - 0.00001f;
    if (!(x2 > 0.0f)) x2 = -x2;
    f32 x3 = -x2;
    if (x < x3) x = x3;
    mVelocity.y = x;
    if (!mIsFallChecked) {
        f32 y2 = enemy->mPrevPosition.y;
        f32 fallCheckHeight = mFallCheckHeight;
        if (y2 > fallCheckHeight && y2 + x <= fallCheckHeight) {
            mIsFallChecked = true;
            bool v = tryFall(1, NULL, false, 0);
            if (v) return;
        }
    }
    f32 y3 = mVelocity.y;
    EnemyBase* enemy2 = mEnemy;
    if (!(y3 <= 0.0f)) {
        if ((enemy2->mStatus & 0x800000) != 0) mVelocity.y = 0.0f;
    } else {
        bool v3 = enemy2->isOnGround();
        if (v3) {
            if (mStep < 2) {
                mFlags |= 2;
                mVelocity.y = y3 * -0.22f;
                if (mStep == 0) {
                    EnemyBase* enemy3 = mEnemy;
                    enemy3->onBound();
                }
            } else {
                mVelocity.y = getGroundVelocityY();
                u32 time = mTimer.mTime;
                if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
            }
            s32 v6 = (u8)(mStep + 1);
            mStep = v6;
            if (v6 == 2) {
                if ((mEnemy->mEnemyFlags & 0x80000) == 0) {
                    mTimer.mDuration = 0;
                    mTimer.mRate = 0.0f;
                    mTimer.mTime = 0;
                } else {
                    startStun(mTimer.mDuration - mTimer.mTime, 1);
                }
            }
        }
    }
    u32 time2 = mBlinkTimer.mTime;
    u32 duration = mBlinkTimer.mDuration;
    if (time2 < duration) {
        time2 = (s32)time2 + 1;
        mBlinkTimer.mTime = time2;
    }
    if (time2 >= duration) mFlags &= ~8;
    if (mTimer.mDuration <= mTimer.mTime) {
        EnemyBase* enemy4 = mEnemy;
        if ((enemy4->mEnemyFlags & 0x80000) != 0 && enemy4->mMoveKind != 5) {
            ((StateMachine<EnemyReaction>*)this)->change(2);
            return;
        }
    }
    finishFrame(0, (mEnemy->mEnemyFlags & 0x80000) != 0 ? 1 : 0);
    return;
}

void EnemyReaction::enterHammerFlatDie()
{
    mEnemy->setLife(0);
    mIsFlat = false;
    startDieKnockBack(cRT_HammerFlatDie, 1.0f);
    if (!((xlink::HandleELink*)&mDeathEffect)->isAlive()) mEnemy->mEventPlayer.startEffect((xlink::HandleELink*)&mDeathEffect, "DeathEx");
}

void EnemyReaction::enterTornadoFreeze()
{
    f32 x;
    s32 v3;
    s32 faintFramesLeft;
    s32 v10;
    EnemyBase* enemy = mEnemy;
    u8 moveKind = enemy->mMoveKind;
    if (moveKind != 0 && moveKind != 4 && moveKind != 5) {
        if (enemy->mLife > 0) {
            startKnockBack(cRT_TornadoFreeze, 0x14, false, 0.32f);
            if (!mEnemy->wasFrozen() && (mEnemy->mEnemyFlags & 0x80000) != 0) {
                v3 = 1;
            } else {
                v3 = 0;
            }
            mIsTornadoStun = v3;
            if (v3 != 0) {
                EnemyBase* enemy2 = mEnemy;
                if (enemy2->mMoveKind != 2) {
                    s8 stunAnim = enemy2->mStunAnim;
                    if (stunAnim >= 0) enemy2->changeAnim(stunAnim, -1, 1);
                }
            }
        } else {
            startDieKnockBack(cRT_TornadoFreeze, 0.32f);
        }
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        EnemyBase* enemy3 = mEnemy;
        f32 x13 = playerPosition->x - enemy3->mPosition.x;
        f32 x14 = playerPosition->z - enemy3->mPosition.z;
        f32 x15 = __builtin_sqrtf(x13 * x13 + x14 * x14);
        if (x15 > 4.0f) x15 = 4.0f;
        mVelocity.setMul(mVelocity, 0.3f + (4.0f - x15) * 0.25f * 0.7f);
        return;
    }
    begin();
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy4 = mEnemy;
    enemy4->mStatus |= 1;
    f32 tornadoGravity = mTornadoGravity;
    if (tornadoGravity <= 0.0f) tornadoGravity = 0.022f;
    mVelocity.y = getJumpSpeed(0x31, tornadoGravity, 0.0f, 0.0f);
    EnemyBase* enemy5 = mEnemy;
    if (enemy5->mMoveKind != 5) {
        faintFramesLeft = 0x96;
    } else {
        if (enemy5->mFaintFramesLeft == 0) enemy5->mFaintFramesLeft = enemy5->mFaintFrames;
        faintFramesLeft = mEnemy->mFaintFramesLeft;
    }
    mTimer.mDuration = faintFramesLeft;
    if (faintFramesLeft == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)faintFramesLeft;
    }
    mTimer.mTime = 0;
    mTornadoFrames = 0x31;
    mTornadoFrame = 0;
    mAngleSpeed = 0xA720000;
    mFlags |= 8;
    mBlinkTimer.mDuration = 0xC;
    mBlinkTimer.mRate = 0.083333336f;
    mBlinkTimer.mTime = 0;
    if (!mEnemy->wasFrozen() && (mEnemy->mEnemyFlags & 0x80000) != 0) {
        v10 = 1;
    } else {
        v10 = 0;
    }
    mIsTornadoStun = v10;
    notifyStart(cRT_TornadoFreeze, mDamage.mKind, (s8)mDamage.mElement, 0);
    mEnemy->pauseAttack();
    mTornadoEndTimer.mDuration = 0x11;
    mTornadoEndTimer.mRate = 0.05882353f;
    mTornadoEndTimer.mTime = 0;
    if (mDamage.mDamage != 0) playDamageSound(mEnemy, &mDamage);
    EnemyBase* enemy6 = mEnemy;
    s8 stunAnim2 = enemy6->mStunAnim;
    if (stunAnim2 >= 0) enemy6->changeAnim(stunAnim2, -1, 1);
    mFallCheckHeight = 0.0f;
    mIsFallChecked = false;
    EnemyBase* enemy7 = mEnemy;
    mFallCheckHeight = enemy7->mPosition.y + 0.1f;
    enemy7->disableCodes5And6();
    EnemyBase* enemy8 = mEnemy;
    enemy8->mStatus |= (s32)0xC0000000;
    mEnemy->playSE(sead::SafeString("SE_EN_TR_BLOW_UP"), NULL);
}

void EnemyReaction::enterZeroKnockBack()
{
    if (mEnemy->mLife <= 0) {
        startDieKnockBack(cRT_ZeroKnockBack, 0.0f);
        return;
    }
    checkStunned();
    startKnockBack(cRT_ZeroKnockBack, 8, mWasStunned, 0.0f);
}

void EnemyBase::startInvalidEffect(sead::Vector3f* position, s32 attackKind)
{
    sead::Vector3f vector;
    f32 x = position->x;
    f32 y = position->y;
    vector.z = position->z;
    vector.x = x;
    vector.y = y;
    vector.y = getEffectHeight(attackKind);
    createReactInvalidEffect(&vector);
}

void EnemyReaction::exitSmallKnockBack(EnemyReactionKind next)
{
    if (mEnemy->mLife > 0) {
        endKnockBack(cRT_SmallKnockBack, (EnemyReactionKind)(u8)next);
        return;
    }
    endDieKnockBack(cRT_SmallKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterSmallKnockBack()
{
    if (mEnemy->mLife <= 0) {
        startDieKnockBack(cRT_SmallKnockBack, 0.65f);
        return;
    }
    checkStunned();
    startKnockBack(cRT_SmallKnockBack, 8, mWasStunned, 0.25f);
}

EnemyReaction* EnemyBase::setLaunchAnim(s16 anim, s8 rotation)
{
    EnemyReaction* reaction = mReaction;
    reaction->setLaunchAnim(anim, rotation);
    return reaction;
}

void EnemyReaction::setLaunchAnim(s16 anim, s8 rotation)
{
    mLaunchAnim = anim;
    if (rotation >= 0) mLaunchRotation = rotation;
}

void EnemyReaction::exitShadowLinkFaint(EnemyReactionKind next)
{
    endKnockBack(cRT_ShadowLinkFaint, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterShadowLinkFaint()
{
    startKnockBack(cRT_ShadowLinkFaint, 0, false, 0.0f);
}

void EnemyReaction::executeSpecialDieKnockBack()
{
    updateDieKnockBack(cRT_SpecialDieKnockBack);
}

void EnemyReaction::exitSandPillarLiftUp(EnemyReactionKind next)
{
    end(next);
    EnemyBase* enemy = mEnemy;
    enemy->mAnimBlend = enemy->mDefaultAnimBlend;
    notifyEnd(cRT_SandPillarLiftUp, (EnemyReactionKind)(u8)next, 0x1F, 0, 1);
}

void EnemyReaction::enterSandPillarLiftUp()
{
    s32 v = 0;
    begin();
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy = mEnemy;
    mSandPillarPosition = enemy->mSandPillarPosition;
    mTimer.mDuration = 0x82;
    mTimer.mRate = 0.0076923077f;
    mTimer.mTime = 0;
    mIsSandPillarEnd = false;
    mEnemy->mAnimBlend = 2;
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus |= 0x200;
    mFlags |= 2;
    s8 sandPillarAnim = mSandPillarAnim;
    if (sandPillarAnim >= 0) {
        mEnemy->playAnim(sandPillarAnim, -1, 0);
        v = 1;
    }
    s32 v6 = mEnemy->getAnim();
    f32 x8 = mEnemy->getAnimFrame();
    mEnemy->mIsAnimStarted = false;
    notifyStart(cRT_SandPillarLiftUp, 0x1F, 0, 0);
    s32 v9 = mEnemy->getAnim();
    f32 animFrame5 = mEnemy->getAnimFrame();
    if (v != 0 || mEnemy->mIsAnimStarted || v6 != v9 || x8 != animFrame5) {
        s32 v10 = toUInt(mEnemy->getAnimFrameMax());
        if ((u32)v10 > mTimer.mDuration) {
            mTimer.mDuration = v10;
            if (v10 == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)v10;
            }
            mTimer.mTime = 0;
        }
    }
    EnemyBase* enemy3 = mEnemy;
    enemy3->mStatus &= 0x3FFFFFFF;
}

u8* getIceColor0(s32 a0)
{
    return getIceColor0();
}

u8* getIceColor(s32 a0)
{
    return getIceColor();
}

void EnemyReaction::exitHammerShockFreeze(EnemyReactionKind next)
{
    end(next);
    mEnemy->resumeAttack();
    notifyEnd(cRT_HammerShockFreeze, (EnemyReactionKind)(u8)next, mDamage.mKind, (s8)mDamage.mElement, 1);
}

void EnemyReaction::enterHammerShockFreeze()
{
    s32 faintFramesLeft;
    begin();
    mFlags = mFlags & ~8 | 1;
    EnemyBase* enemy = mEnemy;
    enemy->mStatus &= ~1;
    f32 hammerShockGravity = mHammerShockGravity;
    if (hammerShockGravity <= 0.0f) hammerShockGravity = 0.03f;
    mVelocity.y = getJumpSpeed(0x24, hammerShockGravity, 0.0f, 0.0f);
    EnemyBase* enemy2 = mEnemy;
    if (enemy2->mMoveKind != 5) {
        faintFramesLeft = 0x4B;
    } else {
        if (enemy2->mFaintFramesLeft == 0) enemy2->mFaintFramesLeft = enemy2->mFaintFrames;
        faintFramesLeft = mEnemy->mFaintFramesLeft;
    }
    mTimer.mDuration = faintFramesLeft;
    if (faintFramesLeft == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)faintFramesLeft;
    }
    mTimer.mTime = 0;
    mFlags |= 8;
    mBlinkTimer.mDuration = 0xC;
    mBlinkTimer.mRate = 0.083333336f;
    mBlinkTimer.mTime = 0;
    notifyStart(cRT_HammerShockFreeze, mDamage.mKind, (s8)mDamage.mElement, 0);
    mEnemy->pauseAttack();
    mFallCheckHeight = 0.0f;
    mIsFallChecked = false;
    EnemyBase* enemy3 = mEnemy;
    mFallCheckHeight = enemy3->mPosition.y + 0.1f;
    enemy3->disableCodes5And6();
    EnemyBase* enemy4 = mEnemy;
    enemy4->mStatus |= (s32)0xC0000000;
    mEnemy->playSE(sead::SafeString("SE_EN_HM_DRIVE_UP"), NULL);
    EnemyBase* enemy5 = mEnemy;
    s8 stunAnim = enemy5->mStunAnim;
    if (stunAnim >= 0) enemy5->changeAnim(stunAnim, -1, 1);
    Timer* timer = &mEnemy->mInvincibleTimer;
    field<s32>(timer, 0x7C) = 0x32;
    field<f32>(timer, 0x80) = 0.02f;
    field<s32>(timer, 0x78) = 0;
}

void EnemyReaction::startEffect(EnemyDamage* damage, s32 a2, s32 a3)
{
    s32 effect3[2];
    s32 effect2[2];
    s32 effect[2];
    s32 element;
    u8 damage2;
    s32 v3;
    s32 v4;
    const char* p;
    xlink::UserInstanceELink* effects;
    EnemyBase* enemy4;
    xlink::EventELink* event2;
    sead::Vector3f* position;
    s32 v8;
    EnemyBase* enemy2;
    EnemyBase* enemy3;
    s32 v2 = mEnemy->isHitBodyPlain();
    s32* hitBodyFlags = mEnemy->getHitBodyFlags();
    if (v2 != 0) {
        v3 = 1;
        v4 = v3;
    } else {
        s32 hitBodyFlags7 = *hitBodyFlags;
        v3 = hitBodyFlags7 & 16;
        s32 v5 = v3;
        if (v5 != 0) v3 = 1;
        v4 = hitBodyFlags7 & 32;
        s32 v6 = (((u32)v2 >= 0) != 0);
        s32 v7 = v4;
        if (v7 != 0) v4 = 1;
        v8 = hitBodyFlags7 & 64;
        if (v8 == 0) goto L17;
    }
    v8 = 1;
L17:;
    switch (damage->mKind) {
    case 0: case 8:
        element = (s8)damage->mElement;
        if (element == 1) {
            if ((a3 == 0 && damage->mDamage == 0) || a2 == 0 || (mEnemy->mEnemyFlags & 0x10000000) == 0) return;
            if (!((xlink::HandleELink*)&mFireEffect)->isAlive()) goto L50;
            return;
        }
        damage2 = damage->mDamage;
        if (element != 3) {
            if (damage2 == 0) goto LC3;
            EnemyBase* enemy = mEnemy;
            ((xlink::HandleELink*)effect)->mEvent = NULL;
            enemy->mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactHit");
            xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
            if (!event || event->mId != ((xlink::HandleELink*)effect)->mId) goto LD7;
            ((xlink::HandleELink*)effect)->mEvent->setPosition(&damage->mPosition);
            goto LD7;
        }
        if (damage2 == 0) return;
        p = "ReactIce";
        effects = mEnemy->mEventPlayer.mEffects;
        if (!effects) return;
        break;
    case 1:
        if (a2 == 0 || (a3 == 0 && damage->mDamage == 0) || (mEnemy->mEnemyFlags & 0x10000000) == 0 || ((xlink::HandleELink*)&mFireEffect)->isAlive()) return;
        goto L50;
    case 2:
        if (damage->mDamage == 0) return;
        p = "ReactIce";
        effects = mEnemy->mEventPlayer.mEffects;
        if (!effects) return;
        break;
    case 5:
        if (v3 == 0) return;
        if (damage->mDamage == 0) goto LE0;
        enemy2 = mEnemy;
        if (damage->mSwordKind == 1) {
            startStabEffect(enemy2, damage);
            goto LD7;
        }
        startCutEffect(enemy2, damage, NULL);
        goto LD7;
    case 7:
        if (v4 == 0) return;
        if (damage->mDamage == 0) goto LC3;
        startStabEffect(mEnemy, damage);
        return;
    case 9:
        if (v8 == 0 || damage->mDamage == 0) return;
        goto L65;
    case 10:
        if (v8 == 0 || damage->mDamage == 0) return;
        goto L65;
    case 11:
        if (damage->mDamage == 0) return;
        enemy3 = mEnemy;
        startCutEffect(enemy3, damage, &enemy3->mPosition);
        return;
    case 12:
        return;
    case 13:
        if ((a3 == 0 && damage->mDamage == 0) || a2 == 0 || (mEnemy->mEnemyFlags & 0x10000000) == 0) return;
        if (!((xlink::HandleELink*)&mFireEffect)->isAlive()) goto L50;
        return;
    case 14:
        if (damage->mDamage == 0) goto LC3;
        enemy4 = mEnemy;
        ((xlink::HandleELink*)effect3)->mEvent = NULL;
        enemy4->mEventPlayer.startEffect(((xlink::HandleELink*)effect3), "ReactHit");
        event2 = ((xlink::HandleELink*)effect3)->mEvent;
        if (!event2) return;
        if (event2->mId == ((xlink::HandleELink*)effect3)->mId) ((xlink::HandleELink*)effect3)->mEvent->setPosition(&damage->mPosition);
        return;
    case 16:
        if (damage->mDamage == 0) goto LE0;
        startCutEffect(mEnemy, damage, NULL);
        startHitLight(damage);
        return;
    case 3: case 4: case 6: case 15: default:
        if (damage->mElement != 1 || (a3 == 0 && damage->mDamage == 0) || a2 == 0 || (mEnemy->mEnemyFlags & 0x10000000) == 0) return;
        if (!((xlink::HandleELink*)&mFireEffect)->isAlive()) goto L50;
        return;
    }
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect2), effects, p);
    return;
LD7:;
    startHitLight(damage);
    return;
L65:;
    startCutEffect(mEnemy, damage, NULL);
    return;
L50:;
    mEnemy->mEventPlayer.startEffect((xlink::HandleELink*)&mFireEffect, "ReactFire");
    return;
LC3:;
    position = damage->getPosition();
    mEnemy->createReactInvalidEffect(position);
    return;
LE0:;
    sead::Vector3f* position7 = damage->getPosition();
    mEnemy->createReactInvalidEffect(position7);
    startHitLight(damage);
}

void EnemyBase::setFreezeFrames(s32 freezeFrames, s32 comebackFrames)
{
    mReaction->setFreezeFrames(freezeFrames, comebackFrames);
}

void EnemyReaction::setFreezeFrames(s32 freezeFrames, s32 comebackFrames)
{
    if (freezeFrames < 0) freezeFrames = 0xB4;
    mFreezeFrames = freezeFrames;
    if (comebackFrames < 0) {
        mComebackFrames = 0x3C;
    } else {
        mComebackFrames = comebackFrames;
    }
}

void EnemyReaction::updateKnockBack(s32 shakeFrames, s32 stunFrames, s32 comesBack, f32 wallRate, s32 wasStunned)
{
    s32 groundHeight[2];
    s32 v14;
    s32 shakeAngle2;
    f32 shake2;
    f32* p2;
    f32 z;
    s32 framesLeft;
    s32 v25;
    f32 x29;
    f32 x30;
    f32 z2;
    f32 x;
    s32 v = comesBack;
    EnemyBase* enemy = mEnemy;
    u8 moveKind = enemy->mMoveKind;
    s32 enemyFlags = enemy->mEnemyFlags;
    s32 v2 = (moveKind == 0 || moveKind == 5 ? 1 : 0) ^ 1;
    s32 v3 = (enemyFlags & 0x80000) == 0 && moveKind != 5 ? 0 : 1;
    s32 state = (u8)mStateMachine.mState;
    s32 isFrozen = (s8)state == 0x12 ? 1 : 0;
    mFrame++;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    u32 time2 = mAnimTimer.mTime;
    if (time2 < mAnimTimer.mDuration) mAnimTimer.mTime = (s32)time2 + 1;
    u32 time3 = mKnockBackTimer.mTime;
    if (time3 < mKnockBackTimer.mDuration) mKnockBackTimer.mTime = (s32)time3 + 1;
    u8 step = mStep;
    if (step == 0) {
        EnemyBase* enemy2 = mEnemy;
        enemy2->mAngle = mAngleSpeed + enemy2->mAngle;
        bool isOnWall = mEnemy->isOnWall();
        if (isOnWall) slowAtWall(wallRate);
        if ((mFlags & 32) != 0) {
            u32 time4 = mTurnTimer.mTime;
            u32 duration = mTurnTimer.mDuration;
            if (time4 < duration) {
                time4 = (s32)time4 + 1;
                mTurnTimer.mTime = time4;
            }
            lerpAngle(&mEnemy->mAngle, mStartAngle, mTurnAngle, (s32)duration == 0 || (s32)time4 == 0 ? 0.0f : (duration <= time4 ? 1.0f : (f32)(u32)time4 * mTurnTimer.mRate));
        }
        if (isFrozen != 0) {
            s32 shakeAngle = mShakeAngle;
            f32* p = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
            f32 shake = (*p + p[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.12f;
            mOffset.z = shake;
            mOffset.x = shake;
            mOffset.y = 0.0f;
            mShakeAngle = shakeAngle + 0x35555520;
            s32 frame = sSceneMgr->mFrame;
            EnemyBase* enemy3 = mEnemy;
            if (frame << 0x1E >= 0) {
                enemy3->setIceColor();
            } else {
                enemy3->clearIceColor();
            }
        }
        if (mKnockBackTimer.mTime < mKnockBackTimer.mDuration) goto L117;
        mFlags &= ~8;
        field<f32>(groundHeight, 0x0) = 0.0f;
        if (isFrozen != 0) {
            EnemyBase* enemy4 = mEnemy;
            u8 iceReaction = enemy4->mIceReaction;
            if (iceReaction == 0 || iceReaction == 1) {
                ((StateMachine<EnemyReaction>*)this)->change(0x13);
                return;
            }
            if (enemy4->mLife <= 0) {
                ((StateMachine<EnemyReaction>*)this)->change(0x1F);
                return;
            }
            mDamage.clear();
            ((StateMachine<EnemyReaction>*)this)->change(0);
            return;
        }
        if (v2 != 0 || getGroundKind(&mEnemy->mPosition, (f32*)groundHeight, false) == 4) {
            if (shakeFrames == 0) {
                mStep = 2;
                mTimer.mDuration = stunFrames;
                if (stunFrames == 0) {
                    mTimer.mRate = 0.0f;
                } else {
                    mTimer.mRate = 1.0f / (f32)(u32)stunFrames;
                }
                mTimer.mTime = 0;
                if (stunFrames == 0) goto L117;
                mFlags |= 2;
                if (v3 != 0) goto L113;
                goto LDE;
            }
            mFlags |= 2;
            mStep = 1;
            mTimer.mDuration = shakeFrames;
            v14 = 0;
            mTimer.mRate = 1.0f / (f32)(u32)shakeFrames;
        } else {
            mStep = 2;
            mTimer.mDuration = 0;
            v14 = 0;
            mTimer.mRate = 0.0f;
        }
        mTimer.mTime = v14;
        goto L117;
    }
    if (step != 1) goto L117;
    shakeAngle2 = mShakeAngle;
    p2 = &sSinCosTable[((u32)shakeAngle2 >> 0x18) * 4];
    shake2 = (*p2 + p2[1] * ((f32)(u32)(shakeAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.028f;
    mOffset.z = shake2;
    mOffset.x = shake2;
    mOffset.y = 0.0f;
    mShakeAngle = shakeAngle2 + 0x35555520;
    if (mTimer.mDuration > mTimer.mTime) goto L117;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mShakeAngle = 0;
    mOffset.z = z;
    mStep = 2;
    if (mEnemy->mMoveKind == 2) goto L117;
    mTimer.mDuration = stunFrames;
    if (stunFrames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)stunFrames;
    }
    mTimer.mTime = 0;
    if (stunFrames == 0) goto L117;
    if (v3 != 0) goto L113;
LDE:;
    mTimer.mDuration = 0;
    mTimer.mRate = 0.0f;
    goto L117;
L113:;
    startStun(stunFrames, (u32)(state - 5) > 4 && (s8)state != 0xA ? 0 : 1);
L117:;
    EnemyBase* enemy5 = mEnemy;
    if (enemy5->mMoveKind == 5 && (-v3 & stunFrames) == 0) {
        u8 groundMaterial = enemy5->mGroundMaterial;
        if (groundMaterial == 9 || groundMaterial == 0x16) {
            x29 = mVelocity.z * 0.94f;
            mVelocity.x *= 0.94f;
            goto L14A;
        }
    }
    framesLeft = mKnockBackTimer.mDuration - mKnockBackTimer.mTime;
    v25 = framesLeft > 1 ? framesLeft : 1;
    if (framesLeft <= 1) framesLeft = 1;
    x30 = mVelocity.x;
    mVelocity.x = x30 + (0.0f - x30) * (1.0f / (f32)v25);
    z2 = mVelocity.z;
    x29 = z2 + (0.0f - z2) * (1.0f / (f32)framesLeft);
L14A:;
    mVelocity.z = x29;
    if (mTimer.mTime >= mTimer.mDuration && mAnimTimer.mDuration > mAnimTimer.mTime) {
        mFlags &= ~8;
        if (v2 != 0 || getGroundKind(&mEnemy->mPosition, NULL, false) == 4) mFlags |= 2;
        mTimer.mDuration = 1;
        mTimer.mRate = 1.0f;
        mTimer.mTime = 0;
    }
    if (v3 != 0) {
        if (wasStunned != 0 && mEnemy->mLife > 0) {
            v = 1;
            goto L176;
        }
        if (stunFrames != 0) goto L176;
    }
    v = 0;
L176:;
    finishFrame(1, v);
}

f32 func_002B04E8()
{
    return 0.2f;
}

void EnemyReaction::executeBoomerangHookshotFreeze()
{
    s32 faintFramesLeft;
    s32 v3;
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind != 5) {
        faintFramesLeft = 0x78;
    } else {
        if (enemy->mFaintFramesLeft == 0) enemy->mFaintFramesLeft = enemy->mFaintFrames;
        faintFramesLeft = mEnemy->mFaintFramesLeft;
    }
    s32 v = 0;
    s32 v2 = v;
    if ((mEnemy->mEnemyFlags & 0x20000000) != 0) {
        faintFramesLeft = v;
        v3 = v;
    } else {
        v = 1;
        v3 = 0xA;
    }
    updateKnockBack(v3, faintFramesLeft, v, 0.8f, v2);
}

void EnemyReaction::enterSpecialDieKnockBack()
{
    mEnemy->setLife(-4);
    mIsFlat = false;
    startDieKnockBack(cRT_SpecialDieKnockBack, 1.0f);
    if (!((xlink::HandleELink*)&mDeathEffect)->isAlive()) mEnemy->mEventPlayer.startEffect((xlink::HandleELink*)&mDeathEffect, "DeathEx");
}

void EnemyReaction::exitBoyoyon(EnemyReactionKind next)
{
    endKnockBack(cRT_Boyoyon, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::endKnockBack(EnemyReactionKind reaction, EnemyReactionKind next)
{
    EnemyBase* enemy = mEnemy;
    s32 v = 1;
    if (enemy->mMoveKind == 5) enemy->mVelocity = mVelocity;
    end(next);
    EnemyBase* enemy2 = mEnemy;
    enemy2->mAnimBlend = enemy2->mDefaultAnimBlend;
    mEnemy->resumeAttack();
    if (reaction == cRT_IceKnockBack) {
        if (next == cRT_IceKnockBack || next == cRT_IceFreeze || next == cRT_Comeback || next == cRT_IceBreak) {
            mEnemy->setIceColor();
            v = 0;
        } else {
            mEnemy->clearIceColor();
        }
    }
    notifyEnd(reaction, next, mDamage.mKind, (s8)mDamage.mElement, v);
}

void EnemyReaction::setDieKnockBack(s8 anim, s8 landAnim, s32 turnFrames, f32 speed, f32 endSpeed, s32 frames, bool turnsAway, s32 turnMask)
{
    mDieKnockBack.mAnim = anim;
    mDieKnockBack.mLandAnim = landAnim;
    mDieKnockBack.mTurnFrames = turnFrames >= 0 ? (u8)turnFrames : 4;
    mDieKnockBack.mTurnMask |= turnMask;
    f32 x = endSpeed;
    mDieKnockBack.mTurnsAway = turnsAway;
    if (!(speed >= 0.0f)) speed = 0.3f;
    mDieKnockBack.mFrames = frames > 0 ? (u8)frames : 0xC;
    mDieKnockBack.mSpeed = speed;
    u8 turnFrames2 = mDieKnockBack.mTurnFrames;
    if (!(x >= 0.0f)) endSpeed = 0.0f;
    mDieKnockBack.mEndSpeed = endSpeed;
    mDieKnockBack.unk57 = turnFrames2 == 0 ? 1 : 0;
}

void EnemyReaction::executeHammerFlatDie()
{
    updateDieKnockBack(cRT_HammerFlatDie);
}

void EnemyReaction::updateDieKnockBack(EnemyReactionKind reaction)
{
    f32 x11;
    s32 v2;
    s32 v12;
    f32 y;
    s32 v11;
    s32 v3;
    s32 v21;
    f32 x;
    f32 z;
    s32 v = reaction == cRT_HammerFlatDie || reaction == cRT_SpecialDieKnockBack ? 1 : 0;
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind == 5) {
        v2 = 1;
    } else {
        v2 = 0;
        if (!enemy->mIsBoss && reaction == cRT_HammerFlatDie) {
            v3 = 1;
            goto L14;
        }
    }
    v3 = 0;
L14:;
    mFrame++;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    bool v4 = mEnemy->isOnWall();
    if (v4) slowAtWall(0.8f);
    if ((mFlags & 32) != 0) {
        u32 duration = mDieKnockBack.mTurnTimer.mDuration;
        u32 time2 = mDieKnockBack.mTurnTimer.mTime;
        if (time2 < duration) {
            time2 = (s32)time2 + 1;
            mDieKnockBack.mTurnTimer.mTime = time2;
        }
        lerpAngle(&mEnemy->mAngle, mStartAngle, mDieKnockBack.mTurnAngle, (s32)duration == 0 || (s32)time2 == 0 ? 0.0f : (duration <= time2 ? 1.0f : (f32)(u32)time2 * mDieKnockBack.mTurnTimer.mRate));
    }
    u32 time3 = mDieKnockBack.mTimer.mTime;
    u32 duration2 = mDieKnockBack.mTimer.mDuration;
    if (time3 >= duration2) {
        mVelocity.z = 0.0f;
        mVelocity.x = 0.0f;
    } else {
        s32 v9 = duration2 - time3;
        s32 v10 = v9 > 1 ? v9 : 1;
        f32 x9 = mDieKnockBack.mEndVelocity.x;
        if (v9 <= 1) v9 = 1;
        f32 x10 = mVelocity.x;
        mVelocity.x = x10 + (x9 - x10) * (1.0f / (f32)v10);
        z = mVelocity.z;
        mVelocity.z = z + (mDieKnockBack.mEndVelocity.z - z) * (1.0f / (f32)v9);
    }
    if (v3 != 0) {
        mIsFlat = true;
        u32 duration3 = mDieKnockBack.mFlattenTimer.mDuration;
        if ((s32)duration3 == 0) {
            x11 = 1.0f;
            v11 = 1;
            v12 = 0;
        } else {
            u32 time4 = mDieKnockBack.mFlattenTimer.mTime;
            v11 = 0;
            x11 = (s32)time4 == 0 ? 0.0f : (duration3 <= time4 ? 1.0f : (f32)(u32)time4 * mDieKnockBack.mFlattenTimer.mRate);
            v12 = duration3 - time4;
        }
        EnemyBase* enemy2 = mEnemy;
        f32 collisionRadius = enemy2->mCollisionRadius;
        f32 x12 = 1.0f - x11;
        if (collisionRadius < 0.45f) collisionRadius = 0.45f;
        mFlatScale.y = 0.2f + x12 * 0.8f;
        mFlatScale.x = 1.0f + ((collisionRadius + 0.25f) / collisionRadius - 1.0f) * x11;
        mFlatScale.z = 1.0f + ((collisionRadius + 0.15f) / collisionRadius - 1.0f) * x11;
        f32 scale = enemy2->mScale;
        enemy2->mScale = scale + (1.0f - scale) * (1.0f / (f32)(v12 > 1 ? v12 : 1));
        EnemyBase* enemy3 = mEnemy;
        y = enemy3->mModelOffset.y;
        enemy3->mModelOffset.y = y + (enemy3->mDieModelHeight - y) * (1.0f / (f32)(v12 > 1 ? v12 : 1));
        if (v11 == 0) {
            u32 time5 = mDieKnockBack.mFlattenTimer.mTime;
            if ((s32)(mDieKnockBack.mFlattenTimer.mDuration - time5) < 2) {
                x11 = 1.0f;
                s32 v13 = 2 - (mDieKnockBack.mFlattenTimer.mDuration - time5);
                if (v13 == 2) goto LBC;
                if (v13 != 0) {
                    if ((u32)v13 >= 2) goto LBC;
                    x11 = (f32)(u32)v13 * 0.5f;
                    goto LBC;
                }
            }
            x11 = 0.0f;
        }
    LBC:;
        mOffset.x = mDieKnockBack.mFlatOffset.x;
        mOffset.y = x11 * 0.1f;
        mOffset.z = mDieKnockBack.mFlatOffset.z + x11 * 0.1f;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        EnemyBase* enemy4 = mEnemy;
        f32 x13 = playerPosition->y + 0.01f;
        f32 y2 = enemy4->mPosition.y;
        if (y2 > x13) {
            if (v12 <= 1) v12 = 1;
            enemy4->mPosition.y = y2 + (x13 - y2) * (1.0f / (f32)v12);
        }
        EnemyBase* enemy5 = mEnemy;
        enemy5->mParts.setTiltBackRate(0.2f * (x12 * enemy5->mProfile->mShapeTable.mTiltBackRate));
    }
    u32 duration4 = mDieKnockBack.mTimer.mDuration;
    u32 time6 = mDieKnockBack.mTimer.mTime;
    if (time6 < duration4) mDieKnockBack.mTimer.mTime = (s32)time6 + 1;
    u32 time7 = mDieKnockBack.mFlattenTimer.mTime;
    if (time7 < mDieKnockBack.mFlattenTimer.mDuration) mDieKnockBack.mFlattenTimer.mTime = (s32)time7 + 1;
    s8 currentAnim = mDieKnockBack.mCurrentAnim;
    s32 v15 = currentAnim;
    if (v15 < 0) currentAnim = mDieKnockBack.mAnim;
    if (((v ^ 1) & ~v3) == 0 || currentAnim < 0) {
        if (mDieKnockBack.mTimer.mTime < duration4) goto L157;
    } else {
        s8 landAnim = mDieKnockBack.mLandAnim;
        s32 anim = mEnemy->getAnim();
        if (anim != currentAnim) {
            if (landAnim < 0 || mEnemy->getAnim() != landAnim) goto L13A;
            bool v16 = mEnemy->isAnimEnd();
            if (!v16 || mDieKnockBack.mTimer.mTime < mDieKnockBack.mTimer.mDuration) goto L157;
        } else {
            bool v18 = mEnemy->isAnimEnd();
            if (!v18) goto L157;
            if (landAnim < 0) {
                if (mDieKnockBack.mTimer.mTime < mDieKnockBack.mTimer.mDuration) goto L157;
                mTimer.mDuration = 0;
                mTimer.mRate = 0.0f;
                mTimer.mTime = 0;
                goto L13A;
            }
            bool v20 = mEnemy->isOnGround();
            if (v20) {
                mEnemy->mAnimBlend = 0;
                mEnemy->playAnim(landAnim, -1, 0);
                goto L157;
            }
        }
    }
    mTimer.mDuration = 0;
    v21 = 0;
    mTimer.mRate = 0.0f;
    goto L139;
L157:;
    mTimer.mDuration = 1;
    v21 = 0;
    mTimer.mRate = 1.0f;
L139:;
    mTimer.mTime = v21;
L13A:;
    if (v != 0 && mDieKnockBack.mTimer.mDuration <= mDieKnockBack.mTimer.mTime) {
        mTimer.mDuration = 0;
        mTimer.mRate = 0.0f;
        mTimer.mTime = 0;
    }
    if (v3 != 0) {
        if (!mDieKnockBack.mIsFlatEnd) {
            if (mTimer.mTime >= mTimer.mDuration) {
                mDieKnockBack.mIsFlatEnd = true;
                mTimer.mDuration = 1;
                mTimer.mRate = 1.0f;
                mTimer.mTime = 0;
                bool v24 = ((xlink::HandleELink*)&mDeathEffect)->isAlive();
                if (v24) {
                    xlink::EventELink* deathEffect = mDeathEffect;
                    if (deathEffect && deathEffect->mId == mDeathEffectId) {
                        nw::eft::EmitterSet* emitterSet = deathEffect->mEffect.mEmitterSet;
                        if (emitterSet && deathEffect->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                        deathEffect->mFlags = deathEffect->mFlags & ~4 | 8;
                    }
                }
            }
        } else {
            u32 time8 = mDieKnockBack.mFlatEndTimer.mTime;
            u32 duration5 = mDieKnockBack.mFlatEndTimer.mDuration;
            if (duration5 > time8) {
                time8 = (s32)time8 + 1;
                mDieKnockBack.mFlatEndTimer.mTime = time8;
            }
            mTimer.mDuration = time8 >= duration5 ? 0 : 1;
            if (time8 >= duration5) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f;
            }
            mTimer.mTime = 0;
        }
    }
    finishFrame(v2, 0);
}

void EnemyReaction::startKnockBack(EnemyReactionKind reaction, s32 frames, bool wasStunned, f32 speed)
{
    s32 knockBackFrames;
    s32 v3;
    Timer* timer8;
    s32 v2;
    u16* p;
    s32 v23;
    f32 x;
    knockBackFrames = frames;
    s32 v = wasStunned;
    if (mDamage.mDamage != 0 && ((u8)mDamage.mKind == 1 || mDamage.mElement == 1)) {
        v = 0;
    } else if (v != 0) {
        goto L27;
    }
    if (reaction == cRT_AttackBack) {
        if (mEnemy->mMoveKind != 2) {
            v2 = 0;
            goto L21;
        }
    } else if (reaction == cRT_IceKnockBack) {
        v2 = 0;
        goto L2A;
    }
    if ((u32)(reaction - 5) <= 4) goto L27;
    v2 = 1;
L21:;
    if (v2 != 0) goto L78;
    goto L28;
L27:;
    v2 = 0;
L28:;
    if (reaction != cRT_AttackBack) goto L2A;
L78:;
    v3 = 1;
    goto L2B;
L2A:;
    v3 = 0;
L2B:;
    begin();
    EnemyBase* enemy = mEnemy;
    f32 knockBackSpeed = enemy->getKnockBackRate(reaction, &mDamage, &knockBackFrames) * speed;
    if (knockBackFrames == 0) knockBackFrames = 1;
    mFlags |= 1;
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus &= ~1;
    mVelocity.setMul(mDamage.mDirection, knockBackSpeed);
    s32 knockBackFrames2 = knockBackFrames;
    mTimer.mDuration = knockBackFrames2;
    if (knockBackFrames2 == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)knockBackFrames2;
    }
    mTimer.mTime = 0;
    mKnockBackTimer.mDuration = knockBackFrames2;
    if (knockBackFrames2 == 0) {
        mKnockBackTimer.mRate = 0.0f;
    } else {
        mKnockBackTimer.mRate = 1.0f / (f32)(u32)knockBackFrames2;
    }
    mKnockBackTimer.mTime = 0;
    if ((u32)(reaction - 5) <= 4 || reaction == cRT_DalianFaint) {
        if (mDamage.mDamage == 0) {
            mEnemy->playSE(sead::SafeString("SE_EN_DAMAGE_FAINT"), NULL);
        } else {
            playDamageSound(mEnemy, &mDamage);
        }
        f32 faintKnockBackRate = mFaintKnockBackRate;
        f32 x16 = mVelocity.z * faintKnockBackRate;
        mVelocity.x *= faintKnockBackRate;
        mVelocity.z = x16;
    } else if (mDamage.mDamage != 0) {
        playDamageSound(mEnemy, &mDamage);
    }
    if (reaction == cRT_IceKnockBack) mEnemy->setIceColor();
    mOffset = sead::Vector3f::zero;
    mShakeAngle = 0;
    u8 moveKind = mEnemy->mMoveKind;
    s32 v14 = moveKind == 0 || moveKind == 5 ? 1 : 0;
    if ((v14 ^ 1) == 0) mVelocity.y = getGroundVelocityY();
    mEnemy->mAnimBlend = mKnockBackAnimBlend;
    s8 kind = mDamage.mKind;
    if (kind != 1) {
        s32 element = (s8)mDamage.mElement;
        if (element != 1) {
            if (kind == 2 || element == 3) {
                Timer* timer = &mEnemy->mInvincibleTimer;
                field<s32>(timer, 0x58) = 0x32;
                field<f32>(timer, 0x5C) = 0.02f;
                field<s32>(timer, 0x54) = 0;
                goto LAF;
            }
            if (kind == 0xD) {
                Timer* timer2 = &mEnemy->mInvincibleTimer;
                field<s32>(timer2, 0x70) = 0x16;
                field<f32>(timer2, 0x74) = 0.045454547f;
                field<s32>(timer2, 0x6C) = 0;
                goto LAF;
            }
            if (kind == 0xB) {
                Timer* timer3 = &mEnemy->mInvincibleTimer;
                field<s32>(timer3, 0x64) = 0x46;
                field<f32>(timer3, 0x68) = 0.014285714f;
                field<s32>(timer3, 0x60) = 0;
                goto LAF;
            }
            if (kind == 8) {
                Timer* timer4 = &mEnemy->mInvincibleTimer;
                field<s32>(timer4, 0x88) = 0x32;
                field<f32>(timer4, 0x8C) = 0.02f;
                field<s32>(timer4, 0x84) = 0;
                goto LAF;
            }
            if (kind == 0xC) {
                Timer* timer5 = &mEnemy->mInvincibleTimer;
                field<s32>(timer5, 0x7C) = 0x32;
                field<f32>(timer5, 0x80) = 0.02f;
                field<s32>(timer5, 0x78) = 0;
                goto LAF;
            }
            if (kind == 9) {
                Timer* timer6 = &mEnemy->mInvincibleTimer;
                field<s32>(timer6, 0x94) = 0x18;
                field<f32>(timer6, 0x98) = 0.041666668f;
                field<s32>(timer6, 0x90) = 0;
                goto LAF;
            }
            if (element != 2) goto LAF;
            Timer* timer7 = &mEnemy->mInvincibleTimer;
            field<s32>(timer7, 0xB8) = 0x2D;
            field<f32>(timer7, 0xBC) = 0.022222223f;
            field<s32>(timer7, 0xB4) = 0;
            goto LAF;
        }
    }
    timer8 = &mEnemy->mInvincibleTimer;
    field<s32>(timer8, 0x4C) = 0x16;
    field<f32>(timer8, 0x50) = 0.045454547f;
    field<s32>(timer8, 0x48) = 0;
LAF:;
    mAnimTimer.mDuration = 0;
    mAnimTimer.mRate = 0.0f;
    mAnimTimer.mTime = 0;
    if (v == 0 && (u32)(reaction - 5) <= 4) {
        EnemyBase* enemy3 = mEnemy;
        s8 stunAnim = enemy3->mStunAnim;
        if (stunAnim >= 0) enemy3->changeAnim(stunAnim, -1, 1);
        EnemyBase* enemy4 = mEnemy;
        enemy4->mStatus |= 0x800;
    }
    s32 oldAnim = mEnemy->getAnim();
    f32 oldAnimFrame = mEnemy->getAnimFrame();
    if (v3 == 0) {
        EnemyBase* enemy5 = mEnemy;
        enemy5->mStatus |= 0x800;
    }
    mEnemy->mIsAnimStarted = false;
    notifyStart(reaction, mDamage.mKind, (s8)mDamage.mElement, 0);
    EnemyBase* enemy6 = mEnemy;
    enemy6->mStatus &= ~0x800;
    mEnemy->pauseAttack();
    if ((u32)(reaction - 5) <= 4) {
        mFlags &= ~32;
    } else {
        u16 flags = mFlags;
        if ((flags & 32) == 0) {
            bool turns = isKindInMask(&mTurnMask, mDamage.mKind);
            if (!turns) goto L168;
            s32 turnFrames = mTurnFrames;
            if (turnFrames == 0) goto L168;
            s32 knockBackFrames3 = knockBackFrames;
            if ((u32)turnFrames > (u32)knockBackFrames3) turnFrames = knockBackFrames3;
            mTurnTimer.mDuration = turnFrames;
            if (turnFrames == 0) {
                mTurnTimer.mRate = 0.0f;
            } else {
                mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames;
            }
            mTurnTimer.mTime = 0;
            p = &mFlags;
            v23 = mFlags | 32;
        } else {
            s32 turnFrames2 = mTurnFrames;
            s32 knockBackFrames4 = knockBackFrames;
            if ((u32)turnFrames2 > (u32)knockBackFrames4) turnFrames2 = knockBackFrames4;
            if (turnFrames2 != 0) {
                if ((u32)turnFrames2 > (u32)knockBackFrames4) turnFrames2 = knockBackFrames4;
                mTurnTimer.mDuration = turnFrames2;
                if (turnFrames2 == 0) {
                    mTurnTimer.mRate = 0.0f;
                } else {
                    mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames2;
                }
                mTurnTimer.mTime = 0;
                goto L168;
            }
            p = &mFlags;
            v23 = flags & ~32;
        }
        *p = v23;
    }
L168:;
    if (knockBackSpeed == 0.0f) {
        mFlags &= ~32;
    } else {
        mTurnAngle = getAngle(-mVelocity.x, -mVelocity.z);
    }
    if (v3 != 0) {
        s32 newAnim = mEnemy->getAnim();
        f32 animFrame5 = mEnemy->getAnimFrame();
        EnemyBase* enemy7 = mEnemy;
        if (enemy7->mIsAnimStarted || oldAnim != newAnim || oldAnimFrame != animFrame5) {
            s32 animFrames = toUInt(enemy7->getAnimFrameMax());
            mAnimTimer.mDuration = animFrames;
            if (animFrames == 0) {
                mAnimTimer.mRate = 0.0f;
            } else {
                mAnimTimer.mRate = 1.0f / (f32)(u32)animFrames;
            }
            mAnimTimer.mTime = 0;
            if ((mEnemy->mEnemyFlags & 0x40000000) != 0) return;
        }
    }
    if (v2 != 0) {
        s32 knockBackAnim = mKnockBackAnim;
        if (knockBackAnim >= 0) {
            mEnemy->playAnim(knockBackAnim, -1, 0);
            s32 animFrames2 = toUInt(mEnemy->getAnimFrameMax());
            mAnimTimer.mDuration = animFrames2;
            if (animFrames2 == 0) {
                mAnimTimer.mRate = 0.0f;
            } else {
                mAnimTimer.mRate = 1.0f / (f32)(u32)animFrames2;
            }
            mAnimTimer.mTime = 0;
        }
    }
}

EnemyReaction* EnemyBase::setDieTurn(s32 frames, s32 mask, bool turnsAway)
{
    EnemyReaction* reaction = mReaction;
    reaction->setDieTurn(frames, mask, turnsAway);
    return reaction;
}

void EnemyReaction::setDieTurn(s32 frames, s32 mask, bool turnsAway)
{
    mDieKnockBack.mTurnFrames = frames >= 0 ? (u8)frames : 4;
    mDieKnockBack.mTurnMask = mask | mDieKnockBack.mTurnMask;
    mDieKnockBack.mTurnsAway = turnsAway;
}

bool EnemyReaction::tryFallWhileStunned()
{
    s32 v2;
    EnemyBase* enemy = mEnemy;
    if ((enemy->mStatus & 0x400000) == 0 && ((sSceneMgr->mFrame & 3) == 2 || (u8)mStateMachine.mState == 0x13 || (enemy->mEnemyFlags & (s32)0x80000000) != 0 || enemy->mIsInDungeonGanon || enemy->mIsInDungeonHera || enemy->mFallChecksAround || enemy->mMoveKind == 5) && tryFall(1, NULL, false, 0)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void EnemyReaction::exitSpecialDieKnockBack(EnemyReactionKind next)
{
    endDieKnockBack(cRT_SpecialDieKnockBack, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::endDieKnockBack(EnemyReactionKind reaction, EnemyReactionKind next)
{
    if (mIsFlat) {
        mIsFlat = false;
        mEnemy->updateOwnModel();
        EnemyBase* enemy = mEnemy;
        enemy->mEnemyFlags &= ~1;
        enemy->mParts.showModels(false);
        EnemyBase* enemy2 = mEnemy;
        enemy2->mEnemyFlags &= ~2;
        enemy2->mParts.showShadows(false);
    }
    end(next);
    mEnemy->pauseAttack();
    EnemyBase* enemy3 = mEnemy;
    enemy3->mAnimBlend = enemy3->mDefaultAnimBlend;
    notifyEnd(reaction, next, mDamage.mKind, (s8)mDamage.mElement, 1);
}

void EnemyReaction::exitBoomerangHookshotFreeze(EnemyReactionKind next)
{
    endKnockBack(cRT_BoomerangHookshotFreeze, (EnemyReactionKind)(u8)next);
}

void EnemyReaction::enterBoomerangHookshotFreeze()
{
    startKnockBack(cRT_BoomerangHookshotFreeze, 8, false, 0.22f);
    mFlags |= 8;
}

void EnemyReaction::startDieKnockBack(EnemyReactionKind reaction, f32 rate)
{
    s32 b64;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v;
    f32 x;
    s32 v3;
    s32 v4;
    s32 v6;
    s32 v5;
    s32 v15;
    f32 x37;
    f32 x36;
    f32 z;
    u16* p;
    s32 v35;
    F3 q1;
    begin();
    EnemyBase* enemy = mEnemy;
    if (enemy->mMoveKind != 5 && !enemy->mIsBoss) {
        v3 = 0;
        if (reaction == cRT_HammerFlatDie) {
            v4 = 1;
            goto L6F;
        }
    } else {
        v3 = 1;
    }
    v5 = 0x14;
    if (reaction != v5) v5 = 0x1E;
    v4 = 0;
    if (reaction != v5) {
        v6 = 0;
        goto L14;
    }
L6F:;
    v6 = 1;
L14:;
    s32 v7 = v6 ^ 1;
    b64 = mDieKnockBack.mFrames;
    f32 knockBackRate3 = enemy->getKnockBackRate(reaction, &mDamage, &b64);
    f32 speed = mDieKnockBack.mSpeed;
    f32 x4 = knockBackRate3 * rate;
    if (b64 == 0) b64 = 1;
    mFlags |= 1;
    EnemyBase* enemy2 = mEnemy;
    f32 x5 = v6 != 0 ? 0.45f : x4 * speed;
    enemy2->mStatus &= ~1;
    mFlags &= ~8;
    q1 = mEnemy->takeHitWithoutReaction();
    f32 x6 = q1.v[0];
    f32 x7 = q1.v[1];
    f32 x8 = q1.v[2];
    vector2.x = x6;
    vector2.y = x7;
    vector2.z = x8;
    mVelocity.setMul(vector2, x5);
    mDieKnockBack.mEndVelocity.setMul(vector2, v6 != 0 ? 0.0f : mDieKnockBack.mEndSpeed);
    if (v6 != 0) {
        if (v3 != 0 || (u8)mDamage.mKind != 8) {
            b64 = 6;
        } else {
            b64 = 0;
            mVelocity.z = 0.0f;
            mVelocity.x = 0.0f;
        }
    }
    s32 v10 = b64;
    mDieKnockBack.mTimer.mDuration = v10;
    if (v10 == 0) {
        mDieKnockBack.mTimer.mRate = 0.0f;
    } else {
        mDieKnockBack.mTimer.mRate = 1.0f / (f32)(u32)v10;
    }
    mDieKnockBack.mTimer.mTime = 0;
    u8 turnFrames = mDieKnockBack.mTurnFrames;
    mDieKnockBack.mTurnTimer.mDuration = turnFrames;
    if (turnFrames == 0) {
        mDieKnockBack.mTurnTimer.mRate = 0.0f;
    } else {
        mDieKnockBack.mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames;
    }
    mDieKnockBack.mTurnTimer.mTime = 0;
    u8 moveKind = mEnemy->mMoveKind;
    s32 v11 = moveKind == 0 || moveKind == 5 ? 1 : 0;
    if ((v11 ^ 1) == 0 || moveKind == 1) mVelocity.y = getGroundVelocityY();
    mEnemy->mAnimBlend = mDieKnockBack.mAnimBlend;
    playDamageSound(mEnemy, &mDamage);
    mDieKnockBack.mFlatEndTimer.mDuration = 0x14;
    mDieKnockBack.mFlatEndTimer.mRate = 0.05f;
    mDieKnockBack.mFlatEndTimer.mTime = 0;
    mDieKnockBack.mIsFlatEnd = false;
    mTimer.mDuration = 1;
    mTimer.mRate = 1.0f;
    mTimer.mTime = 0;
    mFlatAngle = 0x15555555;
    s32 v14 = (s32)((u8*)mEnemy->mModel + 0xE0);
    f32 x20 = field<f32>(v14, 0x18);
    f32 x21 = field<f32>(v14, 0x0);
    f32 x22 = field<f32>(v14, 0xC);
    f32 x23 = x20;
    f32 x24 = field<f32>(v14, 0x1C);
    f32 x25 = field<f32>(v14, 0x20);
    if (!(x20 > 0.0f)) x20 = -x20;
    if (1.0f - x20 >= 1.1920929e-7f) {
        v15 = getAngle(x24, x25);
        if (!(0.0f <= -x23)) {
            atanTable(-x23 >= -0.70710677f ? -(-x23) / __builtin_sqrtf(1.0f - -x23 * -x23) : -__builtin_sqrtf(1.0f - -x23 * -x23) / -x23);
        } else {
            f32 x29 = __builtin_sqrtf(1.0f - -x23 * -x23);
            if (-x23 <= 0.70710677f) {
                atanTable(-x23 / x29);
            } else {
                atanTable(x29 / -x23);
            }
        }
        x36 = x21;
        x37 = x22;
    } else {
        v15 = 0;
        x37 = -field<f32>(v14, 0x4);
        x36 = -(x23 * field<f32>(v14, 0x8));
    }
    getAngle(x37, x36);
    mFlatAngle = v15;
    mDieKnockBack.mFlatOffset.x = 0.0f;
    mDieKnockBack.mFlatOffset.y = 0.0f;
    mDieKnockBack.mFlatOffset.z = 0.0f;
    if (v4 != 0) {
        vector.setSub(mDamage.mAttackerPosition, mEnemy->mPosition);
        f32 x42 = vector.x;
        z = vector.z;
        vector3.x = x42;
        vector3.z = z;
        vector3.y = 0.0f;
        if (__builtin_sqrtf(x42 * x42 + z * z) > 0.3f) {
            vector3.normalize();
            vector3.setMul(vector3, 0.3f);
        }
        mDieKnockBack.mFlatOffset = vector3;
        EnemyBase* enemy3 = mEnemy;
        s32 v22 = enemy3->mEnemyFlags & ~4;
        enemy3->mEnemyFlags = v22;
        mEnemy->mEnemyFlags = v22 & ~8;
    }
    mDieKnockBack.mFlattenTimer.mDuration = 4;
    mDieKnockBack.mFlattenTimer.mRate = 0.25f;
    mDieKnockBack.mFlattenTimer.mTime = 0;
    s32 v23 = mEnemy->getAnim();
    f32 x50 = mEnemy->getAnimFrame();
    if (v4 != 0) {
        EnemyBase* enemy4 = mEnemy;
        s8 stunAnim = enemy4->mStunAnim;
        if (stunAnim >= 0) enemy4->playAnim(stunAnim, 0, 1);
    }
    if (v7 == 0) {
        EnemyBase* enemy5 = mEnemy;
        enemy5->mStatus |= 0x800;
    }
    mEnemy->mIsAnimStarted = false;
    notifyStart(reaction, mDamage.mKind, (s8)mDamage.mElement, 0);
    EnemyBase* enemy6 = mEnemy;
    enemy6->mStatus &= ~0x800;
    EnemyBase* enemy7 = mEnemy;
    u8 breakMaterial = enemy7->mBreakMaterial;
    if (breakMaterial == 4 && (u8)mDamage.mKind == 8) enemy7->startDeathEffect(6, breakMaterial);
    s32 v30 = mEnemy->getAnim();
    f32 x63 = mEnemy->getAnimFrame();
    mEnemy->pauseAttack();
    if (v4 == 0) {
        u16 flags = mFlags;
        if ((flags & 32) == 0) {
            bool v33 = isKindInMask(&mDieKnockBack.mTurnMask, mDamage.mKind);
            if (!v33) goto L172;
            s32 turnFrames2 = mDieKnockBack.mTurnFrames;
            if (turnFrames2 == 0) goto L172;
            s32 v34 = b64;
            if ((u32)turnFrames2 > (u32)v34) turnFrames2 = v34;
            mDieKnockBack.mTurnTimer.mDuration = turnFrames2;
            if (turnFrames2 == 0) {
                mDieKnockBack.mTurnTimer.mRate = 0.0f;
            } else {
                mDieKnockBack.mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames2;
            }
            mDieKnockBack.mTurnTimer.mTime = 0;
            p = &mFlags;
            v35 = mFlags | 32;
        } else {
            s32 turnFrames3 = mDieKnockBack.mTurnFrames;
            s32 v36 = b64;
            if ((u32)turnFrames3 > (u32)v36) turnFrames3 = v36;
            if (turnFrames3 != 0) {
                if ((u32)turnFrames3 > (u32)v36) turnFrames3 = v36;
                mDieKnockBack.mTurnTimer.mDuration = turnFrames3;
                if (turnFrames3 == 0) {
                    mDieKnockBack.mTurnTimer.mRate = 0.0f;
                } else {
                    mDieKnockBack.mTurnTimer.mRate = 1.0f / (f32)(u32)turnFrames3;
                }
                mDieKnockBack.mTurnTimer.mTime = 0;
                goto L172;
            }
            p = &mFlags;
            v35 = flags & ~32;
        }
        *p = v35;
    } else {
        mFlags &= ~32;
    }
L172:;
    if (x5 == 0.0f) {
        mFlags &= ~32;
    } else {
        s32 angle10 = getAngle(-mVelocity.x, -mVelocity.z);
        mDieKnockBack.mTurnAngle = angle10;
        if (mDieKnockBack.mTurnsAway) mDieKnockBack.mTurnAngle = angle10 + (s32)(s32)0x80000000;
    }
    if (v7 != 0) {
        mDieKnockBack.mCurrentAnim = -1;
        EnemyBase* enemy8 = mEnemy;
        if (enemy8->mIsAnimStarted || v23 != v30 || x50 != x63) {
            mDieKnockBack.mCurrentAnim = v30;
            if ((enemy8->mEnemyFlags & 0x40000000) != 0) return;
        }
        s8 anim3 = mDieKnockBack.mAnim;
        if (anim3 >= 0) {
            mDieKnockBack.mCurrentAnim = -1;
            enemy8->playAnim(anim3, -1, 0);
        }
    }
}

void EnemyBase::setKnockBackTurn(s32 frames, s32 mask)
{
    mReaction->setKnockBackTurn(frames, mask);
}

void EnemyReaction::setKnockBackTurn(s32 frames, s32 mask)
{
    if (frames < 0) frames = 4;
    mTurnFrames = frames;
    mTurnMask |= mask;
}

EnemyReaction* EnemyBase::setDieAnimBlend(u8 frames)
{
    EnemyReaction* reaction = mReaction;
    reaction->setDieAnimBlend(frames);
    return reaction;
}

void EnemyReaction::setDieAnimBlend(u8 frames)
{
    if (frames < 0) frames = 2;
    mDieKnockBack.mAnimBlend = frames;
}

EnemyReaction* EnemyBase::setKnockBackAnimBlend(u8 frames)
{
    EnemyReaction* reaction = mReaction;
    reaction->setKnockBackAnimBlend(frames);
    return reaction;
}

void EnemyReaction::setKnockBackAnimBlend(u8 frames)
{
    if (frames < 0) frames = 2;
    mKnockBackAnimBlend = frames;
}

s32 func_002B200C(s32 a0)
{
    return func_002B2010();
}

s32 func_002B2010()
{
    return 2;
}

bool EnemyReaction::update()
{
    if ((unk3A & 1) != 0) {
        mStateMachine.execute();
    }
    unk3A |= 1;
    s32 state = (u8)mStateMachine.mState;
    if (state != 0) state = 1;
    return state;
}

void EnemyReaction::executeFall()
{
    s32 b28[2];
    f32 x8;
    f32 x9;
    EnemyBase* enemy;
    f32 x13;
    f32 fallGroundHeight;
    f32 x;
    mFrame++;
    u32 duration = mTimer.mDuration;
    u32 time = mTimer.mTime;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    u32 time2 = mFallMoveTimer.mTime;
    if (time2 >= mFallMoveTimer.mDuration) {
        mVelocity.z = 0.0f;
        mVelocity.x = 0.0f;
    } else {
        mFallMoveTimer.mTime = (s32)time2 + 1;
    }
    u8 step = mStep;
    if (step == 0) {
        if (mTimer.mTime >= duration) {
            mStep = 1;
            mTimer.mDuration = 0x2D;
            mTimer.mRate = 0.022222223f;
            mTimer.mTime = 0;
            u8 fallKind = mFallKind;
            if (fallKind != 1) {
                if (fallKind == 2) goto L130;
                if (fallKind != 3) goto L3A;
            }
            fallGroundHeight = mFallGroundHeight;
            if (!(fallGroundHeight > 0.0f)) fallGroundHeight = -fallGroundHeight;
            if (fallGroundHeight <= 2.5f) goto L130;
        L3A:;
            mEnemy->playSE(sead::SafeString("SE_EN_FALL"), NULL);
        }
    } else if (step == 1) {
        f32 x5 = 0.2f;
        mFallFrames++;
        u8 fallKind2 = mFallKind;
        if (fallKind2 == 1) {
            u32 time3 = mTimer.mTime;
            x5 = 0.7f;
            s32 v3 = duration - time3;
            if (v3 <= 1) v3 = 1;
            f32 x6 = mScale.x;
            f32 x7 = x6 + (x5 - x6) * (1.0f / (f32)v3);
            mScale.x = x7;
            if (time3 >= duration) {
                mTimer.mDuration = 0xFFFF;
                mTimer.mRate = 0.000015259022f;
                mTimer.mTime = 0;
            }
            mScale.z = x7;
            mScale.y = x7;
            x8 = mVelocity.y - 0.05f;
            x9 = -0.15f;
            if (!(x8 < x9)) goto LAB;
        } else {
            if (fallKind2 == 2 || fallKind2 == 3) {
                u32 time4 = mTimer.mTime;
                f32 x22 = mVelocity.y - 0.02f;
                if (x22 < -0.2f) x22 = -0.2f;
                mVelocity.y = x22;
                if (time4 >= duration) {
                    mTimer.mDuration = 0xFFFF;
                    mTimer.mRate = 0.000015259022f;
                    mTimer.mTime = 0;
                }
                chase(&mEnemy->mAngle, 0, 0x4FA4FA4);
                goto L79;
            }
            f32 x10 = x5;
            s32 v4 = duration - mTimer.mTime;
            if (v4 <= 1) v4 = 1;
            f32 x11 = mScale.x;
            f32 x12 = x11 + (x10 - x11) * (1.0f / (f32)v4);
            mScale.x = x12;
            mScale.z = x12;
            mScale.y = x12;
            x8 = mVelocity.y - 0.01f;
            x9 = -0.07f;
            if (!(x8 < x9)) goto LAB;
        }
        mVelocity.y = x9;
        goto LAD;
    LAB:;
        mVelocity.y = x8;
    LAD:;
        enemy = mEnemy;
        x13 = (1.0f - mScale.y) / (1.0f - x5);
        if ((enemy->mEnemyFlags & 0x10000) != 0) {
            s32 fallPitch = mFallPitch;
            lerpAngle(&enemy->mPitch, fallPitch, fallPitch + (s32)(s32)0xD5555556, x13);
        }
        lerpAngle(&mEnemy->mAngle, mStartAngle, 0, x13);
    L79:;
        EnemyBase* enemy2 = mEnemy;
        s32 status = enemy2->mStatus;
        if ((status & 0x4000) == 0) {
            if ((status & 32) == 0) {
                if (mFallKind != 3 || (status & 4) == 0) {
                    if (!enemy2->isOnGround() || mFallFrames < 0x1F) goto L130;
                    field<f32>(b28, 0x0) = 0.0f;
                    s32 groundKind = getGroundKind(&mEnemy->mPosition, (f32*)b28, false);
                    f32 x23 = field<f32>(b28, 0x0);
                    if (!(x23 > 0.0f)) x23 = -x23;
                    if (x23 < 0.27f) {
                        if (groundKind == 1) {
                            fallIntoWater(mEnemy);
                            mFallShrinkTimer.mDuration = 0xC;
                            mFallShrinkTimer.mRate = 0.083333336f;
                            mTimer.mDuration = 0x1E;
                            mFallShrinkTimer.mTime = 0;
                            mTimer.mRate = 0.033333335f;
                            mTimer.mTime = 0;
                            mStep = 2;
                            return;
                        }
                        if (groundKind == 2) goto L119;
                    }
                    if (mStep != 2) {
                        mDamage.clear();
                        ((StateMachine<EnemyReaction>*)this)->change(0);
                        return;
                    }
                } else {
                    ((StateMachine<EnemyReaction>*)this)->change(0xD);
                }
                return;
            }
        L119:;
            ((StateMachine<EnemyReaction>*)this)->change(0xC);
            return;
        }
        fallIntoWater(enemy2);
        mFallShrinkTimer.mDuration = 0xC;
        mFallShrinkTimer.mRate = 0.083333336f;
        mFallShrinkTimer.mTime = 0;
        mTimer.mDuration = 0x1E;
        mTimer.mRate = 0.033333335f;
        mTimer.mTime = 0;
        mStep = 2;
    } else if (step == 2) {
        u32 time5 = mFallShrinkTimer.mTime;
        u32 duration2 = mFallShrinkTimer.mDuration;
        if (time5 < duration2) {
            time5 = (s32)time5 + 1;
            mFallShrinkTimer.mTime = time5;
        }
        s32 v22 = duration2 - time5;
        if (v22 <= 1) v22 = 1;
        f32 x46 = mScale.x;
        f32 x47 = x46 + (0.01f - x46) * (1.0f / (f32)v22);
        mScale.x = x47;
        mScale.z = x47;
        mScale.y = x47;
    }
L130:;
    finishFrame(0, 0);
}

EnemyReaction::EnemyReaction(EnemyBase* enemy)
    : mStep(0),
      mTimer(0xFFFF),
      mEnemy(enemy),
      mFlags(0),
      unk3A(0),
      mVelocity(sead::Vector3f::zero),
      mScale(sead::Vector3f::ones),
      mFlatAngle(0),
      mFlatScale(sead::Vector3f::ones),
      mIsFlat(false),
      mAngleOffset(0),
      mAngleSpeed(0),
      mOffset(sead::Vector3f::zero),
      mSavedPushRate(1.0f),
      mSavedCollisionMask(0),
      mStartAngle(0),
      mStartPlayerPosition(sead::Vector3f::zero),
      mSavedScale(1.0f),
      mTurnAngle(0),
      mTurnFrames(4),
      mKnockBackAnimBlend(2),
      mKnockBackAnim(-1),
      mTurnMask(0),
      mFaintKnockBackRate(1.0f),
      mLaunchPitch(0),
      mLaunchHeight(0.0f),
      unk17C(0.0f),
      mLaunchAnim(-1),
      mLaunchRotation(-1),
      mHammerShockGravity(0.0f),
      mTornadoFrames(0),
      mTornadoFrame(0),
      mIsTornadoStun(false),
      mTornadoGravity(0.0f),
      mFallPitch(0),
      mFallStartHeight(0.0f),
      mFallGroundHeight(0.0f),
      mFallKind(0),
      mFallFrames(0),
      mFallAnim(-1),
      mFallCheckHeight(0.0f),
      mIsFallChecked(false),
      mShakeAngle(0),
      mShakeRate(1.0f),
      mSandPillarPosition(sead::Vector3f::zero),
      mSandPillarAnim(-1),
      mSandPillarEndAnim(-1),
      mIsSandPillarEnd(false),
      mStunSwingRate(1.0f),
      mStunSwingAngle(0),
      mStunSwingSize(0),
      mFreezeFrames(180),
      mComebackFrames(60),
      mStunEffect(NULL),
      mStunEffectId(0),
      mFireEffect(NULL),
      mFireEffectId(0),
      mDeathEffect(NULL),
      mDeathEffectId(0)
{
    typedef StateMachine<EnemyReaction>::Exit Exit;

    mStateMachine.initialize(this, 33);
    mStateMachine.registerState(cRT_None, "cRT_None", &EnemyReaction::enterNone, &EnemyReaction::executeNone, (Exit)&EnemyReaction::exitNone);
    mStateMachine.registerState(cRT_SandPillarLiftUp, "cRT_SandPillarLiftUp", &EnemyReaction::enterSandPillarLiftUp, &EnemyReaction::executeSandPillarLiftUp, (Exit)&EnemyReaction::exitSandPillarLiftUp);
    mStateMachine.registerState(cRT_AttackBack, "cRT_AttackBack", &EnemyReaction::enterAttackBack, &EnemyReaction::executeAttackBack, (Exit)&EnemyReaction::exitAttackBack);
    mStateMachine.registerState(cRT_Boyoyon, "cRT_Boyoyon", &EnemyReaction::enterBoyoyon, &EnemyReaction::executeBoyoyon, (Exit)&EnemyReaction::exitBoyoyon);
    mStateMachine.registerState(cRT_IceFreeze, "cRT_IceFreeze", &EnemyReaction::enterIceFreeze, &EnemyReaction::executeIceFreeze, (Exit)&EnemyReaction::exitIceFreeze);
    mStateMachine.registerState(cRT_HammerShockFreeze, "cRT_HammerShockFreeze", &EnemyReaction::enterHammerShockFreeze, &EnemyReaction::executeHammerShockFreeze, (Exit)&EnemyReaction::exitHammerShockFreeze);
    mStateMachine.registerState(cRT_TornadoFreeze, "cRT_TornadoFreeze", &EnemyReaction::enterTornadoFreeze, &EnemyReaction::executeTornadoFreeze, (Exit)&EnemyReaction::exitTornadoFreeze);
    mStateMachine.registerState(cRT_BoomerangHookshotFreeze, "cRT_BoomerangHookshotFreeze", &EnemyReaction::enterBoomerangHookshotFreeze, &EnemyReaction::executeBoomerangHookshotFreeze, (Exit)&EnemyReaction::exitBoomerangHookshotFreeze);
    mStateMachine.registerState(cRT_ZeroKnockBack, "cRT_ZeroKnockBack", &EnemyReaction::enterZeroKnockBack, &EnemyReaction::executeZeroKnockBack, (Exit)&EnemyReaction::exitZeroKnockBack);
    mStateMachine.registerState(cRT_SmallKnockBack, "cRT_SmallKnockBack", &EnemyReaction::enterSmallKnockBack, &EnemyReaction::executeSmallKnockBack, (Exit)&EnemyReaction::exitSmallKnockBack);
    mStateMachine.registerState(cRT_KnockBack, "cRT_KnockBack", &EnemyReaction::enterKnockBack, &EnemyReaction::executeKnockBack, (Exit)&EnemyReaction::exitKnockBack);
    mStateMachine.registerState(cRT_BigKnockBack, "cRT_BigKnockBack", &EnemyReaction::enterBigKnockBack, &EnemyReaction::executeBigKnockBack, (Exit)&EnemyReaction::exitBigKnockBack);
    mStateMachine.registerState(cRT_IceKnockBack, "cRT_IceKnockBack", &EnemyReaction::enterIceKnockBack, &EnemyReaction::executeIceKnockBack, (Exit)&EnemyReaction::exitIceKnockBack);
    mStateMachine.registerState(cRT_Launch, "cRT_Launch", &EnemyReaction::enterLaunch, &EnemyReaction::executeLaunch, (Exit)&EnemyReaction::exitLaunch);
    mStateMachine.registerState(cRT_LaunchLava, "cRT_LaunchLava", &EnemyReaction::enterLaunch, &EnemyReaction::executeLaunch, (Exit)&EnemyReaction::exitLaunch);
    mStateMachine.registerState(cRT_SinkingSand, "cRT_SinkingSand", &EnemyReaction::enterSinkingSand, &EnemyReaction::executeSinkingSand, (Exit)&EnemyReaction::exitSinkingSand);
    mStateMachine.registerState(cRT_Fall, "cRT_Fall", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallNoStruggle, "cRT_FallNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToWater, "cRT_FallToWater", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToWaterNoStruggle, "cRT_FallToWaterNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToLava, "cRT_FallToLava", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToLavaNoStruggle, "cRT_FallToLavaNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToSinkingSand, "cRT_FallToSinkingSand", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToSinkingSandNoStruggle, "cRT_FallToSinkingSandNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_Comeback, "cRT_Comeback", &EnemyReaction::enterComeback, &EnemyReaction::executeComeback, (Exit)&EnemyReaction::exitComeback);
    mStateMachine.registerState(cRT_DalianFaint, "cRT_DalianFaint", &EnemyReaction::enterDalianFaint, &EnemyReaction::executeDalianFaint, (Exit)&EnemyReaction::exitDalianFaint);
    mStateMachine.registerState(cRT_DrinkPurple, "cRT_DrinkPurple", &EnemyReaction::enterDrinkPurple, &EnemyReaction::executeDrinkPurple, (Exit)&EnemyReaction::exitDrinkPurple);
    mStateMachine.registerState(cRT_SpecialDieKnockBack, "cRT_SpecialDieKnockBack", &EnemyReaction::enterSpecialDieKnockBack, &EnemyReaction::executeSpecialDieKnockBack, (Exit)&EnemyReaction::exitSpecialDieKnockBack);
    mStateMachine.registerState(cRT_SandRodFaint, "cRT_SandRodFaint", &EnemyReaction::enterSandRodFaint, &EnemyReaction::executeSandRodFaint, (Exit)&EnemyReaction::exitSandRodFaint);
    mStateMachine.registerState(cRT_ShadowLinkFaint, "cRT_ShadowLinkFaint", &EnemyReaction::enterShadowLinkFaint, &EnemyReaction::executeShadowLinkFaint, (Exit)&EnemyReaction::exitShadowLinkFaint);
    mStateMachine.registerState(cRT_IceBreak, "cRT_IceBreak", &EnemyReaction::enterIceBreak, &EnemyReaction::executeIceBreak, (Exit)&EnemyReaction::exitIceBreak);
    mStateMachine.registerState(cRT_HammerBreak, "cRT_HammerBreak", &EnemyReaction::enterHammerBreak, &EnemyReaction::executeHammerBreak, (Exit)&EnemyReaction::exitHammerBreak);
    mStateMachine.registerState(cRT_HammerFlatDie, "cRT_HammerFlatDie", &EnemyReaction::enterHammerFlatDie, &EnemyReaction::executeHammerFlatDie, (Exit)&EnemyReaction::exitHammerFlatDie);
    mStateMachine.change(cRT_None);
}

// Plays the animation from its start, or with the last parameter changes to it, and then tells the class through slot 7C.
s32 EnemyBase::setAnim(s32 anim, s32 frames, bool changes)
{
    s32 v = frames;
    if (frames < 0 && getAnim() == 5) v = 0xC;
    s32 v2 = v;
    if (!changes) {
        playAnim(anim, v2, 0);
    } else {
        changeAnim(anim, v2, 0);
    }
    return vcall<s32>(this, 0x7C, anim, v);
}

void EnemyBase::func_002F90FC()
{

}

EnemySoldierBase::EnemySoldierBase(ActorParam* param)
    : EnemySoldierType(param, &sEnemySoldierParam)
{
    sead::Vector3f vector;
    f32 territoryRadius;
    s32 v3;
    f32 x;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mOwner = this;
    mJointCallback.mAngle = 0;
    mTarget = *&sead::Vector3f::zero;
    mTargetAngle = 0;
    mLastDirection = 4;
    mSpeed = 0.0f;
    mTerritoryRadius = 7.0f;
    mTerritoryRadiusSq = 49.0f;
    mLookFrames = 0;
    mLookPhase = 5;
    mNoticeDistance = 1.5f;
    mShadowJoint = -1;
    mRightHandJoint = -1;
    mLeftHandJoint = -1;
    mIsAlert = false;
    mWatchesForPlayer = true;
    mIsWalkBlocked = false;
    s32 v = getActorId();
    s32 v2 = 0xE;
    s32 i = 0;
    for (;;) {
        if (sGrassEnemyActorIds[i] != v) {
            i++;
            if (i < 0xE) continue;
            break;
        }
        v2 = (u8)i;
        if (v2 != 9) break;
    L43:;
        v3 = 0;
    L44:;
        ModelResource* modelResource = mProfile->findModelResource_00527934(sSoldierModelFileNames[v2]);
        if (modelResource) {
            s32 v5 = modelResource->findModelIndex(sSoldierModelNames[v2]);
            if (v5 >= 0) {
                createModel(sEnemySoldierParam.mModelFlags, 0, v5, 0xB);
                if (v3 != 0) {
                    createMaterialAnim(1);
                    addMaterialAnim(0, sSoldierModelNames[v2]);
                    bindMaterialAnim(0, mModel);
                    startMaterialAnim();
                    playMaterialAnim(0, 0);
                }
                s32 v19 = mEnemyFlags & ~0x200;
                mEnemyFlags = v19;
                if ((u16)param->mArgs[2] != 1) mEnemyFlags = v19 | 0x8000;
                s32 v20 = mModel->findJoint("head0");
                if (v20 != 0xFFFF) {
                    mJointCallback.mHeadJoint = v20;
                    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v20];
                    h3dBoneTransform->mFlags |= 16;
                    mModel->mJointCallback = &mJointCallback;
                }
                s32 v22 = mModel->findJoint("chest");
                if (v22 != 0xFFFF) {
                    mJointCallback.mChestJoint = v22;
                    H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[v22];
                    h3dBoneTransform2->mFlags |= 16;
                    mModel->mJointCallback = &mJointCallback;
                }
                s32 v24 = mModel->findJoint("skl_root");
                if (v24 != 0xFFFF) mShadowJoint = v24;
                s32 v26 = mModel->findJoint("Rhand");
                if (v26 != 0xFFFF) mRightHandJoint = v26;
                s32 v28 = mModel->findJoint("Lhand");
                if (v28 != 0xFFFF) mLeftHandJoint = v28;
                s16 args = mArgs[1];
                if (args == 0) {
                    territoryRadius = mTerritoryRadius;
                } else {
                    territoryRadius = args >= 0 ? (f32)args : 10000.0f;
                    mTerritoryRadius = territoryRadius;
                }
                mTerritoryRadiusSq = territoryRadius * territoryRadius;
                setKnockBackTurn(0, 0x7FFF);
                vector.x = 0.0f;
                vector.y = 0.7f;
                vector.z = -0.5f;
                setExtraSphere(&vector, 0, 0.5f);
                if (param->mArgs[2] >= 2) {
                    mWatchesForPlayer = true;
                    mIsAlert = true;
                }
                return;
            }
        }
        mIsDead = true;
        return;
    }
    if (v2 == 0xC || v2 == 0xD) goto L43;
    v3 = 1;
    goto L44;
}

void EnemyStalfosBone::executeMove()
{
    if ((s32)mStateMachine.mTimer > 5) {
        mEnemyFlags |= 0x34;
        mParts.enableAttacks(1);
    }
    if ((s32)mStateMachine.mTimer > 0x258) mStateMachine.change(cState_Die);
}

bool GuardContact::set(ContactInfo* contact)
{
    s32 v;
    if ((mIgnoredLayers & lsl(1, contact->mAttribute & 0x1F)) != 0) {
        v = 0;
    } else {
        mDepth = contact->mDepth;
        mActorId = contact->mOtherId;
        v = 1;
    }
    return v;
}

bool Kokko::onGuardContact(ContactInfo* contact)
{
    return mGuardContact->add(contact);
}

bool GuardContact::add(ContactInfo* contact)
{
    s32 v;
    if ((mIgnoredLayers & lsl(1, contact->mAttribute & 0x1F)) != 0) {
        v = 0;
    } else {
        f32 depth = contact->mDepth;
        if (mDepth < depth) {
            mDepth = depth;
            mActorId = contact->mOtherId;
        }
        v = 1;
    }
    return v;
}

GuardContact::GuardContact()
{
    mActorId = 0;
    mIgnoredLayers = 0xD80;
    mDepth = -3.40282347e38f;
}

s32 func_004CB9BC(EnemyBee* a0)
{
    return (!a0->mHasPlayerBadge && a0->mKind != cEnemyBeeKind_Bottle ? 0 : 1) ^ 1;
}

s32 func_004CBAE0(EnemyBee* a0)
{
    return (!a0->mHasShadowLinkBadge && a0->mKind != cEnemyBeeKind_ShadowLink ? 0 : 1) ^ 1;
}

void EnemyBase::move()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState != 0) {
        vector3.setAdd(mPushVelocity, reaction->mVelocity);
        vector4 = vector3;
        mPosition.setAdd(mPosition, vector4);
        return;
    }
    vector.setAdd(mPushVelocity, mVelocity);
    vector2 = vector;
    mPosition.setAdd(mPosition, vector2);
    mAngle = mAngleSpeed + mAngle;
    mPitch = mPitchSpeed + mPitch;
}

void EnemyBase::vanish(s32 dropsItem)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (dropsItem != 0) {
        f32 x = mDropHeight + 0.5f;
        vector.x = 0.0f;
        vector.y = x;
        vector.z = 0.0f;
        if ((u32)mDropItem >= 0x19) {
            dropItemAt(&vector, mAngle);
        } else {
            vector2 = mPosition;
            vector2.setAdd(vector2, vector);
            dropItem(&vector2, mAngle, mDropItem);
        }
    }
    if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
    mIsDead = true;
}

bool EnemyLeever::onCollide(ContactInfo* contact)
{
    if ((contact->mAttribute & 0x7E0) == 0xC0) mIsOnSand = true;
    return EnemyBase::onCollide(contact);
}

bool EnemyBase::onCollide(ContactInfo* contact)
{
    f32 x;
    s32 v8;
    u16 attribute2;
    s32 v9;
    s32 v12;
    s32 v13;
    f32 y;
    s32 status3;
    s32 wasOnWall;
    bool isGround2;
    F3 q1;
    s32 status = mStatus;
    s32 v = contact->mNormal.y < -0.95f ? 1 : 0;
    if ((status & 0x1000000) == 0) {
        if (v == 0) goto L12;
    } else if (v == 0) {
        return v;
    }
    mStatus = status | 0x800000;
L12:;
    u16 attribute = contact->mAttribute;
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    if (mIsOutsideDungeons && material == 0x13 && (attribute & 0x1F) == 4) {
        if (mMoveKind == 2) return false;
        mEventPlayer.setMaterial(material);
    } else {
        mEventPlayer.setMaterial(material);
        if ((attribute & 0x1F) == 6 && (material == 0xF || material == 0x18)) {
            s32 wasOnWall2 = isOnWall();
            recordContact(&mContactFlags, contact);
            if (wasOnWall2 != 0 || !isOnWall()) return true;
            mWallNormal = contact->mNormal;
            mWallNormal.normalize();
            return true;
        }
    }
    if (!mIsCheckingMainSphere || (attribute & 0x1F) == 6 || 0x3F7D70A4 > bits(contact->mNormal.y) || mIsBoss || mMoveKind == 2 || (mPrevStatus & 0x400000) == 0 || mCurrentCollisionRadius <= 0.5f || !(mPrevPosition.y + 0.15f <= contact->mPosition.y)) {
        if (mIsCheckingExtraSpheres) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjSandPillar && mMoveKind != 5) return false;
            }
        }
        s32 status2 = mStatus;
        if ((status2 & 0x100) == 0 && (status2 & 0x400) == 0) {
            Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor2) {
                s32 actorId2 = actor2->getActorId();
                if (actorId2 != cActorId_MojBeltConveyor) {
                    bool isGround = isGroundContact(&contact->mAttribute, &contact->mNormal, false);
                    if (isGround) {
                        if ((mStatus & 0x100) == 0) {
                            Actor* actor3 = (Actor*)actor2->checkDerivedRuntimeTypeInfo(ObjSandPillar::getRuntimeTypeInfoStatic());
                            if (actor3) actor3 = actor2;
                            if (actor3) {
                                mStatus |= 0x100;
                                mSandPillarPosition = actor3->mPosition;
                            }
                        }
                        if ((mStatus & 0x400) == 0 && sead::IsDerivedFrom<MojFloorBreakBase>(actor2)) mStatus |= 0x400;
                    }
                } else {
                    q1 = ((MojBeltConveyor*)actor2)->getMove();
                    f32 move3 = q1.v[0];
                    f32 move4 = q1.v[1];
                    f32 move5 = q1.v[2];
                    mPushVelocity.x = move3;
                    mPushVelocity.y = move4;
                    mPushVelocity.z = move5;
                }
            }
        }
        if (material == 6) {
            if ((attribute & 0x1F) == 7) {
                y = contact->mNormal.y;
                if (!(y > 0.0f)) y = -y;
                if (y <= 0.995f) return false;
                v8 = mStatus | 4;
                goto LE7;
            }
        } else {
            if (material == 0xB) {
                f32 y2 = contact->mNormal.y;
                if (!(y2 > 0.0f)) y2 = -y2;
                if (y2 <= 0.995f) goto LE8;
                v8 = mStatus | 32;
                goto LE7;
            }
            if (material == 0xC) {
                f32 y3 = contact->mNormal.y;
                if (!(y3 > 0.0f)) y3 = -y3;
                if (y3 <= 0.995f) return false;
                s32 status4 = mStatus;
                v8 = (attribute & 0x1F) == 7 ? status4 | 0x4000 : status4 | 0x8000;
                goto LE7;
            }
        }
        attribute2 = contact->mAttribute;
        v9 = (u32)(attribute2 & 0x7E0) >> 5;
        if ((attribute2 & 0x1F) == 6) {
            s32 v10 = v9;
            s32 v11 = 0xF;
            if (v10 != v11) {
                v10 = v9;
                v11 = 0x18;
            }
            v12 = 1;
            if (v10 == v11) {
                v13 = 1;
                goto L104;
            }
        } else {
            v12 = v9 == 0x12 ? 1 : 0;
        }
        v13 = 0;
    L104:;
        if (mIsCollisionSmall && v12 != 0 && v13 == 0) {
            v = 0;
            unk89E = true;
            return v;
        }
        if (((attribute & 0x1F) == 6 && contact->mNormal.y > 0.8f) || (mCodeMask & lsl(1, attribute2 & 0x1F)) == 0 || (attribute & 0x1F) == 7) return false;
        status3 = mStatus;
        if (status3 << 0xD >= 0 && (u32)(bits(contact->mNormal.y) + (s32)(s32)0xC57CED90) < 0x496872A) mStatus = status3 | 0x40000;
        wasOnWall = isOnWall();
        recordContact(&mContactFlags, contact);
        if (wasOnWall == 0 && isOnWall()) {
            mWallNormal = contact->mNormal;
            mWallNormal.normalize();
        }
        isGround2 = isGroundContact(&contact->mAttribute, &contact->mNormal, false);
        if (!isGround2 || (attribute & 0x1F) == 0xA || (attribute & 0x1F) == 0xB) return true;
        mStatus |= 0x400000;
        return true;
    LE7:;
        mStatus = v8;
    LE8:;
        recordContact(&mContactFlags, contact);
        v = 1;
        return v;
    }
    return false;
}

void EnemyBase::init()
{
    s32 v5;
    mIsInitialized = true;
    applyAttackRate(mAttack);
    applyAttackRate(mAttack2);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2 && (u32)(sStageMgr2->mLocation.mCourse - 0x18) <= 2) {
        u8 moveKind = mMoveKind;
        if (moveKind == 0 || moveKind == 5) {
            v5 = mEnemyFlags | 0x8000;
        } else {
            if (moveKind != 1) goto L1E;
            v5 = mEnemyFlags & ~0x8000;
        }
        mEnemyFlags = v5;
    }
L1E:;
    s32 life = (u16)mLife;
    mPrevLife = life;
    mLifeMax = life;
    mCurrentScale = 1.0f + sEnemyMgr->mCameraTilt * (mScale - 1.0f);
    void* ownUpdateModel = mOwnUpdateModel;
    if (!ownUpdateModel) {
        updateModel(NULL, 0);
    } else {
        vcall<void>(ownUpdateModel, 0x0, (s32)ownUpdateModel);
    }
    updateVisibility(1);
    Course course = sStageMgr->mLocation.mCourse;
    mIsOutsideDungeons = (u32)course <= 5 || (u32)(course - 0x16) <= 4 ? 1 : 0;
    ActorModel* model = mModel;
    if (model) {
        ActorProfile* profile = mProfile;
        if (profile && profile->mShapeTable.mGroundMaterialMode != 2) checkGroundMaterial(model);
    }
}

void EnemyBase::reduceLife(s32 damage)
{
    s32 v = (s16)((u16)mLife - damage);
    mLife = v;
    if (v < -0x40) mLife = -0x40;
}

void EnemyBase::updateVisibility(s32 isInRange)
{
    s32 i;
    u8 modelNum = mParts.mModelNum;
    if (isInRange != 0) {
        s32 v = mStatus & 0x1000;
        if (v != 0) {
            s32 j = 0;
            s32 v11 = mEnemyFlags & 1;
            if (v11 != 0) v11 = 1;
            if (modelNum != 0) {
                do {
                    EnemyPart* enemyPart2 = &mParts.mModels[j];
                    if ((enemyPart2->mFlags & 1) != 0) enemyPart2->mModel->setVisible(v11);
                    j++;
                } while (mParts.mModelNum > (u32)j);
            }
            s32 k = 0;
            u8 shadowNum = mParts.mShadowNum;
            s32 v14 = (mEnemyFlags & 2) != 0 ? 1 : 0;
            if (shadowNum != 0) {
                do {
                    mParts.mShadows[k]->setVisible(v14);
                    k++;
                } while (mParts.mShadowNum > (u32)k);
            }
            u8 attackNum = mParts.mAttackNum;
            s32 v17 = (mEnemyFlags & 4) != 0 ? 1 : 0;
            s32 m = 0;
            if (attackNum != 0) {
                do {
                    s32 v18 = (s32)((u8*)this + m * 4 + 0x5A8);
                    m++;
                    field<u8>(field<s32>(v18, 0x70), 0x61) = v17;
                } while (mParts.mAttackNum > (u32)m);
            }
            s32 v19 = (mStatus & 0x2000) != 0 && (mEnemyFlags & 8) != 0 ? 1 : 0;
            i = 0;
            if (mParts.mBodyNum == 0) return;
            for (;;) {
                s32 v20 = (s32)((u8*)this + i * 4 + 0x5A8);
                i++;
                field<u8>(field<s32>(v20, 0x8C), 0x61) = v19;
                if (mParts.mBodyNum <= (u32)i) return;
            }
        }
    }
    s32 v2 = 0;
    if (modelNum != 0) {
        do {
            EnemyPart* enemyPart = &mParts.mModels[v2];
            if ((enemyPart->mFlags & 1) != 0) enemyPart->mModel->setVisible(false);
            v2++;
        } while (mParts.mModelNum > (u32)v2);
    }
    for (s32 v5 = 0; mParts.mShadowNum > (u32)v5; v5++) {
        mParts.mShadows[v5]->setVisible(false);
    }
    s32 v8 = 0;
    if (mParts.mAttackNum != 0) {
        do {
            s32 v9 = (s32)((u8*)this + v8 * 4 + 0x5A8);
            v8++;
            field<u8>(field<s32>(v9, 0x70), 0x61) = 0;
        } while (mParts.mAttackNum > (u32)v8);
    }
    i = 0;
    if (mParts.mBodyNum != 0) {
        do {
            s32 v10 = (s32)((u8*)this + i * 4 + 0x5A8);
            i++;
            field<u8>(field<s32>(v10, 0x8C), 0x61) = 0;
        } while (mParts.mBodyNum > (u32)i);
    }
}

void EnemyDamage::set(HitInfo* hit, sead::Vector3f* direction, s32 damage, f32 effectHeight, s32 angle)
{
    mElement = hit->mElement;
    mKind = hit->mKind;
    mPosition = hit->mPosition;
    mDirection.x = direction->x;
    mDirection.y = direction->y;
    mDirection.z = direction->z;
    unk26 = hit->mLayer;
    mDamage = damage;
    mAttackDirection = hit->mAttackDirection;
    mSwordKind = 0;
    mSwordLevel = 0;
    mEffectHeight = effectHeight;
    mAttackerId = hit->mAttackerId;
    mAngle = angle;
    mAttackerPosition.x = hit->unk3C;
    mAttackerPosition.y = hit->unk40;
    mAttackerPosition.z = hit->unk44;
    if ((u8)mKind == 5) {
        mSwordKind = (u32)hit->mSwordBits >> 0x1C;
        mSwordLevel = (u32)(hit->mSwordBits & 0xC000000) >> 0x1A;
    }
    if (mAttackDirection.x == 0.0f && mAttackDirection.z == 0.0f) {
        mAttackDirection.x = direction->x;
        mAttackDirection.y = direction->y;
        mAttackDirection.z = direction->z;
    }
}

void EnemyDamage::clear()
{
    mElement = 0;
    mKind = 0x1F;
    unk26 = 0;
    mDamage = 0;
    mSwordKind = 0;
    mSwordLevel = 0;
    mPosition = sead::Vector3f::zero;
    mDirection.x = 0.0f;
    mDirection.y = 0.0f;
    mDirection.z = 1.0f;
    mAttackDirection = sead::Vector3f::zero;
    mEffectHeight = 0.0f;
    mAngle = 0;
    mAttackerPosition.x = 0.0f;
    mAttackerPosition.y = 0.0f;
    mAttackerPosition.z = 0.0f;
}

EnemyDamage::EnemyDamage()
{
    mPosition = *&sead::Vector3f::zero;
    mKind = 0;
    mElement = 0;
    unk26 = 0;
    mDamage = 0;
    mSwordKind = 0;
    mSwordLevel = 0;
    unk2A = 0;
    mEffectHeight = 0.0f;
    mAttackerId = 0;
    mAngle = 0;
    mAttackerPosition = *&sead::Vector3f::zero;
    clear();
}

// Pushes the enemy out of others, then out of the walls and the ground, and notes what it stands on.
void EnemyBase::updateCollision()
{
    sead::Vector3f move6;
    sead::Vector3f move5;
    sead::Vector3f move4;
    sead::Vector3f offset3;
    sead::Vector3f move3;
    sead::Vector3f offset2;
    sead::Vector3f move2;
    sead::Vector3f offset;
    sead::Vector3f move;
    f32 x;
    f32 y;
    s32 status;
    mUncorrectedPosition = mPosition;
    mPrevStatus = mStatus;
    unk89E = false;
    clearContacts();
    mStatus = mStatus & (s32)0xFE3B38DB | 0x10000;
    updateCollisionRadius();
    f32 x6 = 0.0f;
    s32 hasMoved = 0;
    mWallNormal.x = x6;
    mWallNormal.y = x6;
    mWallNormal.z = x6;
    mPushVelocity.x = x6;
    mPushVelocity.y = x6;
    mPushVelocity.z = x6;
    mAttackerId = 0;
    mIsCheckingMainSphere = false;
    if ((mEnemyFlags & 0x30) != 0) {
        move = *&sead::Vector3f::zero;
        if ((mEnemyFlags & 32) == 0) {
            if ((mEnemyFlags & 16) == 0) goto L158;
        } else {
            f32 x7 = x6;
            if (mPushRate == x7) {
                if ((mEnemyFlags & 16) == 0) goto L158;
            } else {
                move2.x = x7;
                move2.y = x7;
                move2.z = x7;
                bool isPushed = checkHitInRoom(&move2, mBodyShape, (ContactDelegate*)mPushFilter, mPushMask, NULL, NULL);
                if (isPushed) {
                    move2.y = x7;
                    move2.setMul(move2, mPushRate);
                    mPosition.setAdd(mPosition, move2);
                }
                if (!mBody2Shape) {
                    if ((mEnemyFlags & 16) == 0) goto L158;
                } else {
                    move3.x = x7;
                    move3.y = x7;
                    move3.z = x7;
                    bool isPushed2 = checkHitInRoom(&move3, mBody2Shape, (ContactDelegate*)mPushFilter, mPushMask, NULL, NULL);
                    if (!isPushed2) {
                        if ((mEnemyFlags & 16) == 0) goto L158;
                    } else {
                        move3.y = x7;
                        move3.setMul(move3, mPushRate);
                        mPosition.setAdd(mPosition, move3);
                        if ((mEnemyFlags & 16) == 0) goto L158;
                    }
                }
            }
        }
        offset.setSub(mPosition, mPrevPosition);
        f32 currentCollisionRadius = mCurrentCollisionRadius;
        y = offset.y;
        s32 v9 = (mEnemyFlags & 0x400000) == 0 && mCollisionRadius == currentCollisionRadius && !(mPosition.y - mPrevPosition.y > currentCollisionRadius * 0.7f) ? 0 : 1;
        if (!(mPosition.y > mPrevPosition.y)) {
            status = mStatus;
        } else {
            mIsCheckingExtraSpheres = false;
            mStatus |= 0x1000000;
            f32 currentCollisionRadius2 = mCurrentCollisionRadius;
            offset2.x = x6;
            f32 x34 = currentCollisionRadius2 >= 0.55f ? currentCollisionRadius2 : 0.55f;
            offset2.y = x34;
            offset2.z = x6;
            if ((mExtraSphereMask & 1) != 0) {
                f32 y2 = mExtraSpheres[0].mOffset.y;
                if (y2 > x6) offset2.y = x34 + y2;
            }
            move4.x = x6;
            move4.y = x6;
            move4.z = x6;
            if (v9 == 0) {
                s32 v10 = moveAndCollide(&move4, &offset2, mCodeMask, x34);
                if (v10 == 0) goto LB9;
            } else {
                s32 v12 = moveAndCollide2(&move4, &offset2, mCodeMask | 0x60, x34);
                if (v12 == 0) goto LB9;
            }
            mPosition.setAdd(mPosition, move4);
        LB9:;
            mContactFlags.mFlags &= ~2;
            status = mStatus & (s32)0xFEBB38DB;
            mStatus = status;
        }
        mStatus = status & ~0x1000000;
        if (mExtraSphereMask != 0) {
            mIsCheckingExtraSpheres = true;
            for (s32 i = 0; (u32)i < 2; i++) {
                if ((mExtraSphereMask & lsl(1, i)) != 0) {
                    EnemyExtraSphere* enemyExtraSphere = &mExtraSpheres[(i & 1)];
                    mStatus |= 0x40500;
                    f32 radius = enemyExtraSphere->mRadius;
                    f32 x47 = enemyExtraSphere->mOffset.x;
                    f32 x48 = enemyExtraSphere->mOffset.y + radius;
                    offset3.z = enemyExtraSphere->mOffset.z;
                    offset3.x = x47;
                    offset3.y = x48;
                    if (mPosition.y <= mPrevPosition.y) {
                        f32 x49 = radius * 2.0f;
                        if (x49 < 2.0f && enemyExtraSphere->mOffset.y + x49 > 2.0f) {
                            f32 x50 = 2.0f - radius;
                            if (x50 > radius) offset3.y = x50;
                        }
                    }
                    f32 x51 = x6;
                    move5.x = x51;
                    move5.y = x51;
                    move5.z = x51;
                    s32 v14 = moveAndCollide(&move5, &offset3, mCodeMask & ~0x60, radius);
                    if (v14 != 0) {
                        move5.y = x51;
                        mPosition.setAdd(mPosition, move5);
                    }
                }
            }
            mContactFlags.mFlags &= ~2;
            s32 status2 = mStatus;
            mIsCheckingMainSphere = true;
            mIsCheckingExtraSpheres = false;
            mStatus = status2 & (s32)0xFEBB38DB;
            move6.x = x6;
            move6.y = x6;
            move6.z = x6;
            f32 currentCollisionRadius3 = mCurrentCollisionRadius;
            s32 v16 = mCodeMask | 0x60;
            if (v9 == 0) {
                s32 v17 = moveAndCollideMore(&move6, &mCollisionOffset, v16, currentCollisionRadius3);
                if (v17 == 0) goto L149;
            } else {
                s32 v19 = moveAndCollideMore2(&move6, &mCollisionOffset, v16, currentCollisionRadius3);
                if (v19 == 0) goto L149;
            }
        } else {
            mIsCheckingMainSphere = true;
            mIsCheckingExtraSpheres = false;
            move6.x = x6;
            move6.y = x6;
            move6.z = x6;
            f32 currentCollisionRadius4 = mCurrentCollisionRadius;
            s32 v21 = mCodeMask | 0x60;
            if (v9 == 0) {
                s32 v22 = moveAndCollide(&move6, &mCollisionOffset, v21, currentCollisionRadius4);
                if (v22 == 0) goto L149;
            } else {
                s32 v24 = moveAndCollide2(&move6, &mCollisionOffset, v21, currentCollisionRadius4);
                if (v24 == 0) goto L149;
            }
        }
        mPosition.setAdd(mPosition, move6);
        hasMoved = 1;
    L149:;
        s32 v26 = mStatus & 0x40000;
        if (v26 != 0) v26 = 1;
        if ((v26 & hasMoved) != 0 && mMoveKind != 2 && x6 > y) {
            f32 y3 = mPrevPosition.y;
            if (mPosition.y > y3) mPosition.y = y3;
        }
    }
L158:;
    s32 status3 = mStatus;
    if ((status3 & 0x100) == 0) {
        mSandPillarFrames = 0;
    } else {
        if (mPosition.y > mPrevPosition.y) mStatus = status3 | 0x200;
        u8 sandPillarFrames = mSandPillarFrames;
        if (sandPillarFrames < 128) mSandPillarFrames = sandPillarFrames + 1;
    }
    if ((mEnemyFlags & 0x1000000) == 0) {
        mSinkOffset = x6;
    } else {
        f32 sinkOffset = mSinkOffset;
        if ((mStatus & 0x8000) != 0) x6 = -0.25f;
        mTargetSinkOffset = x6;
        if (x6 != sinkOffset) mSinkOffset = sinkOffset + (x6 - sinkOffset) * 0.1f;
    }
    bool v27 = isFallenOut();
    if (v27) vanish(0);
    mMovement.setSub(mPosition, mPrevPosition);
    mStatus &= ~0x10000000;
}

void EnemyBubble::updateOwnModel()
{
    updateModel(&mModelAngle, 0);
}

// Color, place, animation and shadow; the replaceable steps of a child come in between.
void EnemyBase::updateModel(s32* angle, s32 isForced)
{
    s32 b158[66];
    s32 v11;
    f32 x11;
    s32 v12;
    s32 v16;
    f32 x;
    Shadow* shadow2;
    sead::Vector3f* vector3f3;
    s32 v = angle ? *angle : mAngle;
    f32 baseScale = *mProfile->mBaseScale;
    field<s32>(b158, 0x18) = (s32)&mReaction;
    f32 sinkOffset = mSinkOffset;
    f32 y = mModelOffset.y;
    s32 state = (u8)mReaction->mStateMachine.mState;
    if (baseScale == 0.0f) baseScale = 1.0f;
    if (state == 0x12 || state == 0x13) mStatus |= 0x200000;
    field<s32>(b158, 0x70) = (s32)&mModel;
    ActorModel* model = mModel;
    field<s32>(b158, 0x9C) = (s32)&mOwnUpdateCollision;
    if (model) {
        field<s32>(b158, 0xC) = (s32)&mParts;
        s32 i = 0;
        if (mParts.mModelNum != 0) {
            do {
                ActorModel* model2 = mParts.mModels[i].mModel;
                if (model2 != model) {
                    model2->setGroundMaterial(model->getGroundMaterial());
                    model2->setGroundKind(model->getGroundKind());
                }
                i++;
            } while (mParts.mModelNum > (u32)i);
            if (!mModel) goto L23D;
        }
        if (isForced != 0 || mModel->mIsVisible) {
            s32 status = mStatus;
            if ((status & 0x200000) == 0 && (u8)mReaction->mStateMachine.mState != 0x12) {
                s32 v6 = 1;
                if ((status & 0xC000000) != 0) {
                    if ((status & 0x4000000) == 0) {
                        if ((status & 0x8000000) == 0) goto L66;
                    } else if ((s32)((u32)sSceneMgr->mFrame % 6) != 0 || (u8)mHasNormalColor == 0) {
                        goto L66;
                    }
                    v6 = 0;
                }
            L66:;
                if (mHasNormalColor != v6 || field<u8>(field<s32>(b158, 0x9C), 0x28) != 0) {
                    setColor(v6);
                    mIsColorDirty = false;
                }
                s32 pulseKind = mPulseKind;
                if (pulseKind != 0 || mPulseTimer.mTime < mPulseTimer.mDuration) {
                    u8 pulseFallFrames = mPulseFallFrames;
                    u8 pulsePauseFrames = mPulsePauseFrames;
                    u8 fastPulsePauseFrames = mFastPulsePauseFrames;
                    u8 pulseRiseFrames = mPulseRiseFrames;
                    if (mLife <= 0) pulseKind = 0;
                    s32 v9 = pulsePauseFrames + (pulseFallFrames + pulseRiseFrames);
                    s32 v10 = mFastPulseFallFrames + mFastPulseRiseFrames;
                    if (pulseKind != 0 && mPulseIntervalTimer.mDuration <= mPulseIntervalTimer.mTime) {
                        if (pulseKind == 1) {
                            mPulseTimer.mDuration = pulseFallFrames + pulseRiseFrames;
                            if (pulseFallFrames + pulseRiseFrames == 0) {
                                mPulseTimer.mRate = 0.0f;
                            } else {
                                mPulseTimer.mRate = 1.0f / (f32)(u32)(pulseFallFrames + pulseRiseFrames);
                            }
                            mPulseTimer.mTime = 0;
                            mPulseIntervalTimer.mDuration = v9;
                            if (v9 == 0) {
                                mPulseIntervalTimer.mRate = 0.0f;
                            } else {
                                mPulseIntervalTimer.mRate = 1.0f / (f32)(u32)v9;
                            }
                            mPulseIntervalTimer.mTime = 0;
                            v11 = 1;
                        } else {
                            mPulseTimer.mDuration = v10;
                            if (v10 == 0) {
                                mPulseTimer.mRate = 0.0f;
                            } else {
                                mPulseTimer.mRate = 1.0f / (f32)(u32)v10;
                            }
                            mPulseTimer.mTime = 0;
                            mPulseIntervalTimer.mDuration = fastPulsePauseFrames + v10;
                            if (fastPulsePauseFrames + v10 == 0) {
                                mPulseIntervalTimer.mRate = 0.0f;
                            } else {
                                mPulseIntervalTimer.mRate = 1.0f / (f32)(u32)(fastPulsePauseFrames + v10);
                            }
                            mPulseIntervalTimer.mTime = 0;
                            v11 = 2;
                        }
                        mCurrentPulseKind = v11;
                    }
                    u32 duration = mPulseTimer.mDuration;
                    if ((s32)duration != 0) {
                        u32 time = mPulseTimer.mTime;
                        if ((s32)time == 0) {
                            x11 = 0.0f;
                        } else {
                            if (duration <= time) goto LB3;
                            x11 = (f32)(u32)time * mPulseTimer.mRate;
                            if (x11 >= 1.0f) goto LB4;
                        }
                        v12 = 1;
                        goto LB5;
                    }
                LB3:;
                    x11 = 1.0f;
                LB4:;
                    v12 = 0;
                LB5:;
                    if (field<u8>(field<s32>(b158, 0x9C), 0x5B) == 0) {
                        u8* color = ((EnemyParts*)field<s32>(b158, 0xC))->getColor(1);
                        mPulseBaseColor = field<s32>(color, 0x0);
                    }
                    mIsPulsing = v12;
                    if (v12 == 0) {
                        ((EnemyParts*)field<s32>(b158, 0xC))->clearColor(1);
                    } else {
                        f32 x12 = (f32)(mCurrentPulseKind == 1 ? mPulseRiseFrames : mFastPulseRiseFrames) / (f32)(u32)mPulseTimer.mDuration;
                        f32 x13 = !(x11 < x12) ? 1.0f - (x11 - x12) / (1.0f - x12) : x11 / x12;
                        field<s32>(b158, 0x4) = mPulseColor;
                        f32 x14 = 1.0f - x13;
                        field<u8>(b158, 0x7) = toUInt((f32)(u32)field<u8>(this, 0x877) * x14 + (f32)(u32)field<u8>(b158, 0x7) * x13);
                        field<u8>(b158, 0x6) = toUInt((f32)(u32)field<u8>(this, 0x876) * x14 + (f32)(u32)field<u8>(b158, 0x6) * x13);
                        field<u8>(b158, 0x5) = toUInt((f32)(u32)field<u8>(this, 0x875) * x14 + (f32)(u32)field<u8>(b158, 0x5) * x13);
                        field<u8>(b158, 0x4) = 0xFF;
                        ((EnemyParts*)field<s32>(b158, 0xC))->setColor((S_004FD348*)((s32)b158 + 4), 1);
                    }
                    if (mPulseTimer.mTime >= mPulseTimer.mDuration) mCurrentPulseKind = 0;
                }
            }
            if ((mEnemyFlags & 0x400) != 0) {
                f32 x15 = mCurrentScale * baseScale;
                sead::Vector3f* vector3f = &mReaction->mScale;
                f32 x16 = mStartScale.y * mModelScale.y * x15;
                f32 x17 = mStartScale.x * mModelScale.x * x15;
                f32 x18 = mStartScale.z * mModelScale.z * x15;
                f32 x19 = mPosition.y + (y + sinkOffset);
                f32 x20 = mPosition.z + mModelOffset.z;
                field<f32>(b158, 0xB8) = mPosition.x + mModelOffset.x;
                field<f32>(b158, 0xBC) = x19;
                field<f32>(b158, 0xC0) = x20;
                s32 v15 = field<s32>(field<s32>(b158, 0x18), 0x0);
                if (field<u8>(v15, 0x4) != 0) {
                    v16 = 1;
                    ((sead::Vector3f*)((s32)b158 + 0xB8))->setAdd(*(sead::Vector3f*)((s32)b158 + 0xB8), *(sead::Vector3f*)(v15 + 0x70));
                    v += field<s32>(field<s32>(field<s32>(b158, 0x18), 0x0), 0x68);
                } else {
                    v16 = 0;
                }
                void* ownModelPosition = mOwnModelPosition;
                if (ownModelPosition && v16 == 0) {
                    vcall<void>(ownModelPosition, 0x0, (s32)b158 + 0xB8);
                } else {
                    EnemyReaction* reaction = mReaction;
                    if (reaction->mIsFlat) {
                        s32 v19 = reaction->mFlatScale.x == sead::Vector3f::ones.x && reaction->mFlatScale.y == flt((s32)data_007A9258) && reaction->mFlatScale.z == flt((s32)data_007A925C) ? 1 : 0;
                        if ((v19 ^ 1) != 0) {
                            f32 x54 = func_002B04E8();
                            s32 flatAngle = mReaction->mFlatAngle;
                            field<f32>(b158, 0x30) = 1.0f;
                            field<f32>(b158, 0x34) = 0.0f;
                            field<f32>(b158, 0x38) = 0.0f;
                            field<f32>(b158, 0x40) = 0.0f;
                            field<f32>(b158, 0x44) = 1.0f;
                            field<f32>(b158, 0x48) = 0.0f;
                            field<f32>(b158, 0x50) = 0.0f;
                            field<f32>(b158, 0x54) = 0.0f;
                            field<f32>(b158, 0x58) = 1.0f;
                            field<s32>(b158, 0x3C) = field<s32>(b158, 0xB8);
                            field<s32>(b158, 0x4C) = field<s32>(b158, 0xBC);
                            field<s32>(b158, 0x5C) = field<s32>(b158, 0xC0);
                            makeRotation((sead::Matrix34f*)((s32)b158 + 0x60), toInt(x54 * (f32)flatAngle), 0, 0);
                            field<s32>(b158, 0x0) = bits(reaction->mFlatScale.x);
                            field<f32>(b158, 0x4) = 0.0f;
                            field<f32>(b158, 0x8) = 0.0f;
                            field<f32>(b158, 0x10) = 0.0f;
                            field<s32>(b158, 0x14) = bits(reaction->mFlatScale.y);
                            field<f32>(b158, 0x18) = 0.0f;
                            field<f32>(b158, 0x20) = 0.0f;
                            field<f32>(b158, 0x24) = 0.0f;
                            field<s32>(b158, 0x28) = bits(reaction->mFlatScale.z);
                            field<f32>(b158, 0xC) = 0.0f;
                            field<f32>(b158, 0x1C) = 0.0f;
                            field<f32>(b158, 0x2C) = 0.0f;
                            if ((mEnemyFlags & 0x800) == 0) {
                                makeMatrixY((sead::Matrix34f*)((s32)b158 + 0xC8), v, (sead::Vector3f*)&sead::Vector3f::zero);
                            } else {
                                makeMatrix((sead::Matrix34f*)((s32)b158 + 0xC8), mPitch, v, (sead::Vector3f*)&sead::Vector3f::zero);
                            }
                            multiplyMatrix((sead::Matrix34f*)((s32)b158 + 0x60), (sead::Matrix34f*)((s32)b158 + 0x60), (sead::Matrix34f*)((s32)b158 + 0xC8));
                            multiplyMatrix((sead::Matrix34f*)b158, (sead::Matrix34f*)b158, (sead::Matrix34f*)((s32)b158 + 0x60));
                            multiplyMatrix((sead::Matrix34f*)((s32)b158 + 0x30), (sead::Matrix34f*)((s32)b158 + 0x30), (sead::Matrix34f*)b158);
                            ActorModel* model5 = mModel;
                            model5->mFlags |= 0x40000000;
                            copyMatrix(&model5->mMatrix, (sead::Matrix34f*)((s32)b158 + 0x30));
                            goto L20B;
                        }
                    }
                    s32 v20 = mEnemyFlags & 0x800;
                    ActorModel* model3 = mModel;
                    model3->mFlags |= 0x40000000;
                    if (v20 == 0) {
                        makeMatrixY(&model3->mMatrix, v, (sead::Vector3f*)((s32)b158 + 0xB8));
                    } else {
                        makeMatrix(&model3->mMatrix, mPitch, v, (sead::Vector3f*)((s32)b158 + 0xB8));
                    }
                    field<s32>(b158, 0x84) = 0;
                    field<s32>(b158, 0x80) = 0;
                    bool stunSwing = mReaction->getStunSwing((s32*)((s32)b158 + 0x84), (s32*)((s32)b158 + 128));
                    if (stunSwing) {
                        makeRotation((sead::Matrix34f*)((s32)b158 + 64), 0, -field<s32>(b158, 0x80), 0);
                        f32 x41 = field<f32>(b158, 0x80);
                        field<f32>(b158, 0x74) = field<f32>(b158, 0x84);
                        field<f32>(b158, 0x78) = x41;
                        field<s32>(b158, 0x7C) = 0;
                        makeMatrixZXY((sead::Matrix34f*)b158, (s32*)((s32)b158 + 0x74), (sead::Vector3f*)&sead::Vector3f::zero);
                        multiplyMatrix((sead::Matrix34f*)b158, (sead::Matrix34f*)b158, (sead::Matrix34f*)((s32)b158 + 64));
                        ActorModel* model4 = mModel;
                        model4->mFlags |= 0x40000000;
                        multiplyMatrix(&model4->mMatrix, (sead::Matrix34f*)(field<s32>(field<s32>(b158, 0x70), 0x0) + 128), (sead::Matrix34f*)b158);
                    }
                }
            L20B:;
                ActorModel* model6 = mModel;
                f32 x83 = x17 * vector3f->x;
                f32 x84 = x18 * vector3f->z;
                f32 x85 = x16 * vector3f->y;
                model6->mFlags |= 0x40000000;
                model6->mScale.x = x83;
                model6->mScale.y = x85;
                model6->mScale.z = x84;
            }
            s32 enemyFlags = mEnemyFlags;
            if ((enemyFlags & 0x300) != 0 && (mReaction->mFlags & 1) == 0) {
                if ((enemyFlags & 0x100) != 0) {
                    Animator* anim = mAnim;
                    if (anim) {
                        anim->update();
                        mAnim->apply(mModel, 0);
                    }
                }
                if ((mEnemyFlags & 0x200) != 0) {
                    Animator* materialAnim = mMaterialAnim;
                    if (materialAnim) {
                        materialAnim->update();
                        mMaterialAnim->apply(mModel, 0);
                    }
                }
            }
            void* afterAnim = mAfterAnim;
            if (afterAnim) vcall<void>(afterAnim, 0x0);
            mModel->updateMatrix();
        }
    }
L23D:;
    s32 enemyFlags2 = mEnemyFlags;
    if (enemyFlags2 << 0x19 >= 0) {
        CollisionShape* attackShape = mAttackShape;
        sead::Vector3f* vector3f2 = &mModel->mScale;
        if (attackShape) {
            Collider* attack = mAttack;
            if (attack && attack->mIsEnabled) {
                void* ownAttackShape = mOwnAttackShape;
                if (!ownAttackShape) {
                    attackShape->mPosition = mPosition;
                    ((sead::Vector3f*)((s32)b158 + 4))->setAdd(mPosition, mAttackOffset);
                    copy<3>((void*)((s32)b158 + 0x30), (void*)((s32)b158 + 4));
                    mAttackShape->setTransform(&mAttackSize, (sead::Matrix34f*)((u8*)vector3f2 + 0xC), (sead::Vector3f*)((s32)b158 + 0x30));
                } else {
                    vcall<void>(ownAttackShape, 0x0);
                }
            }
        }
        CollisionShape* attack2Shape = mAttack2Shape;
        if (attack2Shape) {
            Collider* attack2 = mAttack2;
            if (attack2 && attack2->mIsEnabled) {
                void* ownAttack2Shape = mOwnAttack2Shape;
                if (!ownAttack2Shape) {
                    attack2Shape->mPosition = mPosition;
                    ((sead::Vector3f*)((s32)b158 + 4))->setAdd(mPosition, mAttack2Offset);
                    copy<3>((void*)((s32)b158 + 0x30), (void*)((s32)b158 + 4));
                    mAttack2Shape->setTransform(&mAttack2Size, (sead::Matrix34f*)((u8*)vector3f2 + 0xC), (sead::Vector3f*)((s32)b158 + 0x30));
                } else {
                    vcall<void>(ownAttack2Shape, 0x0);
                }
            }
        }
        copy<3>((void*)((s32)b158 + 16), &mBodySize);
        copy<3>((void*)((s32)b158 + 0x24), &mBody2Size);
        CollisionShape* bodyShape = mBodyShape;
        if (bodyShape) {
            void* ownBodyShape = mOwnBodyShape;
            if (!ownBodyShape) {
                bodyShape->mPosition = mPosition;
                ((sead::Vector3f*)((s32)b158 + 0x30))->setAdd(mPosition, mBodyOffset);
                copy<3>(b158, (void*)((s32)b158 + 0x30));
                mBodyShape->setTransform((sead::Vector3f*)((s32)b158 + 16), (sead::Matrix34f*)((u8*)vector3f2 + 0xC), (sead::Vector3f*)b158);
            } else {
                vcall<void>(ownBodyShape, 0x0);
            }
        }
        CollisionShape* body2Shape = mBody2Shape;
        if (body2Shape) {
            void* ownBody2Shape = mOwnBody2Shape;
            if (!ownBody2Shape) {
                body2Shape->mPosition = mPosition;
                ((sead::Vector3f*)((s32)b158 + 0x30))->setAdd(mPosition, mBody2Offset);
                copy<3>(b158, (void*)((s32)b158 + 0x30));
                mBody2Shape->setTransform((sead::Vector3f*)((s32)b158 + 0x24), (sead::Matrix34f*)((u8*)vector3f2 + 0xC), (sead::Vector3f*)b158);
            } else {
                vcall<void>(ownBody2Shape, 0x0, (s32)ownBody2Shape);
            }
        }
    }
    Shadow* shadow = mShadow;
    if (shadow && (isForced != 0 || shadow->isVisible())) {
        ((sead::Vector3f*)((s32)b158 + 0x18))->setAdd(mPosition, mShadowOffset);
        f32 x162 = field<f32>(b158, 0x1C);
        f32 x163 = field<f32>(b158, 0x20);
        field<f32>(b158, 0x0) = field<f32>(b158, 0x18);
        field<f32>(b158, 0x4) = x162;
        field<f32>(b158, 0x8) = x163;
        EnemyReaction* reaction2 = mReaction;
        if ((u8)reaction2->mStateMachine.mState != 0) ((sead::Vector3f*)b158)->setAdd(*(sead::Vector3f*)b158, reaction2->mOffset);
        if (!(y + sinkOffset > 0.0f)) {
            mShadow->setPosition((sead::Vector3f*)b158);
        } else {
            if ((mEnemyFlags & 0x200000) == 0) {
                shadow2 = mShadow;
                vector3f3 = (sead::Vector3f*)b158;
            } else {
                f32 x172 = field<f32>(b158, 0x4) + (y + sinkOffset);
                f32 x173 = field<f32>(b158, 0x8) + mModelOffset.z;
                vector3f3 = (sead::Vector3f*)((s32)b158 + 0x18);
                field<f32>(b158, 0x18) = field<f32>(b158, 0x0) + mModelOffset.x;
                field<f32>(b158, 0x1C) = x172;
                field<f32>(b158, 0x20) = x173;
                shadow2 = mShadow;
            }
            shadow2->setPosition(vector3f3);
        }
        ActorModel* model7 = mModel;
        if (model7) {
            f32 x178 = 1.0f / (mScale * baseScale) * mShadowScale;
            f32 x179 = model7->mScale.z * x178;
            field<f32>(b158, 0x18) = model7->mScale.x * x178;
            field<f32>(b158, 0x1C) = 1.0f;
            field<f32>(b158, 0x20) = x179;
            mShadow->setScale((sead::Vector3f*)((s32)b158 + 0x18));
            sead::Vector3f* vector3f4 = &mShadow->mScale;
            if (field<u8>(field<s32>(b158, 0x9C), 0x9F) != 0 || vector3f4->x != vector3f4->z) {
                makeRotationXYZ((sead::Matrix33f*)((s32)b158 + 0x24), 0, v, 0);
                mShadow->setRotation((sead::Matrix33f*)((s32)b158 + 0x24));
            }
        }
    }
    mAnimTime++;
}

void EnemyBase::postCalc(s32 result)
{
    GuardContact* guardContact = mGuardContact;
    if (guardContact) {
        guardContact->mActorId = 0;
        guardContact->mDepth = -3.40282347e38f;
    }
    mStatus &= ~0x2000000;
    if (result == 2) {
        mCurrentScale = 1.0f + sEnemyMgr->mCameraTilt * (mScale - 1.0f);
        if (mLookDistanceSq > 0.0f) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 x = playerPosition->x - mPosition.x;
            f32 x2 = playerPosition->z - mPosition.z;
            if (x * x + x2 * x2 <= mLookDistanceSq) sPlayerMgr->requestLookAt(&mPosition, mLookKind, 0.07f);
        }
    } else if (result == 0) {
        f32 currentScale = mCurrentScale;
        s32 v3 = 0;
        f32 x7 = 1.0f + sEnemyMgr->mCameraTilt * (mScale - 1.0f);
        mCurrentScale = x7;
        s32 enemyFlags = mEnemyFlags;
        if (x7 != currentScale) v3 = 1;
        if ((enemyFlags & 0x4000000) != 0 && sEventMgr->mCurrent && !mIsOutsideDungeons) {
            if (!mIsBoss && mMoveKind == 0) mPosition.y = -0.00001f + mPosition.y;
            void* ownUpdateCollision = mOwnUpdateCollision;
            if (!ownUpdateCollision) {
                updateCollision();
            } else {
                vcall<void>(ownUpdateCollision, 0x0);
            }
        } else if (v3 == 0) {
            goto L93;
        }
        s32 enemyFlags2 = mEnemyFlags;
        mEnemyFlags = enemyFlags2 & ~0x300;
        void* ownUpdateModel = mOwnUpdateModel;
        if (!ownUpdateModel) {
            updateModel(NULL, 0);
        } else {
            vcall<void>(ownUpdateModel, 0x0);
        }
        s32 enemyFlags3 = mEnemyFlags;
        s32 v12 = (s32)((u32)(enemyFlags2 & 0x100) >> 8) != 0 ? enemyFlags3 | 0x100 : enemyFlags3 & ~0x100;
        mEnemyFlags = v12;
        mEnemyFlags = (s32)((u32)(enemyFlags2 & 0x200) >> 9) != 0 ? v12 | 0x200 : v12 & ~0x200;
        s32 offset = mJointModels.mOffset;
        s32 v13 = (s32)((u8*)this + -offset + 0x884);
        EnemyJointModel* enemyJointModel = (EnemyJointModel*)((u8*)mJointModels.mStartEnd.mNext + -offset);
        while ((u32)(s32)enemyJointModel != (u32)v13) {
            enemyJointModel->update(NULL, NULL, NULL);
            enemyJointModel = (EnemyJointModel*)(field<s32>(enemyJointModel, offset + 0x4) - offset);
        }
    }
L93:;
    Actor::postCalc(result);
}

void EnemyBase::updateTimers()
{
    mPrevLife = (u16)mLife;
    u32 duration = mHitEffectTimer.mDuration;
    u32 time = mHitEffectTimer.mTime;
    if (time < duration) {
        mHitEffectTimer.mTime = (s32)time + 1;
        if ((s32)time + 1 >= duration) mReaction->endEffects();
    }
    s32 v3 = mStatus & ~0x4000000;
    mStatus = v3;
    u32 time2 = mBlinkTimer.mTime;
    if (time2 < mBlinkTimer.mDuration) {
        mStatus = v3 | 0x4000000;
        mBlinkTimer.mTime = (s32)time2 + 1;
    }
    u32 time3 = mInvincibleTimer.mTime;
    if (time3 < mInvincibleTimer.mDuration) mInvincibleTimer.mTime = (s32)time3 + 1;
    u32 time4 = mSpinInvincible.mTime;
    if (time4 < mSpinInvincible.mDuration) mSpinInvincible.mTime = (s32)time4 + 1;
    u32 time5 = mCutInvincible.mTime;
    if (time5 < mCutInvincible.mDuration) mCutInvincible.mTime = (s32)time5 + 1;
    u32 time6 = mStabInvincible.mTime;
    if (time6 < mStabInvincible.mDuration) mStabInvincible.mTime = (s32)time6 + 1;
    u32 time7 = mDashInvincible.mTime;
    if (time7 < mDashInvincible.mDuration) mDashInvincible.mTime = (s32)time7 + 1;
    u32 time8 = mSwordBeamInvincible.mTime;
    if (time8 < mSwordBeamInvincible.mDuration) mSwordBeamInvincible.mTime = (s32)time8 + 1;
    u32 time9 = mFireInvincible.mTime;
    if (time9 < mFireInvincible.mDuration) mFireInvincible.mTime = (s32)time9 + 1;
    u32 time10 = mIceInvincible.mTime;
    if (time10 < mIceInvincible.mDuration) mIceInvincible.mTime = (s32)time10 + 1;
    u32 time11 = mTornadoInvincible.mTime;
    if (time11 < mTornadoInvincible.mDuration) mTornadoInvincible.mTime = (s32)time11 + 1;
    u32 time12 = mLanternInvincible.mTime;
    if (time12 < mLanternInvincible.mDuration) mLanternInvincible.mTime = (s32)time12 + 1;
    u32 time13 = mShockWaveInvincible.mTime;
    if (time13 < mShockWaveInvincible.mDuration) mShockWaveInvincible.mTime = (s32)time13 + 1;
    u32 time14 = mHammerInvincible.mTime;
    if (time14 < mHammerInvincible.mDuration) mHammerInvincible.mTime = (s32)time14 + 1;
    u32 time15 = mHookShotInvincible.mTime;
    if (time15 < mHookShotInvincible.mDuration) mHookShotInvincible.mTime = (s32)time15 + 1;
    u32 time16 = mBoomerangInvincible.mTime;
    if (time16 < mBoomerangInvincible.mDuration) mBoomerangInvincible.mTime = (s32)time16 + 1;
    u32 time17 = mNetInvincible.mTime;
    if (time17 < mNetInvincible.mDuration) mNetInvincible.mTime = (s32)time17 + 1;
    u32 time18 = mSandRodInvincible.mTime;
    if (time18 < mSandRodInvincible.mDuration) mSandRodInvincible.mTime = (s32)time18 + 1;
    u32 time19 = unk730.mTime;
    if (time19 < unk730.mDuration) unk730.mTime = (s32)time19 + 1;
    u32 time20 = mStunTimer.mTime;
    if (time20 < mStunTimer.mDuration) mStunTimer.mTime = (s32)time20 + 1;
    u32 time21 = mPulseTimer.mTime;
    if (time21 < mPulseTimer.mDuration) mPulseTimer.mTime = (s32)time21 + 1;
    u32 time22 = mPulseIntervalTimer.mTime;
    if (time22 < mPulseIntervalTimer.mDuration) mPulseIntervalTimer.mTime = (s32)time22 + 1;
    if (mReaction->isStunned() || (u8)mReaction->mStateMachine.mState == 0) {
        u16 faintFramesLeft = mFaintFramesLeft;
        if (faintFramesLeft != 0) mFaintFramesLeft = faintFramesLeft - 1;
    }
}

// False when the enemy is dead and has only to go; children stop their update then.
bool EnemyBase::updateDamage()
{
    s32 b28[2];
    mWasCollisionSmall = mIsCollisionSmall;
    mIsCollisionSmall = false;
    updateTimers();
    s32 enemyFlags = mEnemyFlags;
    if ((enemyFlags & 0x3000) == 0) {
        mHit->clear();
        s32 hasChecked = 0;
        s32 status = mStatus;
        s32 wasDead = mLife <= 0 ? 1 : 0;
        if ((status & 0x180000) != 0) {
            mStatus = status & ~0x180000;
            if ((mEnemyFlags & 128) != 0 || (u8)mReaction->mStateMachine.mState != 0) {
                HitAttr* hitAttr = mHitAttr;
                if (hitAttr) {
                    s32 v6 = (u8)(u16)hitAttr->mDamages[16];
                    if (v6 != 0) {
                        makeItemHit(mHit, v6 == 2 ? 1 : 0, (u32)(status & 0x100000) >> 0x14);
                        hasChecked = 1;
                        mHitBody = 0;
                        goto LA0;
                    }
                }
            }
        }
        mHitBody = 0;
        if (!mIsDying && (((mEnemyFlags & 128) != 0 && (u8)mReaction->mStateMachine.mState == 0 && mBlinkTimer.mTime >= mBlinkTimer.mDuration) || mReaction->canReact())) {
            if ((mStatus & 8) == 0) {
                HitAttr* hitAttr2 = mHitAttr;
                mCheckedBody = 0;
                mCheckedHitAttr = hitAttr2;
                b28[0] = (s32)mHitFilter;
                b28[1] = (s32)hitAttr2;
                checkHitInRoom(mBodyShape, (ContactDelegate*)mHitCallback, mBodyMask, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
                if (mHit->mKindMask == 0) {
                    CollisionShape* body2Shape = mBody2Shape;
                    if (body2Shape) {
                        HitAttr* body2HitAttr = mBody2HitAttr;
                        EnemyBaseDelegate* hitFilter = mHitFilter;
                        if (!body2HitAttr) body2HitAttr = mHitAttr;
                        mCheckedHitAttr = body2HitAttr;
                        mCheckedBody = 1;
                        b28[1] = (s32)body2HitAttr;
                        b28[0] = (s32)hitFilter;
                        checkHitInRoom(body2Shape, (ContactDelegate*)mHitCallback, mBodyMask, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
                    }
                }
            } else {
                CollisionShape* body2Shape2 = mBody2Shape;
                if (body2Shape2) {
                    HitAttr* body2HitAttr2 = mBody2HitAttr;
                    EnemyBaseDelegate* hitFilter2 = mHitFilter;
                    if (!body2HitAttr2) body2HitAttr2 = mHitAttr;
                    mCheckedHitAttr = body2HitAttr2;
                    mCheckedBody = 1;
                    b28[1] = (s32)body2HitAttr2;
                    b28[0] = (s32)hitFilter2;
                    checkHitInRoom(body2Shape2, (ContactDelegate*)mHitCallback, mBodyMask, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
                }
                if (mHit->mKindMask == 0) {
                    HitAttr* hitAttr3 = mHitAttr;
                    EnemyBaseDelegate* hitFilter3 = mHitFilter;
                    mCheckedBody = 0;
                    mCheckedHitAttr = hitAttr3;
                    b28[0] = (s32)hitFilter3;
                    b28[1] = (s32)hitAttr3;
                    checkHitInRoom(mBodyShape, (ContactDelegate*)mHitCallback, mBodyMask, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
                }
            }
            hasChecked = 1;
        }
    LA0:;
        if (mLife <= 0) {
            GuardContact* guardContact = mGuardContact;
            if (guardContact) {
                guardContact->mActorId = 0;
                guardContact->mDepth = -3.40282347e38f;
            }
            mStatus &= ~0x2000000;
        }
        if (hasChecked != 0) {
            HitInfo* hit = mHit;
            if (hit->mKindMask != 0) {
                if ((mEnemyFlags & 0x20000000) != 0) {
                    HitKind kind = hit->mKind;
                    if (kind == cHitKind_HookShot || kind == cHitKind_Boomerang) {
                        HitAttr* hitAttr4 = mHitAttr;
                        if (hitAttr4 && (u32)kind < 0x13) {
                            s16* p = &hitAttr4->mDamages[safeIndex(kind, 0x12)];
                            if ((u8)(u16)*p == 2) hit->mDamage += 4;
                        }
                    }
                }
                HitInfo* hit2 = mHit;
                u16 damage = hit2->mDamage;
                if (damage != 0) {
                    f32 x27 = getDamageRate(hit2) * (f32)(u32)damage;
                    s32 v17 = toUInt(x27) << 16;
                    s32 scaledDamage = (u32)v17 >> 16;
                    if (scaledDamage == 0 && x27 != 0.0f) scaledDamage = 1;
                    mHit->mDamage = scaledDamage;
                    s32 newLife = (s16)((u16)mLife - scaledDamage);
                    mLife = newLife;
                    if (newLife < -0x40) mLife = -0x40;
                }
            }
        }
        StageMgr* sStageMgr2 = sStageMgr;
        if (!sStageMgr2 || sStageMgr2->mLocation.mCourse != cCourse_DungeonEast || sStageMgr2->mLocation.mStage != 2) {
            mStatus &= ~64;
            bool isInRoom = isInOwnRoom((s32*)b28);
            if (!isInRoom && (u8)mReaction->mStateMachine.mState == 0 && sMapMgr->getRoomHeightDiff(mRoom, b28[0]) > 3.0f) mStatus |= 64;
        }
        if ((u8)mReaction->mStateMachine.mState == 0 && mLife > 0) {
            if ((mPrevStatus & 64) == 0) {
                bool isOverValley = touchesValley();
                if (isOverValley && mMoveKind == 0) {
                    s32 actorId = getActorId();
                    if (actorId != cActorId_EnemyBubble) {
                        s32 actorId2 = getActorId();
                        if (actorId2 != cActorId_EnemyIceBubble) {
                            mDeathKind = 0;
                            if ((mEnemyFlags & 0x3000) == 0) {
                                mDropItem = 0xFF;
                                die(0, 0, 0);
                                mEnemyFlags |= 0x2000;
                                mLife = 0;
                                return false;
                            }
                        }
                    }
                }
            } else if ((mEnemyFlags & 0x3000) == 0) {
                mDropItem = 0xFF;
                die(0, 0, 0);
                mEnemyFlags |= 0x2000;
                return false;
            }
        }
        if (wasDead == 0) checkReaction(1, NULL);
        bool isReacting = mReaction->update();
        if ((isReacting || (mEnemyFlags & 0x4000) != 0 || (mStatus & 0x10000000) != 0) && (mEnemyFlags & 0x8000) != 0) mIsCollisionSmall = true;
        return true;
    }
    StageMgr* sStageMgr3 = sStageMgr;
    if (!sStageMgr3 || (u32)(sStageMgr3->mLocation.mCourse - 0x18) > 2) {
        u8 deathKind = mDeathKind;
        if (deathKind != 0 && deathKind != 9) {
            vanish(1 & ~((u32)enemyFlags >> 0xD));
            return false;
        }
    }
    vanish(0);
    return false;
}

void moveCapsule(HitChecker* a0, sead::Vector3f* start, sead::Vector3f* end, f32 radius)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    CollisionShape* shape = a0->mShape;
    if (shape) {
        CollisionShapeCapsule* collisionShapeCapsule = sead::DynamicCast<CollisionShapeCapsule>(shape);
        if (collisionShapeCapsule) {
            vector.setAdd(*start, *end);
            vector2 = vector;
            vector2.setMul(vector2, 0.5f);
            collisionShapeCapsule->mLastPosition = collisionShapeCapsule->mPosition;
            collisionShapeCapsule->mPrevPosition = collisionShapeCapsule->mPosition;
            collisionShapeCapsule->mPosition = vector2;
            f32 y = end->y;
            f32 z = end->z;
            f32 x8 = start->x;
            f32 y2 = start->y;
            f32 z2 = start->z;
            collisionShapeCapsule->mEnd.x = end->x;
            collisionShapeCapsule->mEnd.y = y;
            collisionShapeCapsule->mStart.x = x8;
            collisionShapeCapsule->mStart.y = y2;
            collisionShapeCapsule->mStart.z = z2;
            collisionShapeCapsule->mEnd.z = z;
            collisionShapeCapsule->mRadius = radius;
            collisionShapeCapsule->update();
        }
    }
}

bool HitChecker::onContact(ContactInfo* contact)
{
    HitInfo* hitInfo = mHitInfo;
    if (hitInfo) {
        HitAttr* hitAttr = mHitAttr;
        if (hitAttr) {
            if (!hitInfo->add(hitAttr, contact)) return false;
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                ObjIcicle* objIcicle = sead::DynamicCast<ObjIcicle>(actor);
                if (objIcicle) {
                    objIcicle->shatter(true);
                    return true;
                }
            }
            ColliderAttr* otherAttr = contact->mOtherAttr;
            if (!otherAttr || otherAttr->mHitKind != cHitKind_HookShot) return false;
            Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
            if (!actor2) return false;
            ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor2);
            if (!objHookShot || !objHookShot->startReturn()) return false;
        }
        return true;
    }
    return false;
}

bool EnemyBase::onGuardContact(ContactInfo* contact)
{
    sead::Vector3f vector;
    f32 x;
    GuardContact* guardContact = mGuardContact;
    s32 playerId = sPlayerMgr->getPlayerId();
    GuardContact* guardContact2 = mGuardContact;
    if (guardContact->mActorId != playerId) {
        bool v = guardContact2->set(contact);
        if (!v) return false;
    } else {
        bool v3 = guardContact2->accepts(contact);
        if (!v3) return false;
    }
    s32 playerId2 = sPlayerMgr->getPlayerId();
    HitAttr* queryAttr = contact->mQueryAttr;
    s32 v5 = contact->mOtherId == playerId2 ? 1 : 0;
    if (queryAttr && (u16)queryAttr->mWeapon == 4) mStatus |= 0x2000000;
    if (v5 != 0) {
        makeVector(&vector, mAngle, 1.0f);
        vector.y = 0.0f;
        Collider* attack = mAttack;
        if (attack) {
            f32 x5 = attack->mAttr.mAttackDirection.x;
            if (x5 != 0.0f || attack->mAttr.mAttackDirection.z != 0.0f) {
                vector.x = x5;
                vector.y = attack->mAttr.mAttackDirection.y;
                vector.z = attack->mAttr.mAttackDirection.z;
                vector.y = 0.0f;
                vector.normalize();
            }
        }
        bool v8 = sPlayerMgr->isGuarded(&vector, &contact->mPosition, contact->mOtherFlags, NULL);
        if (v8) mStatus |= 0x2000000;
    }
    return true;
}

bool EnemyBase::filterPush(ContactInfo* contact)
{
    HitAttr* hitAttr;
    s32 playerId = sPlayerMgr->getPlayerId();
    s32 otherId = contact->mOtherId;
    s32 status = mStatus;
    s32 otherAttr = otherId == playerId ? 1 : 0;
    if ((status & 0x40000000) == 0 || otherAttr == 0) {
        if ((status & (s32)0x80000000) >= 0 || otherAttr != 0) {
            Actor* actor = sActorMgr->mTable.findById(otherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjIcicle) return false;
                s32 actorId2 = actor->getActorId();
                if (actorId2 == cActorId_EnemyBee) return false;
            }
            otherAttr = (s32)contact->mOtherAttr;
            if (otherAttr != 0) {
                s8 v = field<s8>(otherAttr, 0x1);
                if (v == 0xB) return false;
                if (v > 0xB) {
                    if (v == 0xC || v == 0xF) return false;
                    if (v == 0x1F) goto L43;
                } else if (v == 1 || v == 5 || v == 6 || v == 8) {
                    return false;
                }
                hitAttr = mHitAttr;
                if (hitAttr && (u32)v < 0x13) {
                    otherAttr = (u8)(u16)hitAttr->mDamages[safeIndex(v, 0x12)];
                    if (otherAttr == 0) return otherAttr;
                }
            L43:;
                otherAttr = 1;
            }
        }
        return otherAttr;
    }
    return false;
}

void EnemyBase::updateOwnModel()
{
    void* ownUpdateModel = mOwnUpdateModel;
    if (!ownUpdateModel) {
        updateModel(NULL, 0);
        return;
    }
    vcall<void>(ownUpdateModel, 0x0);
}

s32 func_004F7D10()
{
    StageMgr* sStageMgr2 = sStageMgr;
    return sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_CrossBattle ? 1 : 0;
}

void EnemyBase::updateCollisionRadius()
{
    f32 x;
    if (!mIsCollisionSmall && mWasCollisionSmall && mCollisionRadius > 0.2f) {
        mCurrentCollisionRadius = 0.2f;
        mCollisionOffset.x = 0.0f;
        mCollisionOffset.z = 0.0f;
        mCollisionOffset.y = 0.2f;
    }
    f32 collisionRadius = mCollisionRadius;
    f32 currentCollisionRadius = mCurrentCollisionRadius;
    if (collisionRadius != currentCollisionRadius) {
        if (!(currentCollisionRadius < collisionRadius)) {
            x = currentCollisionRadius - collisionRadius * 0.08f;
            mCurrentCollisionRadius = x;
            if (!(x > collisionRadius)) goto L27;
        } else {
            x = currentCollisionRadius + collisionRadius * 0.08f;
            mCurrentCollisionRadius = x;
            if (x > collisionRadius) goto L27;
        }
        collisionRadius = x;
    L27:;
        mCurrentCollisionRadius = collisionRadius;
        mCollisionOffset.x = 0.0f;
        mCollisionOffset.z = 0.0f;
        mCollisionOffset.y = collisionRadius;
    }
}

EnemyExtraSphere::EnemyExtraSphere()
{
    mRadius = 0.5f;
    mOffset = *&sead::Vector3f::zero;
}

bool EnemyHockBock::onHit(ContactInfo* contact)
{
    s32 v3;
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 2) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind != (HitKind)-1 && hitKind != (HitKind)31) {
                mStateMachine.change(cState_EscapeAttack);
                v3 = 0;
                return v3;
            }
        }
    }
    if (mHitWaitTimer.mTime >= mHitWaitTimer.mDuration) return EnemyBase::onHit(contact);
    v3 = 0;
    return v3;
}

bool EnemyBase::onHit(ContactInfo* contact)
{
    HitInfo* hit = mHit;
    hit->mKindMask = mNewHit.mKindMask;
    hit->mAttackerId = mNewHit.mAttackerId;
    hit->mDirection = mNewHit.mDirection;
    hit->mPosition = mNewHit.mPosition;
    hit->mLayer = mNewHit.mLayer;
    hit->mKind = mNewHit.mKind;
    hit->unk22 = mNewHit.unk22;
    hit->mElement = mNewHit.mElement;
    hit->mAttackDirection = mNewHit.mAttackDirection;
    hit->mDamage = mNewHit.mDamage;
    hit->unk32 = mNewHit.unk32;
    hit->unk34 = mNewHit.unk34;
    hit->mSwordBits = mNewHit.mSwordBits;
    hit->unk3C = mNewHit.unk3C;
    hit->unk40 = mNewHit.unk40;
    hit->unk44 = mNewHit.unk44;
    mAttackerId = contact->mOtherId;
    mHitBody = mCheckedBody;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        ObjIcicle* objIcicle = sead::DynamicCast<ObjIcicle>(actor);
        if (objIcicle) {
            objIcicle->shatter(true);
            return false;
        }
    }
    if ((mEnemyFlags & 0x2000000) != 0) {
        Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor2) {
            ObjFireBall* objFireBall = sead::DynamicCast<ObjFireBall>(actor2);
            if (objFireBall) {
                objFireBall->breakApart();
                return false;
            }
        }
    }
    if (otherAttr && otherAttr->mHitKind == cHitKind_HookShot) {
        ColliderAttr* otherAttr2 = contact->mOtherAttr;
        if (otherAttr2 && otherAttr2->mHitKind == cHitKind_HookShot) {
            Actor* actor3 = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor3) {
                ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor3);
                if (objHookShot && objHookShot->startReturn()) {
                    mHookShotId = contact->mOtherId;
                    mPullingHookShotId = contact->mOtherId;
                    return false;
                }
            }
        }
    }
    return false;
}

f32 getJumpSpeed(s32 frames, f32 gravity, f32 startHeight, f32 endHeight)
{
    f32 x = 0.0f;
    f32 x2 = x;
    f32 x3 = x2;
    if (frames != 0) {
        if ((frames & 1) != 0) {
            x3 -= gravity;
            x2 += x3;
        }
        s32 v = (u32)frames >> 1;
        if (v != 0) {
            do {
                v--;
                x2 = x2 + (x3 - gravity);
                x3 = x3 - gravity - gravity;
                x += x3;
            } while (v != 0);
        }
        x2 += x;
    }
    return (endHeight - x2 - startHeight) / (f32)(u32)frames;
}

f32 EnemyBase::getDamageRate(HitInfo* hit)
{
    return 1.0f;
}

s32 getShapeCode(CollisionShape* shape)
{
    if (shape) shape = (CollisionShape*)(shape->mAttribute & 0x1F);
    return (s32)shape;
}

bool EnemyBubble::filterHit(ContactInfo* contact)
{
    mBodyShape->mAttribute = 0;
    if (mBurningHitAttr == mHitAttr) {
        HitKind hitKind = contact->mOtherAttr->mHitKind;
        if (hitKind == cHitKind_Boomerang || hitKind == cHitKind_HookShot || hitKind == cHitKind_Arrow) mBodyShape->mAttribute = 0xA0;
    }
    return EnemyBase::filterHit(contact);
}

bool EnemyBase::filterHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        if (mInvincibleTimer.mTime < mInvincibleTimer.mDuration && otherAttr->mHitKind != (HitKind)31) return false;
        s32 element = (s8)otherAttr->mElement;
        HitKind hitKind = otherAttr->mHitKind;
        if ((mEnemyFlags & 0x800000) != 0 && hitKind == cHitKind_Rod) {
            if (element == 2) return false;
        } else if (hitKind == cHitKind_Net) {
            if (mNetInvincible.mTime < mNetInvincible.mDuration) return false;
        } else if (hitKind == cHitKind_Hammer) {
            if (mHammerInvincible.mTime < mHammerInvincible.mDuration) return false;
        } else if (hitKind == cHitKind_HookShot) {
            if (mHookShotInvincible.mTime < mHookShotInvincible.mDuration) return false;
        } else if (hitKind == cHitKind_Sword) {
            s32 v = (u32)contact->mOtherUserData >> 0x1C;
            if ((mSpinInvincible.mTime < mSpinInvincible.mDuration && (v == 2 || v == 4)) || (mCutInvincible.mTime < mCutInvincible.mDuration && v == 0) || (mDashInvincible.mTime < mDashInvincible.mDuration && v == 3) || (mStabInvincible.mTime < mStabInvincible.mDuration && v == 1)) return false;
        } else if (hitKind == cHitKind_Rod) {
            if (element == 2) {
                if (mSandRodInvincible.mTime < mSandRodInvincible.mDuration) return false;
                goto L8D;
            }
        } else if (hitKind == cHitKind_Fire) {
            goto L6B;
        }
        if (element != 1) {
            if (hitKind == cHitKind_Ice || element == 3) {
                if (mIceInvincible.mTime < mIceInvincible.mDuration) return false;
                goto L8D;
            }
            if (hitKind == cHitKind_Tornado) {
                if (mTornadoInvincible.mTime < mTornadoInvincible.mDuration) return false;
                goto L8D;
            }
            if (hitKind == cHitKind_SwordBeam) {
                if (mSwordBeamInvincible.mTime < mSwordBeamInvincible.mDuration) return false;
                goto L8D;
            }
            if (hitKind == cHitKind_ShockWave) {
                if (mShockWaveInvincible.mTime < mShockWaveInvincible.mDuration) return false;
                goto L8D;
            }
            if (hitKind == cHitKind_Boomerang && mBoomerangInvincible.mTime < mBoomerangInvincible.mDuration) return false;
            goto L8D;
        }
    L6B:;
        if (mFireInvincible.mTime < mFireInvincible.mDuration) return false;
    }
L8D:;
    if (mIgnoresSameKind) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor && mProfile->mId == actor->mProfile->mId) return false;
    }
    ColliderAttr* otherAttr2 = contact->mOtherAttr;
    if (otherAttr2) {
        HitKind hitKind2 = otherAttr2->mHitKind;
        if (hitKind2 == cHitKind_ShockWave) {
            s32 lastShockWaveId = mLastShockWaveId;
            if (lastShockWaveId != 0 && lastShockWaveId == contact->mOtherId) return false;
        } else if (hitKind2 == cHitKind_Tornado) {
            s32 lastTornadoId = mLastTornadoId;
            if (lastTornadoId != 0 && lastTornadoId == contact->mOtherId) return false;
        } else if (hitKind2 == cHitKind_Boomerang) {
            mBoomerangInvincible.mDuration = 0xA;
            mBoomerangInvincible.mRate = 0.1f;
            mBoomerangInvincible.mTime = 0;
        }
    }
    HitInfo* hit = mHit;
    mNewHit.mKindMask = hit->mKindMask;
    mNewHit.mAttackerId = hit->mAttackerId;
    mNewHit.mDirection = hit->mDirection;
    mNewHit.mPosition = hit->mPosition;
    mNewHit.mLayer = hit->mLayer;
    mNewHit.mKind = hit->mKind;
    mNewHit.unk22 = hit->unk22;
    mNewHit.mElement = hit->mElement;
    mNewHit.mAttackDirection = hit->mAttackDirection;
    mNewHit.mDamage = hit->mDamage;
    mNewHit.unk32 = hit->unk32;
    mNewHit.unk34 = hit->unk34;
    mNewHit.mSwordBits = hit->mSwordBits;
    mNewHit.unk3C = hit->unk3C;
    mNewHit.unk40 = hit->unk40;
    mNewHit.unk44 = hit->unk44;
    bool v2 = mNewHit.add(mCheckedHitAttr, contact);
    if (v2) v2 = true;
    return v2;
}

void EnemyCoppi::enterDie()
{
    die(-1);
}

void EnemyBase::die(s8 dropItem)
{
    mDropItem = dropItem;
    die(0, 0, 0);
}

bool EnemyBase::die(s32 vanishes, s32 dropsItem, s32 isForced)
{
    s32 v = 0;
    if ((s32)(1 & ~((u32)mStatus >> 4) | isForced) != 0) {
        if (mHasDeathEffect) startDeathEffect(mDeathKind, mBreakMaterial);
        v = 1;
    }
    s32 v4 = mStatus | 16;
    mStatus = v4;
    if (isForced != 0) {
        if ((v4 & 0x200000) != 0) {
            clearIceColor();
            mDeathKind = 8;
        }
    } else {
        mStatus = v4 & ~0x3000;
    }
    if (vanishes != 0) vanish(dropsItem);
    return v;
}

void EnemyBase::setPlayerLook(u8 kind, f32 distance)
{
    f32 x = mCollisionRadius + distance;
    mLookDistanceSq = x * x;
    mLookKind = kind;
}

void EnemyBase::setAttackDelegate(ContactDelegate* delegate)
{
    Collider* attack = mAttack;
    if (attack) attack->mContactDelegate = delegate;
    Collider* attack2 = mAttack2;
    if (attack2) attack2->mContactDelegate = delegate;
}

LineHit::LineHit()
{
    mPosition = *&sead::Vector3f::zero;
    mNormal.x = 0.0f;
    mNormal.y = 1.0f;
    mNormal.z = 0.0f;
    mRate = 1.0f;
    mActorId = 0;
}

void EnemyBase::createModel(s32 modelFlags, s32 modelIndex, s32 resourceIndex, s32 partFlags)
{
    s32 b20[4];
    mResource = mProfile->mModelResources[modelIndex];
    field<s32>(b20, 0x4) = 0;
    field<s32>(b20, 0x8) = 0;
    field<s32>(b20, 0x0) = 1;
    ActorModel* actorModel = Actor::createModel(modelFlags | 1, modelIndex, resourceIndex, field<s32>(b20, 0x0), field<s32>(b20, 0x4), field<s32>(b20, 0x8));
    mModel = actorModel;
    field<u8>(b20, 0x0) = (u8)partFlags | 4;
    mParts.addModel(actorModel, (u8*)b20, -1.0f);
    mEnemyFlags |= 0x400;
}

void EnemyBase::setMoveKind(u8 kind)
{
    s32 v;
    CollisionShape* attack2Shape;
    mMoveKind = kind;
    CollisionShape* attackShape = mAttackShape;
    if (kind == 2) {
        if (attackShape) attackShape->mFlags &= ~8;
        attack2Shape = mAttack2Shape;
        if (!attack2Shape) return;
        v = attack2Shape->mFlags & ~8;
    } else {
        if (attackShape) attackShape->mFlags |= 8;
        attack2Shape = mAttack2Shape;
        if (!attack2Shape) return;
        v = attack2Shape->mFlags | 8;
    }
    attack2Shape->mFlags = v;
}

void EnemyBase::setExtraSphere(sead::Vector3f* offset, s32 index, f32 radius)
{
    EnemyExtraSphere* enemyExtraSphere = &mExtraSpheres[(index & 1)];
    enemyExtraSphere->mRadius = radius;
    f32 y = offset->y;
    f32 z = offset->z;
    enemyExtraSphere->mOffset.x = offset->x;
    enemyExtraSphere->mOffset.y = y;
    enemyExtraSphere->mOffset.z = z;
    mExtraSphereMask = lsl(1, index) | mExtraSphereMask;
}

void EnemyBase::changeHitAttr(HitAttr* hitAttr)
{
    Collider* attack = mAttack;
    if ((mStatus & 0x20000) != 0) {
        changeHitAttr(attack, hitAttr);
        Collider* attack22 = mAttack2;
        if (attack22) changeHitAttr(attack22, hitAttr);
        disableAttack();
        return;
    }
    changeHitAttr(attack, hitAttr);
    applyAttackRate(mAttack);
    Collider* attack2 = mAttack2;
    if (!attack2) return;
    changeHitAttr(attack2, hitAttr);
    applyAttackRate(mAttack2);
}

void EnemyMedium::executeChantToWall()
{
    mStateMachine.change(5);
    applyGravity(&mVelocity.y, true, getGravity());
}

void applyGravity(f32* speed, bool limited, f32 gravity)
{
    f32 x = *speed - gravity;
    if (limited && -0.2f > x) x = -0.2f;
    *speed = x;
}

f32 getGravity()
{
    return 0.12f;
}

// Starts the reaction that a hit, a hole or a sand pillar asks for; children go to their state Reaction then.
bool EnemyBase::checkReaction(s32 isReacting, u8* hasStarted)
{
    s32 b24[2];
    bool v;
    EnemyReactionKind chosenReaction;
    s32 status = mStatus;
    u8* started = hasStarted;
    if (isReacting == 0) mStatus = status & ~0x20000000;
    if ((mEnemyFlags & 0x4000) == 0) {
        EnemyReaction* reaction = mReaction;
        if (isReacting == 0) {
            if ((u8)reaction->mStateMachine.mState != 0) goto LD9;
        } else {
            v = reaction->canReact();
            if (!v) return v;
        }
        if (!started) started = (u8*)b24;
        field<u8>(b24, 0x0) = 0;
        if (isReacting != 0 || (s32)((u32)(status & 0x20000000) >> 0x1D) == 0 || !mReaction->tryFall(1, &mFallPosition, false, 0)) {
            EnemyReaction* reaction2 = mReaction;
            if ((u8)reaction2->mStateMachine.mState == 0) {
                if (!mIsBoss) {
                    u8 moveKind = mMoveKind;
                    if (moveKind != 0 && moveKind != 5) goto LA5;
                    s32 status2 = mStatus;
                    if ((status2 & 32) != 0) {
                        if (reaction2->tryFall(1, NULL, false, 0)) goto L10D;
                        goto LA5;
                    }
                    if ((status2 & 64) != 0) {
                        if (reaction2->tryFall(1, NULL, true, 0)) goto L10D;
                        goto LA5;
                    }
                    if ((mPrevStatus & 0x400) != 0 && (status2 & 0x400) == 0) {
                        if (reaction2->tryFall(1, NULL, false, 0)) goto L10D;
                        goto LA5;
                    }
                    if (!mFallChecksAround) {
                        s32 enemyFlags = mEnemyFlags;
                        if ((enemyFlags & (s32)0x80000000) == 0) {
                            if (!mIsInDungeonGanon || (enemyFlags & 16) == 0) goto L81;
                        } else if ((enemyFlags & 16) == 0) {
                            goto L81;
                        }
                        if ((status2 & 0x400000) == 0 && (!mIsInDungeonGanon || (sSceneMgr->mFrame & 3) == 0)) {
                            if (reaction2->tryFall(1, NULL, false, 0)) goto L10D;
                            goto LA5;
                        }
                    } else if ((mEnemyFlags & 16) != 0 && (status2 & 0x400000) == 0) {
                        if (reaction2->tryFall(1, NULL, false, 1)) goto L10D;
                        goto LA5;
                    }
                }
            L81:;
                if (mMoveKind == 5 && (sSceneMgr->mFrame & 1) != 0) {
                    StageMgr* sStageMgr2 = sStageMgr;
                    if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_CrossBattle) {
                        s32 stage = sStageMgr2->mLocation.mStage;
                        if ((stage == 3 || stage == 2) && reaction2->tryFall(1, NULL, false, 0)) goto L10D;
                    }
                }
            }
        LA5:;
            if (*started == 0) {
                u8 sandPillarFrames = mSandPillarFrames;
                if (mHit->mDamage == 0 && mGuardContact->mActorId != 0) {
                    Collider* attack = mAttack;
                    if (attack && attack->mAttr.mDamage != 0 && !sPlayerMgr->isBlinking()) {
                        GuardContact* guardContact = mGuardContact;
                        s32 playerId = sPlayerMgr->getPlayerId();
                        if (guardContact->mActorId == playerId) {
                            if (isReacting != 0 || !startReaction(cRT_AttackBack)) goto LDC;
                            *started = 1;
                            goto LDC;
                        }
                    }
                }
                chosenReaction = chooseReaction(mHit);
                if (chosenReaction != cRT_None && startReaction(chosenReaction)) {
                    *started = 1;
                    if (isReacting != 0) goto LD9;
                }
            LDC:;
                if (*started == 0) {
                    if ((u32)(sandPillarFrames - 4) > 2) {
                        if ((mStatus & 2) == 0) goto L103;
                    } else {
                        u8 moveKind2 = mMoveKind;
                        if (moveKind2 != 0 && moveKind2 != 5) {
                            if ((mStatus & 2) == 0) goto L103;
                        } else {
                            if ((mStatus & 0x200) != 0) {
                                if (isReacting != 0) return false;
                                if (!startReaction(cRT_SandPillarLiftUp)) goto L105;
                                *started = 1;
                                goto L105;
                            }
                            if ((mStatus & 2) == 0) goto L103;
                        }
                    }
                    if (startReaction(cRT_Boyoyon, &mStunPosition)) {
                        mStatus &= ~2;
                        *started = 1;
                        if (isReacting == 0) goto L105;
                        goto LD9;
                    }
                }
            }
        L103:;
            if (isReacting != 0) return false;
        L105:;
            s32 status3 = mStatus;
            if ((status3 & 2) != 0) mStatus = status3 & ~2;
            if ((u8)mReaction->mStateMachine.mState == 0) return false;
        }
    L10D:;
        *started = 1;
        return true;
    LD9:;
        v = true;
        return v;
    }
    return false;
}

bool EnemyBase::startReaction(EnemyReactionKind reaction)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (reaction == cRT_AttackBack) return startReaction(reaction, Actor::getPlayerPosition());
    HitInfo* hit = mHit;
    if (hit->mKindMask != 0) return startReaction(reaction, &hit->mPosition);
    makeVector(&vector2, mAngle, 1.0f);
    vector2.y = 0.0f;
    vector.setAdd(mPosition, vector2);
    vector3 = vector;
    return startReaction(reaction, &vector3);
}

bool EnemyBase::startReaction(EnemyReactionKind reaction, sead::Vector3f* hitPosition)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 enemyDamage[17];
    bool v;
    f32 x;
    f32 x11;
    f32 x8;
    f32 y;
    f32 x15;
    f32 x27;
    Timer* timer2;
    s32 v12;
    s32 cutInvincibleFrames;
    Timer* timer;
    s32 v11;
    F3 q1;
    F3 q2;
    F3 q3;
    F3 q4;
    if (reaction == cRT_None) {
        v = mReaction->start(cRT_None, mHit, &sead::Vector3f::ex, 0, 1, 0);
    } else {
        v = mReaction->canStart((EnemyReactionKind)(u8)reaction);
        if (v) {
            HitInfo* hit = mHit;
            s32 v3 = reaction != cRT_AttackBack ? mHit->mDamage : 0;
            u8 layer = hit->mLayer;
            HitKind kind = hit->mKind;
            s32 v4 = (u32)hit->mSwordBits >> 0x1C;
            q1 = getHitDirection(&mPosition, hit, reaction, layer, hitPosition, kind, v4);
            f32 hitDirection3 = q1.v[0];
            f32 hitDirection4 = q1.v[1];
            f32 hitDirection5 = q1.v[2];
            vector.x = hitDirection3;
            vector.y = hitDirection4;
            vector.z = hitDirection5;
            ((EnemyDamage*)enemyDamage)->mPosition = *&sead::Vector3f::zero;
            ((EnemyDamage*)enemyDamage)->mKind = 0;
            ((EnemyDamage*)enemyDamage)->mElement = 0;
            ((EnemyDamage*)enemyDamage)->mSwordKind = 0;
            ((EnemyDamage*)enemyDamage)->unk26 = 0;
            ((EnemyDamage*)enemyDamage)->mSwordLevel = 0;
            ((EnemyDamage*)enemyDamage)->mDamage = 0;
            ((EnemyDamage*)enemyDamage)->unk2A = 0;
            ((EnemyDamage*)enemyDamage)->mEffectHeight = 0.0f;
            ((EnemyDamage*)enemyDamage)->mAttackerId = 0;
            ((EnemyDamage*)enemyDamage)->mAngle = 0;
            f32 x5 = sead::Vector3f::zero.x;
            y = sead::Vector3f::zero.y;
            ((EnemyDamage*)enemyDamage)->mAttackerPosition.z = sead::Vector3f::zero.z;
            ((EnemyDamage*)enemyDamage)->mAttackerPosition.x = x5;
            ((EnemyDamage*)enemyDamage)->mAttackerPosition.y = y;
            ((EnemyDamage*)enemyDamage)->clear();
            if (reaction == cRT_AttackBack) {
                HitInfo* hit2 = mHit;
                if (hit2->mKindMask == 0) {
                    if (kind != cHitKind_ShockWave) {
                        if (kind > cHitKind_ShockWave) {
                            if (kind == cHitKind_Lantern || kind == cHitKind_Net || kind == (HitKind)31) goto LC0;
                        } else if (kind == cHitKind_Sword || kind == cHitKind_Hammer || kind == cHitKind_HookShot) {
                            goto LC0;
                        }
                        x8 = mPosition.y + mEffectHeight;
                        goto LA6;
                    }
                LC0:;
                    x8 = sPlayerMgr->mPlayerPosition->y + mEffectHeight;
                LA6:;
                    f32 angle = flt(mAngle);
                    ((EnemyDamage*)enemyDamage)->clear();
                    ((EnemyDamage*)enemyDamage)->mDirection = vector;
                    ((EnemyDamage*)enemyDamage)->mEffectHeight = x8;
                    (f32&)((EnemyDamage*)enemyDamage)->mAngle = angle;
                } else {
                    if (kind != cHitKind_ShockWave) {
                        if (kind > cHitKind_ShockWave) {
                            if (kind == cHitKind_Lantern || kind == cHitKind_Net || kind == (HitKind)31) goto LB6;
                        } else if (kind == cHitKind_Sword || kind == cHitKind_Hammer || kind == cHitKind_HookShot) {
                            goto LB6;
                        }
                        x11 = mPosition.y + mEffectHeight;
                        goto L92;
                    }
                LB6:;
                    x11 = sPlayerMgr->mPlayerPosition->y + mEffectHeight;
                L92:;
                    ((EnemyDamage*)enemyDamage)->set(hit2, &vector, v3, x11, mAngle);
                }
            } else {
                if (kind != cHitKind_ShockWave) {
                    if (kind > cHitKind_ShockWave) {
                        if (kind == cHitKind_Lantern || kind == cHitKind_Net || kind == (HitKind)31) goto LCA;
                    } else if (kind == cHitKind_Sword || kind == cHitKind_Hammer || kind == cHitKind_HookShot) {
                        goto LCA;
                    }
                    x15 = mPosition.y + mEffectHeight;
                    goto L44;
                }
            LCA:;
                x15 = sPlayerMgr->mPlayerPosition->y + mEffectHeight;
            L44:;
                ((EnemyDamage*)enemyDamage)->set(mHit, &vector, v3, x15, mAngle);
            }
            q2 = getKnockBackDirection(reaction, ((EnemyDamage*)enemyDamage));
            f32 knockBackDirection3 = q2.v[0];
            f32 knockBackDirection4 = q2.v[1];
            f32 knockBackDirection5 = q2.v[2];
            vector2.x = knockBackDirection3;
            vector2.y = knockBackDirection4;
            vector2.z = knockBackDirection5;
            f32 x19 = vector2.normalize();
            ((EnemyDamage*)enemyDamage)->mDirection = vector2;
            mStatus &= ~128;
            EnemyReactionKind v10 = selectReaction(reaction, ((EnemyDamage*)enemyDamage));
            mReactionNum++;
            s8 kind2 = ((EnemyDamage*)enemyDamage)->mKind;
            if (kind2 == 5) {
                switch (((EnemyDamage*)enemyDamage)->mSwordKind) {
                case 0:
                    cutInvincibleFrames = mCutInvincibleFrames;
                    timer = &mCutInvincible;
                    if (cutInvincibleFrames < 0) cutInvincibleFrames = 0x16;
                    v11 = 0;
                    mCutInvincible.mDuration = cutInvincibleFrames;
                    if (cutInvincibleFrames == 0) goto L120;
                    break;
                case 1:
                    cutInvincibleFrames = mStabInvincibleFrames;
                    timer = &mStabInvincible;
                    if (cutInvincibleFrames < 0) cutInvincibleFrames = 0x16;
                    v11 = 0;
                    mStabInvincible.mDuration = cutInvincibleFrames;
                    if (cutInvincibleFrames == 0) goto L120;
                    break;
                case 2: case 4:
                    x27 = 0.016666668f;
                    timer2 = &mSpinInvincible;
                    v12 = 0;
                    mSpinInvincible.mDuration = 0x3C;
                    goto LE5;
                case 3:
                    timer2 = &mDashInvincible;
                    v12 = 0;
                    x27 = 0.03125f;
                    mDashInvincible.mDuration = 32;
                    goto LE5;
                default:
                    goto LE7;
                }
                timer->mRate = 1.0f / (f32)(u32)cutInvincibleFrames;
                goto L126;
            L120:;
                timer->mRate = 0.0f;
            L126:;
                timer->mTime = v11;
                goto LE7;
            LE5:;
                timer2->mRate = x27;
            } else {
                if (kind2 == 6) {
                    mSwordBeamInvincible.mDuration = 0x1E;
                    mSwordBeamInvincible.mRate = 0.033333335f;
                    mSwordBeamInvincible.mTime = 0;
                    goto LE7;
                }
                if (kind2 != 0xE) {
                    if (kind2 == 0xC) {
                        mLastShockWaveId = ((EnemyDamage*)enemyDamage)->mAttackerId;
                        goto LE7;
                    }
                    if (kind2 != 0xB) goto LE7;
                    mLastTornadoId = ((EnemyDamage*)enemyDamage)->mAttackerId;
                    goto LE7;
                }
                timer2 = &mNetInvincible;
                mNetInvincible.mDuration = 0x32;
                v12 = 0;
                timer2->mRate = 0.02f;
            }
            timer2->mTime = v12;
        LE7:;
            if (v10 != (EnemyReactionKind)33) {
                if (reaction != v10) {
                    q3 = getHitDirection(&mPosition, mHit, v10, layer, hitPosition, kind, v4);
                    f32 hitDirection9 = q3.v[0];
                    f32 hitDirection10 = q3.v[1];
                    f32 hitDirection11 = q3.v[2];
                    vector2.x = hitDirection9;
                    vector2.y = hitDirection10;
                    vector2.z = hitDirection11;
                    ((EnemyDamage*)enemyDamage)->mDirection.x = hitDirection9;
                    ((EnemyDamage*)enemyDamage)->mDirection.y = hitDirection10;
                    ((EnemyDamage*)enemyDamage)->mDirection.z = hitDirection11;
                    q4 = getKnockBackDirection(reaction, ((EnemyDamage*)enemyDamage));
                    f32 knockBackDirection9 = q4.v[0];
                    f32 knockBackDirection10 = q4.v[1];
                    f32 knockBackDirection11 = q4.v[2];
                    vector2.x = knockBackDirection9;
                    vector2.y = knockBackDirection10;
                    vector2.z = knockBackDirection11;
                    vector2.normalize();
                    ((EnemyDamage*)enemyDamage)->mDirection = vector2;
                }
                mReaction->start((EnemyReactionKind)(u8)v10, mHit, &vector2, v3, 1, 0);
                if (v10 != cRT_None) {
                    v = true;
                    return v;
                }
            }
            return false;
        }
    }
    return v;
}

F3 Actor::getShapeHalfSizes(s32 index)
{
    sead::Vector3f* vector3f = &mProfile->mShapeTable.getShape(index)->mSize;
    return pack(mStartScale.x * vector3f->x, mStartScale.y * vector3f->y, mStartScale.z * vector3f->z);
}

void EnemyBase::setColor(s8 isNormal)
{
    s32 b20[2];
    s32* p;
    mHasNormalColor = isNormal;
    if (isNormal != 0) {
        p = &mNormalColor;
    } else {
        if ((data_0070A580 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A580) != 0) {
            data_0070A584 = 0xFF;
            data_0070A585 = 0;
            data_0070A586 = 0;
            data_0070A587 = 0;
        }
        bool isBoss = mIsBoss;
        PackedColor* flashColor = getFlashColor(isBoss);
        p = (s32*)&data_0070A584;
        (s32&)data_0070A584 = field<s32>(flashColor, 0x0);
        if (!isBoss) field<u8>(p, 0x0) = mFlashAlpha;
    }
    u8 v2 = field<u8>(p, 0x2);
    u8 v3 = field<u8>(p, 0x1);
    u8 v4 = field<u8>(p, 0x0);
    field<u8>(b20, 0x0) = field<u8>(p, 0x3);
    field<u8>(b20, 0x1) = v2;
    field<u8>(b20, 0x2) = v3;
    field<u8>(b20, 0x3) = v4;
    u8 v5 = field<u8>(this, 0x826);
    u8 v6 = field<u8>(this, 0x825);
    u8 v7 = field<u8>(this, 0x824);
    field<u8>(b20, 0x4) = field<u8>(this, 0x827);
    field<u8>(b20, 0x5) = v5;
    field<u8>(b20, 0x6) = v6;
    field<u8>(b20, 0x7) = v7;
    for (s32 i = 0; mParts.mModelNum > (u32)i; i++) {
        EnemyPart* enemyPart = &mParts.mModels[i];
        ActorModel* model = enemyPart->mModel;
        if (model) {
            for (s32 j = 0; model->mMaterialStates->mNum > j; j++) {
                if ((enemyPart->mFlags & 2) == 0) {
                    model->setConstantColor(j, 2, (u32*)((s32)b20 + 4));
                } else {
                    model->setConstantColor(j, 2, (u32*)b20);
                }
            }
        }
    }
}

s32 EnemyBase::startDeathEffect(s32 deathKind, s32 material)
{
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 v = (s32)data_006F5988;
    switch (deathKind) {
    case 0:
        return ((EventPlayerHost&)*this).playValley();
    case 1: case 3: case 7:
        break;
    case 5:
        field<s32>(((sead::SafeString*)string2), 0x0) = v;
        ((sead::SafeString*)string2)->mStringTop = "SE_EN_ICE_BREAK";
        playSE((*(sead::SafeString*)string2), NULL);
        return ((EventPlayerHost&)*this).playIceBreak();
    case 6:
        switch (material) {
        case 1: case 4:
            field<s32>(((sead::SafeString*)string3), 0x0) = v;
            ((sead::SafeString*)string3)->mStringTop = "SE_EN_BREAK_STONE";
            playSE((*(sead::SafeString*)string3), NULL);
            break;
        case 2: case 3:
            field<s32>(((sead::SafeString*)string4), 0x0) = v;
            ((sead::SafeString*)string4)->mStringTop = "SE_EN_BREAK_BONE";
            v = playSE((*(sead::SafeString*)string4), NULL);
            if (material == 3) return v;
            break;
        case 0: default:
            return v;
        }
        return ((EventPlayerHost&)*this).playHammerBreak();
    case 2: case 4: default:
        field<s32>(((sead::SafeString*)string), 0x0) = v;
        ((sead::SafeString*)string)->mStringTop = "SE_EN_DEATH_FX";
        playSE((*(sead::SafeString*)string), NULL);
        v = vcall<s32>((&((EventPlayerHost&)*this)), 0x30);
        break;
    }
    return v;
}

s32 playReflectSound(s32 attackKind, Actor* actor, sead::Vector3f* position, s32 isThrown)
{
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 v = (s32)data_006F5988;
    if (isThrown == 0) {
        if (attackKind == 5) {
            field<s32>(((sead::SafeString*)string), 0x0) = v;
            ((sead::SafeString*)string)->mStringTop = "SE_EN_REFLECT_SWORD";
            return actor->playSEAt((*(sead::SafeString*)string), position, NULL);
        }
        if (attackKind == 8) {
            field<s32>(((sead::SafeString*)string2), 0x0) = v;
            ((sead::SafeString*)string2)->mStringTop = "SE_EN_REFLECT_HAMMER";
            return actor->playSEAt((*(sead::SafeString*)string2), position, NULL);
        }
        if (attackKind == 0xE) {
            field<s32>(((sead::SafeString*)string3), 0x0) = v;
            ((sead::SafeString*)string3)->mStringTop = "SE_EN_REFLECT_NET";
            return actor->playSEAt((*(sead::SafeString*)string3), position, NULL);
        }
    } else {
        if (attackKind == 9) {
            field<s32>(((sead::SafeString*)string4), 0x0) = v;
            ((sead::SafeString*)string4)->mStringTop = "SE_HookShot_REFLECT";
            return actor->playSEAt((*(sead::SafeString*)string4), position, NULL);
        }
        if (attackKind == 0xA) {
            field<s32>(((sead::SafeString*)string5), 0x0) = v;
            ((sead::SafeString*)string5)->mStringTop = "SE_Boomerang_REFLECT";
            v = actor->playSEAt((*(sead::SafeString*)string5), position, NULL);
        }
    }
    return v;
}

void EnemyBase::createShapes(EnemyShapeIndices* shapes)
{
    s32 b1030;
    s32 b30;
    s32 v;
    f32 x;
    f32 y;
    f32 z;
    F3 q1;
    F3 q2;
    F3 q3;
    F3 q4;
    F3 q5;
    s8 collision = shapes->mCollision;
    s8 attack = shapes->mAttack;
    s8 body = shapes->mBody;
    s8 body2 = shapes->mBody2;
    s8 attack2 = shapes->mAttack2;
    f32 shapeHalfSize3 = getShapeHalfSize(attack, 1);
    mAttackOffset.x = 0.0f;
    mAttackOffset.y = shapeHalfSize3;
    mAttackOffset.z = 0.0f;
    q1 = getShapeHalfSizes(attack);
    f32 shapeHalfSizes2 = q1.v[0];
    f32 shapeHalfSizes3 = q1.v[1];
    f32 shapeHalfSizes4 = q1.v[2];
    mAttackSize.x = shapeHalfSizes2;
    mAttackSize.y = shapeHalfSizes3;
    mAttackSize.z = shapeHalfSizes4;
    if (attack2 >= 0) {
        f32 shapeHalfSize8 = getShapeHalfSize(attack2, 1);
        mAttack2Offset.x = 0.0f;
        mAttack2Offset.y = shapeHalfSize8;
        mAttack2Offset.z = 0.0f;
        q2 = getShapeHalfSizes(attack2);
        f32 shapeHalfSizes7 = q2.v[0];
        f32 shapeHalfSizes8 = q2.v[1];
        f32 shapeHalfSizes9 = q2.v[2];
        mAttack2Size.x = shapeHalfSizes7;
        mAttack2Size.y = shapeHalfSizes8;
        mAttack2Size.z = shapeHalfSizes9;
    }
    if (body2 >= 0) {
        f32 shapeHalfSize13 = getShapeHalfSize(body2, 1);
        mBody2Offset.x = 0.0f;
        mBody2Offset.y = shapeHalfSize13;
        mBody2Offset.z = 0.0f;
        q3 = getShapeHalfSizes(body2);
        f32 shapeHalfSizes12 = q3.v[0];
        f32 shapeHalfSizes13 = q3.v[1];
        f32 shapeHalfSizes14 = q3.v[2];
        mBody2Size.x = shapeHalfSizes12;
        mBody2Size.y = shapeHalfSizes13;
        mBody2Size.z = shapeHalfSizes14;
    }
    v = attack;
    s32 v2 = body;
    if (v == v2) {
        v = attack;
        v2 = collision;
    }
    if (v != v2) {
        f32 shapeHalfSize18 = getShapeHalfSize(body, 1);
        mBodyOffset.x = 0.0f;
        mBodyOffset.y = shapeHalfSize18;
        mBodyOffset.z = 0.0f;
        q4 = getShapeHalfSizes(body);
        f32 shapeHalfSizes17 = q4.v[0];
        f32 shapeHalfSizes18 = q4.v[1];
        f32 shapeHalfSizes19 = q4.v[2];
        mBodySize.x = shapeHalfSizes17;
        mBodySize.y = shapeHalfSizes18;
        mBodySize.z = shapeHalfSizes19;
        f32 shapeHalfSize23 = getShapeHalfSize(collision, 1);
        mCollisionOffset.x = 0.0f;
        mCollisionOffset.y = shapeHalfSize23;
        mCollisionOffset.z = 0.0f;
        q5 = getShapeHalfSizes(collision);
        x = q5.v[0];
    } else {
        mCollisionOffset = mAttackOffset;
        mBodyOffset = mCollisionOffset;
        x = mAttackSize.x;
        y = mAttackSize.y;
        z = mAttackSize.z;
        mBodySize.x = x;
        mBodySize.y = y;
        mBodySize.z = z;
    }
    f32 x2 = x * 0.5f;
    mCurrentCollisionRadius = x2;
    mCollisionRadius = x2;
    mCollisionOffset.y = x2;
    if (attack >= 0) mAttackShape = createShape(attack);
    if (body >= 0) mBodyShape = createShape(body);
    if (attack2 >= 0) {
        mAttack2 = new Collider();
        mAttack2Shape = createShape(attack2);
    }
    if (body2 >= 0) mBody2Shape = createShape(body2);
    CollisionShape* bodyShape = mBodyShape;
    if (bodyShape) {
        bodyShape->mAttribute = 0;
        bodyShape->mFlags &= ~0x1F00;
    }
    CollisionShape* body2Shape = mBody2Shape;
    if (body2Shape) {
        body2Shape->mAttribute = 0;
        body2Shape->mFlags &= ~0x1F00;
    }
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->update();
    CollisionShape* attack2Shape = mAttack2Shape;
    if (attack2Shape) attack2Shape->update();
    CollisionShape* bodyShape2 = mBodyShape;
    if (bodyShape2) bodyShape2->update();
    CollisionShape* body2Shape2 = mBody2Shape;
    if (body2Shape2) body2Shape2->update();
    s32 v16 = data_00695144;
    s32 v17 = data_00695148;
    mGuardDelegate.mOwner = this;
    mGuardDelegate.mFunction[0] = v16;
    mGuardDelegate.mFunction[1] = v17;
    s32 v18 = data_0069514C;
    s32 v19 = data_00695150;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v18;
    mHitDelegate.mFunction[1] = v19;
    s32 v20 = data_00695154;
    s32 v21 = data_00695158;
    mHitFilterDelegate.mOwner = this;
    mHitFilterDelegate.mFunction[0] = v20;
    mHitFilterDelegate.mFunction[1] = v21;
    s32 v22 = data_0069515C;
    s32 v23 = data_00695160;
    mPushFilterDelegate.mOwner = this;
    mPushFilterDelegate.mFunction[1] = v23;
    mPushFilterDelegate.mFunction[0] = v22;
    CollisionShape* attackShape2 = mAttackShape;
    if (attackShape2) {
        b30 = mId;
        initCollider(mAttack, attackShape2, mHitAttr, &b30, mRoom, (ContactDelegate*)&mGuardDelegate, 0xFFFF);
        CollisionShape* attackShape3 = mAttackShape;
        attackShape3->mFlags |= 8;
        Collider* attack3 = mAttack;
        if (attack3) {
            u8 attackNum = mParts.mAttackNum;
            if (attackNum < 7) {
                if (attackNum != 0) {
                    s32 v26 = attackNum & 1;
                    for (s32 i = 0; (u32)v26 > (u32)i; i++) {
                        if (mParts.mAttacks[i] == attack3) goto L10D;
                    }
                    while (attackNum > (u32)v26) {
                        if (mParts.mAttacks[v26] == attack3 || mParts.mAttacks[v26 + 1] == attack3) goto L10D;
                        v26 += 2;
                    }
                }
                mParts.mAttacks[attackNum] = attack3;
                mParts.mAttackNum++;
            }
        }
    }
L10D:;
    CollisionShape* attack2Shape2 = mAttack2Shape;
    if (attack2Shape2) {
        b1030 = mId;
        initCollider(mAttack2, attack2Shape2, mHitAttr, &b1030, mRoom, (ContactDelegate*)&mGuardDelegate, 0xFFFF);
        CollisionShape* attack2Shape3 = mAttack2Shape;
        attack2Shape3->mFlags |= 8;
        Collider* attack22 = mAttack2;
        if (attack22) {
            u8 attackNum2 = mParts.mAttackNum;
            if (attackNum2 < 7) {
                if (attackNum2 != 0) {
                    s32 v29 = attackNum2 & 1;
                    for (s32 j = 0; (u32)v29 > (u32)j; j++) {
                        if (mParts.mAttacks[j] == attack22) goto L13F;
                    }
                    while (attackNum2 > (u32)v29) {
                        if (mParts.mAttacks[v29] == attack22 || mParts.mAttacks[v29 + 1] == attack22) goto L13F;
                        v29 += 2;
                    }
                }
                mParts.mAttacks[attackNum2] = attack22;
                mParts.mAttackNum++;
            }
        }
    }
L13F:;
    mEnemyFlags |= 0xBC;
}

void EnemyBase::startInvalidEffect(HitInfo* hit)
{
    startInvalidEffect(&hit->mPosition, hit->mKind);
    if (hit->mKind != cHitKind_Sword) return;
    createSwordReboundLight(&hit->mPosition, (u32)(hit->mSwordBits & 0xC000000) >> 0x1A);
}

PackedColor* getFlashColor(s32 isBoss)
{
    if ((data_0070A570 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A570) != 0) {
        sFlashColor.a = 0xFF;
        sFlashColor.b = 0;
        sFlashColor.g = 0;
        sFlashColor.r = 0;
    }
    if (isBoss == 0) {
        sFlashColor.r = sEnemyFlashColor.r;
        sFlashColor.g = sEnemyFlashColor.g;
        sFlashColor.b = sEnemyFlashColor.b;
        sFlashColor.a = sEnemyFlashColor.a;
    } else {
        sFlashColor.r = sBossFlashColor.r;
        sFlashColor.g = sBossFlashColor.g;
        sFlashColor.b = sBossFlashColor.b;
        sFlashColor.a = sBossFlashColor.a;
    }
    return &sFlashColor;
}

bool EnemyBase::isInRange()
{
    s32 v2 = Actor::isInRange();
    mStatus &= ~0xC000000;
    mLookDistanceSq = 0.0f;
    updateVisibility(v2);
    mKeepsCameraFocus = false;
    mReactionNum = 0;
    mHit->clear();
    return v2;
}

s32 EnemyBase::playReflectSound(s32 attackKind, s32 isThrown)
{
    return ::playReflectSound(attackKind, this, &mPosition, isThrown);
}

F3 getHitDirection(sead::Vector3f* position, HitInfo* hit)
{
    F3 q1;
    q1 = getHitDirection(position, hit, 16, hit->mLayer, &hit->mPosition, hit->mKind, (u32)hit->mSwordBits >> 0x1C);
    f32 hitDirection3 = q1.v[0];
    f32 hitDirection4 = q1.v[1];
    f32 hitDirection5 = q1.v[2];
    return pack(hitDirection3, hitDirection4, hitDirection5);
}

F3 getHitDirection(sead::Vector3f* position, HitInfo* hit, s32 reaction, s32 attackerKind, sead::Vector3f* hitPosition, s32 attackKind, s32 swordKind)
{
    sead::Vector3f vector29;
    sead::Vector3f vector28;
    sead::Vector3f vector27;
    sead::Vector3f vector26;
    sead::Vector3f vector25;
    sead::Vector3f vector24;
    sead::Vector3f vector23;
    sead::Vector3f vector22;
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z4;
    f32 y;
    f32 x;
    f32 z;
    vector4.x = 0.0f;
    vector4.y = 1.0f;
    vector4.z = 0.0f;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    switch (reaction - 5) {
    case 0: case 6: case 8: case 14: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        vector4.y = 0.0f;
        return pack(vector4.x, vector4.y, vector4.z);
    case 2: case 3: case 5: case 24:
        vector5.setSub(*position, *playerPosition);
        z = vector5.z;
        vector4.x = vector5.x;
        vector4.z = z;
        vector4.y = 0.0f;
        vector4.normalize();
        return pack(vector4.x, vector4.y, vector4.z);
    case 9: case 10: case 11: case 12: case 13: case 25:
        if (reaction == 0x12) {
            makeVector(&vector3, *sPlayerMgr2->mPlayerAngle, 1.0f);
            vector3.y = 0.0f;
            vector.setSub(*position, *playerPosition);
            f32 z2 = vector.z;
            vector2.x = vector.x;
            vector2.z = z2;
            vector2.y = 0.0f;
            vector2.normalize();
            vector6.setMul(vector2, 1.25f);
            vector9 = vector6;
            vector10.setAdd(vector3, vector9);
            vector4 = vector10;
            vector4.normalize();
            return pack(vector4.x, vector4.y, vector4.z);
        }
        if (attackKind == 5) {
            if (swordKind == 3) {
                makeVector(&vector7, *sPlayerMgr2->mPlayerAngle, 1.0f);
                vector7.y = 0.0f;
                vector14.setSub(*position, *hitPosition);
                f32 z3 = vector14.z;
                vector8.x = vector14.x;
                vector8.z = z3;
                vector8.y = 0.0f;
                vector8.normalize();
                vector18.setMul(vector8, 2.0f);
                vector13 = vector18;
                vector20.setAdd(vector7, vector13);
                vector4 = vector20;
                vector4.normalize();
                return pack(vector4.x, vector4.y, vector4.z);
            }
        } else {
            if (attackKind == 9 || attackKind == 0xA) {
                vector25.setSub(*position, *playerPosition);
                vector4 = vector25;
                vector4.y = 0.0f;
                vector4.normalize();
                return pack(vector4.x, vector4.y, vector4.z);
            }
            if (attackKind == 0xF) break;
        }
        if (attackerKind == 0xC || attackerKind == 3) {
            if (hit->mAttackDirection.x != 0.0f || hit->mAttackDirection.z != 0.0f) {
                f32 x94 = hit->mAttackDirection.x;
                y = hit->mAttackDirection.y;
                vector15.z = hit->mAttackDirection.z;
                vector15.x = x94;
                vector15.y = y;
                vector15.y = 0.0f;
                vector15.normalize();
                vector27.setSub(*position, *hitPosition);
                f32 z5 = vector27.z;
                vector16.x = vector27.x;
                vector16.z = z5;
                vector16.y = 0.0f;
                vector16.normalize();
                vector28.setMul(vector15, 2.5f);
                f32 y2 = vector28.y;
                f32 z6 = vector28.z;
                vector23.x = vector28.x;
                vector23.y = y2;
                vector23.z = z6;
                vector29.setAdd(vector16, vector23);
                f32 y3 = vector29.y;
                f32 z7 = vector29.z;
                vector4.x = vector29.x;
                vector4.y = y3;
                vector4.z = z7;
                vector4.normalize();
                return pack(vector4.x, vector4.y, vector4.z);
            }
            if (attackerKind == 3) {
                vector19.setSub(*position, *hitPosition);
                vector4 = vector19;
                vector4.y = 0.0f;
                vector4.normalize();
                return pack(vector4.x, vector4.y, vector4.z);
            }
        }
        makeVector(&vector12, *sPlayerMgr2->mPlayerAngle, 1.0f);
        vector12.y = 0.0f;
        vector22.setSub(*position, *playerPosition);
        z4 = vector22.z;
        vector11.x = vector22.x;
        vector11.z = z4;
        vector11.y = 0.0f;
        vector11.normalize();
        vector24.setMul(vector11, 2.0f);
        vector21 = vector24;
        vector26.setAdd(vector12, vector21);
        vector4 = vector26;
        vector4.normalize();
        return pack(vector4.x, vector4.y, vector4.z);
    case 1: case 4: case 7: case 15: default:
        break;
    }
    vector17.setSub(*position, *hitPosition);
    vector4 = vector17;
    vector4.y = 0.0f;
    vector4.normalize();
    return pack(vector4.x, vector4.y, vector4.z);
}

// Moving doesn't stop at surfaces with these collision codes; what flies does this.
void EnemyBase::disableCodes5And6()
{
    mCodeMask &= ~0x60;
}

bool EnemyBase::playMaterialAnim(s32 anim, s32 isForced)
{
    s32 v;
    if (isForced == 0 && mStatus << 0x14 < 0) {
        v = 0;
    } else {
        AnimRequest animRequest(anim, 0xA, false);
        mMaterialAnim->play(&animRequest);
        EnemyReaction* reaction = mReaction;
        reaction->mFlags &= ~1;
        v = 1;
    }
    return v;
}

void EnemyLynel::enterFire()
{
    mHasFired = false;
    playAnim(4, -1, 0);
}

bool EnemyBase::playAnim(s32 anim, s32 blend, s32 force)
{
    s32 v;
    if (force == 0 && mStatus << 0x14 < 0) {
        v = 0;
    } else {
        void* ownPlayAnim = mOwnPlayAnim;
        if (blend < 0) blend = mAnimBlend;
        if (!ownPlayAnim) {
            AnimRequest animRequest(anim, blend, false);
            mAnim->play(&animRequest);
        } else {
            vcall<void>(ownPlayAnim, 0x0, anim, blend);
        }
        EnemyReaction* reaction = mReaction;
        reaction->mFlags &= ~1;
        mIsAnimStarted = true;
        mAnimTime = 0;
        v = 1;
    }
    return v;
}

void EnemyBase::addMaterialAnim(s32 index, const sead::SafeString& name)
{
    mMaterialAnim->loadResource(index, name, mResource);
    mMaterialAnim->bind(index, mModel);
}

void EnemyBase::addAnim(s32 index, const sead::SafeString& name)
{
    mAnim->loadResource_00169688(index, name, mResource);
    mAnim->bind(index, mModel);
}

void EnemyBase::updateMaterialAnim(s32 a1)
{
    Animator* materialAnim = mMaterialAnim;
    if (!materialAnim) return;
    materialAnim->update();
    mMaterialAnim->apply(mModel, a1);
}

void EnemyBase::updateAnim()
{
    Animator* anim = mAnim;
    if (!anim) return;
    anim->update();
    mAnim->apply(mModel, 0);
}

void EnemyMedium::enterFlinchRevival()
{
    changeAnim(0xC, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(0xC, -1);
    changeHitAttr(mStunHitAttr);
    disableAttack();
}

void EnemyBase::disableAttack()
{
    f32 x;
    setHitAttr(mAttack, mHitAttr);
    Collider* attack = mAttack;
    if (attack) {
        u16 v3 = attack->mAttr.unk12;
        u8 layer = attack->mAttr.mLayer;
        attack->mAttr.mLayer = 0;
        attack->mAttr.mHitKind = (HitKind)31;
        attack->mAttr.mDamageKind = 0xFF;
        attack->mAttr.mElement = 0;
        attack->mAttr.mAttackDirection.x = 0.0f;
        attack->mAttr.mAttackDirection.y = 0.0f;
        attack->mAttr.mAttackDirection.z = 0.0f;
        attack->mAttr.mDamage = 0;
        attack->mAttr.unk12 = -1;
        attack->mAttr.unk14 = 1.0f;
        mAttack->mAttr.mLayer = layer;
        mAttack->mAttr.unk12 = v3;
        Collider* attack2 = mAttack2;
        if (attack2) {
            Collider* attack3 = mAttack;
            attack2->mAttr.mLayer = attack3->mAttr.mLayer;
            attack2->mAttr.mHitKind = attack3->mAttr.mHitKind;
            attack2->mAttr.mDamageKind = (u8)attack3->mAttr.mDamageKind;
            attack2->mAttr.mElement = attack3->mAttr.mElement;
            attack2->mAttr.mAttackDirection = attack3->mAttr.mAttackDirection;
            attack2->mAttr.mDamage = attack3->mAttr.mDamage;
            attack2->mAttr.unk12 = attack3->mAttr.unk12;
            attack2->mAttr.unk14 = attack3->mAttr.unk14;
        }
    }
}

// The foul fruit, which the game calls Dalian (durian), makes the enemies around faint; without a position it is the player's.
void EnemyBase::takeDalian(sead::Vector3f* position, f32 range)
{
    sead::Vector3f* playerPosition = position;
    mIsItemUsedByPlayer = !playerPosition ? 1 : 0;
    if (!playerPosition) playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 x2 = x - mPosition.x;
    f32 x3 = playerPosition->z - mPosition.z;
    if (__builtin_sqrtf(x2 * x2 + x3 * x3) < range) {
        mItemPosition.x = x;
        mItemPosition.y = playerPosition->y;
        mItemPosition.z = playerPosition->z;
        mStatus |= 0x80000;
    }
}

// The purple potion hurts the enemies around; without a position it is the player's.
void EnemyBase::takePotion(s32 damage, sead::Vector3f* position, f32 range)
{
    sead::Vector3f* playerPosition = position;
    sead::Vector3f* vector3f = playerPosition;
    if (!vector3f) playerPosition = (sead::Vector3f*)this;
    mPotionDamage = damage;
    mIsItemUsedByPlayer = !vector3f ? 1 : 0;
    if (!vector3f) playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 x2 = x - mPosition.x;
    f32 x3 = playerPosition->z - mPosition.z;
    if (__builtin_sqrtf(x2 * x2 + x3 * x3) < range) {
        mItemPosition.x = x;
        mItemPosition.y = playerPosition->y;
        mItemPosition.z = playerPosition->z;
        mStatus |= 0x100000;
    }
}

void EnemyBase::setPulseColor(PulseColor* color)
{
    mPulseColor = color->unk0;
}

void EnemyBase::setFastPulseFrames(u8 rise, u8 fall, u8 pause)
{
    if (rise == 0) rise = 0xA;
    mFastPulseRiseFrames = rise;
    if (fall == 0) {
        mFastPulseFallFrames = 0xF;
    } else {
        mFastPulseFallFrames = fall;
    }
    if (pause == 0) {
        mFastPulsePauseFrames = 5;
    } else {
        mFastPulsePauseFrames = pause;
    }
}

void EnemyBase::setEffectHeight(f32 height)
{
    mEffectHeight = height;
}

void EnemyPamet::enterStruggle()
{
    changeHitAttr(mLyingHitAttr);
    mEnemyFlags |= 128;
    playAnim(2, -1, 0);
    disablePush();
}

void EnemyBase::disablePush()
{
    mPushRate = 0.0f;
}

EnemyBase* EnemyBase::onFocusPrepare()
{
    return this;
}

void EnemyBase::onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage)
{

}

void EnemyBase::shrinkCollision()
{
    mIsCollisionSmall = true;
}

void EnemyBase::setMaterialAnimFrame(f32 frame)
{
    Animator* materialAnim = mMaterialAnim;
    if (materialAnim) {
        AnimTrack* tracks = materialAnim->mTracks;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
    }
}

void EnemyBase::setAnimFrame(f32 frame)
{
    Animator* anim = mAnim;
    if (anim) {
        AnimTrack* tracks = anim->mTracks;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
    }
}

bool EnemyBase::stopFall(f32* speed)
{
    bool v = Actor::isOnGround();
    if (!v || !(*speed <= 0.0f)) return false;
    *speed = (mStatus & 0x40000) != 0 ? -0.12f : -0.00001f;
    return true;
}

void EnemyBase::setSandPillarAnims(s8 anim, s8 endAnim)
{
    EnemyReaction* reaction = mReaction;
    reaction->mSandPillarAnim = anim;
    reaction->mSandPillarEndAnim = endAnim;
}

void EnemyBase::onBound()
{
    playSE(sead::SafeString("SE_EN_BOUND_FLOOR"), NULL);
}

void fallIntoWater(Actor* actor)
{
    actor->playSE(sead::SafeString("SE_EN_FALL_WATER"), NULL);
    ((EventPlayerHost&)*actor).playWaterFall();
}

// How much bigger an enemy gets for each unit it is above the ground.
f32 getHopScaleRate()
{
    return 0.3125f;
}

void EnemyBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{

}

void EnemyReaction::enterIceBreak()
{
    begin();
    EnemyBase* enemy = mEnemy;
    enemy->mEnemyFlags &= ~0xC;
    mEnemy->setLife(0);
    mEnemy->mDeathKind = 5;
    EnemyBase* enemy2 = mEnemy;
    enemy2->mStatus |= 0x800;
    notifyStart(cRT_IceBreak, 0x1F, 0, 0);
    EnemyBase* enemy3 = mEnemy;
    enemy3->mStatus &= ~0x800;
    mEnemy->pauseAttack();
}

void EnemyBase::pauseAttack()
{
    s32 status = mStatus;
    if (status << 0xE < 0) return;
    mStatus = status | 0x20000;
    disableAttack();
}

void EnemyBase::createMaterialAnim(s32 num)
{
    mMaterialAnim = new Animator(num, sEmptyString, 1);
}

void EnemyBase::createAnim(u16 num)
{
    mAnim = createAnimator(num, true);
}

void EnemyBase::bindMaterialAnim(s32 index, ActorModel* model)
{
    Animator* materialAnim = mMaterialAnim;
    if (!materialAnim) return;
    materialAnim->bind(index, model);
}

void EnemyBase::onFocusEnd()
{

}

void EnemyBase::startMaterialAnim()
{
    mMaterialAnim->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mMaterialAnim->play(&animRequest);
    mEnemyFlags |= 0x200;
}

void EnemyBase::startAnim()
{
    mAnim->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0, false);
    mAnim->play(&animRequest);
    mEnemyFlags |= 0x100;
}

void EnemyBase::setMaterialAnimSpeed(f32 speed)
{
    Animator* materialAnim = mMaterialAnim;
    if (materialAnim) materialAnim->mTracks->mSpeed = speed;
}

void EnemyBase::setAnimSpeed(f32 speed)
{
    Animator* anim = mAnim;
    if (anim) anim->mTracks->mSpeed = speed;
}

EnemyReactionKind EnemyBase::chooseReaction(HitInfo* hit)
{
    sead::Vector3f center;
    CollisionShape* bodyShape;
    s32 bodyMaterial;
    s32 swordKind;
    s32 knockBack;
    s32 steps;
    u8 breakMaterial;
    u8 v2;
    s32 v3;
    u16 damage;
    u8 moveKind2;
    s32 element;
    f32 z;
    f32 x;
    f32 y;
    u8 moveKind;
    EnemyReactionKind kindMask = (EnemyReactionKind)hit->mKindMask;
    if (kindMask != cRT_None) {
        EnemyReactionKind chosenReaction = cRT_None;
        switch (hit->mKind) {
        case cHitKind_Fire:
            goto L25;
        case cHitKind_Ice:
            if (hit->mDamage == 0) goto L11E;
            if (mIceReaction != 2) goto L11A;
            break;
        case cHitKind_Rod:
            element = (s8)hit->mElement;
            if (element == 1) goto L25;
            if (element != 2) goto L11E;
            if ((mStatus & 0x200000) != 0) {
                kindMask = (EnemyReactionKind)hit->mDamage;
                if (kindMask == cRT_None) return kindMask;
            }
            z = mPosition.z;
            x = mCollisionRadius + -0.0f;
            y = mPosition.y;
            center.x = mPosition.x;
            center.y = y + x;
            center.z = z;
            kindMask = (EnemyReactionKind)isSphereInView(sWorldRenderer, &center, x);
            if (kindMask == cRT_None) return kindMask;
            chosenReaction = cRT_SandRodFaint;
            goto L10A;
        case cHitKind_Shield: case cHitKind_Body:
            goto L10A;
        case cHitKind_Sword:
            swordKind = (u32)hit->mSwordBits >> 0x1C;
            if (swordKind == 0 && hit->mDamage != 0 && (mEnemyFlags & 0x8000000) != 0 && (s32)((u32)(hit->mSwordBits & 0xC000000) >> 0x1A) != 0 && mLifeMax <= mPrevLife && mLife <= -4) {
                chosenReaction = cRT_SpecialDieKnockBack;
                goto L10A;
            }
            knockBack = hit->mDamage == 0 ? 0xF : 16;
            steps = 0;
            if (swordKind == 1) {
                steps = -1;
            } else if (swordKind == 2 || swordKind == 4) {
                steps = 1;
            }
            chosenReaction = shiftKnockBack((EnemyReactionKind)(u8)knockBack, steps, 0);
            goto L10A;
        case cHitKind_Hammer:
            if (hit->mDamage == 0) goto L109;
            if (mIsBoss || mMoveKind == 5 || mLife > 0) goto LFB;
            breakMaterial = mBreakMaterial;
            if (breakMaterial == 0) {
                chosenReaction = cRT_HammerFlatDie;
                goto L10A;
            }
            if (breakMaterial == 4) goto LFB;
            chosenReaction = cRT_HammerBreak;
            goto L10A;
        case cHitKind_HookShot: case cHitKind_Boomerang:
            if (mLife <= 0) goto L11E;
            if ((mStatus & 0x200000) == 0) {
                if (mHitBody == 0) {
                    bodyShape = mBodyShape;
                    if (!bodyShape) goto L7B;
                } else {
                    bodyShape = mBody2Shape;
                    if (!bodyShape) goto L7B;
                }
                bodyMaterial = (u32)(bodyShape->mAttribute & 0x7E0) >> 5;
                if (bodyMaterial == 5 || bodyMaterial == 7 || bodyMaterial == 9) goto L81;
            L7B:;
                if (hit->mDamage == 0) {
                    if ((u8)mReaction->mStateMachine.mState == 7) {
                        startInvalidEffect(&hit->mPosition, hit->mKind);
                        if (hit->mKind == cHitKind_Sword) goto L64;
                        goto L94;
                    }
                } else if ((mEnemyFlags & 0x20000000) != 0) {
                    goto L81;
                }
                chosenReaction = cRT_BoomerangHookshotFreeze;
                goto L137;
            L81:;
                chosenReaction = cRT_SmallKnockBack;
                goto L137;
            }
            if (hit->mDamage != 0) goto L6C;
            startInvalidEffect(&hit->mPosition, hit->mKind);
            if (hit->mKind != cHitKind_Sword) goto L94;
        L64:;
            createSwordReboundLight(&hit->mPosition, (u32)(hit->mSwordBits & 0xC000000) >> 0x1A);
        L94:;
            ::playReflectSound(hit->mKind, this, &mPosition, 1);
            setInvincible(hit->mKind, (s8)hit->mElement);
            goto L10A;
        case cHitKind_Tornado:
            if ((mStatus & 0x200000) != 0 && hit->mDamage == 0) goto L10D;
            chosenReaction = cRT_TornadoFreeze;
            goto L10A;
        case cHitKind_ShockWave:
            moveKind = mMoveKind;
            if (moveKind == 2 || moveKind == 3) goto L10A;
            if ((mStatus & 0x200000) != 0 && hit->mDamage == 0) goto L10D;
            chosenReaction = cRT_HammerShockFreeze;
            goto L10A;
        case cHitKind_Lantern:
            goto L11E;
        case cHitKind_Net:
            if (hit->mDamage >= 8) goto L109;
            goto L11E;
        case cHitKind_Bomb:
            goto LFB;
        case cHitKind_Bomber:
            chosenReaction = cRT_DrinkPurple;
            goto L10A;
        case 18:
            if ((mStatus & 0x200000) == 0) {
                chosenReaction = cRT_DalianFaint;
                goto L137;
            }
            if (hit->mDamage == 0) goto L10D;
            chosenReaction = cRT_SmallKnockBack;
            goto L10D;
        case cHitKind_Object: case cHitKind_SwordBeam: case cHitKind_Arrow: default:
            v2 = hit->mKind;
            v3 = 0;
            if (v2 == v3) {
                v2 = hit->mElement;
                v3 = 3;
            }
            damage = hit->mDamage;
            if (v2 != v3) {
                if (damage == 0) goto L11E;
                goto L109;
            }
            if (damage == 0) goto L11E;
            if (mIceReaction != 2) goto L11A;
            break;
        }
        chosenReaction = cRT_IceFreeze;
        goto L10A;
    L11A:;
        chosenReaction = cRT_IceKnockBack;
        goto L10A;
    L25:;
        chosenReaction = cRT_Launch;
        goto L10A;
    L109:;
        chosenReaction = cRT_KnockBack;
        goto L10A;
    L11E:;
        chosenReaction = cRT_SmallKnockBack;
        goto L10A;
    LFB:;
        chosenReaction = cRT_BigKnockBack;
    L10A:;
        if ((mStatus & 0x200000) == 0) goto L120;
    L10D:;
        if (mLife <= 0) {
            if (chosenReaction == cRT_IceKnockBack) goto L125;
            kindMask = cRT_IceBreak;
            return kindMask;
        }
    L120:;
        if (chosenReaction == cRT_IceKnockBack) goto L125;
        if (chosenReaction != cRT_Launch) goto L137;
        moveKind2 = mMoveKind;
        if (moveKind2 == 5 || ((moveKind2 == 0 || moveKind2 == 4) && hit->mDamage != 0 && mLife <= 0)) goto L137;
    L6C:;
        chosenReaction = cRT_KnockBack;
        goto L137;
    L125:;
        if (mMoveKind == 5) {
            kindMask = cRT_IceFreeze;
            return kindMask;
        }
    L137:;
        s32 enemyFlags = mEnemyFlags;
        if ((enemyFlags & 0x40000) != 0 && (u32)((u8)chosenReaction - 5) <= 4) chosenReaction = cRT_SmallKnockBack;
        if ((enemyFlags & 0x20000) != 0 && (chosenReaction == cRT_Launch || chosenReaction == cRT_TornadoFreeze || chosenReaction == cRT_HammerShockFreeze)) chosenReaction = cRT_SmallKnockBack;
        kindMask = chosenReaction;
    }
    return kindMask;
}

EnemyReaction* EnemyBase::setDieKnockBack(s8 anim, s8 landAnim, s32 turnFrames, f32 speed, f32 endSpeed, s32 frames, bool turnsAway, s32 turnMask)
{
    EnemyReaction* reaction = mReaction;
    reaction->setDieKnockBack(anim, landAnim, turnFrames, speed, endSpeed, frames, turnsAway, turnMask);
    return reaction;
}

void EnemyBase::setInvincible(s32 attackKind, s32 element)
{
    s32 cutInvincibleFrames;
    s32 stabInvincibleFrames;
    if (element != 1) {
        if (element != 3) {
            if (element == 2) {
                mSandRodInvincible.mDuration = 0x2D;
                mSandRodInvincible.mRate = 0.022222223f;
                mSandRodInvincible.mTime = 0;
                return;
            }
            switch (attackKind) {
            case 1:
                goto L1B;
            case 2:
                break;
            case 5:
                mSpinInvincible.mDuration = 0x3C;
                mSpinInvincible.mRate = 0.016666668f;
                mSpinInvincible.mTime = 0;
                cutInvincibleFrames = mCutInvincibleFrames;
                if (cutInvincibleFrames < 0) cutInvincibleFrames = 0x16;
                mCutInvincible.mDuration = cutInvincibleFrames;
                if (cutInvincibleFrames == 0) {
                    mCutInvincible.mRate = 0.0f;
                } else {
                    mCutInvincible.mRate = 1.0f / (f32)(u32)cutInvincibleFrames;
                }
                mCutInvincible.mTime = 0;
                mDashInvincible.mDuration = 32;
                mDashInvincible.mRate = 0.03125f;
                mDashInvincible.mTime = 0;
                stabInvincibleFrames = mStabInvincibleFrames;
                if (stabInvincibleFrames < 0) stabInvincibleFrames = 0x16;
                mStabInvincible.mDuration = stabInvincibleFrames;
                if (stabInvincibleFrames == 0) {
                    mStabInvincible.mRate = 0.0f;
                } else {
                    mStabInvincible.mRate = 1.0f / (f32)(u32)stabInvincibleFrames;
                }
                mStabInvincible.mTime = 0;
                return;
            case 6:
                mSwordBeamInvincible.mDuration = 0x1E;
                mSwordBeamInvincible.mRate = 0.033333335f;
                mSwordBeamInvincible.mTime = 0;
                return;
            case 8:
                mHammerInvincible.mDuration = 0x32;
                mHammerInvincible.mRate = 0.02f;
                mHammerInvincible.mTime = 0;
                return;
            case 9:
                mHookShotInvincible.mDuration = 0x18;
                mHookShotInvincible.mRate = 0.041666668f;
                mHookShotInvincible.mTime = 0;
                return;
            case 11:
                mTornadoInvincible.mDuration = 0x46;
                mTornadoInvincible.mRate = 0.014285714f;
                mTornadoInvincible.mTime = 0;
                return;
            case 12:
                mShockWaveInvincible.mDuration = 0x32;
                mShockWaveInvincible.mRate = 0.02f;
                mShockWaveInvincible.mTime = 0;
                return;
            case 13:
                mLanternInvincible.mDuration = 0x16;
                mLanternInvincible.mRate = 0.045454547f;
                mLanternInvincible.mTime = 0;
                return;
            case 14:
                mNetInvincible.mDuration = 0x32;
                mNetInvincible.mRate = 0.02f;
                mNetInvincible.mTime = 0;
                return;
            case 0: case 3: case 4: case 7: case 10: default:
                return;
            }
        }
        mIceInvincible.mDuration = 0x32;
        mIceInvincible.mRate = 0.02f;
        mIceInvincible.mTime = 0;
        return;
    }
L1B:;
    mFireInvincible.mDuration = 0x16;
    mFireInvincible.mRate = 0.045454547f;
    mFireInvincible.mTime = 0;
}

void EnemyBase::resumeAttack()
{
    s32 status = mStatus;
    if ((status & 0x20000) == 0) return;
    mStatus = status & ~0x20000;
    if ((status & 0) != 0) {
        disableAttack();
        return;
    }
    Collider* attack = mAttack;
    if (attack) {
        setHitAttr(attack, mHitAttr);
        applyAttackRate(mAttack);
    }
    Collider* attack2 = mAttack2;
    if (!attack2) return;
    setHitAttr(attack2, mHitAttr);
    applyAttackRate(mAttack2);
}

void EnemyBase::makeItemHit(HitInfo* hit, s32 hurts, s32 isPotion)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    s32 v2 = isPotion != 0 ? 16 : 0x12;
    hit->clear();
    vector.setSub(mPosition, mItemPosition);
    hit->mDirection = vector;
    hit->mDirection.y = 0.0f;
    hit->mDirection.normalize();
    hit->mKindMask |= lsl(1, v2);
    f32 x11 = mBodySize.x * 0.5f;
    vector3.setSub(mItemPosition, mPosition);
    f32 z = vector3.z;
    vector2.x = vector3.x;
    vector2.z = z;
    vector2.y = 0.0f;
    vector2.normalize();
    vector2.setMul(vector2, x11);
    vector4.setAdd(mPosition, vector2);
    y = vector4.y;
    f32 z2 = vector4.z;
    hit->mPosition.x = vector4.x;
    hit->mPosition.y = y;
    hit->mPosition.z = z2;
    s32 v4 = isPotion;
    s32 v5 = 0;
    f32 x27 = y + mEffectHeight;
    if (v4 != v5) {
        v4 = hurts;
        v5 = 0;
    }
    s32 potionDamage = 0;
    hit->mPosition.y = x27;
    hit->mKind = (HitKind)v2;
    if (v4 != v5) potionDamage = mPotionDamage;
    hit->mDamage = potionDamage;
    s32 id = mProfile->mId;
    if (id == cActorId_EnemyBee) {
        EnemyBee* enemyBee = sead::DynamicCast<EnemyBee>(this);
        if (enemyBee) {
            if (!mIsItemUsedByPlayer) {
                s32 v6 = func_004CBAE0(enemyBee);
                if (v6 == 0) goto L77;
                id = 3;
            } else {
                s32 v8 = func_004CB9BC(enemyBee);
                if (v8 == 0) goto L77;
                id = 0xC;
            }
            hit->mLayer = id;
            goto L69;
        }
    L77:;
        hit->clear();
        return;
    }
L69:;
    hit->mAttackDirection = hit->mDirection;
}

bool EnemyBase::changeAnim(s32 anim, s32 blend, s32 force)
{
    Animator* anim2 = mAnim;
    if (anim2) anim2 = (Animator*)anim2->mTracks->mAnim;
    if ((u32)(s32)anim2 != (u32)anim) {
        if (force == 0) {
            s32 status2 = mStatus;
            if (status2 << 0x14 < 0) return false;
        }
        void* ownPlayAnim = mOwnPlayAnim;
        if (blend < 0) blend = mAnimBlend;
        if (!ownPlayAnim) {
            AnimRequest animRequest(anim, blend, false);
            mAnim->play(&animRequest);
        } else {
            vcall<void>(ownPlayAnim, 0x0, anim, blend);
        }
        EnemyReaction* reaction2 = mReaction;
        reaction2->mFlags &= ~1;
        mIsAnimStarted = true;
        mAnimTime = 0;
        return true;
    }
    if (force == 0) {
        s32 status = mStatus;
        if (status << 0x14 < 0) return false;
    }
    EnemyReaction* reaction = mReaction;
    reaction->mFlags &= ~1;
    return false;
}

void EnemyBase::onFocusStart()
{

}

void EnemyBase::setFaintKnockBackRate(f32 rate)
{
    mReaction->mFaintKnockBackRate = rate;
}

void EnemyPamet::exitStruggle(s32 next)
{
    enablePush();
}

void EnemyBase::enablePush()
{
    mPushRate = 1.0f;
}

void EnemyBase::setTornadoInvincible(s32 frames)
{
    mTornadoInvincible.mDuration = frames;
    if (frames == 0) {
        mTornadoInvincible.mRate = 0.0f;
    } else {
        mTornadoInvincible.mRate = 1.0f / (f32)(u32)frames;
    }
    mTornadoInvincible.mTime = 0;
}

EnemyReactionKind EnemyBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    mStatus |= 128;
    return reaction;
}

void EnemyBase::setKnockBackAnim(s32 anim, s32 turnFrames, s32 turnMask)
{
    mReaction->setKnockBackTurn(turnFrames, turnMask);
    mReaction->mKnockBackAnim = (s8)anim;
}

// The effect, the sound and the blinking of a hit, for enemies that go on with what they do.
void EnemyBase::showHit(HitInfo* hit, s32 frames, s32 a3, s32 onlyKnockBacks)
{
    s32 damageInfo[17];
    sead::Vector3f direction;
    s32 v8;
    f32 x12;
    s32 damage;
    s32 hurts;
    f32 x;
    f32 y;
    F3 q1;
    s32 duration = frames;
    if (duration == 0) duration = 1;
    EnemyReactionKind chosenReaction = chooseReaction(hit);
    HitKind kind = hit->mKind;
    q1 = getHitDirection(&mPosition, mHit, chosenReaction, hit->mLayer, &hit->mPosition, kind, (u32)hit->mSwordBits >> 0x1C);
    f32 hitDirection3 = q1.v[0];
    f32 hitDirection4 = q1.v[1];
    f32 hitDirection5 = q1.v[2];
    direction.x = hitDirection3;
    direction.y = hitDirection4;
    direction.z = hitDirection5;
    if (chosenReaction == cRT_AttackBack) {
        damage = 0;
    } else {
        damage = hit->mDamage;
        if (damage != 0) {
            hurts = 1;
            goto L1F;
        }
    }
    hurts = 0;
L1F:;
    s32 v5 = hurts;
    mHitEffectTimer.mDuration = 0;
    mHitEffectTimer.mRate = 0.0f;
    mHitEffectTimer.mTime = 0;
    mReaction->endEffects();
    mBlinkTimer.mDuration = 0;
    mBlinkTimer.mRate = 0.0f;
    mBlinkTimer.mTime = 0;
    if (onlyKnockBacks != 0 && chosenReaction != cRT_IceFreeze) {
        v8 = (u8)chosenReaction;
        if (v8 != 0x1E && (u32)(v8 - 0xE) > 3 && v8 != 0x12 && v8 != 0x1D) return;
    }
    ((EnemyDamage*)damageInfo)->mPosition = *&sead::Vector3f::zero;
    ((EnemyDamage*)damageInfo)->mKind = 0;
    ((EnemyDamage*)damageInfo)->mElement = 0;
    ((EnemyDamage*)damageInfo)->mSwordKind = 0;
    ((EnemyDamage*)damageInfo)->unk26 = 0;
    ((EnemyDamage*)damageInfo)->mSwordLevel = 0;
    ((EnemyDamage*)damageInfo)->mDamage = 0;
    ((EnemyDamage*)damageInfo)->unk2A = 0;
    ((EnemyDamage*)damageInfo)->mEffectHeight = 0.0f;
    ((EnemyDamage*)damageInfo)->mAttackerId = 0;
    ((EnemyDamage*)damageInfo)->mAngle = 0;
    f32 x9 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    ((EnemyDamage*)damageInfo)->mAttackerPosition.z = sead::Vector3f::zero.z;
    ((EnemyDamage*)damageInfo)->mAttackerPosition.x = x9;
    ((EnemyDamage*)damageInfo)->mAttackerPosition.y = y;
    ((EnemyDamage*)damageInfo)->clear();
    if (kind != cHitKind_ShockWave) {
        if (kind > cHitKind_ShockWave) {
            if (kind == cHitKind_Lantern || kind == cHitKind_Net || kind == (HitKind)31) goto L95;
        } else if (kind == cHitKind_Sword || kind == cHitKind_Hammer || kind == cHitKind_HookShot) {
            goto L95;
        }
        x12 = mPosition.y + mEffectHeight;
        goto L5C;
    }
L95:;
    x12 = sPlayerMgr->mPlayerPosition->y + mEffectHeight;
L5C:;
    ((EnemyDamage*)damageInfo)->set(hit, &direction, damage, x12, a3);
    mReaction->startEffect(((EnemyDamage*)damageInfo), 1, 0);
    mHitEffectTimer.mDuration = duration;
    if (duration == 0) {
        mHitEffectTimer.mRate = 0.0f;
    } else {
        mHitEffectTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mHitEffectTimer.mTime = 0;
    v8 = v5;
    if (v8 != 0) {
        s32 v12 = kind;
        s32 v13 = 1;
        if (v12 != v13) {
            v12 = ((EnemyDamage*)damageInfo)->mElement;
            v13 = 1;
        }
        if (v12 == v13) {
            playSEAt("SE_EN_DAMAGE_FIRE", &((EnemyDamage*)damageInfo)->mPosition, NULL);
        } else {
            playSEAt("SE_EN_DAMAGE", &((EnemyDamage*)damageInfo)->mPosition, NULL);
        }
        mBlinkTimer.mDuration = duration;
        v8 = 0;
        if (duration == 0) {
            mBlinkTimer.mRate = 0.0f;
        } else {
            mBlinkTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mBlinkTimer.mTime = v8;
    }
}

void EnemyBase::setFireInvincible(s32 frames)
{
    mFireInvincible.mDuration = frames;
    if (frames == 0) {
        mFireInvincible.mRate = 0.0f;
    } else {
        mFireInvincible.mRate = 1.0f / (f32)(u32)frames;
    }
    mFireInvincible.mTime = 0;
}

void EnemyMedium::exitFlinchRevival(s32 next)
{
    changeHitAttr(mNormalHitAttr);
    enableAttack();
}

void EnemyBase::enableAttack()
{
    if ((mStatus & 0x20000) != 0) {
        disableAttack();
        return;
    }
    Collider* attack = mAttack;
    if (attack) {
        setHitAttr(attack, mHitAttr);
        applyAttackRate(mAttack);
    }
    Collider* attack2 = mAttack2;
    if (!attack2) return;
    setHitAttr(attack2, mHitAttr);
    applyAttackRate(mAttack2);
}

void EnemyBase::setAnimBlend(u8 frames)
{
    mDefaultAnimBlend = frames;
    mAnimBlend = frames;
}

EnemyParam::EnemyParam(const sead::SafeString& resourceName, s32 flags, s32 modelFlags, s32 modelIndex, EnemyShapeIndices* shapes, s32 partFlags)
{
    mFlags = flags;
    mModelFlags = modelFlags | 1;
    mModelIndex = modelIndex;
    mResourceIndex = -1;
    ((FlowFileEntry*)&mShapes)->copyFrom((S_004FC5F8*)shapes);
    mResourceName.mStringTop = &mResourceName.mBuffer[0];
    mResourceName.mBufferSize = 32;
    ((char*)mResourceName.mStringTop)[31] = 0;
    mResourceName.copy(resourceName);
    mPartFlags = partFlags;
}

EnemyParam::EnemyParam(s32 flags, s32 modelFlags, s32 modelIndex, s32 resourceIndex, EnemyShapeIndices* shapes, s32 partFlags)
{
    mFlags = flags;
    mModelFlags = modelFlags | 1;
    mModelIndex = modelIndex;
    mResourceIndex = resourceIndex;
    ((FlowFileEntry*)&mShapes)->copyFrom((S_004FC5F8*)shapes);
    mPartFlags = partFlags;
}

void func_004FC788()
{

}

void EnemyBase::setLife(s32 life)
{
    mLife = life;
}

bool EnemyParts::addModel(ActorModel* model, u8* flags, f32 alpha)
{
    if (model) {
        u8 modelNum = mModelNum;
        if (modelNum < 7) {
            if (modelNum != 0) {
                s32 v = modelNum & 1;
                for (s32 i = 0; (u32)v > (u32)i; i++) {
                    if (mModels[i].mModel == model) return true;
                }
                if (modelNum <= (u32)v) goto L23;
                for (;;) {
                    s32 v2 = v * 3;
                    if ((u32)field<s32>(this, v2 * 4) == (u32)(s32)model || (u32)field<s32>(this, v2 * 4 + 0xC) == (u32)(s32)model) break;
                    v += 2;
                    if (modelNum <= (u32)v) goto L23;
                }
                return true;
            }
        L23:;
            if (alpha >= 0.0f) model->mTiltBackRate = alpha;
            for (s32 j = 0; model->mMaterialStates->mNum > j; j++) {
                s32 v3 = j * 0x11;
                s32 v4 = v3 * 5;
                H3dMaterialState* states = model->mMaterialStates->mStates;
                s32 v5 = (s32)((u8*)states + v4 * 4);
                if ((s32)((u8*)states + v4 * 4) != 0) field<u16>(v5, 0x0) |= 0x400;
            }
            u8 modelNum2 = mModelNum;
            mModels[modelNum2].mModel = model;
            u8 modelNum3 = mModelNum;
            mModels[modelNum3].mFlags = *flags;
            u8 modelNum4 = mModelNum;
            mModels[modelNum4].mAlpha = alpha;
            mModelNum++;
            return true;
        }
    }
    return false;
}

void EnemyParts::setTiltBackRate(f32 rate)
{
    s32 i = 0;
    if (mModelNum != 0) {
        do {
            s32 v = i * 3;
            i++;
            s32 v2 = (s32)((u8*)this + v * 4);
            if ((field<u8>(v2, 0x4) & 4) != 0) {
                s32 v3 = field<s32>(this, v * 4);
                if (v3 != 0) {
                    field<f32>(v3, 0x134) = rate;
                    field<f32>(v2, 0x8) = rate;
                }
            }
        } while (mModelNum > (u32)i);
    }
}

bool EnemyParts::addBody(Collider* body)
{
    if (body) {
        u8 bodyNum = mBodyNum;
        if (bodyNum < 7) {
            if (bodyNum != 0) {
                s32 v = bodyNum & 1;
                for (s32 i = 0; (u32)v > (u32)i; i++) {
                    if (mBodies[i] == body) return true;
                }
                if ((u32)v < bodyNum) {
                    do {
                        if (mBodies[v] == body || mBodies[v + 1] == body) return true;
                        v += 2;
                    } while (bodyNum > (u32)v);
                }
            }
            mBodies[bodyNum] = body;
            mBodyNum++;
            return true;
        }
    }
    return false;
}

void EnemyJewelRock::exitInterval(s32 next)
{
    mEnemyFlags |= 1;
    mParts.showModels(true);
    mMasks[0]->mModel->setVisible(true);
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
}

void EnemyParts::enableAttacks(u8 isEnabled)
{
    s32 i = 0;
    if (mAttackNum != 0) {
        do {
            s32 v = (s32)((u8*)this + i * 4);
            i++;
            field<u8>(field<s32>(v, 0x70), 0x61) = isEnabled;
        } while (mAttackNum > (u32)i);
    }
}

void EnemyParts::clearIceColor()
{
    for (s32 i = 0; mModelNum > (u32)i; i++) {
        ActorModel* model = mModels[i].mModel;
        if (model) {
            s32 v = model->mFlags | 0x4000;
            model->mFlags = v;
            model->mFlags = v & ~0x80000;
        }
    }
}

void EnemyBase::clearIceColor()
{
    mStatus &= ~0x200000;
    for (s32 i = 0; mParts.mModelNum > (u32)i; i++) {
        ActorModel* model = mParts.mModels[i].mModel;
        if (model) {
            s32 v = model->mFlags | 0x4000;
            model->mFlags = v;
            model->mFlags = v & ~0x80000;
        }
    }
    mStatus &= ~0x200000;
    mParts.clearColor(0);
}

void EnemyParts::clearColor(s32 isPulse)
{
    ActorModel* model;
    for (s32 i = 0; mModelNum > (u32)i; i++) {
        EnemyPart* enemyPart = &mModels[i];
        if (isPulse != 0) {
            if ((enemyPart->mFlags & 8) == 0) goto L18;
        } else if ((enemyPart->mFlags & 2) == 0 && (enemyPart->mFlags & 8) == 0) {
            goto L18;
        }
        model = enemyPart->mModel;
        if (model) {
            s32 v = model->mFlags | 0x4000;
            model->mFlags = v;
            model->mFlags = v & ~0x10000;
        }
    L18:;
    }
}

void EnemyBase::setIceColor()
{
    s32 color4u8[1];
    u8* iceColor0 = getIceColor0((s32)this);
    mStatus |= 0x200000;
    u8 iceColor02 = iceColor0[2];
    u8 iceColor03 = iceColor0[1];
    u8 iceColor04 = *iceColor0;
    ((sead::Color4u8*)color4u8)->r = iceColor0[3];
    ((sead::Color4u8*)color4u8)->g = iceColor02;
    ((sead::Color4u8*)color4u8)->b = iceColor03;
    ((sead::Color4u8*)color4u8)->a = iceColor04;
    u8 modelNum = mParts.mModelNum;
    for (s32 i = 0; modelNum > (u32)i; i++) {
        ActorModel* model = mParts.mModels[i].mModel;
        if (model) {
            model->mFlags |= 0x80000;
            for (s32 j = 0; model->mMaterialStates->mNum > j; j++) {
                model->setMaterialColor(j, 0, ((sead::Color4u8*)color4u8));
            }
        }
        modelNum = mParts.mModelNum;
    }
    u8* p = getIceColor(modelNum);
    mStatus |= 0x200000;
    mParts.setColor((S_004FD348*)p, 0);
}

void EnemyParts::setColor(S_004FD348* color, s32 isPulse)
{
    s32 color4u8[1];
    ActorModel* model;
    u8 v = color->unk2;
    u8 v2 = color->unk1;
    u8 v3 = color->unk0;
    ((sead::Color4u8*)color4u8)->r = color->unk3;
    ((sead::Color4u8*)color4u8)->g = v;
    ((sead::Color4u8*)color4u8)->b = v2;
    ((sead::Color4u8*)color4u8)->a = v3;
    for (s32 i = 0; mModelNum > (u32)i; i++) {
        EnemyPart* enemyPart = &mModels[i];
        if (isPulse != 0) {
            if ((enemyPart->mFlags & 8) == 0) goto L2E;
        } else if ((enemyPart->mFlags & 2) == 0 && (enemyPart->mFlags & 8) == 0) {
            goto L2E;
        }
        model = enemyPart->mModel;
        if (model) {
            model->mFlags |= 0x10000;
            for (s32 j = 0; model->mMaterialStates->mNum > j; j++) {
                model->setMaterialColor(j, 1, ((sead::Color4u8*)color4u8));
            }
        }
    L2E:;
    }
}

EnemyPart::EnemyPart()
{
    mModel = NULL;
    mFlags = 0xB;
    mAlpha = 1.0f;
}

bool EnemyBase::kill(s32 dropsItem, u8 deathKind)
{
    s32 v;
    if ((mEnemyFlags & 0x100000) == 0) {
        v = 0;
    } else {
        mDeathKind = deathKind;
        die(1, dropsItem, 0);
        v = 1;
    }
    return v;
}

static void addShadow(EnemyParts* parts, Shadow* shadow)
{
    if (parts->mShadowNum >= 7) return;
    for (s32 i = 0; i < parts->mShadowNum; i++) {
        if (parts->mShadows[i] == shadow) return;
    }
    parts->mShadows[parts->mShadowNum] = shadow;
    parts->mShadowNum++;
}

EnemyBase::EnemyBase(ActorParam* param, EnemyParam* enemyParam)
    : Actor(param), mModel(NULL), mAnim(NULL), mAnimTime(0), mMaterialAnim(NULL), mShadow(NULL), mAttack(new Collider()), mAttackShape(NULL), mAttack2(NULL),
      mAttack2Shape(NULL), mBodyShape(NULL), mBody2Shape(NULL), mGuardContact(new GuardContact()), mHit(new HitInfo()), mHitCallback(&mHitDelegate),
      mHitFilter(&mHitFilterDelegate), mPushFilter(&mPushFilterDelegate), mAttackOffset(sead::Vector3f::zero), mAttackSize(sead::Vector3f::ones),
      mBodyOffset(sead::Vector3f::zero), mBodySize(sead::Vector3f::ones), mAttack2Offset(sead::Vector3f::zero), mAttack2Size(sead::Vector3f::ones),
      mBody2Offset(sead::Vector3f::zero), mBody2Size(sead::Vector3f::ones), mBody2HitAttr(NULL), mCheckedHitAttr(NULL), mCheckedBody(0), mHitBody(0),
      mCollisionOffset(sead::Vector3f::zero), mCollisionRadius(1.0f), mCurrentCollisionRadius(1.0f), mPushRate(1.0f),
      mUncorrectedPosition(sead::Vector3f::zero), mDeathKind(8), mResource(NULL), mModelScale(sead::Vector3f::ones), mScale(1.0f), mCurrentScale(1.0f),
      mShadowScale(1.0f), mAngleSpeed(0), mPitch(0), mPitchSpeed(0), mLife(4), mLifeMax(4), mPrevLife(4), mLifeBeforeFall(4),
      mReaction(new EnemyReaction(this)), mGuardDelegate(NULL, NULL), mHitDelegate(NULL, NULL),
      mHitFilterDelegate(NULL, NULL), mPushFilterDelegate(NULL, NULL), mCollisionDelegate(NULL, NULL), mSinkOffset(0.0f), mTargetSinkOffset(0.0f), mBodyMask(0x1F08), mPushMask(0x36), mCodeMask(0xDDF),
      mWallNormal(sead::Vector3f::zero), mEnemyFlags(0x1F390003), mStatus(0x3000), mPrevStatus(0x3000), mDefaultAnimBlend(10), mAnimBlend(10),
      mWasCollisionSmall(false), mIsCollisionSmall(false), mExtraSphereMask(0), mSandPillarFrames(0), mSandPillarPosition(sead::Vector3f::zero),
      mHasNormalColor(1), mStunAnim(-1), mStunSwing(-1), mFloatsWhileStunned(false), mDropItem(-1), mFaintFrames(90), mFaintFramesLeft(0),
      mCutInvincibleFrames(-1), mStabInvincibleFrames(-1), mEffectHeight(1.2f), mHookShotId(0), mPullingHookShotId(0), mAttackerId(0),
      mPushVelocity(sead::Vector3f::zero), mMoveKind(0), mOwnUpdateCollision(NULL), mOwnUpdateModel(NULL), mOwnModelPosition(NULL), mOwnBodyShape(NULL),
      mOwnBody2Shape(NULL), mOwnAttackShape(NULL), mOwnAttack2Shape(NULL), mOwnPlayAnim(NULL), mAfterAnim(NULL), mNormalColor(0xFFFFFFFF),
      mIsColorDirty(false), mKeepsCameraFocus(false), mIsAnimStarted(false), mStunPosition(sead::Vector3f::zero), mPotionDamage(0),
      mItemPosition(sead::Vector3f::zero), mIsBoss(false), mIsCheckingExtraSpheres(false), mIsInitialized(false), mLookDistanceSq(0.0f), mLookKind(2),
      mFlashAlpha(getFlashColor(0)->a), mIgnoresSameKind(false), mStaysStunned(false), mDropHeight(0.0f), mHasDeathEffect(true), mPulseKind(0),
      mCurrentPulseKind(0), mIsPulsing(false), mPulseBaseColor(0x80808080), mPulseColor(sDefaultPulseColor.unk0), mPulseRiseFrames(10), mPulseFallFrames(20),
      mPulsePauseFrames(40), mFastPulseRiseFrames(10), mFastPulseFallFrames(15), mFastPulsePauseFrames(5), unk882(0), mBreakMaterial(0), mIceReaction(0),
      mIsBeeTarget(true), mReactionNum(0), mDieModelHeight(0.0f), mIsDying(false), mFallChecksAround(false), unk89E(false), unk89F(false), mLastShockWaveId(0),
      mLastTornadoId(0), mMovement(sead::Vector3f::zero), mIsCheckingMainSphere(false), mIsInDungeonGanon(false), mIsOutsideDungeons(false),
      mIsItemUsedByPlayer(true), mIsInDungeonHera(false)
{
    mShadowOffset.x = 0.0f;
    mShadowOffset.y = 0.0f;
    mShadowOffset.z = 0.0f;
    mModelOffset.x = 0.0f;
    mModelOffset.y = 0.0f;
    mModelOffset.z = 0.0f;
    mJointModels.mOffset = 40;
    unk3CC = 1;

    for (s32 i = 0; i < 7; i++) {
        mParts.mModels[i].mModel = NULL;
        mParts.mModels[i].mFlags = 0xB;
        mParts.mModels[i].mAlpha = 1.0f;
        mParts.mShadows[i] = NULL;
        mParts.mAttacks[i] = NULL;
        mParts.mBodies[i] = NULL;
    }

    if ((enemyParam->mFlags & 1) == 0) {
        s32 resourceIndex = enemyParam->mResourceIndex;
        ModelResource* resource = mProfile->mModelResources[enemyParam->mModelIndex];
        if (resourceIndex < 0) resourceIndex = resource->findModelIndex(enemyParam->mResourceName);
        s32 partFlags = enemyParam->mPartFlags;
        mResource = mProfile->mModelResources[enemyParam->mModelIndex];
        mModel = Actor::createModel(enemyParam->mModelFlags | 1, enemyParam->mModelIndex, resourceIndex, true, 0, 0);
        u8 flags = partFlags | 4;
        mParts.addModel(mModel, &flags, -1.0f);
        mEnemyFlags |= 0x400;
    }
    if ((enemyParam->mFlags & 2) == 0) createShapes(&enemyParam->mShapes);

    typedef bool (EnemyBase::*ContactFunction)(ContactInfo*);
    mCollisionDelegate.mOwner = this;
    (ContactFunction&)mCollisionDelegate.mFunction = &EnemyBase::onCollide;
    mContactDelegate = (ContactDelegate*)&mCollisionDelegate;

    if ((enemyParam->mFlags & 4) == 0 && mProfile && mProfile->mShapeTable.hasShadow(0) && mProfile->mShapeTable.getShadow(0)) {
        mShadow = createShadow(0);
        if (mShadow) addShadow(&mParts, mShadow);
    }
    if (mDefaultHitAttr) {
        mLifeMax = mDefaultHitAttr->mLife;
        mLife = mDefaultHitAttr->mLife;
    }
    if (sStageMgr) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_DungeonGanon) {
            mIsInDungeonGanon = true;
        } else if (course == cCourse_DungeonHera) {
            mIsInDungeonHera = true;
        }
    }
}

bool EnemyBase::isOnGround()
{
    return Actor::isOnGround();
}

bool EnemyBase::isInOwnRoom(s32* room)
{
    s32 v;
    if (mRoom >= 0) {
        s32 roomAt = sMapMgr->getRoomAt(&mPosition);
        if (roomAt >= 0) {
            if (room) *room = roomAt;
            if (mRoom != roomAt) {
                v = 0;
                return v;
            }
        }
    }
    v = 1;
    return v;
}

bool EnemyBase::isPlayerInHeight(f32 offset)
{
    f32 x = sPlayerMgr->mPlayerPosition->y - (mPosition.y + offset);
    return mMinHeightDiff < x && mMaxHeightDiff > x ? 1 : 0;
}

bool EnemyBase::isInHeight(f32 height, f32 offset)
{
    f32 x = height - (mPosition.y + offset);
    return mMinHeightDiff < x && mMaxHeightDiff > x ? 1 : 0;
}

bool EnemyReaction::isStunned()
{
    return mStunTimer.mTime < mStunTimer.mDuration ? 1 : 0;
}

bool EnemyReaction::getStunSwing(s32* size, s32* angle)
{
    s32 v;
    if (mStunTimer.mTime >= mStunTimer.mDuration) {
        v = 0;
    } else {
        *size = mStunSwingSize;
        *angle = mStunSwingAngle;
        v = 1;
    }
    return v;
}

bool EnemyReaction::canStart(EnemyReactionKind reaction)
{
    if ((u32)reaction < 0x21) {
        s32 state = (u8)mStateMachine.mState;
        if (state == 0 || ((u8)state < 0x15 && (reaction != cRT_AttackBack || (u8)state <= 3))) return true;
    }
    return false;
}

bool EnemyReaction::canReact()
{
    return (u32)(mFlags & 2) >> 1;
}

bool GuardContact::accepts(ContactInfo* contact)
{
    return (mIgnoredLayers & lsl(1, contact->mAttribute & 0x1F)) != 0 ? 0 : 1;
}

f32 MapMgr::getRoomHeightDiff(s32 room, s32 otherRoom)
{
    MapRooms* rooms = mRooms;
    return !rooms ? 0.0f : rooms->mRooms[room].mCenter.y - rooms->mRooms[otherRoom].mCenter.y;
}

bool EnemyBase::isFrozen()
{
    return (u32)(mStatus & 0x200000) >> 0x15;
}

// The blow goes the way the enemy looks, give or take some degrees (0 stands for 70).
bool EnemyDamage::isFromBehind(s32 degrees)
{
    s32 b10;
    s32 v2;
    s32 v12;
    f32 x = mDirection.x;
    f32 z = mDirection.z;
    s32 v = degrees;
    if (x != 0.0f || z != 0.0f) {
        if (z == 0.0f && x == 0.0f) {
            v2 = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    v2 = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    v2 = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                v2 = atanTable(-z / x) + 0x40000000;
            } else {
                v2 = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                v2 = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                v2 = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            v2 = 0x40000000 - atanTable(z / x);
        } else {
            v2 = atanTable(x / z);
        }
        s32 v11 = v2 - mAngle;
        if (v == 0) v = 0x46;
        b10 = v11;
        if ((u32)absAngle(&b10) <= (u32)(v * 0x5B05B << 5)) {
            v12 = 1;
            return v12;
        }
    }
    v12 = 0;
    return v12;
}

sead::Vector3f* EnemyDamage::getPosition()
{
    f32 x;
    if ((data_0070A588 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A588) != 0) {
    }
    data_007368C8 = bits(mPosition.x);
    data_007368CC = bits(mPosition.y);
    data_007368D0 = bits(mPosition.z);
    data_007368CC = bits(mEffectHeight);
    return (sead::Vector3f*)&data_007368C8;
}

f32 EnemyBase::getLifeRate()
{
    f32 x = 0.0f;
    s16 life = mLife;
    if (life > 0) {
        s16 lifeMax = mLifeMax;
        if (lifeMax > 0) x = (f32)life / (f32)lifeMax;
    }
    return x;
}

bool EnemyBase::wasFrozen()
{
    return (u32)(mPrevStatus & 0x200000) >> 0x15;
}

bool EnemyBase::isModelVisible()
{
    ActorModel* model = mModel;
    if (model) model = (ActorModel*)model->mIsVisible;
    return (s32)model;
}

f32 EnemyBase::getAttackRate(bool isFirst)
{
    return 1.0f;
}

s32 EnemyBase::getLifeMax()
{
    return mLifeMax;
}

bool EnemyBase::checkChance(s32 percent)
{
    s32 v;
    if (sPadMgr->mRandom.getU32(0x64) < (u32)percent) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void EnemyBase::applyAttackRate(Collider* attack)
{
    if (mIsInitialized && attack) {
        s32 damage = attack->mAttr.mDamage;
        f32 attackRate3 = getAttackRate(mAttack == attack ? 1 : 0);
        if (attackRate3 != 0.0f) {
            if (bits(attackRate3) == 0x3F800000) goto L22;
            if (damage != 0) {
                s32 v = toInt((f32)(u32)damage * attackRate3) << 16;
                damage = (u32)v >> 16;
                if (damage != 0) goto L22;
                damage = 1;
                goto L22;
            }
        }
        damage = 0;
    L22:;
        attack->mAttr.mDamage = damage;
    }
}

f32 EnemyBase::getEffectHeight(s32 attackKind)
{
    f32 y;
    f32 effectHeight = mEffectHeight;
    if (attackKind != 0xC) {
        if (attackKind > 0xC) {
            if (attackKind == 0xD || attackKind == 0xE || attackKind == 0x1F) goto L10;
        } else if (attackKind == 5 || attackKind == 8 || attackKind == 9) {
            goto L10;
        }
        y = mPosition.y;
        return y + effectHeight;
    }
L10:;
    y = sPlayerMgr->mPlayerPosition->y;
    return y + effectHeight;
}

sead::Random* getRandom()
{
    return &sPadMgr->mRandom;
}

f32 func_0058A7E8(s32 a0, s32 a1, s32 a2)
{
    return field<f32>(a2, 0xC);
}

s32* EnemyBase::getHitBodyFlags()
{
    s32* p;
    if (mHitBody == 0) {
        CollisionShape* bodyShape = mBodyShape;
        if (bodyShape) return &bodyShape->mFlags;
    }
    CollisionShape* body2Shape = mBody2Shape;
    if (body2Shape) {
        p = &body2Shape->mFlags;
    } else {
        p = (s32*)C_0070A57C::getRuntimeTypeInfoStatic();
        *p = 0;
    }
    return p;
}

bool EnemyBase::isMaterialAnimEnd()
{
    Animator* materialAnim = mMaterialAnim;
    if (materialAnim) {
        AnimTrack* tracks = materialAnim->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (tracks->mFrame <= 0.0f) return true;
            } else if (tracks->mFrame == tracks->mEndFrame) {
                return true;
            }
        }
        return false;
    }
    return true;
}

bool EnemyBase::isAnimEnd()
{
    Animator* anim = mAnim;
    if (anim) {
        AnimTrack* tracks = anim->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (tracks->mFrame <= 0.0f) return true;
            } else if (tracks->mFrame == tracks->mEndFrame) {
                return true;
            }
        }
        return false;
    }
    return true;
}

bool EnemyBase::isHitBodyPlain()
{
    CollisionShape* bodyShape;
    if (mHitBody == 0) {
        bodyShape = mBodyShape;
        if (!bodyShape) return true;
    } else {
        bodyShape = mBody2Shape;
        if (!bodyShape) return true;
    }
    s32 v = bodyShape->mAttribute & 0x7E0;
    if ((s32)((u32)v >> 5) != 0) return false;
    return true;
}

f32 EnemyBase::getMaterialAnimFrame()
{
    Animator* materialAnim = mMaterialAnim;
    return !materialAnim ? 0.0f : materialAnim->mTracks->mFrame;
}

f32 EnemyBase::getAnimFrame()
{
    Animator* anim = mAnim;
    return !anim ? 0.0f : anim->mTracks->mFrame;
}

f32 EnemyBase::getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames)
{
    return 1.0f;
}

s32 EnemyBase::getAnim()
{
    Animator* anim = mAnim;
    if (anim) anim = (Animator*)anim->mTracks->mAnim;
    return (s32)anim;
}

f32 EnemyBase::getMaterialAnimFrameMax()
{
    Animator* materialAnim = mMaterialAnim;
    return !materialAnim ? 0.0f : materialAnim->mTracks->mEndFrame;
}

f32 EnemyBase::getAnimFrameMax()
{
    Animator* anim = mAnim;
    return !anim ? 0.0f : anim->mTracks->mEndFrame;
}

// The animation came past the frame since the last update.
bool EnemyBase::isAnimFrame(f32 frame)
{
    Animator* anim = mAnim;
    if (anim) {
        f32* p = &anim->mTracks->mFrame;
        f32 p2 = *p;
        f32 p3 = p[1];
        f32 p4 = p[3];
        if (!(p3 <= p2)) {
            if (!(p4 <= p3)) {
                if ((frame > p3 && frame <= p4) || (frame >= 0.0f && frame <= p2)) return true;
            } else if (frame >= 0.0f && frame <= p2) {
                return true;
            }
        } else if (p3 < frame && p2 >= frame) {
            return true;
        }
        return false;
    }
    return true;
}

bool EnemyBase::isInView(f32 margin)
{
    sead::Vector3f vector;
    f32 collisionRadius = mCollisionRadius;
    f32 x = mPosition.x;
    if (!(margin > 0.0f)) margin = -margin;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    vector.x = x;
    vector.y = y + (collisionRadius + margin);
    vector.z = z;
    return isSphereInView(sWorldRenderer, &vector, collisionRadius + margin);
}

u8* EnemyParts::getColor(s32 index)
{
    ActorModel* model;
    if ((data_0070A594 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A594) != 0) {
        data_0070A599 = 128;
        data_0070A59A = 128;
        data_0070A598 = 128;
        data_0070A59B = 128;
    }
    u8 modelNum = mModelNum;
    s32 i = 0;
    if (modelNum != 0) {
        for (;;) {
            model = mModels[i].mModel;
            if (model && model->mMaterialStates->mNum > 0) break;
            i++;
            if (modelNum <= (u32)i) goto L31;
        }
        u32* constantColor = model->getConstantColor(0, index);
        data_0070A59B = field<u8>(constantColor, 0x0);
        data_0070A59A = field<u8>(constantColor, 0x1);
        data_0070A599 = field<u8>(constantColor, 0x2);
        data_0070A598 = field<u8>(constantColor, 0x3);
        return (u8*)&data_0070A598;
    }
L31:;
    data_0070A598 = 128;
    data_0070A599 = 128;
    data_0070A59A = 128;
    data_0070A59B = 128;
    return (u8*)&data_0070A598;
}
