#include "Actor/Boss/MediumGanonSummonArray.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/EnemyMediumGanonCameraDelegate.hpp"
#include "Actor/Boss/EnemyMediumGanonJointCallback.hpp"
#include "Actor/Boss/EnemyMediumGanonShadow.hpp"
#include "Actor/Boss/MediumGanonBallRally.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcHilda.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/CastToFlatLightArrow.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00709C78_8.hpp"
#include "Actor/TridentAttack.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/Emitter.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Interpolation.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "Types.hpp"

extern s32 data_006981CC;
extern s32 data_006981D0;
extern s32 data_006981D4;
extern s32 data_006981D8;
extern s32 data_006981DC;
extern s32 data_006981E0;
extern s32 data_006981E4;
extern s32 data_006981E8;
extern s32 sMediumGanonAttackWeights[3];
extern s32 sMediumGanonWarpToPlayerWeights[3];
extern s32 sMediumGanonWarpAwayWeights[3];
extern s32 sMediumGanonWarpAwayDarkWeights[3];
extern s32 sMediumGanonGuardChances[3];
extern f32 sMediumGanonWarpCorners[8];
extern u8 data_00698260[];
extern u8 data_0069826C[];
extern u8 data_00698278[];
extern f32 sMediumGanonWallJumpRunSpeed;
extern f32 sMediumGanonWallJumpSpeed;
extern f32 sMediumGanonWallJumpGravity;
extern f32 sMediumGanonWallJumpAnimSpeed;
extern u8 data_00726BC4[];

void MainCamera::setVsGanonAddDistance(f32 distance)
{
    mStack->setVsGanonAddDistance(distance);
}

void CameraStack::setVsGanonAddDistance(f32 distance)
{
    CameraController* top = mTop;
    top->setVsGanonAddDistance(0.0f);
}

void MainCamera::setGanonPosition(sead::Vector3f* position)
{
    mStack->setGanonPosition(position);
}

void killMediumFires()
{
    sActorMgr->mTable.forEach((void*)&killMediumFire, NULL);
}

void PlayerMgr::setWallInSide(u8 side)
{
    mStateMgr->setWallInSide(side);
}

bool EnemyMediumGanon::onBodyHit(ContactInfo* contact)
{
    s32 v2 = onHit(contact);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (otherAttr && actor) actor->getActorId();
    return v2;
}

void EnemyMediumGanon::onBallHit(s32 index)
{
    changeAnim(0x1F, -1, 0);
    mIsHitByBall[index] = true;
}

void EnemyMediumGanon::executeGuard()
{
    sead::Vector3f target;
    s32 nextState;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    turnTo(&target, 0x2222222, 0.2f);
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        Actor::getPlayerPosition();
        if (mIsSecondBattle == 1) {
            nextState = mPhase == 2 ? 0x11 : 0xE;
            goto L21;
        }
        nextState = chooseAction(4);
        if (nextState != 0x23) goto L21;
    }
    if (!mIsDodging) return;
    nextState = chooseWarpState();
L21:;
    mStateMachine.change(nextState);
}

// Of the two points 5.5 from itself and 3.75 from where the player will be in 40 frames, the one farther away.
bool EnemyMediumGanon::getWarpToPlayerPosition(sead::Vector3f* out)
{
    s32 b98[28];
    f32 outX;
    f32 outY;
    f32 outZ;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 x = bits(playerPosition->x);
    s32 y = bits(playerPosition->y);
    field<s32>(b98, 0x5C) = bits(playerPosition->z);
    field<s32>(b98, 0x54) = x;
    field<s32>(b98, 0x58) = y;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) {
        field<f32>(b98, 0x0) = 0.0f;
        field<f32>(b98, 0x4) = 0.0f;
        field<f32>(b98, 0x8) = 0.0f;
    } else {
        sead::Vector3f* playerVelocity = sPlayerMgr2->mPlayerVelocity;
        field<s32>(b98, 0x0) = bits(playerVelocity->x);
        field<s32>(b98, 0x4) = bits(playerVelocity->y);
        field<s32>(b98, 0x8) = bits(playerVelocity->z);
        field<f32>(b98, 0x4) = 0.0f;
    }
    ((sead::Vector3f*)((s32)b98 + 0x54))->setMulAdd(40.0f, *(sead::Vector3f*)b98, *(sead::Vector3f*)((s32)b98 + 0x54));
    copy<3>((void*)((s32)b98 + 0x18), &mVisiblePosition);
    copy<3>((void*)((s32)b98 + 0x24), &mPosition);
    copy<3>((void*)((s32)b98 + 0x44), (void*)&sead::Vector3f::zero);
    ((sead::Vector3f*)((s32)b98 + 8))->setSub(*(sead::Vector3f*)((s32)b98 + 0x54), *(sead::Vector3f*)((s32)b98 + 0x18));
    field<f32>(b98, 0xC) = 0.0f;
    f32 x9 = field<f32>(b98, 0x8);
    f32 x10 = field<f32>(b98, 0x10);
    f32 distance = ((sead::Vector3f*)((s32)b98 + 8))->normalize();
    if (distance > 1.1920929e-7f) {
        copy<3>((void*)((s32)b98 + 0x60), (void*)((s32)b98 + 8));
        copy<3>((void*)((s32)b98 + 0x30), (void*)&sead::Vector3f::zero);
        f32 alongDistance = (16.1875f + (x9 * x9 + 0.0f * 0.0f + x10 * x10)) * 0.5f / distance;
        setLength((sead::Vector3f*)((s32)b98 + 0x60), alongDistance);
        f32 sideSquare = 30.25f - alongDistance * alongDistance;
        f32 x21 = field<f32>(b98, 0x10);
        f32 x22 = -field<f32>(b98, 0x8);
        if (sideSquare >= 0.0f) {
            field<f32>(b98, 0x30) = x21;
            field<f32>(b98, 0x34) = 0.0f;
            field<f32>(b98, 0x38) = x22;
            ((sead::Vector3f*)((s32)b98 + 0x30))->setMul(*(sead::Vector3f*)((s32)b98 + 0x30), __builtin_sqrtf(sideSquare));
        }
        copy<3>((void*)((s32)b98 + 0x24), (void*)((s32)b98 + 0x60));
        ((sead::Vector3f*)((s32)b98 + 0x24))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x24), *(sead::Vector3f*)((s32)b98 + 0x18));
        copy<3>((void*)((s32)b98 + 0x44), (void*)((s32)b98 + 0x30));
        copy<3>(b98, (void*)((s32)b98 + 0x24));
        copy<3>((void*)((s32)b98 + 0xC), (void*)((s32)b98 + 0x24));
        ((sead::Vector3f*)b98)->setAdd(*(sead::Vector3f*)b98, *(sead::Vector3f*)((s32)b98 + 0x44));
        ((sead::Vector3f*)((s32)b98 + 0xC))->setSub(*(sead::Vector3f*)((s32)b98 + 0xC), *(sead::Vector3f*)((s32)b98 + 0x44));
        ((sead::Vector3f*)((s32)b98 + 0x34))->setSub(*(sead::Vector3f*)b98, *(sead::Vector3f*)((s32)b98 + 0x54));
        field<f32>(b98, 0x38) = 0.0f;
        f32 x42 = field<f32>(b98, 0x34);
        f32 x43 = field<f32>(b98, 0x3C);
        if (__builtin_sqrtf(x42 * x42 + x43 * x43) < 3.75f) {
            setLength((sead::Vector3f*)((s32)b98 + 0x34), 3.75f);
            ((sead::Vector3f*)b98)->setAdd(*(sead::Vector3f*)((s32)b98 + 0x34), *(sead::Vector3f*)((s32)b98 + 0x54));
        }
        clampToCircle((sead::Vector3f*)b98, &mWallRing.mCenter, 6.0f);
        ((sead::Vector3f*)((s32)b98 + 0x38))->setSub(*(sead::Vector3f*)((s32)b98 + 0xC), *(sead::Vector3f*)((s32)b98 + 0x54));
        field<f32>(b98, 0x3C) = 0.0f;
        f32 x60 = field<f32>(b98, 0x38);
        f32 x61 = field<f32>(b98, 0x40);
        if (__builtin_sqrtf(x60 * x60 + x61 * x61) < 3.75f) {
            setLength((sead::Vector3f*)((s32)b98 + 0x38), 3.75f);
            ((sead::Vector3f*)((s32)b98 + 0xC))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x38), *(sead::Vector3f*)((s32)b98 + 0x54));
        }
        clampToCircle((sead::Vector3f*)((s32)b98 + 0xC), &mWallRing.mCenter, 6.0f);
        f32 x74 = field<f32>(b98, 0x18);
        f32 x75 = field<f32>(b98, 0x20);
        f32 x76 = field<f32>(b98, 0x0) - x74;
        f32 x77 = field<f32>(b98, 0x14);
        f32 x78 = field<f32>(b98, 0x8) - x75;
        f32 x79 = field<f32>(b98, 0xC) - x74;
        if (x76 * x76 + x78 * x78 > x79 * x79 + (x77 - x75) * (x77 - x75)) {
            outX = field<f32>(b98, 0x0);
            outY = field<f32>(b98, 0x4);
            outZ = field<f32>(b98, 0x8);
        } else {
            outZ = x77;
            outX = field<f32>(b98, 0xC);
            outY = field<f32>(b98, 0x10);
        }
        out->x = outX;
        out->y = outY;
        out->z = outZ;
    }
    return true;
}

bool EnemyMediumGanon::filterBodyHit(ContactInfo* contact)
{
    s32 guardChances[4];
    PlayerMgr* sPlayerMgr2;
    f32 lifeRate_;
    u32 random;
    s8 state;
    Actor* trident;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjMediumThunder || actorId == cActorId_ObjMediumFire || actorId == cActorId_ObjMediumGanonFireObj) return false;
        if (actorId == cActorId_ObjMediumGanonBall) return filterHit(contact);
        if (actorId == cActorId_ObjFlatLightArrow) return false;
    }
    if (!otherAttr) return filterHit(contact);
    s32 lifeLevel = 1;
    HitKind hitKind = otherAttr->mHitKind;
    if (!mIsSecondBattle) {
        switch (hitKind) {
        case cHitKind_Object: case cHitKind_Fire: case cHitKind_Ice: case cHitKind_Rod: case cHitKind_Arrow: case cHitKind_Bomb: case cHitKind_Bomber:
            state = mStateMachine.mState;
            if (state != 2 && state != 3) return filterHit(contact);
            break;
        case cHitKind_Sword:
            trident = sActorMgr->mTable.findById(mTridentId);
            if (trident && (u32)field<s32>(trident, 0x4DC) > (u32)field<s32>(trident, 0x4D8)) return false;
            if (getAnim() != 0x16 || !isInFront(Actor::getPlayerPosition(), 4.0f) || mGuardCheckTimer.mDuration > mGuardCheckTimer.mTime) return filterHit(contact);
            sPlayerMgr2 = sPlayerMgr;
            if (!sPlayerMgr2 || !sPlayerMgr2->isCutting()) return filterHit(contact);
            lifeRate_ = getLifeRate();
            if (lifeRate_ > 0.8f) {
                lifeLevel = 0;
            } else if (lifeRate_ <= 0.5f) {
                lifeLevel = 2;
            }
            random = sPadMgr->mRandom.getU32(0x64);
            copy<3>(guardChances, (void*)sMediumGanonGuardChances);
            if ((s32)random < guardChances[lifeLevel]) {
                mStateMachine.change(cState_Guard);
                return filterHit(contact);
            }
            mGuardCheckTimer.mDuration = 0xC;
            mGuardCheckTimer.mRate = 0.083333336f;
            mGuardCheckTimer.mTime = 0;
            return filterHit(contact);
        case cHitKind_Shield: case cHitKind_SwordBeam: case cHitKind_Hammer: case cHitKind_HookShot: case cHitKind_Boomerang: case cHitKind_Tornado: case cHitKind_ShockWave: case cHitKind_Lantern: case cHitKind_Net: default:
            return filterHit(contact);
        }
    } else {
        if (hitKind != cHitKind_Fire && hitKind != cHitKind_Ice && hitKind != cHitKind_Rod && hitKind != cHitKind_Bomber) return filterHit(contact);
        s8 state2 = mStateMachine.mState;
        if (state2 != 0xE && state2 != 0xF && state2 != 16 && state2 != 0x11 && state2 != 0x12) return filterHit(contact);
    }
    mIsDodging = lifeLevel;
    return false;
}

void EnemyMediumGanon::executeToWall()
{
    sead::Vector3f target2;
    sead::Vector3f offset;
    sead::Vector3f target;
    f32 x;
    mEvent.update();
    sead::Vector3f* wallCenter_ = mWallRing.getWallCenter(mWall);
    sead::Vector3f* wallNormal = mWallRing.getNormal(mWall);
    s32 wallAngle = mWallRing.getAngle(mWall);
    target.setMul(*wallNormal, 3.5f);
    offset = target;
    target2.setAdd(*wallCenter_, offset);
    f32 targetX = target2.x;
    f32 targetZ = target2.z;
    if (mStep == 0) {
        u32 time = mStateTimer.mTime;
        u32 duration = mStateTimer.mDuration;
        if (time < duration) {
            s32* p = (s32*)duration;
            s32 v4 = 0;
            s32* p2 = (s32*)((s32)time + 1);
            if ((u32)(s32)p != (u32)v4) {
                p = p2;
                v4 = 0;
            }
            s32 framesLeft = duration - (s32)p2;
            mStateTimer.mTime = (s32)p2;
            f32 timeRate = (u32)(s32)p == (u32)v4 ? 0.0f : ((u32)duration <= (u32)(s32)p2 ? 1.0f : (f32)(u32)(s32)p2 * mStateTimer.mRate);
            if (framesLeft != 0) {
                p2 = &mAngle;
                approachIn(p2, wallAngle, framesLeft);
                f32 moveRate = hermite(0.0f, 1.0f, 1.0f, 0.0f, timeRate);
                f32 startX = mWallMoveStart.x;
                mPosition.x = startX + (targetX - startX) * moveRate;
                f32 startZ = mWallMoveStart.z;
                mPosition.z = startZ + (targetZ - startZ) * moveRate;
            }
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            return;
        }
        mVelocity.y = 0.05f;
        mStateTimer.mDuration = 0x19;
        mStateTimer.mRate = 0.04f;
        mStateTimer.mTime = 0;
        mWallMoveStart = mPosition;
        mStep = 1;
    }
    s32 anim_ = getAnim();
    if (anim_ == 0x1F) {
        f32 gravity = mGravity;
        mGravity = gravity + (0.05f - gravity) * 0.05f;
        u32 time2 = mStateTimer.mTime;
        u32 duration2 = mStateTimer.mDuration;
        if (time2 < duration2) {
            time2 = (s32)time2 + 1;
            mStateTimer.mTime = time2;
        }
        u32 v8 = duration2;
        s32 v9 = 0;
        if ((s32)v8 != v9) {
            v8 = time2;
            v9 = 0;
        }
        s32 framesLeft2 = duration2 - time2;
        f32 timeRate2 = (s32)v8 == v9 ? 0.0f : (duration2 <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate);
        if (framesLeft2 != 0) {
            approachIn(&mAngle, wallAngle, framesLeft2);
            f32 moveRate2 = hermite(0.0f, 1.0f, 1.0f, 0.0f, timeRate2);
            f32 startX2 = mWallMoveStart.x;
            mPosition.x = startX2 + (targetX - startX2) * moveRate2;
            f32 z3 = mWallMoveStart.z;
            mPosition.z = z3 + (targetZ - z3) * moveRate2;
        }
        bool isLanded = isOnGround();
        if (!isLanded) {
            anim_ = isAnimEnd();
            if (anim_ == 0) return;
        }
        playAnim(32, -1, 0);
        startQuake(0x19, 0.08f, 100.0f);
        return;
    }
    if (anim_ == 32) {
        u32 time3 = mStateTimer.mTime;
        u32 duration3 = mStateTimer.mDuration;
        if (time3 < duration3) {
            time3 = (s32)time3 + 1;
            mStateTimer.mTime = time3;
        }
        u32 v18 = duration3;
        s32 v19 = 0;
        if ((s32)v18 != v19) {
            v18 = time3;
            v19 = 0;
        }
        s32 framesLeft3 = duration3 - time3;
        f32 timeRate3 = (s32)v18 == v19 ? 0.0f : (duration3 <= time3 ? 1.0f : (f32)(u32)time3 * mStateTimer.mRate);
        if (framesLeft3 != 0) {
            approachIn(&mAngle, wallAngle, framesLeft3);
            f32 moveRate3 = hermite(0.0f, 1.0f, 1.0f, 0.0f, timeRate3);
            f32 startX3 = mWallMoveStart.x;
            mPosition.x = startX3 + (targetX - startX3) * moveRate3;
            f32 z4 = mWallMoveStart.z;
            mPosition.z = z4 + (targetZ - z4) * moveRate3;
        }
        anim_ = isAnimEnd();
        if (anim_ != 0) {
            mAngle = wallAngle;
            playAnim(0x24, -1, 0);
            mStateTimer.mDuration = 0x60;
            mStateTimer.mRate = 0.010416667f;
            mStateTimer.mTime = 0;
        }
    } else if (anim_ == 0x21) {
        anim_ = isAnimFrame(32.0f);
        if (anim_ != 0) mStateMachine.change(cState_WallIn);
    } else if (anim_ == 0x24) {
        u32 time4 = mStateTimer.mTime;
        if (time4 < mStateTimer.mDuration) {
            anim_ = (s32)time4 + 1;
            mStateTimer.mTime = anim_;
        } else {
            playAnim(0x21, -1, 0);
            anim_ = mEnemyFlags & ~0x30;
            mEnemyFlags = anim_;
        }
    }
}

void EnemyMediumGanon::executeWallIn()
{
    s32 offset2[3];
    sead::Vector3f offset;
    sead::Matrix34f effectMatrix;
    sead::Vector3f wallPoint;
    sead::Vector3f direction;
    sead::Vector3f center;
    s32 wall[2];
    s32 v;
    f32 x;
    f32 z;
    s32 nextState;
    u32 time4;
    u32 duration3;
    f32 fadeRate;
    F3 q1;
    Timer* timer = (Timer*)mEvent.update();
    s32 step = mStep;
    if (step == 0) {
        u32 time = mWallInTimer.mTime;
        u32 v2 = mWallInTimer.mDuration;
        if (time < v2) mWallInTimer.mTime = (s32)time + 1;
        u32 duration = mWallInTimer.mDuration;
        u32 time2 = mWallInTimer.mTime;
        s32 isMoveEnd = time < v2 ? 0 : 1;
        u32 v4 = duration;
        s32 v5 = 0;
        if ((s32)v4 != v5) {
            v4 = time2;
            v5 = 0;
        }
        lerp(&mPosition, &mWallOutPosition, &mWallMoveStart, hermite(0.0f, 0.0f, 1.0f, 1.5f, (s32)v4 == v5 ? 0.0f : (duration <= time2 ? 1.0f : (f32)(u32)time2 * mWallInTimer.mRate)));
        timer = &mMoveTimer;
        if ((s32)time2 == 0x14) {
            u32 time3 = mWallInTimer.mTime;
            u32 duration2 = mWallInTimer.mDuration;
            timer->mDuration = duration2 - time3;
            if ((s32)duration2 == (s32)time3) {
                timer->mRate = 0.0f;
            } else {
                timer->mRate = 1.0f / (f32)(u32)(duration2 - time3);
            }
            timer->mTime = 0;
        } else if ((s32)time2 < 0x14) {
            goto L5F;
        }
        time4 = mMoveTimer.mTime;
        duration3 = mMoveTimer.mDuration;
        if (time4 < duration3) mMoveTimer.mTime = (s32)time4 + 1;
        if ((s32)duration3 != 0) {
            u32 time5 = timer->mTime;
            if ((s32)time5 != 0) {
                fadeRate = duration3 <= time5 ? 1.0f : (f32)(u32)time5 * timer->mRate;
                goto L5C;
            }
        }
        fadeRate = 0.0f;
    L5C:;
        setAlpha(1.0f - fadeRate);
    L5F:;
        if ((s32)time2 == 0xA) {
            mIsInWall = true;
            center = mWallRing.mCenter;
            center.y = mWallPosition.y;
            offset.setSub(mPosition, center);
            z = offset.z;
            direction.x = offset.x;
            direction.z = z;
            direction.y = 0.0f;
            direction.normalize();
            s32 wallAngle = angleOf(direction);
            field<s32>(wall, 0x0) = 0;
            q1 = mWallRing.castRayFromCenter(wallAngle, (s32*)wall);
            f32 x20 = q1.v[0];
            f32 x21 = q1.v[1];
            f32 x22 = q1.v[2];
            timer = (Timer*)&wallPoint;
            wallPoint.x = x20;
            wallPoint.y = x21;
            wallPoint.z = x22;
            xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
            if (effectUser) {
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&offset, effectUser, "ToImage");
                xlink::EventELink* effect = (xlink::EventELink*)bits(offset.x);
                s32 effectId = bits(offset.y);
                if (effect) {
                    wallPoint.y = mStartPosition.y;
                    moveByAngle(&wallPoint, mAngle, 0.0f);
                    s32 angle = mAngle;
                    offset2[0] = (s32)(s32)0xF8E38E38;
                    offset2[1] = angle;
                    offset2[2] = 0;
                    makeMatrixXYZ(&effectMatrix, (s32*)offset2, &wallPoint);
                    if (effect) {
                        if (effect->mId == effectId) effect->setMatrix(&effectMatrix);
                    }
                }
            }
        } else if (isMoveEnd != 0) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mEnemyFlags &= ~7;
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            mStep++;
        }
    } else if (step == 1) {
        u32 time6 = mStateTimer.mTime;
        if (mStateTimer.mDuration <= time6) {
            mStep = 2;
            mEvent.end();
            if (mFlagNums[0] != 0) setFlag(0, true);
            if (mPhase < 2) {
                updateWaitAngle(true);
                return;
            }
            updateLastWaitAngle(true);
            return;
        }
        timer = (Timer*)((s32)time6 + 1);
        mStateTimer.mTime = (s32)timer;
    } else if (step == 2 && timer) {
        u8 phase = mPhase;
        timer = (Timer*)&mStateMachine;
        if (phase == 0) {
            nextState = 0x15;
        } else {
            if (phase != 1) {
                if (phase != 2) return;
                ((StateMachine<EnemyMediumGanon>*)timer)->change(cState_WallWaitLast);
                return;
            }
            nextState = 0x16;
        }
        ((StateMachine<EnemyMediumGanon>*)timer)->change(nextState);
    }
}

bool EnemyMediumGanon::guardArrow(ObjFlatLightArrow* arrow)
{
    sead::Vector3f arrowPosition;
    sead::Vector3f offset;
    bool isStarted;
    s8 state = arrow->mStateMachine.mState;
    if (state == 4 || state == 3) {
        isStarted = false;
    } else {
        arrowPosition = arrow->mPosition;
        offset.setSub(arrowPosition, mWallRing.mCenter);
        isStarted = arrow->startBalance();
        if (isStarted) {
            s32 anim = mFlatAnimator->mTracks->mAnim;
            if (anim == 0 || anim == 3 || anim == 6) {
                AnimRequest request(3, 0, false);
                mFlatAnimator->play(&request);
            }
            s32 guardedArrowId = mGuardedArrowId;
            if (guardedArrowId != 0) {
                ObjFlatLightArrow* guardedArrow = castToFlatLightArrow(sActorMgr->mTable.findById(guardedArrowId));
                if (guardedArrow) reflectArrow(guardedArrow);
            }
            mGuardedArrowId = arrow->mId;
            isStarted = true;
            mGuardedArrowSpeed = arrow->getWallSpeed();
            mHasGuardedArrow = isStarted;
        }
    }
    return isStarted;
}

void EnemyMediumGanon::postCalc(s32 result)
{
    sead::Vector3f playerPoint4;
    sead::Vector3f playerPoint3;
    sead::Vector3f playerPoint2;
    sead::Vector3f focus2;
    sead::Vector3f playerPoint;
    sead::Vector3f focus;
    sead::Vector3f target;
    f32 y;
    f32 ganonRate = 1.0f;
    if (mWallModel) {
        s32 lightSet = sLightMgr->getSlot3Index();
        if (mLightSet == -1) mLightSet = lightSet;
        mWallModel->setLightSet((u16)lightSet, false, false);
        if (result == 0 && mIsInWall) {
            if (mLightSet == lightSet) {
                u32 lightTime = mLightChangeTimer.mTime;
                u32 lightDuration = mLightChangeTimer.mDuration;
                ActorModel* wallModel = mWallModel;
                u32 flags = wallModel->mFlags;
                wallModel->mFlags = lightTime >= lightDuration ? (s32)(flags | 1) : (s32)(flags & ~1);
                mWallModel->setVisible(lightTime >= lightDuration ? 0 : 1);
                mLightChangeTimer.mDuration = 0x12C;
                mLightChangeTimer.mRate = 0.0033333334f;
                mLightChangeTimer.mTime = 0;
            } else {
                u32 time = mLightChangeTimer.mTime;
                if (mLightChangeTimer.mDuration > time) {
                    mLightChangeTimer.mTime = (s32)time + 1;
                } else {
                    ActorModel* wallModel2 = mWallModel;
                    if (wallModel2) {
                        wallModel2->mFlags |= 1;
                        mWallModel->setVisible(false);
                    }
                }
            }
        }
    }
    CameraMgr* sCameraMgr2 = sCameraMgr;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sCameraMgr2) {
        if (!mIsOnWall) {
            if (mLife > 0) {
                sCameraMgr2->setVsGanonAddDistance(mCameraAddDistance);
                MainCamera* camera = sCameraMgr2->mCamera;
                if (camera) {
                    playerPoint = *Actor::getPlayerPosition();
                    s8 state = mStateMachine.mState;
                    f32 alpha = mAlpha;
                    if (state == 32) {
                        alpha = 0.0f;
                    } else {
                        if (mIsSecondBattle == 1) alpha = ganonRate;
                        if (state == 0xC || (state == 0x21 && (u8)mStateMachine.mPrevState == cState_ThrowTrident)) {
                            alpha = 0.0f;
                            Actor* trident = sActorMgr->mTable.findById(mTridentId);
                            if (trident) {
                                f32 x6 = trident->mPosition.x;
                                y = trident->mPosition.y;
                                playerPoint.z = trident->mPosition.z;
                                playerPoint.x = x6;
                                playerPoint.y = y;
                            }
                        }
                    }
                    lerp(&target, &playerPoint, &mPosition, alpha);
                    chaseRate(&mCameraFocus, target, 0.125f, 0.0f, 0.5f);
                    focus = mCameraFocus;
                    focus.setAdd(focus, sMediumGanonCameraFocusOffset);
                    camera->addFocusInDistance(&focus, 0x64, 5.0f);
                }
            }
        } else {
            sCameraMgr2->setGanonPosition(&mWallPosition);
            if (!sPlayerMgr2 || !sPlayerMgr2->isPlayerScaled()) {
                MainCamera* camera2 = sCameraMgr2->mCamera;
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 x25 = playerPosition->x;
                f32 y2 = playerPosition->y;
                playerPoint2.z = playerPosition->z;
                (s32&)target.x = (s32)data_0069826C;
                playerPoint2.x = x25;
                playerPoint2.y = y2;
                s32 hasSoldier = sActorMgr->mTable.countIf(&target);
                if (hasSoldier != 0) ganonRate = 0.35f;
                lerp(&focus2, &playerPoint2, &mWallPosition, ganonRate);
                chaseRate(&mCameraFocus, focus2, 0.125f, 0.0f, 0.5f);
                if (camera2) camera2->addFocusInDistance(&mCameraFocus, 0xA, 5.0f);
            }
            playerPoint3.setSub(mWallPosition, mWallRing.mCenter);
            s32 ganonAngle = angleOf(playerPoint3);
            playerPoint4.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            s32 playerAngle = angleOf(playerPoint4);
            s32 isGameOver = 0;
            if (sPlayerMgr2) {
                sPlayerMgr2->setWallInSide(playerAngle - ganonAngle > 0 ? 2 : 1);
                isGameOver = sPlayerMgr2->isGameOverRunning();
                if (isGameOver != 0) {
                    mVsCameraTimer.mDuration = 0;
                    mVsCameraTimer.mRate = 0.0f;
                    mVsCameraTimer.mTime = 0;
                }
            }
            Actor* cameraTag = sActorMgr->mTable.findById(mCameraTagId);
            if (cameraTag) {
                field<u8>(cameraTag, 0x40E) = mVsCameraTimer.mTime < mVsCameraTimer.mDuration ? 1 : 0;
                if (isGameOver != 0) cameraTag->calc();
            }
        }
    }
    EnemyBase::postCalc(result);
}

bool EnemyMediumGanon::reflectArrow(ObjFlatLightArrow* arrow)
{
    s32 animRequest4[23];
    s32 animRequest3[23];
    s32 animRequest2[23];
    s32 effect2[3];
    sead::Vector3f arrowPosition;
    s32 effect[2];
    sead::Vector3f offset;
    sead::Matrix34f matrix;
    s32 isReflected;
    if ((u8)arrow->mStateMachine.mState == cState_Guard) {
        isReflected = 0;
    } else {
        arrowPosition = arrow->mPosition;
        offset.setSub(arrowPosition, mWallRing.mCenter);
        s32 arrowAngle = angleOf(offset);
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        s32 effectAngle = arrowAngle + (s32)(s32)0x80000000;
        if (effectUser) {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Barrier");
            xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
            s32 id = ((xlink::HandleELink*)effect)->mId;
            if (event) {
                arrowPosition.y += 1.5f;
                moveByAngle(&arrowPosition, effectAngle, 0.1f);
                effect2[2] = 0;
                effect2[0] = 0xA;
                effect2[1] = effectAngle;
                makeMatrixXYZ(&matrix, (s32*)effect2, &arrowPosition);
                if (event && event->mId == id) event->setMatrix(&matrix);
            }
        }
        arrow->reflect();
        switch (mFlatAnimator->mTracks->mAnim) {
        case 0: case 3: case 6:
            if ((u8)mStateMachine.mState != cState_WallWaitLast) {
                AnimRequest animRequest(3, 0, false);
                mFlatAnimator->play(&animRequest);
                goto L80;
            }
            if ((s32)sPadMgr->mRandom.getU32(0x64) < 0x32) goto L5F;
            break;
        case 4:
            new (((AnimRequest*)animRequest2)) AnimRequest(5, 0, false);
            mFlatAnimator->play(((AnimRequest*)animRequest2));
            goto L80;
        case 7:
            break;
        case 8:
            goto L5F;
        case 1: case 2: case 5: default:
            goto L80;
        }
        new (((AnimRequest*)animRequest3)) AnimRequest(8, 0, false);
        mFlatAnimator->play(((AnimRequest*)animRequest3));
        goto L80;
    L5F:;
        new (((AnimRequest*)animRequest4)) AnimRequest(7, 0, false);
        mFlatAnimator->play(((AnimRequest*)animRequest4));
    L80:;
        isReflected = 1;
        if (mGuardedArrowId == arrow->mId) mGuardedArrowId = 0;
        mHasGuardedArrow = isReflected;
    }
    return isReflected;
}

void EnemyMediumGanon::executeHitBall()
{
    getBall(0);
    updateRallyMove(true);
    s32 anim = getAnim();
    if (anim == 0x1C || anim == 0x1D) {
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_PreHitBall);
        }
    }
}

void EnemyMediumGanon::enterDie()
{
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0x84 | 3;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mJointCallback.setMode(0);
    mShake.reset();
    if (mIsSecondBattle) {
        mStep = 0;
        mEvent.mCameraMode = cBossCameraMode_Fixed;
        mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
        mEvent.setActorsActive(cActorId_NpcHilda);
        mEvent.mSkipsExplosion = true;
        mCameraStep = 0;
        s32 v23 = data_006981E4;
        s32 v24 = data_006981E8;
        mDieCameraDelegate.mOwner = this;
        mDieCameraDelegate.mFunction[0] = v23;
        mDieCameraDelegate.mFunction[1] = v24;
        mEvent.mDieCameraParam = 0x2A;
        mEvent.mCameraMode = cBossCameraMode_Delegate;
        mEvent.mCameraDelegate = (BossCameraDelegate*)&mDieCameraDelegate;
        mEvent.start(0, 0, true);
        playAnim(0x29, -1, 0);
        playMaterialAnim(0, 0);
        mEnemyFlags |= 0x200;
        placeHilda();
        ActorModel* actorModel2 = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
        actorModel2->mFlags |= 0x90000;
        return;
    }
    mStateTimer.mDuration = 0xF0;
    mStateTimer.mRate = 0.004166667f;
    mStateTimer.mTime = 0;
    unkB30.mDuration = 0x3C;
    unkB30.mRate = 0.016666668f;
    unkB30.mTime = 0;
    mEvent.mSkipsExplosion = true;
    mCameraStep = 0;
    s32 v = data_006981DC;
    s32 v2 = data_006981E0;
    mDieCameraDelegate.mOwner = this;
    mDieCameraDelegate.mFunction[0] = v;
    mDieCameraDelegate.mFunction[1] = v2;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mDieCameraDelegate;
    mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
    mEvent.start(0x28, 0, true);
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) {
        Actor* actor2 = sActorMgr->mTable.findById(mTridentId);
        if (!actor2) actor2 = NULL;
        if (field<u8>(actor2, 0x410) != 0) {
            Actor* actor3 = sActorMgr->mTable.findById(mTridentId);
            if (!actor3) actor3 = NULL;
            ((StateMachine<ObjMediumGanonTrident>*)((u8*)actor3 + 0x40C))->change(ObjMediumGanonTrident::cState_FadeHide);
        }
    }
    playAnim(0x17, -1, 0);
    playMaterialAnim(1, 0);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    mEnemyFlags |= 0x200;
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
    mEvent.shakeCamera(7);
    startQuake(0x96, 0.25f, 120.0f);
}

void EnemyMediumGanon::executeWallOut()
{
    s32 b78[23];
    f32 x;
    s32 angle;
    u32 time;
    u32 time2;
    u32 time3;
    u32 duration;
    f32 moveRate;
    u32 duration2;
    f32 fadeRate;
    u32 time6;
    s32 nextTime;
    u32 time7;
    u32 duration3;
    f32 moveRate2;
    u32 time9;
    AnimTrack* tracks;
    f32 frame;
    xlink::UserInstanceELink* effectUser;
    xlink::EventELink* effect;
    s32 effectId;
    s32 isEventEnd = mEvent.update();
    switch (mStep) {
    case 0:
        tracks = mFlatAnimator->mTracks;
        if (tracks->mIsLoop) goto L121;
        frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L121;
        } else if (frame != tracks->mEndFrame) {
            goto L121;
        }
        mStep = 1;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        ((sead::Vector3f*)b78)->setSub(mWallPosition, mWallRing.mCenter);
        mAngle = angleOf(*(sead::Vector3f*)b78) + (s32)(s32)0x80000000;
        mEnemyFlags |= 7;
        if (!mIsFlatMirrored) {
            changeAnim(0x22, -1, 0);
        } else {
            changeAnim(0x23, -1, 0);
        }
        startQuake(0xB4, 0.1f, 120.0f);
        copy<3>((void*)((s32)b78 + 16), &mWallPosition);
        effectUser = mEventPlayer.mEffects;
        if (!effectUser) goto L121;
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b78, effectUser, "OutImage");
        effect = (xlink::EventELink*)field<s32>(b78, 0x0);
        effectId = field<s32>(b78, 0x4);
        if (!effect) goto L121;
        field<s32>(b78, 0x14) = bits(mStartPosition.y);
        moveByAngle((sead::Vector3f*)((s32)b78 + 16), mAngle, 0.0f);
        angle = mAngle;
        field<s32>(b78, 0x4) = (s32)(s32)0xF8E38E38;
        field<s32>(b78, 0x8) = angle;
        field<s32>(b78, 0xC) = 0;
        makeMatrixXYZ((sead::Matrix34f*)((s32)b78 + 32), (s32*)((s32)b78 + 4), (sead::Vector3f*)((s32)b78 + 16));
        if (!effect || effect->mId != effectId) goto L121;
        effect->setMatrix((sead::Matrix34f*)((s32)b78 + 32));
        goto L121;
    case 1:
        time = mWallOutTimer.mTime;
        if (time < mWallOutTimer.mDuration) mWallOutTimer.mTime = (s32)time + 1;
        time2 = mMoveTimer.mTime;
        if (time2 < mMoveTimer.mDuration) mMoveTimer.mTime = (s32)time2 + 1;
        time3 = mWallOutTimer.mTime;
        if ((s32)time3 == 0xF) mIsInWall = false;
        if (time3 >= mWallOutTimer.mDuration) {
            mStateTimer.mDuration = 4;
            mStateTimer.mRate = 0.25f;
            mStateTimer.mTime = 0;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 2;
        }
        duration = mWallOutTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time4 = mWallOutTimer.mTime;
            if ((s32)time4 != 0) {
                moveRate = duration <= time4 ? 1.0f : (f32)(u32)time4 * mWallOutTimer.mRate;
                goto LA5;
            }
        }
        moveRate = 0.0f;
    LA5:;
        lerp(&mPosition, &mWallMoveStart, &mWallMoveMiddle, hermite(0.0f, 0.0f, 1.0f, 0.0f, moveRate));
        duration2 = mMoveTimer.mDuration;
        if ((s32)duration2 != 0) {
            u32 time5 = mMoveTimer.mTime;
            if ((s32)time5 != 0) {
                fadeRate = duration2 <= time5 ? 1.0f : (f32)(u32)time5 * mMoveTimer.mRate;
                goto LBE;
            }
        }
        fadeRate = 0.0f;
    LBE:;
        setAlpha(fadeRate);
        goto L121;
    case 2:
        time6 = mStateTimer.mTime;
        if (time6 >= mStateTimer.mDuration) {
            mWallOutTimer.mDuration = 0x12;
            mWallOutTimer.mRate = 0.055555556f;
            mWallOutTimer.mTime = 0;
            mStep = 3;
            goto L121;
        }
        nextTime = (s32)time6 + 1;
        break;
    case 3:
        time7 = mWallOutTimer.mTime;
        if (time7 < mWallOutTimer.mDuration) mWallOutTimer.mTime = (s32)time7 + 1;
        if (mWallOutTimer.mTime >= mWallOutTimer.mDuration) {
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 4;
        }
        duration3 = mWallOutTimer.mDuration;
        if ((s32)duration3 != 0) {
            u32 time8 = mWallOutTimer.mTime;
            if ((s32)time8 != 0) {
                moveRate2 = duration3 <= time8 ? 1.0f : (f32)(u32)time8 * mWallOutTimer.mRate;
                goto LFC;
            }
        }
        moveRate2 = 0.0f;
    LFC:;
        lerp(&mPosition, &mWallMoveMiddle, &mWallOutPosition, hermite(0.0f, 0.5f, 1.0f, 1.5f, moveRate2));
        goto L121;
    case 4:
        time9 = mStateTimer.mTime;
        if (time9 >= mStateTimer.mDuration) {
            mStep = 5;
            mEvent.end();
            goto L121;
        }
        nextTime = (s32)time9 + 1;
        break;
    case 5:
        if (isEventEnd == 0) goto L121;
        mStateMachine.change(mPhase == 2 ? 0x1F : 0x1E);
        return;
    default:
        goto L121;
    }
    mStateTimer.mTime = nextTime;
L121:;
    s32 anim = getAnim();
    if ((anim == 0x22 || getAnim() == 0x23) && isAnimEnd()) changeAnim(0x24, 0, 0);
}

void EnemyMediumGanon::exitStun(s32 next)
{
    if (mStateTimer.mTime < mStateTimer.mDuration && next == 0x21) return;
    mJointCallback.setMode(2);
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    changeHitAttr(mGuardHitAttr);
    disableAttack();
}

void EnemyMediumGanon::enterStun()
{
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
    changeHitAttr(mDefaultHitAttr);
    disableAttack();
    mEnemyFlags |= 0x87;
    mStateTimer.mDuration = 0x258;
    mStateTimer.mRate = 0.0016666667f;
    mStateTimer.mTime = 0;
    mJointCallback.setMode(0);
    mStunStartLife = mLife;
    changeAnim(0x24, -1, 0);
}

void EnemyMediumGanon::enterWait()
{
    f32 x;
    mJointCallback.setMode(2);
    mEnemyFlags |= 0x87;
    if (!mIsSecondBattle) {
        changeAnim(0, -1, 0);
    } else {
        changeAnim(0x18, -1, 0);
    }
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        s32 frames = lerpByLife(0x14, 0xF);
        mStateTimer.mDuration = frames;
        if (frames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStateTimer.mTime = 0;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyMediumGanon::enterWalk()
{
    mEnemyFlags |= 0x87;
    changeAnim(1, -1, 0);
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        s32 frames = lerpByLife(0x3C, 0x19);
        mStateTimer.mDuration = frames;
        if (frames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStateTimer.mTime = 0;
    }
}

void EnemyMediumGanon::executeReaction()
{
    s8 prevState = mStateMachine.mPrevState;
    if ((u8)mReaction->mStateMachine.mState == cState_Appear1st) {
        s16 life = mLife;
        if (life > 0) {
            if (prevState == 7 || prevState == 5 || prevState == 6 || prevState == 0xC || prevState == 0x12) {
                mStateMachine.change(prevState);
            } else if (prevState == 0x1E || prevState == 0x1F) {
                if (mStunStartLife - life >= 0x60) {
                    mStateMachine.change(cState_AttackMagic);
                } else {
                    mStateMachine.change(prevState);
                }
            } else if (!mIsBallHit) {
                if (!mIsDodging) {
                    mStateMachine.change(cState_Wait);
                } else {
                    mStateMachine.change(chooseWarpState());
                }
            } else {
                mIsBallHit = false;
                mBallIds[0] = 0;
                mStateMachine.change(cState_ToWall);
            }
        } else {
            mStateMachine.change(cState_Die);
        }
    }
    if (prevState == 2 || prevState == 3 || prevState == 4) {
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    }
}

void EnemyMediumGanon::executeStunLast()
{
    if (getAnim() != 0x25 || !isAnimEnd()) return;
    changeAnim(0x28, -1, 0);
}

void EnemyMediumGanon::executeWallJump()
{
    f32 wallJumpSpeed = mWallJumpSpeed;
    s32 isLanded = 0;
    f32 height = mWallJumpHeight + wallJumpSpeed;
    mWallJumpHeight = height;
    mWallJumpSpeed = wallJumpSpeed - sMediumGanonWallJumpGravity;
    if (height < 0.0f) {
        isLanded = 1;
        mWallJumpHeight = 0.0f;
    }
    s32 step = mStep;
    if (step == 0) {
        if (isLanded != 0) {
            mStep = 1;
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            AnimRequest request(0, 0, false);
            mFlatAnimator->play(&request);
        }
    } else if (step == 1) {
        f32 wallSpeed = mWallSpeed;
        mWallSpeed = wallSpeed + -wallSpeed * 0.05f;
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mWallSpeed = 0.0f;
            mStateMachine.change(cState_WallWait2);
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    }
    mVelocity.y = 0.0f;
}

void EnemyMediumGanon::executeWarpAway()
{
    sead::Vector3f toCenter;
    s32 toPlayer2;
    sead::Vector3f toPlayer;
    f32 moveRate;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    f32 rate = 0.0f;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    if ((s32)duration != 0) {
        u32 time2 = mMoveTimer.mTime;
        if ((s32)time2 != 0) {
            moveRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mMoveTimer.mRate;
            goto L19;
        }
    }
    moveRate = rate;
L19:;
    lerp(&mPosition, &mMoveStart, &mMoveTarget, hermite(rate, rate, 1.0f, rate, moveRate));
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    Actor* foundTrident = sActorMgr->mTable.findById(mTridentId);
    if (!foundTrident) foundTrident = NULL;
    Actor* trident = foundTrident;
    s32 step = mStep;
    if (step == 0) {
        u32 time3 = mStateTimer.mTime;
        u32 duration2 = mStateTimer.mDuration;
        if (time3 < duration2) mStateTimer.mTime = (s32)time3 + 1;
        if ((s32)duration2 != 0) {
            u32 time4 = mStateTimer.mTime;
            if ((s32)time4 != 0) rate = duration2 <= time4 ? 1.0f : (f32)(u32)time4 * mStateTimer.mRate;
        }
        setAlpha(1.0f - rate);
        if (mStateTimer.mTime >= mStateTimer.mDuration) {
            mStateTimer.mDuration = 0x28;
            mStateTimer.mRate = 0.025f;
            mStateTimer.mTime = 0;
            mStep++;
        }
    } else if (step == 1) {
        u32 time5 = mStateTimer.mTime;
        u32 duration3 = mStateTimer.mDuration;
        if (time5 < duration3) {
            time5 = (s32)time5 + 1;
            mStateTimer.mTime = time5;
        }
        if (time5 >= duration3) {
            mStateTimer.mDuration = 0x23;
            mStateTimer.mRate = 0.028571429f;
            mStateTimer.mTime = 0;
            mEventPlayer.playNamed("WarpOut");
            toPlayer.setSub(*playerPosition, mMoveTarget);
            s32 angle = angleOf(toPlayer);
            mTargetAngle = angle;
            mAngle = angle;
            mStep++;
        }
    } else if (step == 2) {
        u32 time6 = mStateTimer.mTime;
        u32 duration4 = mStateTimer.mDuration;
        if (time6 < duration4) mStateTimer.mTime = (s32)time6 + 1;
        if ((s32)duration4 != 0) {
            u32 time7 = mStateTimer.mTime;
            if ((s32)time7 != 0) rate = duration4 <= time7 ? 1.0f : (f32)(u32)time7 * mStateTimer.mRate;
        }
        setAlpha(rate);
        if (mStateTimer.mTime >= mStateTimer.mDuration) {
            toCenter.setSub(mWallRing.mCenter, mPosition);
            s32 centerAngle = angleOf(toCenter);
            f32 lifeRate_ = getLifeRate();
            s32 v11 = bits(lifeRate_);
            s32 v12 = 0x3F4CCCCD;
            if (v11 <= v12) {
                v11 = bits(lifeRate_);
                v12 = 0x3F000000;
            }
            sead::Random* random = &sPadMgr->mRandom;
            if (v11 > v12) {
                u32 roll = random->getU32(0x64);
                s32 attackChance = lerpByLife(0x32, 0x32);
                if ((s32)roll >= attackChance) {
                    mStateMachine.change(cState_Walk);
                    return;
                }
            } else {
                u32 roll2 = random->getU32(0x64);
                toPlayer2 = centerAngle - mAngle;
                if ((s32)roll2 < 0x64 && absAngle(&toPlayer2) < 0x20000000 && trident) {
                    mStateMachine.change(cState_ThrowTrident);
                    return;
                }
            }
            mStateMachine.change(cState_AttackLongTsuki);
        }
    }
}

void EnemyMediumGanon::updateShadows()
{
    sead::Vector3f direction;
    sead::Vector3f vector;
    sead::Vector3f position;
    sead::Matrix33f rotation;
    sead::Vector3f scale;
    sead::Vector3f rootPosition;
    s32 angle;
    f32 y;
    f32 z;
    ActorModel* model = mModel;
    s32 rootJoint = mRootJoint;
    f32 m = model->mViewMatrix.m[1][1];
    f32 m2 = model->mViewMatrix.m[0][1];
    f32 m3 = model->mViewMatrix.m[2][1];
    sead::Matrix34f* rootMatrix = &model->mSkeletonState->mMatrices[rootJoint];
    rootPosition.x = rootMatrix->m[0][3];
    rootPosition.y = rootMatrix->m[1][3];
    rootPosition.z = rootMatrix->m[2][3];
    f32 shadowScale = mShadowScale;
    f32 heightRate = (10.0f - (mPosition.y - mStartPosition.y)) * 0.1f;
    if (heightRate < 0.0f) {
        heightRate = 0.0f;
    } else if (heightRate > 1.0f) {
        heightRate = 1.0f;
    }
    EnemyMediumGanonShadow** shadows = mShadows;
    EnemyMediumGanonShadow** end = &shadows[mShadowNum];
    f32 spread = heightRate * shadowScale;
    while (shadows != end) {
        EnemyMediumGanonShadow* shadowInfo = *shadows;
        Shadow* shadow = shadowInfo->mShadow;
        s32 joint = shadowInfo->mJoint;
        f32 x3 = shadowInfo->mScale.z * shadowScale;
        f32 x4 = shadowInfo->mScale.y * shadowScale;
        sead::Matrix34f* jointMatrix = &mModel->mSkeletonState->mMatrices[joint];
        scale.x = shadowInfo->mScale.x * shadowScale;
        scale.y = x4;
        scale.z = x3;
        rotateVector(&direction, jointMatrix, &shadowInfo->mDirection);
        transformPoint(&position, jointMatrix, &shadowInfo->mOffset);
        y = position.y;
        f32 x13 = -(y - mPosition.y) / m;
        if (spread < 1.0f) {
            position.setSub(position, rootPosition);
            position.setMul(position, spread);
            position.setAdd(position, rootPosition);
            position.y = y;
        }
        vector.x = m2;
        vector.y = m;
        vector.z = m3;
        vector.x = m2 * 0.5f;
        vector.z = m3 * 0.5f;
        vector.setMul(vector, x13);
        position.setAdd(position, vector);
        shadow->setScale(&scale);
        z = direction.z;
        f32 x36 = direction.x;
        if (z == 0.0f && x36 == 0.0f) {
            angle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x36 >= 0.0f)) {
                if (!(z <= x36)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(z / x36);
                } else {
                    angle = atanTable(x36 / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x36)) {
                angle = atanTable(-z / x36) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(x36 / -z);
            }
        } else if (!(x36 >= 0.0f)) {
            if (!(z >= -x36)) {
                angle = atanTable(z / -x36) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-x36 / z);
            }
        } else if (!(z >= x36)) {
            angle = 0x40000000 - atanTable(z / x36);
        } else {
            angle = atanTable(x36 / z);
        }
        makeRotationXYZ(&rotation, 0, angle, 0);
        shadow->setPosition(&position);
        shadow->setRotation(&rotation);
        shadows = &shadows[1];
    }
}

bool EnemyMediumGanon::onArrowHit(ContactInfo* contact)
{
    sead::Vector3f vector2;
    s32 b1070[3];
    sead::Vector3f vector;
    sead::Matrix34f matrix;
    s32 animRequest[23];
    s32 arrowAngle;
    xlink::UserInstanceELink* effectUser;
    s32 effectAngle;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjFlatLightArrow) {
            s8 state = mStateMachine.mState;
            if (state == 0x15 || state == 0x16 || state == 0x17 || state == 0x1D || state == 0x19 || (state == 0x1A && mWallJumpHeight < 0.2f)) {
                ObjFlatLightArrow* arrow = castToFlatLightArrow(actor);
                if ((u8)mStateMachine.mState == cState_WallArrowEvent) {
                    new (((AnimRequest*)animRequest)) AnimRequest(2, 0, false);
                    mFlatAnimator->playIfChanged(((AnimRequest*)animRequest));
                    mWallSpeed = 0.0f;
                    if (!arrow) goto L5D;
                    arrow->endEvent();
                } else {
                    mStateMachine.change(cState_WallOut);
                    if (!arrow) goto L5D;
                }
                arrow->hit();
                vector2 = arrow->mPosition;
                vector.setSub(vector2, mWallRing.mCenter);
                arrowAngle = angleOf(vector);
                effectUser = mEventPlayer.mEffects;
                effectAngle = arrowAngle + (s32)(s32)0x80000000;
                if (effectUser) {
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame, effectUser, "Barrier");
                    xlink::EventELink* effect = (xlink::EventELink*)bits(((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame);
                    s32 effectId = bits(((AnimRequest*)animRequest)->mTrackBuffer[0].mSpeed);
                    if (effect) {
                        vector2.y += 1.5f;
                        moveByAngle(&vector2, effectAngle, 0.1f);
                        b1070[2] = 0;
                        b1070[0] = 0xA;
                        b1070[1] = effectAngle;
                        makeMatrixXYZ(&matrix, (s32*)b1070, &vector2);
                        if (effect && effect->mId == effectId) effect->setMatrix(&matrix);
                    }
                }
            L5D:;
                s32 guardedArrowId = mGuardedArrowId;
                if (guardedArrowId != 0) {
                    ObjFlatLightArrow* guardedArrow = castToFlatLightArrow(sActorMgr->mTable.findById(guardedArrowId));
                    if (guardedArrow) {
                        reflectArrow(guardedArrow);
                        guardedArrow->mFlags |= 2;
                    }
                }
            }
        }
    }
    return true;
}

void EnemyMediumGanon::executeAppear1st()
{
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) trident->mFlags |= 2;
    if ((s32)mStateMachine.mTimer == 0xA) sSoundMgr->restartLocationBgm();
    if (getAnim() == 2 && isAnimFrame(150.0f)) startQuake(0x41, 0.4f, 120.0f);
    bool isEventEnd = mEvent.updateEntry();
    s32 step = mStep;
    if (step == 0) {
        if (isAnimEnd()) {
            playAnim(0, -1, 0);
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            mStep++;
        }
    } else if (step == 1) {
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mEvent.endEntry();
            mStep++;
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    } else if (step == 2 && isEventEnd) {
        if (trident) trident->mFlags &= ~2;
        mFlags &= ~2;
        mStateMachine.change(cState_Wait);
    }
}

void EnemyMediumGanon::executeAppear2nd()
{
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident != NULL) trident->mFlags |= 2;
    if (mStateMachine.mTimer == 10) sSoundMgr->restartLocationBgm();
    bool isEventEnd = mEvent.updateEntry();
    bool avoidsPlayer = false;
    switch (mStep) {
    case 0:
        if (!isAnimFrame(110.0f)) return;
        mStep++;
        mFloatRate = 0.0f;
        mCameraAddDistance = 0.0f;
        break;
    case 1: {
        f32 framesLeft = getAnimFrameMax() - getAnimFrame();
        if (framesLeft > 0.0f) {
            s32 frames = (s32)framesLeft;
            if (frames < 1) frames = 1;
            mFloatHeight += (4.0f - mFloatHeight) * (1.0f / frames);
        } else {
            mFloatHeight = 4.0f;
        }
        if (isAnimEnd()) {
            playAnim(24, -1, 0);
            mStateTimer.start(60);
            mStep++;
        }
        break;
    }
    case 2:
        if (mStateTimer.mTime < mStateTimer.mDuration) {
            mStateTimer.mTime++;
        } else {
            mEvent.endEntry();
            mStateTimer.start(30);
            mStep++;
            ActorBase** tag = sActorMgr->findNextActor(cActorId_TagCameraVsGanon, sActorMgr->mTable.mActors);
            if (tag != sActorMgr->mTable.mEnd && *tag != NULL) mCameraTagId = (*tag)->mId;
        }
        break;
    case 3: {
        if (isEventEnd) {
            mFlags &= ~2;
            mEvent.mCameraEvent->mPriority = 6;
            mStateMachine.change(cState_RallyWait);
        }
        if (mStateTimer.mTime < mStateTimer.mDuration) mStateTimer.mTime++;
        f32 rate;
        if (mStateTimer.mDuration == 0 || mStateTimer.mTime == 0) {
            rate = 0.0f;
        } else if (mStateTimer.mTime >= mStateTimer.mDuration) {
            rate = 1.0f;
        } else {
            rate = mStateTimer.mTime * mStateTimer.mRate;
        }
        sead::Vector3f toPlayer;
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        toPlayer.x += 4.0f;
        toPlayer.z += -1.0f;
        toPlayer.y = 0.0f;
        clampToCircle(&toPlayer, (sead::Vector3f*)&sead::Vector3f::zero, 2.0f);
        mVelocity.setMulAdd((1.0f - rate) * 0.015f, toPlayer, mVelocity);
        avoidsPlayer = true;
        break;
    }
    default:
        return;
    }
    updateRallyMove(avoidsPlayer);
}

void EnemyMediumGanon::enterGuard()
{
    f32 x;
    mJointCallback.setMode(2);
    mEnemyFlags |= 0x87;
    changeAnim(0x15, 4, 0);
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        s32 frames = lerpByLife(0x3C, 0x1E);
        mStateTimer.mDuration = frames;
        if (frames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStateTimer.mTime = 0;
    }
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident && field<s32>(trident, 0x4DC) - field<s32>(trident, 0x4D8) < 0xA) {
        field<s32>(trident, 0x4DC) = 0xA;
        field<f32>(trident, 0x4E0) = 0.1f;
        field<s32>(trident, 0x4D8) = 0;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mWalkSpeed = 0.0f;
}

void EnemyMediumGanon::executeRallyWait()
{
    chaseRate(&mFloatHeight, 4.0f, 0.1f, 0.0f, 0.1f);
    updateRallyMove(true);
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(mPhase == 2 ? 0x11 : 0xE);
    }
}

void EnemyMediumGanon::executeShootBall()
{
    chaseRate(&mFloatHeight, 4.0f, 0.1f, 0.0f, 0.1f);
    updateRallyMove(true);
    if (getAnim() == 0x1B) {
        if (isAnimFrame(30.0f)) mEvent.shakeCamera(2);
        if (!isAnimFrame(78.0f)) {
            if (isAnimEnd() || getAnimFrame() > 108.0f) mStateMachine.change(cState_PreHitBall);
        } else {
            mStateTimer.mDuration = 0x1E;
            mStateTimer.mRate = 0.033333335f;
            mStateTimer.mTime = 0;
            ObjMediumGanonBall* ball = getBall(0);
            if (ball) ball->shoot();
        }
    }
}

void EnemyMediumGanon::executeWallWait2()
{
    s32 animRequest3[23];
    sead::Vector3f vector;
    s32 animRequest2[23];
    s32 isPlayerInWall;
    f32* p3;
    f32 wallSpeed2;
    f32 walkSpeed;
    s32 v16;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && sPlayerMgr2->isPlayerScaled()) {
        isPlayerInWall = 1;
    } else {
        isPlayerInWall = 0;
    }
    ((AnimRequest*)animRequest2)->mTrackNumMax = (s32)data_0069826C;
    s32 hasSoldier = sActorMgr->mTable.countIf(&((AnimRequest*)animRequest2)->mTrackNumMax);
    if (hasSoldier != 0) hasSoldier = 1;
    s32 canAttack = isPlayerInWall & ~hasSoldier;
    s32 waitAngle = updateWaitAngle(false);
    vector.setSub(mWallPosition, mWallRing.mCenter);
    s32 ownAngle = angleOf(vector);
    s32 oppositeAngle = mPlayerAngle + (s32)(s32)0x80000000;
    Animator* flatAnimator = mFlatAnimator;
    s32 anim = flatAnimator->mTracks->mAnim;
    if (anim != 0) {
        if (anim == 1) {
            s32 v10 = sMediumGanonWallWalkPhaseSpeed + mWalkPhase;
            mWalkPhase = v10;
            f32* p = &sSinCosTable[((u32)v10 >> 0x18) * 4];
            f32* p2 = &mFlatAnimator->mTracks->mFrame;
            f32 runSpeed = -0.75f * (p[2] + p[3] * ((f32)(u32)(v10 & 0xFFFFFF) * 5.9604645e-8f) - -1.0f) / 2.0f + 1.0f;
            bool isStepStart = AnimTrack::isFramePassed(1.0f, *p2, p2[1], p2[3]);
            if (isStepStart) {
                mWalkPhase = 0;
                if (!sPlayerMgr2 || !sPlayerMgr2->isPlayerState(0x6A)) {
                    if (canAttack == 0) {
                        if (waitAngle - ownAngle <= 0) goto L7B;
                    } else if (oppositeAngle - ownAngle >= 0) {
                        goto L7B;
                    }
                    mIsFlatMirrored = false;
                    goto L7C;
                L7B:;
                    mIsFlatMirrored = true;
                }
            }
        L7C:;
            f32 wallSpeed = mWallSpeed;
            if (!mIsFlatMirrored) runSpeed = -runSpeed;
            mWallSpeed = wallSpeed + (runSpeed - wallSpeed) * 0.25f;
            flatAnimator = (Animator*)((ownAngle - oppositeAngle ^ ownAngle - oppositeAngle >> 0x1F) - (ownAngle - oppositeAngle >> 0x1F));
            if ((s32)flatAnimator >= sMediumGanonWaitAngleRange + 0x38E38E3 || canAttack != 0) goto L131;
            new (((AnimRequest*)animRequest2)) AnimRequest(0, 0, false);
            mFlatAnimator->play(((AnimRequest*)animRequest2));
            flatAnimator = (Animator*)((s32)sPadMgr->mRandom.getU32(0x78) + 0x3C);
            mStateTimer.mDuration = (s32)flatAnimator;
            if (!flatAnimator) {
                mStateTimer.mRate = 0.0f;
            } else {
                mStateTimer.mRate = 1.0f / (f32)(u32)(s32)flatAnimator;
            }
            mStateTimer.mTime = 0;
            goto L131;
        }
        if (anim != 3) goto L131;
        AnimTrack* tracks = flatAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto LC3;
            } else if (frame != tracks->mEndFrame) {
                goto LC3;
            }
            AnimRequest animRequest(0, 0, false);
            mFlatAnimator->play(&animRequest);
        }
    }
LC3:;
    v16 = sMediumGanonWallWalkPhaseSpeed + mWalkPhase;
    mWalkPhase = v16;
    p3 = &sSinCosTable[((u32)v16 >> 0x18) * 4];
    wallSpeed2 = mWallSpeed;
    walkSpeed = -0.043750003f * (p3[2] + p3[3] * ((f32)(u32)(v16 & 0xFFFFFF) * 5.9604645e-8f) - -1.0f) / 2.0f + 0.175f;
    if (!mIsFlatMirrored) walkSpeed = -walkSpeed;
    mWallSpeed = wallSpeed2 + (walkSpeed - wallSpeed2) * 0.125f;
    if (canAttack == 0) {
        if ((oppositeAngle - ownAngle ^ oppositeAngle - ownAngle >> 0x1F) - (oppositeAngle - ownAngle >> 0x1F) <= sMediumGanonWaitAngleRange + 0xAAAAAAA) {
            u32 time = mStateTimer.mTime;
            if (mStateTimer.mDuration > time) {
                flatAnimator = (Animator*)((s32)time + 1);
                mStateTimer.mTime = (s32)flatAnimator;
                mVelocity.y = 0.0f;
                return;
            }
            s32 frames = (s32)sPadMgr->mRandom.getU32(0x78) + 0x3C;
            mStateTimer.mDuration = frames;
            if (frames == 0) {
                mStateTimer.mRate = 0.0f;
            } else {
                mStateTimer.mRate = 1.0f / (f32)(u32)frames;
            }
            mStateTimer.mTime = 0;
            flatAnimator = !mIsFlatMirrored ? (Animator*)1 : NULL;
            mIsFlatMirrored = (s32)flatAnimator;
            goto L131;
        }
        if (oppositeAngle - ownAngle < 0) goto L10C;
    } else if (oppositeAngle - ownAngle >= 0) {
        goto L10C;
    }
    mIsFlatMirrored = false;
    goto LE5;
L10C:;
    mIsFlatMirrored = true;
LE5:;
    new (((AnimRequest*)animRequest3)) AnimRequest(1, 0, false);
    mFlatAnimator->play(((AnimRequest*)animRequest3));
L131:;
    mVelocity.y = 0.0f;
    if (canAttack != 0) {
        flatAnimator = (Animator*)mFlatAnimator->mTracks->mAnim;
        if ((u32)(s32)flatAnimator == (u32)1) {
            ((sead::Vector3f*)&((AnimRequest*)animRequest2)->mTrackNumMax)->setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            s32 v20 = angleOf(*(sead::Vector3f*)&((AnimRequest*)animRequest2)->mTrackNumMax);
            ((sead::Vector3f*)&((AnimRequest*)animRequest2)->mTrackNumMax)->setSub(mWallPosition, mWallRing.mCenter);
            s32 angleToPlayer = v20 - angleOf(*(sead::Vector3f*)&((AnimRequest*)animRequest2)->mTrackNumMax);
            flatAnimator = (Animator*)&mStateMachine;
            if (!mIsFlatMirrored) {
                if (angleToPlayer <= 0 || sMediumGanonWallAttackRange <= angleToPlayer) return;
            } else if (angleToPlayer >= 0 || -sMediumGanonWallAttackRange >= angleToPlayer) {
                return;
            }
            ((StateMachine<EnemyMediumGanon>*)flatAnimator)->change(cState_WallAttack);
        }
    }
}

// Behind the warp base as seen from the player, nearer to it the farther the player is.
bool EnemyMediumGanon::getWarpAwayPosition(sead::Vector3f* out)
{
    sead::Vector3f vector;
    f32 x;
    vector.setSub(*Actor::getPlayerPosition(), mWarpAwayBase);
    s32 v2 = angleOf(vector) + (s32)(s32)0x80000000;
    *out = mWarpAwayBase;
    f32 x8 = vector.x;
    f32 x9 = 8.0f;
    f32 z = vector.z;
    f32 x10 = __builtin_sqrtf(x8 * x8 + z * z);
    if (!(x10 <= 0.0f)) x9 = x10 >= 3.0f ? 5.0f : -3.0f * (x10 - 0.0f) / 3.0f + x9;
    moveByAngle(out, v2, x9);
    clampToCircle(out, &mWallRing.mCenter, 6.0f);
    return true;
}

void EnemyMediumGanon::updateWarpAwayBase()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    vector = mWallRing.mCenter;
    sead::Vector3f* vector3f = Actor::getPlayerPosition();
    vector2.setSub(mWarpAwayBase, *vector3f);
    vector2.y = 0.0f;
    if (vector2.normalize() > 1.1920929e-7f) mWarpAwayBase.setMulAdd(2.0f, vector2, *vector3f);
    vector3.setSub(mWarpAwayBase, vector);
    vector3.y = 0.0f;
    if (vector3.normalize() > 2.5f) mWarpAwayBase.setMulAdd(2.5f, vector3, vector);
    if (mAlpha >= 0.9999999f) mVisiblePosition = mPosition;
}

bool EnemyMediumGanon::filterArrow(ContactInfo* contact)
{
    sead::Vector3f vector;
    s8 state2;
    s32 v = 0;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (mIsOnWall && actorId == cActorId_ObjFlatLightArrow) {
            ObjFlatLightArrow* objFlatLightArrow = castToFlatLightArrow(actor);
            if (objFlatLightArrow) {
                f32 wallSpeed2 = objFlatLightArrow->getWallSpeed();
                bool isFlatMirrored = mIsFlatMirrored;
                if (isFlatMirrored == 1) {
                    if (wallSpeed2 > 0.0f) goto L29;
                } else if (!isFlatMirrored && wallSpeed2 < 0.0f) {
                    goto L29;
                }
                state2 = mStateMachine.mState;
                if (state2 == 0x1A) return v;
                if (state2 == 0x15) {
                    guardArrow(objFlatLightArrow);
                    return v;
                }
                reflectArrow(objFlatLightArrow);
                return v;
            L29:;
                vector = objFlatLightArrow->mPosition;
                if (isSphereInView(sWorldRenderer, &vector, 2.0f)) {
                    v = 1;
                } else {
                    s8 state = mStateMachine.mState;
                    if (state != 0x1A && state == 0x17) objFlatLightArrow->mIsDead = true;
                }
            }
        }
    }
    return v;
}

f32 EnemyMediumGanon::getDamageRate(HitInfo* hit)
{
    f32 x;
    if (!mIsDodging) {
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Object) {
            Actor* actor = sActorMgr->mTable.findById(hit->mAttackerId);
            if (!actor) goto L23;
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjMediumGanonBall) goto L23;
        } else if (mIsSecondBattle == 1) {
            if (mStunStartLife - mLife >= 0x60) goto L23;
            if ((u8)mStateMachine.mState == cState_StunLast) {
                x = 100.0f;
                return x;
            }
            if (kind == cHitKind_Sword) {
                s32 v = (u32)(hit->mSwordBits & 0xC000000) >> 0x1A;
                if (v == 1) {
                    x = 1.5f;
                    return x;
                }
                if (v == 2) {
                    x = 1.2f;
                    return x;
                }
            }
        }
        return 1.0f;
    }
L23:;
    x = 0.0f;
    return x;
}

void EnemyMediumGanon::updateShapes()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 x;
    f32 y;
    CollisionShape* attackShape = mAttackShape;
    CollisionShape* bodyShape = mBodyShape;
    if (attackShape && bodyShape) {
        if (!mIsOnWall) {
            s32 rootJoint = mRootJoint;
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[rootJoint];
            transformPoint(&vector2, matrix34f, &sMediumGanonBodyStart);
            transformPoint(&vector, matrix34f, &sMediumGanonBodyEnd);
            f32 x9 = mPosition.y + field<f32>(attackShape, 0x70) * 0.5f;
            attackShape->mPosition = mPosition;
            z = vector2.z;
            f32 x10 = vector.x;
            f32 z2 = vector.z;
            field<f32>(attackShape, 0x58) = vector2.x;
            field<f32>(attackShape, 0x5C) = x9;
            field<f32>(attackShape, 0x60) = z;
            field<f32>(attackShape, 0x64) = x10;
            field<f32>(attackShape, 0x68) = x9;
            field<f32>(attackShape, 0x6C) = z2;
            attackShape->update();
            f32 x15 = mPosition.y + field<f32>(bodyShape, 0x70) * 0.5f;
            bodyShape->mPosition = mPosition;
            f32 z3 = vector2.z;
            f32 x16 = vector.x;
            f32 z4 = vector.z;
            field<f32>(bodyShape, 0x58) = vector2.x;
            field<f32>(bodyShape, 0x5C) = x15;
            field<f32>(bodyShape, 0x60) = z3;
            field<f32>(bodyShape, 0x64) = x16;
            field<f32>(bodyShape, 0x68) = x15;
            field<f32>(bodyShape, 0x6C) = z4;
            bodyShape->update();
        } else {
            s32 x21 = bits(mWallPosition.x);
            s32 z5 = bits(mWallPosition.z);
            f32 x22 = mStartPosition.y + field<f32>(bodyShape, 0x70) * 0.5f;
            attackShape->mPosition.x = flt(x21);
            attackShape->mPosition.y = x22;
            field<s32>(attackShape, 0x58) = x21;
            attackShape->mPosition.z = flt(z5);
            field<f32>(attackShape, 0x5C) = x22;
            field<s32>(attackShape, 0x64) = x21;
            field<s32>(attackShape, 0x60) = z5;
            field<f32>(attackShape, 0x68) = x22;
            field<s32>(attackShape, 0x6C) = z5;
            attackShape->update();
            bodyShape->mPosition.x = flt(x21);
            bodyShape->mPosition.y = x22;
            bodyShape->mPosition.z = flt(z5);
            s32 v7 = field<s32>(attackShape, 0x70);
            field<s32>(bodyShape, 0x58) = x21;
            field<f32>(bodyShape, 0x5C) = x22;
            field<s32>(bodyShape, 0x64) = x21;
            field<s32>(bodyShape, 0x60) = z5;
            field<f32>(bodyShape, 0x68) = x22;
            field<s32>(bodyShape, 0x70) = v7;
            field<s32>(bodyShape, 0x6C) = z5;
            bodyShape->update();
        }
    }
    CollisionShape* flatShape = mFlatShape;
    if (flatShape && mIsOnWall) {
        f32 flatShapeHalfHeight = mFlatShapeHalfHeight;
        y = mWallPosition.y;
        f32 z6 = mWallPosition.z;
        flatShape->mPosition.x = mWallPosition.x;
        flatShape->mPosition.y = y + flatShapeHalfHeight;
        flatShape->mPosition.z = z6;
        mFlatShape->update();
        mIsArrowInFront = false;
        mIsArrowBehind = false;
        checkHitInRoom(mFlatShape, NULL, 0x1000, (ContactDelegate*)&mFlatContactDelegate, NULL);
    }
}

// Floats at a distance from the player during the rally and moves toward where the ball will pass.
void EnemyMediumGanon::updateRallyMove(bool avoidsPlayerX)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    f32 x23;
    f32 x24;
    f32 y;
    ObjMediumGanonBall* objMediumGanonBall = getBall(0);
    mIsFloating = true;
    chaseRate(&mFloatRate, 1.0f, 0.1f, 0.0f, 0.05f);
    s32 v2 = sMediumGanonFloatPhaseSpeed + mFloatPhase;
    mFloatPhase = v2;
    f32* p = &sSinCosTable[((u32)v2 >> 0x18) * 4];
    f32 x3 = mStartPosition.y + mFloatHeight + (*p + p[1] * ((f32)(u32)(v2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.4f;
    vector2.setSub(*Actor::getPlayerPosition(), mPosition);
    vector2.y = 0.0f;
    f32 x8 = vector2.x;
    f32 z = vector2.z;
    s32 angle = mAngle;
    f32 x9 = __builtin_sqrtf(x8 * x8 + z * z);
    if (x9 > 0.0f) {
        s32 v3 = angleOf(vector2);
        f32 x13 = vector2.x;
        angle = v3;
        f32 z2 = vector2.z;
        f32 x14 = x13 > 3.5f ? x13 - 3.5f : (x13 < -3.5f ? x13 + 3.5f : 0.0f);
        f32 x15 = __builtin_sqrtf(x14 * x14 + z2 * z2);
        f32 x16 = 0.0f;
        if (x15 > 5.0f) {
            x16 = 2.0f;
            if (x15 < 12.0f) x16 = (x15 - 5.0f) * 0.14285715f * x16;
        }
        chaseRate(&mCameraAddDistance, x16, 0.1f, 0.0f, 0.02f);
        vector4 = vector2;
        vector4.normalize();
        if (x9 < 6.5f) {
            x23 = 6.5f;
        } else {
            if (x9 <= 10.0f) {
                x24 = 0.0f;
                goto L75;
            }
            x23 = 10.0f;
        }
        x24 = x23 - x9;
    L75:;
        f32 x25 = x24 * 0.01f;
        if (x25 < -0.1f) {
            x25 = -0.1f;
        } else if (x25 > 0.1f) {
            x25 = 0.1f;
        }
        f32 x26 = mFloatRate * x25;
        mVelocity.x = mVelocity.x - vector4.x * x26;
        mVelocity.z = mVelocity.z - vector4.z * x26;
        vector5.setSub(mWallRing.mCenter, mPosition);
        f32 x31 = vector5.x;
        f32 z3 = vector5.z;
        f32 x32 = x31 * x31 + z3 * z3;
        if (x32 > 30.25f) {
            vector5.setMul(vector5, (__builtin_sqrtf(x32) - 5.5f) * 0.075f / __builtin_sqrtf(x32));
            f32 z4 = mVelocity.z;
            mVelocity.x += vector5.x;
            mVelocity.z = z4 + vector5.z;
        }
        if (avoidsPlayerX) {
            f32 x36 = vector2.x;
            if (!(x36 > 0.0f)) x36 = -x36;
            if (x36 < 9.0f) {
                f32 x37 = (9.0f - x36) * 0.11111111f * 0.025f;
                f32 x38 = mVelocity.x;
                mVelocity.x = vector4.x > 0.0f ? x38 - x37 : x38 + x37;
            }
        }
        y = mVelocity.y;
        f32 x39 = mVelocity.z * 0.85f;
        f32 x40 = (mPosition.y - x3) * 0.005f;
        mVelocity.x *= 0.85f;
        mVelocity.z = x39;
        mVelocity.y = (y - x40) * 0.85f;
    }
    if (objMediumGanonBall && (u8)objMediumGanonBall->mStateMachine.mState == cState_Wait) {
        vector6 = objMediumGanonBall->mVelocity;
        vector7.setSub(objMediumGanonBall->mPosition, mPosition);
        makeVector(&vector3, mAngle, 1.0f);
        vector3.y = 0.0f;
        f32 x49 = vector7.x * vector3.x + vector7.y * 0.0f + vector7.z * vector3.z;
        vector6.normalize();
        vector7.setMulAdd(-(vector7.z * vector6.z + (vector7.x * vector6.x + vector7.y * vector6.y)), vector6, vector7);
        f32 x57 = 1.0f;
        vector7.y = 0.0f;
        if (x49 <= 0.0f) {
            x57 = 0.0f;
        } else if (!(x49 >= 4.0f)) {
            x57 = 1.0f * (x49 - 0.0f) / 4.0f + 0.0f;
        }
        f32 x58 = vector7.x;
        f32 z5 = vector7.z;
        if (__builtin_sqrtf(x58 * x58 + 0.0f * 0.0f + z5 * z5) < 4.5f) {
            f32 z6 = vector7.z;
            vector.x = vector7.x;
            vector.y = 0.0f;
            vector.z = z6;
            vector.setMul(vector, x57 * 0.01f);
            mVelocity.setAdd(mVelocity, vector);
        }
    }
    chaseRate(&mAngle, angle, 0, 0x2222222, 0.125f);
    if (mIsDodging) {
        mIsDodging = false;
        mStateMachine.change(cState_WarpAway2nd);
    }
}

// Throws fire from one wall after the other around the arena; true when all is thrown.
bool EnemyMediumGanon::updateFireAttack()
{
    s32 b64[14];
    f32 x13;
    s32 v12;
    f32 x;
    if ((u32)mFireRound <= 5) {
        u32 time = mFireTimer.mTime;
        if (mFireTimer.mDuration > time) {
            mFireTimer.mTime = (s32)time + 1;
        } else {
            field<s32>(b64, 0x24) = (s32)&mFireWallOffset;
            field<s32>(b64, 0x18) = (s32)&mWallRing;
            s32 wallNum = mWallRing.mWallNum;
            s32 fireStartWall = mFireStartWall;
            s32 fireWallOffset = mFireWallOffset;
            if (!mIsFireForward) fireWallOffset = wallNum - fireWallOffset;
            s32 wall = (fireWallOffset + fireStartWall) % wallNum;
            field<s32>(b64, 0x10) = mWallRing.getAngle(wall) + (s32)(s32)0x80000000;
            sead::Vector3f* wallCenter = mWallRing.getWallCenter(wall);
            mWallMoveStart.x = wallCenter->x;
            mWallMoveStart.y = wallCenter->y;
            mWallMoveStart.z = wallCenter->z;
            s32 fireRound = mFireRound;
            field<s32>(b64, 0x8) = (s32)&mLinks[209];
            if (fireRound < 3) {
                mFireTimer.mDuration = 0xF;
                mFireTimer.mRate = 0.06666667f;
                mFireTimer.mTime = 0;
                field<s32>(b64, 0x8) = mId;
                field<s32>(b64, 0x0) = mFireNum;
                requestMediumFire((sead::Vector3f*)field<s32>(b64, 0x18), (s32*)((s32)b64 + 8), (s32*)((s32)b64 + 16), false, false, field<s32>(b64, 0x0));
            } else {
                mFireTimer.mDuration = 0x14;
                mFireTimer.mRate = 0.05f;
                mFireTimer.mTime = 0;
                s32 v4 = mFireRound - 3;
                s32 v5 = mFireNum + 1 & 3;
                s32 v6 = v4 + 1;
                field<s32>(b64, 0x2C) = mId;
                if (v5 == 0) {
                    v4 = 1;
                    v6 = v4;
                }
                field<s32>(b64, 0x0) = v4;
                requestMediumFire((sead::Vector3f*)field<s32>(b64, 0x18), (s32*)((s32)b64 + 0x2C), (s32*)((s32)b64 + 16), false, false, field<s32>(b64, 0x0));
                field<s32>(b64, 0x10) += (s32)(s32)0x80000000;
                s32 v9 = field<s32>(field<s32>(b64, 0x8), 0xCC);
                field<s32>(b64, 0x0) = v6;
                field<s32>(b64, 0x2C) = v9;
                requestMediumFire((sead::Vector3f*)field<s32>(b64, 0x18), (s32*)((s32)b64 + 0x2C), (s32*)((s32)b64 + 16), false, false, field<s32>(b64, 0x0));
            }
            mFireNum++;
            s32 fireWallOffset2 = mFireWallOffset;
            if (fireWallOffset2 < wallNum) field<s32>(field<s32>(b64, 0x24), 0x0) = fireWallOffset2 + 1;
            if (mFireWallOffset == wallNum) {
                s32 fireRound2 = mFireRound;
                if (mPhase == 0) {
                    if (fireRound2 >= 2) goto LBA;
                    mFireRound = fireRound2 + 1;
                    x13 = 0.033333335f;
                    mIsFireForward = !mIsFireForward ? 1 : 0;
                    v12 = 0;
                    mFireTimer.mDuration = 0x1E;
                } else {
                    if (fireRound2 >= 5) goto LBA;
                    mFireRound = fireRound2 + 1;
                    x13 = 0.016666668f;
                    mIsFireForward = !mIsFireForward ? 1 : 0;
                    v12 = 0;
                    mFireTimer.mDuration = 0x3C;
                }
                mFireTimer.mRate = x13;
                mFireTimer.mTime = v12;
                mFireWallOffset = 0;
                goto L93;
            LBA:;
                mFireRound = 6;
            }
        }
    L93:;
        s32 framesLeft = mFireTimer.mDuration - mFireTimer.mTime;
        if (framesLeft <= 1) framesLeft = 1;
        copy<3>((void*)((s32)b64 + 0x18), &mWallMoveStart);
        ((sead::Vector3f*)((s32)b64 + 0x28))->setSub(*(sead::Vector3f*)((s32)b64 + 0x18), mPosition);
        copy<3>((void*)((s32)b64 + 0xC), (void*)((s32)b64 + 0x28));
        ((sead::Vector3f*)((s32)b64 + 0x24))->setMul(*(sead::Vector3f*)((s32)b64 + 0xC), 1.0f / (f32)framesLeft);
        copy<3>(b64, (void*)((s32)b64 + 0x24));
        mPosition.setAdd(mPosition, *(sead::Vector3f*)b64);
    }
    return mFireRound == 6 ? 1 : 0;
}

s32 EnemyMediumGanon::chooseWarpState()
{
    u32 roll = sPadMgr->mRandom.getU32(0x64);
    if (!mWarpsInDark) {
        f32 lifeRate_ = getLifeRate();
        if (lifeRate_ > 0.8f || lifeRate_ > 0.5f || (s32)roll >= 0x14) return 9;
    }
    return 0xB;
}

void EnemyMediumGanon::onBallDelete()
{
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

void EnemyMediumGanon::executeAttackHarai()
{
    sead::Vector3f toPlayer3;
    sead::Vector3f toPlayer;
    f32 timeRate;
    u32 time3;
    Timer* timer;
    s32 holdFrames;
    s32 v26;
    u32 roll;
    s32 continueChance;
    u32 roll2;
    s32 warpChance;
    s32 chargeFrames2;
    u32 roll3;
    s32 warpChance2;
    bool isStartEnd2;
    s32 chargeFrames3;
    u32 time4;
    f32 timeRate2;
    bool isStartEnd;
    u32 roll4;
    s32 warpChance3;
    s32 chargeFrames;
    s32 v7;
    u32 roll5;
    s32 warpChance4;
    u32 time;
    f32 lifeRate_ = getLifeRate();
    s32 lifeLevel = lifeRate_ > 0.8f ? 0 : (lifeRate_ > 0.5f ? 1 : 2);
    Actor* foundTrident = sActorMgr->mTable.findById(mTridentId);
    if (!foundTrident) foundTrident = NULL;
    Actor* trident = foundTrident;
    s32 v2 = getAnim() - 8;
    switch (v2) {
    case 0: case 1:
        isStartEnd = isAnimEnd();
        if (isStartEnd) {
            s32 anim2 = getAnim();
            if (anim2 == 9) {
                chargeFrames = lerpByLife(0, 0);
                v7 = 0;
                mAttackTimer.mDuration = chargeFrames;
                if (chargeFrames == 0) goto L4B;
            } else {
                chargeFrames = lerpByLife(0x2D, 0x1E);
                v7 = 0;
                mAttackTimer.mDuration = chargeFrames;
                if (chargeFrames == 0) goto L4B;
            }
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
            goto L4D;
        L4B:;
            mAttackTimer.mRate = 0.0f;
        L4D:;
            mAttackTimer.mTime = v7;
            playAnim(0xA, -1, 0);
        }
        break;
    case 2:
        break;
    case 3:
        v2 = isAnimEnd();
        if (v2 == 0) {
            if (!trident) return;
            v2 = field<u8>(trident, 0x509);
            if (v2 == 0) return;
            goto L1EC;
        }
        playAnim(0xC, 0, 0);
        if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
        timer = &mAttackTimer;
        holdFrames = lerpByLife(0xF, 0);
        v26 = 0;
        timer->mDuration = holdFrames;
        if (holdFrames == 0) goto L1E4;
        goto L1DE;
    case 4:
        time3 = mAttackTimer.mTime;
        if (mAttackTimer.mDuration > time3) goto L99;
        if (!mHasBlockedSword) {
            playAnim(0xD, 0x18, 0);
            return;
        }
        mHasBlockedSword = false;
        if (lifeLevel <= 0) goto L235;
        roll = sPadMgr->mRandom.getU32(0x64);
        continueChance = lerpByLife(0x19, 0x4B);
        if (continueChance <= (s32)roll) goto L235;
        roll2 = sPadMgr->mRandom.getU32(0x64);
        warpChance = lerpByLife(0x32, 0x50);
        if (warpChance > (s32)roll2) goto L22E;
        chargeFrames2 = toInt(getAnimFrameMax()) + 0x1E;
        mAttackTimer.mDuration = chargeFrames2;
        if (chargeFrames2 == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames2;
        }
        mAttackTimer.mTime = 0;
        playAnim(0xE, 8, 0);
        mJointCallback.setMode(2);
        return;
    case 5:
        v2 = isAnimEnd();
        if (v2 == 0) return;
        if (!mHasBlockedSword) goto L153;
        mHasBlockedSword = false;
        if (lifeLevel < 1) goto L235;
        roll3 = sPadMgr->mRandom.getU32(0x64);
        warpChance2 = lerpByLife(0x23, 0x3C);
        if (warpChance2 <= (s32)roll3) goto L235;
        goto L22E;
    case 6:
        isStartEnd2 = isAnimEnd();
        if (!isStartEnd2) goto L176;
        playAnim(0xF, 0, 0);
        chargeFrames3 = lerpByLife(0xA, 0);
        mAttackTimer.mDuration = chargeFrames3;
        if (chargeFrames3 == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames3;
        }
        mAttackTimer.mTime = 0;
        goto L176;
    case 7:
        goto L176;
    case 8:
        v2 = isAnimEnd();
        if (v2 == 0) {
            if (!trident) return;
            v2 = field<u8>(trident, 0x509);
            if (v2 == 0) return;
            goto L1EC;
        }
        playAnim(0x11, 0, 0);
        if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
        timer = &mAttackTimer;
        holdFrames = lerpByLife(0x14, 0xA);
        v26 = 0;
        timer->mDuration = holdFrames;
        if (holdFrames == 0) goto L1E4;
        goto L1DE;
    case 9:
        time3 = mAttackTimer.mTime;
        if (mAttackTimer.mDuration > time3) goto L99;
        if (!mHasBlockedSword) {
            playAnim(0x12, 0x18, 0);
            return;
        }
        mHasBlockedSword = false;
        if (lifeLevel < 1) goto L235;
        roll4 = sPadMgr->mRandom.getU32(0x64);
        warpChance3 = lerpByLife(0x19, 0x4B);
        if (warpChance3 <= (s32)roll4) goto L235;
        goto L22E;
    case 10:
        v2 = isAnimEnd();
        if (v2 == 0) return;
        if (!mHasBlockedSword) goto L153;
        mHasBlockedSword = false;
        if (lifeLevel < 1) goto L235;
        roll5 = sPadMgr->mRandom.getU32(0x64);
        warpChance4 = lerpByLife(0x23, 0x3C);
        if (warpChance4 <= (s32)roll5) goto L235;
        goto L22E;
    default:
        return;
    }
    time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        u32 duration = mStateTimer.mDuration;
        sead::Vector3f* vector3f = playerPosition;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                timeRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L6C;
            }
        }
        timeRate = 0.0f;
    L6C:;
        s32 angle = mAngle;
        f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
        s32 turnSpeed = toInt((1.0f + -0.19999999f * ((1.0f - (p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f))) * 0.5f)) * 59652324.0f);
        updateDirections();
        toPlayer.setSub(*vector3f, mPosition);
        toPlayer.y = 0.0f;
        chaseRate(&mAngle, angleOf(toPlayer), 0, turnSpeed, (1.0f - timeRate) * 0.5f);
    }
    time3 = mAttackTimer.mTime;
    if (mAttackTimer.mDuration > time3) goto L99;
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_Swing, 0x1E);
    playSE(sead::SafeString("SE_MediumGanon_ATTACK_HARAI"), NULL);
    playAnim(0xB, 2, 0);
    mJointCallback.setMode(0);
    return;
L176:;
    time4 = mStateTimer.mTime;
    if (time4 < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time4 + 1;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        u32 duration2 = mStateTimer.mDuration;
        sead::Vector3f* vector3f2 = playerPosition2;
        if ((s32)duration2 != 0) {
            u32 time5 = mStateTimer.mTime;
            if ((s32)time5 != 0) {
                timeRate2 = duration2 <= time5 ? 1.0f : (f32)(u32)time5 * mStateTimer.mRate;
                goto L18F;
            }
        }
        timeRate2 = 0.0f;
    L18F:;
        updateDirections();
        toPlayer3.setSub(*vector3f2, mPosition);
        toPlayer3.y = 0.0f;
        chaseRate(&mAngle, angleOf(toPlayer3), 0, 0x38E38E3, (1.0f - timeRate2) * 0.5f);
    }
    time3 = mAttackTimer.mTime;
    if (mAttackTimer.mDuration > time3) goto L99;
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_Swing, 0x1E);
    playSE(sead::SafeString("SE_MediumGanon_ATTACK_HARAI_2_MID"), NULL);
    playAnim(16, 2, 0);
    mJointCallback.setMode(0);
    return;
L1EC:;
    mPosition.setMulAdd(0.05f, *(sead::Vector3f*)((u8*)trident + 0x484), mPosition);
    return;
L1E4:;
    timer->mRate = 0.0f;
    goto LD4;
L1DE:;
    timer->mRate = 1.0f / (f32)(u32)holdFrames;
LD4:;
    timer->mTime = v26;
    return;
L99:;
    v2 = (s32)time3 + 1;
    mAttackTimer.mTime = v2;
    return;
L153:;
    mStateMachine.change(cState_Wait);
    return;
L235:;
    mStateMachine.change(chooseWarpState());
    return;
L22E:;
    mStateMachine.change(cState_WarpToPlayer);
    return;
}

void EnemyMediumGanon::executeAttackMagic()
{
    s32 a3;                                                 // the declaration lacks this one
    s32 wall;
    sead::Vector3f toCenter;
    sead::Vector3f toPlayer;
    s32 v;
    s32 v4;
    f32 newTimerRate;
    u32 time3;
    bool farWarpPosition;
    u32 time4;
    s32 v13;
    u32 duration2;
    u32 time5;
    f32 newAlpha;
    s16 life;
    f32 moveRate;
    u32 time;
    u32 duration;
    u8 v5;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 tridentId = mTridentId;
    sActorMgr->mTable.findById(tridentId);
    u32 step = mStep;
    f32 rate = 0.0f;
    switch (step) {
    case 0:
        time = mStateTimer.mTime;
        duration = mStateTimer.mDuration;
        if (time < duration) mStateTimer.mTime = (s32)time + 1;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
        }
        setAlpha(1.0f - rate);
        step = mStateTimer.mTime;
        if (step < mStateTimer.mDuration) return;
        newTimerRate = 0.022222223f;
        v4 = 0;
        mStateTimer.mDuration = 0x2D;
        break;
    case 1:
        time3 = mStateTimer.mTime;
        if (mStateTimer.mDuration > time3) goto L4E;
        mFireTimer.mDuration = 0;
        mFireTimer.mRate = rate;
        mFireTimer.mTime = 0;
        mFireWallOffset = 0;
        mIsFireForward = true;
        mFireNum = 0;
        v5 = mPhase;
        if (v5 != 0) mFireRound = 3;
        if (v5 == 0) mFireRound = 0;
        toCenter.setSub(mWallRing.mCenter, mPosition);
        mWallRing.castRayFromCenter(angleOf(toCenter) + (s32)(s32)0x80000000, &wall);
        mFireStartWall = wall;
        mWallMoveStart = mPosition;
        mStep++;
        return;
    case 2:
        step = updateFireAttack();
        if ((s32)step == 0) return;
        v4 = 0;
        newTimerRate = 0.016666668f;
        mStateTimer.mDuration = 0x3C;
        break;
    case 3:
        step = isAnyMediumFireActive(step, tridentId, v, a3);
        if ((s32)step != 0) return;
        time3 = mStateTimer.mTime;
        if (mStateTimer.mDuration > time3) goto L4E;
        farWarpPosition = getFarWarpPosition(&mMoveTarget);
        if (farWarpPosition) {
            lerp(&mPosition, &mPosition, &mMoveTarget, 0.5f);
            mMoveStart = mPosition;
        }
        mStateTimer.mDuration = 0x28;
        mStateTimer.mRate = 0.025f;
        mStateTimer.mTime = 0;
        mMoveTimer.mDuration = 0x4B;
        mMoveTimer.mRate = 0.013333334f;
        mMoveTimer.mTime = 0;
        mStep++;
        return;
    case 4:
        time4 = mStateTimer.mTime;
        if (time4 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time4 + 1;
            goto L112;
        }
        mStateTimer.mDuration = 0x23;
        mStateTimer.mRate = 0.028571429f;
        mStateTimer.mTime = 0;
        mEventPlayer.playNamed("WarpOut");
        toPlayer.setSub(*playerPosition, mMoveTarget);
        v13 = angleOf(toPlayer);
        mTargetAngle = v13;
        mAngle = v13;
        changeMaterialAnim(2, false);
        updateMaterialAnim(1);
        mEnemyFlags |= 0x200;
        mStep++;
        goto L112;
    case 5:
        duration2 = mStateTimer.mDuration;
        time5 = mStateTimer.mTime;
        if (time5 < duration2) mStateTimer.mTime = (s32)time5 + 1;
        if ((s32)duration2 != 0) {
            u32 time6 = mStateTimer.mTime;
            if ((s32)time6 != 0) {
                newAlpha = duration2 <= time6 ? 1.0f : (f32)(u32)time6 * mStateTimer.mRate;
                goto LF9;
            }
        }
        newAlpha = rate;
    LF9:;
        setAlpha(newAlpha);
        if (mStateTimer.mTime < mStateTimer.mDuration) goto L112;
        life = mLife;
        if (life > 0xC0) {
            mPhase = 0;
        } else {
            mPhase = life > 0x60 ? 1 : 2;
        }
        mStateMachine.change(cState_RallyWait);
        return;
    default:
        if (0 == 0) return;
        goto L112;
    }
    mStateTimer.mRate = newTimerRate;
    mStateTimer.mTime = v4;
    step = mStep + 1;
    mStep = step;
    return;
L4E:;
    mStateTimer.mTime = (s32)time3 + 1;
    return;
L112:;
    u32 duration3 = mMoveTimer.mDuration;
    u32 time7 = mMoveTimer.mTime;
    if (time7 < duration3) mMoveTimer.mTime = (s32)time7 + 1;
    if ((s32)duration3 != 0) {
        u32 time8 = mMoveTimer.mTime;
        if ((s32)time8 != 0) {
            moveRate = duration3 <= time8 ? 1.0f : (f32)(u32)time8 * mMoveTimer.mRate;
            goto L123;
        }
    }
    moveRate = rate;
L123:;
    lerp(&mPosition, &mMoveStart, &mMoveTarget, hermite(rate, rate, 1.0f, rate, moveRate));
}

void EnemyMediumGanon::executeAttackTsuki()
{
    sead::Vector3f toPlayer;
    s32 handle[2];
    u32 time3;
    s32 holdFrames;
    bool isStartEnd;
    u32 time;
    f32 timeRate;
    f32 x = getLifeRate();
    s32 lifeLevel = 1;
    if (x > 0.8f) {
        lifeLevel = 0;
    } else if (x <= 0.5f) {
        lifeLevel = 2;
    }
    Actor* foundTrident = sActorMgr->mTable.findById(mTridentId);
    if (!foundTrident) foundTrident = NULL;
    Actor* trident = foundTrident;
    s32 v2 = getAnim() - 3;
    switch (v2) {
    case 0:
        isStartEnd = isAnimEnd();
        if (isStartEnd) {
            playAnim(4, 0, 0);
            s32 chargeFrames = (s32)sPadMgr->mRandom.getU32(0) + 5;
            mAttackTimer.mDuration = chargeFrames;
            if (chargeFrames == 0) {
                mAttackTimer.mRate = 0.0f;
            } else {
                mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
            }
            mAttackTimer.mTime = 0;
        }
        break;
    case 1:
        break;
    case 2:
        v2 = isAnimEnd();
        if (v2 == 0) {
            if (!trident) return;
            v2 = field<u8>(trident, 0x509);
            if (v2 == 0) return;
            mPosition.setMulAdd(0.1f, *(sead::Vector3f*)((u8*)trident + 0x484), mPosition);
            return;
        }
        playAnim(6, 0, 0);
        if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
        holdFrames = lerpByLife(0, 0);
        mAttackTimer.mDuration = holdFrames;
        if (holdFrames == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)holdFrames;
        }
        mAttackTimer.mTime = 0;
        return;
    case 3:
        time3 = mAttackTimer.mTime;
        if (mAttackTimer.mDuration > time3) goto L89;
        if (mHasBlockedSword && lifeLevel >= 1) {
            u32 roll = sPadMgr->mRandom.getU32(0x64);
            s32 swingChance = lerpByLife(0x19, 0x4B);
            if (swingChance > (s32)roll) {
                mHasBlockedSword = false;
                mStateMachine.change(cState_AttackHarai);
                return;
            }
        }
        playAnim(7, 0x18, 0);
        return;
    case 4:
        v2 = isAnimEnd();
        if (v2 == 0) return;
        if (mHasBlockedSword) {
            mHasBlockedSword = false;
            f32 lifeRate7 = getLifeRate();
            if (lifeRate7 <= 0.8f) {
                mStateMachine.change(chooseWarpState());
                return;
            }
        }
        mStateMachine.change(cState_Wait);
        return;
    default:
        return;
    }
    time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        u32 duration = mStateTimer.mDuration;
        sead::Vector3f* vector3f = playerPosition;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                timeRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L5E;
            }
        }
        timeRate = 0.0f;
    L5E:;
        s32 angle = mAngle;
        f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
        s32 turnSpeed = toInt((1.0f + -0.19999999f * ((1.0f - (p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f))) * 0.5f)) * 59652324.0f);
        updateDirections();
        toPlayer.setSub(*vector3f, mPosition);
        toPlayer.y = 0.0f;
        chaseRate(&mAngle, angleOf(toPlayer), 0, turnSpeed, (1.0f - timeRate) * 0.5f);
    }
    time3 = mAttackTimer.mTime;
    if (mAttackTimer.mDuration <= time3) {
        if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_Thrust, 0x1E);
        playSE(sead::SafeString("SE_MediumGanon_ATTACK_TSUKI"), NULL);
        playAnim(5, 2, 0);
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        if (effectUser) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)handle, effectUser, "AttackTsuki");
        mJointCallback.setMode(0);
        return;
    }
L89:;
    v2 = (s32)time3 + 1;
    mAttackTimer.mTime = v2;
}

void EnemyMediumGanon::exitHitBall(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitWallOut(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
    mEnemyFlags |= 7;
    mIsInWall = false;
    mVsCameraTimer.mDuration = 0;
    mVsCameraTimer.mRate = 0.0f;
    mVsCameraTimer.mTime = 0;
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) ((StateMachine<ObjMediumGanonTrident>*)((u8*)trident + 0x40C))->change(ObjMediumGanonTrident::cState_Parent);
    s32 v5 = data_006981CC;
    s32 v6 = data_006981D0;
    mBodyHitDelegate.mOwner = this;
    mBodyHitDelegate.mFunction[0] = v5;
    mBodyHitDelegate.mFunction[1] = v6;
    s32 v7 = data_006981D4;
    s32 v8 = data_006981D8;
    mBodyFilterDelegate.mOwner = this;
    mBodyFilterDelegate.mFunction[0] = v7;
    mBodyFilterDelegate.mFunction[1] = v8;
}

void EnemyMediumGanon::enterHitBall()
{
    s32 swingsRight;
    f32 x;
    mEnemyFlags |= 0x87;
    if (!mSwingsRight) {
        changeAnim(0x1C, 2, 0);
        swingsRight = 1;
    } else {
        changeAnim(0x1D, 2, 0);
        swingsRight = 0;
    }
    mSwingsRight = swingsRight;
    ObjMediumGanonBall* ball = getBall(0);
    if (ball) {
        ball->hitBack();
        mRecoilVelocity = ball->mVelocity;
        setLength(&mRecoilVelocity, -0.08f);
        mRecoilRate = 0.96f;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mGravity = 0.0f;
    mStateTimer.mDuration = 0x14;
    mStateTimer.mRate = 0.05f;
    mStateTimer.mTime = 0;
}

void EnemyMediumGanon::enterWallOut()
{
    sead::Vector3f center;
    sead::Vector3f toCenter;
    sead::Vector3f start;
    sead::Vector3f fromCenter;
    f32 x;
    killMediumFires();
    mEvent.mEventCameraParam = 0x2A;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mWallCameraDelegate;
    mEvent.start(0, 0, false);
    AnimRequest request(2, 0, false);
    mFlatAnimator->play(&request);
    mWallSpeed = 0.0f;
    disableContact();
    mIsInWall = true;
    center = mWallRing.mCenter;
    toCenter.setSub(center, mWallPosition);
    toCenter.normalize();
    fromCenter.setSub(mWallPosition, mWallRing.mCenter);
    mAngle = angleOf(fromCenter) + (s32)(s32)0x80000000;
    mWallOutPosition = mWallPosition;
    mWallOutPosition.setMulAdd(3.5f, toCenter, mWallOutPosition);
    start = mWallPosition;
    start.setMulAdd(-1.0f, toCenter, start);
    mPosition = start;
    mWallMoveStart = mPosition;
    lerp(&mWallMoveMiddle, &mWallMoveStart, &mWallOutPosition, 0.5f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = 0;
    mJointCallback.setMode(0);
    mWallOutTimer.mDuration = 0x8C;
    mWallOutTimer.mRate = 0.007142857f;
    mWallOutTimer.mTime = 0;
    mMoveTimer.mDuration = 0x14;
    mMoveTimer.mRate = 0.05f;
    mMoveTimer.mTime = 0;
}

void EnemyMediumGanon::executeWallOutLast()
{
    s32 b78[23];
    f32 x;
    s32 angle;
    u32 time;
    u32 time2;
    u32 time3;
    u32 duration;
    f32 moveRate;
    u32 duration2;
    f32 fadeRate;
    u32 time6;
    s32 nextTime;
    u32 time7;
    u32 duration3;
    f32 moveRate2;
    u32 time9;
    AnimTrack* tracks;
    f32 frame;
    xlink::UserInstanceELink* effectUser;
    xlink::EventELink* effect;
    s32 effectId;
    s32 isEventEnd = mEvent.update();
    switch (mStep) {
    case 0:
        tracks = mFlatAnimator->mTracks;
        if (tracks->mIsLoop) goto L122;
        frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L122;
        } else if (frame != tracks->mEndFrame) {
            goto L122;
        }
        mStep = 1;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        ((sead::Vector3f*)b78)->setSub(mWallPosition, mWallRing.mCenter);
        mAngle = angleOf(*(sead::Vector3f*)b78) + (s32)(s32)0x80000000;
        mEnemyFlags |= 7;
        if (!mIsFlatMirrored) {
            changeAnim(0x26, -1, 0);
        } else {
            changeAnim(0x27, -1, 0);
        }
        startQuake(0xB4, 0.1f, 120.0f);
        copy<3>((void*)((s32)b78 + 16), &mWallPosition);
        effectUser = mEventPlayer.mEffects;
        if (!effectUser) goto L122;
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b78, effectUser, "OutImage");
        effect = (xlink::EventELink*)field<s32>(b78, 0x0);
        effectId = field<s32>(b78, 0x4);
        if (!effect) goto L122;
        field<s32>(b78, 0x14) = bits(mStartPosition.y);
        moveByAngle((sead::Vector3f*)((s32)b78 + 16), mAngle, 0.0f);
        angle = mAngle;
        field<s32>(b78, 0x4) = (s32)(s32)0xF8E38E38;
        field<s32>(b78, 0x8) = angle;
        field<s32>(b78, 0xC) = 0;
        makeMatrixXYZ((sead::Matrix34f*)((s32)b78 + 32), (s32*)((s32)b78 + 4), (sead::Vector3f*)((s32)b78 + 16));
        if (!effect || effect->mId != effectId) goto L122;
        effect->setMatrix((sead::Matrix34f*)((s32)b78 + 32));
        goto L122;
    case 1:
        time = mWallOutTimer.mTime;
        if (time < mWallOutTimer.mDuration) mWallOutTimer.mTime = (s32)time + 1;
        time2 = mMoveTimer.mTime;
        if (time2 < mMoveTimer.mDuration) mMoveTimer.mTime = (s32)time2 + 1;
        time3 = mWallOutTimer.mTime;
        if ((s32)time3 == 0xF) mIsInWall = false;
        if (time3 >= mWallOutTimer.mDuration) {
            mStateTimer.mDuration = 4;
            mStateTimer.mRate = 0.25f;
            mStateTimer.mTime = 0;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 2;
        }
        duration = mWallOutTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time4 = mWallOutTimer.mTime;
            if ((s32)time4 != 0) {
                moveRate = duration <= time4 ? 1.0f : (f32)(u32)time4 * mWallOutTimer.mRate;
                goto LA5;
            }
        }
        moveRate = 0.0f;
    LA5:;
        lerp(&mPosition, &mWallMoveStart, &mWallMoveMiddle, hermite(0.0f, 0.0f, 1.0f, 0.0f, moveRate));
        duration2 = mMoveTimer.mDuration;
        if ((s32)duration2 != 0) {
            u32 time5 = mMoveTimer.mTime;
            if ((s32)time5 != 0) {
                fadeRate = duration2 <= time5 ? 1.0f : (f32)(u32)time5 * mMoveTimer.mRate;
                goto LBE;
            }
        }
        fadeRate = 0.0f;
    LBE:;
        setAlpha(fadeRate);
        goto L122;
    case 2:
        time6 = mStateTimer.mTime;
        if (time6 >= mStateTimer.mDuration) {
            mWallOutTimer.mDuration = 0x12;
            mWallOutTimer.mRate = 0.055555556f;
            mWallOutTimer.mTime = 0;
            mStep = 3;
            goto L122;
        }
        nextTime = (s32)time6 + 1;
        break;
    case 3:
        time7 = mWallOutTimer.mTime;
        if (time7 < mWallOutTimer.mDuration) mWallOutTimer.mTime = (s32)time7 + 1;
        if (mWallOutTimer.mTime >= mWallOutTimer.mDuration) {
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 4;
        }
        duration3 = mWallOutTimer.mDuration;
        if ((s32)duration3 != 0) {
            u32 time8 = mWallOutTimer.mTime;
            if ((s32)time8 != 0) {
                moveRate2 = duration3 <= time8 ? 1.0f : (f32)(u32)time8 * mWallOutTimer.mRate;
                goto LFC;
            }
        }
        moveRate2 = 0.0f;
    LFC:;
        lerp(&mPosition, &mWallMoveMiddle, &mWallOutPosition, hermite(0.0f, 0.5f, 1.0f, 1.5f, moveRate2));
        goto L122;
    case 4:
        time9 = mStateTimer.mTime;
        if (time9 >= mStateTimer.mDuration) {
            mStep = 5;
            mEvent.end();
            goto L122;
        }
        nextTime = (s32)time9 + 1;
        break;
    case 5:
        if (isEventEnd == 0) goto L122;
        sPlayerMgr->requestWallOut(false);
        mStateMachine.change(cState_StunLast);
        return;
    default:
        goto L122;
    }
    mStateTimer.mTime = nextTime;
L122:;
    s32 anim = getAnim();
    if ((anim == 0x26 || getAnim() == 0x27) && isAnimEnd()) changeAnim(0x28, 0, 0);
}

void EnemyMediumGanon::executeWallSummons()
{
    sead::Vector3f fromCenter;
    f32 x;
    fromCenter.setSub(mWallPosition, mWallRing.mCenter);
    mWallRing.castRayFromCenter(angleOf(fromCenter), (s32*)&fromCenter);
    mWallRing.getAngle(bits(fromCenter.x));
    f32 wallSpeed = mWallSpeed;
    mWallSpeed = wallSpeed + -wallSpeed * 0.5f;
    s32 step = mStep;
    if (step == 0) {
        AnimTrack* tracks = mFlatAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L43;
            } else if (frame != tracks->mEndFrame) {
                goto L43;
            }
            mStep = 1;
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            summonSoldiers(&mWallPosition);
        }
    } else if (step == 1) {
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mStateMachine.change(mPhase >= 2 ? 0x17 : 0x16);
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    }
L43:;
    mVelocity.y = 0.0f;
}

void EnemyMediumGanon::executeWarpAway2nd()
{
    s32 b48[2];
    sead::Vector3f toPlayer;
    s32 v5;
    s32 v;
    s32 v2;
    f32 moveRate;
    f32 newAlpha;
    f32 rate = 0.0f;
    chaseRate(&mCameraAddDistance, rate, 0.1f, rate, 0.02f);
    field<s32>(b48, 0x0) = (s32)Actor::getPlayerPosition();
    sActorMgr->mTable.findById(mTridentId);
    s32 childBallNum = sActorMgr->countActors(cActorId_ObjMediumGanonBallChild);
    s32 step = mStep;
    if (step == 0) {
        u32 time = mStateTimer.mTime;
        u32 duration = mStateTimer.mDuration;
        if (time < duration) mStateTimer.mTime = (s32)time + 1;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
        }
        setAlpha(1.0f - rate);
        step = mStateTimer.mTime;
        if ((u32)step < mStateTimer.mDuration) return;
        mStateTimer.mDuration = 0x28;
        mStateTimer.mRate = 0.025f;
        mStateTimer.mTime = 0;
        mMoveTimer.mDuration = 0x4B;
        mMoveTimer.mRate = 0.013333334f;
        mMoveTimer.mTime = 0;
    } else {
        if (step != 1) {
            if (step == 2) {
                u32 time3 = mStateTimer.mTime;
                if (time3 < mStateTimer.mDuration) {
                    mStateTimer.mTime = (s32)time3 + 1;
                } else {
                    mStateTimer.mDuration = 0x23;
                    mStateTimer.mRate = 0.028571429f;
                    mStateTimer.mTime = 0;
                    mEventPlayer.playNamed("WarpOut");
                    toPlayer.setSub(*(sead::Vector3f*)field<s32>(b48, 0x0), mMoveTarget);
                    s32 angle = angleOf(toPlayer);
                    mTargetAngle = angle;
                    mAngle = angle;
                    mStep++;
                }
            } else {
                if (step != 3) return;
                u32 time4 = mStateTimer.mTime;
                u32 duration2 = mStateTimer.mDuration;
                if (time4 < duration2) mStateTimer.mTime = (s32)time4 + 1;
                if ((s32)duration2 != 0) {
                    u32 time5 = mStateTimer.mTime;
                    if ((s32)time5 != 0) {
                        newAlpha = duration2 <= time5 ? 1.0f : (f32)(u32)time5 * mStateTimer.mRate;
                        goto L42;
                    }
                }
                newAlpha = rate;
            L42:;
                setAlpha(newAlpha);
                if (mStateTimer.mTime >= mStateTimer.mDuration) {
                    mStateMachine.change(cState_RallyWait);
                    return;
                }
            }
            u32 time6 = mMoveTimer.mTime;
            u32 duration3 = mMoveTimer.mDuration;
            if (time6 < duration3) mMoveTimer.mTime = (s32)time6 + 1;
            if ((s32)duration3 != 0) {
                u32 time7 = mMoveTimer.mTime;
                if ((s32)time7 != 0) {
                    moveRate = duration3 <= time7 ? 1.0f : (f32)(u32)time7 * mMoveTimer.mRate;
                    goto LDA;
                }
            }
            moveRate = rate;
        LDA:;
            lerp(&mPosition, &mMoveStart, &mMoveTarget, hermite(rate, rate, 1.0f, rate, moveRate));
            return;
        }
        step = isAnyMediumFireActive(step, v5, v, v2);
        if (step != 0) return;
        field<s32>(b48, 0x0) = (s32)data_00698260;
        step = sActorMgr->mTable.countIf(b48);
        if (step != 0) return;
        step = sActorMgr->countActors(cActorId_ObjMediumGanonBall);
        if (step != 0) return;
        step = sActorMgr->countActors(cActorId_ObjMediumGanonBallChild);
        if (step != 0 || (childBallNum == 0 ? 1 : 0) == 0) return;
        bool farWarpPosition = getFarWarpPosition(&mMoveTarget);
        if (farWarpPosition) {
            mMoveStart = mPosition;
            mMoveTarget.y = mMoveStart.y;
        }
    }
    mStep++;
    return;
}

void EnemyMediumGanon::disableContact()
{
    disableAttack();
    mEnemyFlags = mEnemyFlags & ~0x30 | 0x4000;
}

void EnemyMediumGanon::updateRushEffect()
{
    s32 effect[2];
    sead::Matrix34f effectMatrix;
    sead::Vector3f effectPosition;
    sead::Matrix34f rotation;
    sead::Vector3f direction;
    sead::Vector3f normal;
    f32 x;
    xlink::EventELink* event = mRushEffect.mEvent;
    if (mFlatAnimator->mTracks->mAnim == 1 && (u8)mStateMachine.mState == cState_WallAttack) {
        if (!event) {
            xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
            if (!effectUser) {
                mRushEffect.mId = 0;
                return;
            }
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Rush");
            mRushEffect = (*(xlink::HandleELink*)effect);
            if (!mRushEffect.mEvent) return;
        }
        playSENum("SE_MediumGanonFlat_RUSH_FX", &mWallPosition, 0, NULL);
        getRushEffectPosition(&effectPosition, &normal, &direction);
        bool isFlatMirrored = mIsFlatMirrored;
        makeRotationZXY(&rotation, 0, angleOf(direction), (s32)(isFlatMirrored ? (void*)(s32)0xF8E38E39 : (void*)0x71C71C7));
        effectMatrix.m[0][0] = 1.0f;
        effectMatrix.m[0][1] = 0.0f;
        effectMatrix.m[0][2] = 0.0f;
        effectMatrix.m[1][0] = 0.0f;
        effectMatrix.m[1][1] = 1.0f;
        effectMatrix.m[1][2] = 0.0f;
        effectMatrix.m[2][0] = 0.0f;
        effectMatrix.m[2][1] = 0.0f;
        effectMatrix.m[2][2] = 1.0f;
        effectMatrix.m[0][3] = effectPosition.x;
        effectMatrix.m[1][3] = effectPosition.y;
        effectMatrix.m[2][3] = effectPosition.z;
        multiplyMatrix(&effectMatrix, &effectMatrix, &rotation);
        xlink::EventELink* event2 = mRushEffect.mEvent;
        if (event2) {
            if (event2->mId == mRushEffect.mId) event2->setMatrix(&effectMatrix);
        }
    } else {
        if (event && event->mId == mRushEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mRushEffect.mEvent = NULL;
        mRushEffect.mId = 0;
    }
}

// Lets soldiers come out of the walls, three or five of them, counted from the wall in front.
void EnemyMediumGanon::summonSoldiers(sead::Vector3f* position)
{
    MediumGanonSummonArray summons;
    s32 buffer[17];
    s32 b48;
    s32 wall;
    sead::Vector3f toCenter;
    sead::Vector3f summonPosition;
    s32 parentId;
    s32 angle[2];
    f32 x;
    toCenter.setSub(mWallRing.mCenter, *position);
    mWallRing.castRayFromCenter(angleOf(toCenter), &wall);
    s32 v4 = 0;
    s32 i = 4;
    summons.mNum = 0;
    summons.mNumMax = 0;
    summons.mPtrs = NULL;
    summons.unk10 = NULL;
    summons.mFree = (MediumGanonSummon*)buffer;
    do {
        i--;
        buffer[v4] = (s32)&buffer[v4 + 2];
        v4 += 2;
    } while (i != 0);
    buffer[8] = 0;
    summons.unk10 = (MediumGanonSummon*)buffer;
    ((sead::PtrArrayImpl*)&summons)->setBuffer(5, &buffer[10]);
    u8 phase = mPhase;
    if (phase == 0 || phase == 1) {
        summons.add(0, 7);
        summons.add(4, 7);
        summons.add(8, 7);
    } else if (phase == 2) {
        summons.add(2, 7);
        summons.add(4, 7);
        summons.add(8, 7);
        summons.add(0xA, 7);
        summons.add(0, 7);
    }
    MediumGanonSummon** it = summons.mPtrs;
    s32 wallNum = mWallRing.mWallNum;
    MediumGanonSummon** end = &it[summons.mNum];
    while (it != end) {
        s32 summonWall = (*it)->mWallOffset + wall;
        if (summonWall >= wallNum) summonWall -= wallNum;
        sead::Vector3f* wallCenter = mWallRing.getWallCenter(summonWall);
        f32 x12 = wallCenter->x;
        f32 y = wallCenter->y;
        summonPosition.z = wallCenter->z;
        summonPosition.x = x12;
        summonPosition.y = y;
        field<s32>(angle, 0x0) = mWallRing.getAngle(summonWall);
        parentId = mId;
        MediumGanonSummon* summon = *it;
        b48 = 0;
        requestMediumSummons(&summonPosition, (s32*)angle, &parentId, (s16)summon->mKind, false, &b48, false);
        it = &it[1];
    }
}

void EnemyMediumGanon::exitReaction(s32 next)
{

}

void EnemyMediumGanon::exitStunLast(s32 next)
{
    if (mStateTimer.mTime < mStateTimer.mDuration && next == 0x21) return;
    mJointCallback.setMode(2);
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    changeHitAttr(mGuardHitAttr);
    disableAttack();
}

void EnemyMediumGanon::exitWallJump(s32 next)
{
    mWallJumpHeight = 0.0f;
    mWallJumpSpeed = 0.0f;
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::exitWarpAway(s32 next)
{
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
}

void EnemyMediumGanon::enterReaction()
{

}

void EnemyMediumGanon::enterStunLast()
{
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        setShapeAttribute(mBodyShape, 0, 0, 1);
        setShapeAttribute(mBody2Shape, 0, 0, 1);
        changeHitAttr(mDefaultHitAttr);
        disableAttack();
        mEnemyFlags |= 0x87;
        mStateTimer.mDuration = 0x258;
        mStateTimer.mRate = 0.0016666667f;
        mStateTimer.mTime = 0;
        mJointCallback.setMode(0);
        mStunStartLife = mLife;
        changeAnim(0x28, -1, 0);
        mPulseKind = mLife <= 0 ? 0 : 2;
    }
}

void EnemyMediumGanon::enterWallJump()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    mWallJumpHeight = 0.0f;
    mWallJumpSpeed = sMediumGanonWallJumpSpeed;
    f32 sMediumGanonWallJumpRunSpeed2 = sMediumGanonWallJumpRunSpeed;
    mWallSpeed = sMediumGanonWallJumpRunSpeed2;
    if (!mIsFlatMirrored) mWallSpeed = -sMediumGanonWallJumpRunSpeed2;
    mStep = 0;
    AnimRequest request(1, 0, false);
    mFlatAnimator->play(&request);
    mFlatAnimator->mTracks->mSpeed = sMediumGanonWallJumpAnimSpeed;
}

void EnemyMediumGanon::enterWarpAway()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0x84 | 1;
    playAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    if (getWarpAwayPosition(&mMoveTarget)) {
        mMoveStart = mPosition;
        toPlayer.setSub(*playerPosition, mMoveTarget);
        mTargetAngle = angleOf(toPlayer);
    }
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
    mEventPlayer.playNamed("WarpIn");
    mMoveTimer.mDuration = 0x55;
    mMoveTimer.mRate = 0.011764706f;
    mMoveTimer.mTime = 0;
    mStep = 0;
    mWalkSpeed = 0.0f;
    mIsDodging = false;
}

void EnemyMediumGanon::executeThrowTrident()
{
    sead::Vector3f target5;
    sead::Vector3f target4;
    sead::Vector3f target2;
    sead::Vector3f target;
    sead::Vector3f fromCenter;
    u32 time;
    sead::Vector3f* playerPosition2;
    u32 duration;
    sead::Vector3f* playerPosition3;
    f32 turnRate;
    u32 time3;
    u32 duration2;
    f32 fadeRate;
    u32 time5;
    u32 time6;
    u32 duration3;
    f32 newAlpha;
    s32 anim;
    u32 time8;
    f32 frame;
    f32 moveRate;
    f32 x;
    Actor* foundTrident = sActorMgr->mTable.findById(mTridentId);
    if (!foundTrident) foundTrident = NULL;
    Actor* trident = foundTrident;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    switch (mStep) {
    case 0:
        frame = getAnimFrame();
        if (frame <= 120.0f) {
            if (trident && field<u8>(trident, 0x410) == 0 && getAnimFrame() > 70.0f) {
                target = mPosition;
                target.y = mPosition.y + 0.5f;
                moveByAngle(&target, mAngle, 7.5f);
                fromCenter.setSub(target, mWallRing.mCenter);
                f32 x9 = fromCenter.x;
                f32 z = fromCenter.z;
                if (x9 * x9 + z * z > 64.0f) setLength(&fromCenter, 8.0f);
                target2.setAdd(mWallRing.mCenter, fromCenter);
                copy<3>((u8*)trident + 0x460, &target2);
                ((StateMachine<ObjMediumGanonTrident>*)((u8*)trident + 0x40C))->change(ObjMediumGanonTrident::cState_ThrowAttack);
            }
        } else {
            mStateTimer.mDuration = 0xA;
            mStateTimer.mRate = 0.1f;
            mStateTimer.mTime = 0;
            mEventPlayer.playNamed("WarpIn");
            mEnemyFlags = mEnemyFlags & ~0x84 | 1;
            mStep++;
        }
        time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mJointCallback.setMode(0);
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
        playerPosition2 = Actor::getPlayerPosition();
        duration = mStateTimer.mDuration;
        playerPosition3 = playerPosition2;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                turnRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L85;
            }
        }
        turnRate = 0.0f;
    L85:;
        updateDirections();
        target4.setSub(*playerPosition3, mPosition);
        target4.y = 0.0f;
        chaseRate(&mAngle, angleOf(target4), 0, 0x16C16C1, (1.0f - turnRate) * 0.2f);
        break;
    case 1:
        time3 = mStateTimer.mTime;
        duration2 = mStateTimer.mDuration;
        if (time3 < duration2) mStateTimer.mTime = (s32)time3 + 1;
        if ((s32)duration2 != 0) {
            u32 time4 = mStateTimer.mTime;
            if ((s32)time4 != 0) {
                fadeRate = duration2 <= time4 ? 1.0f : (f32)(u32)time4 * mStateTimer.mRate;
                goto LB4;
            }
        }
        fadeRate = 0.0f;
    LB4:;
        setAlpha(1.0f - fadeRate);
        if (mStateTimer.mTime < mStateTimer.mDuration) goto L15A;
        mStateTimer.mDuration = 0x28;
        mStateTimer.mRate = 0.025f;
        mStateTimer.mTime = 0;
        playAnim(0x14, 0, 0);
        setAnimSpeed(0.0f);
        mStep++;
        goto L15A;
    case 2:
        time5 = mStateTimer.mTime;
        if (time5 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time5 + 1;
            target5.setSub(*playerPosition, mMoveTarget);
            s32 angle = angleOf(target5);
            mTargetAngle = angle;
            mAngle = angle;
        }
        if (mStateTimer.mDuration > mStateTimer.mTime || !trident || !((ObjMediumGanonTrident*)trident)->tryCatch()) goto L15A;
        mStateTimer.mDuration = 0x23;
        mStateTimer.mRate = 0.028571429f;
        mStateTimer.mTime = 0;
        setAnimSpeed(1.0f);
        mEventPlayer.playNamed("WarpOut");
        mStep++;
        goto L15A;
    case 3:
        time6 = mStateTimer.mTime;
        duration3 = mStateTimer.mDuration;
        if (time6 < duration3) mStateTimer.mTime = (s32)time6 + 1;
        if ((s32)duration3 != 0) {
            u32 time7 = mStateTimer.mTime;
            if ((s32)time7 != 0) {
                newAlpha = duration3 <= time7 ? 1.0f : (f32)(u32)time7 * mStateTimer.mRate;
                goto L11F;
            }
        }
        newAlpha = 0.0f;
    L11F:;
        setAlpha(newAlpha);
        if (mStateTimer.mDuration > mStateTimer.mTime || field<u8>(trident, 0x410) != 0) goto L15A;
        mStep++;
        mEnemyFlags |= 128;
        mStateTimer.mDuration = 0x1E;
        mStateTimer.mRate = 0.033333335f;
        mStateTimer.mTime = 0;
        goto L15A;
    case 4:
        anim = getAnim();
        if ((anim == 0x14 || getAnim() == 0x16) && isAnimEnd()) playAnim(0, -1, 0);
        time8 = mStateTimer.mTime;
        if (time8 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time8 + 1;
            goto L15A;
        }
        mStateMachine.change(cState_Wait);
        return;
    default:
        if (1 != 0) goto L15A;
        break;
    }
    return;
L15A:;
    u32 time9 = mMoveTimer.mTime;
    u32 duration4 = mMoveTimer.mDuration;
    if (time9 < duration4) mMoveTimer.mTime = (s32)time9 + 1;
    if ((s32)duration4 != 0) {
        u32 time10 = mMoveTimer.mTime;
        if ((s32)time10 != 0) {
            moveRate = duration4 <= time10 ? 1.0f : (f32)(u32)time10 * mMoveTimer.mRate;
            goto L16E;
        }
    }
    moveRate = 0.0f;
L16E:;
    lerp(&mPosition, &mMoveStart, &mMoveTarget, hermite(0.0f, 0.0f, 1.0f, 0.0f, moveRate));
}

void EnemyMediumGanon::executeWallWaitLast()
{
    s32 b110[53];
    s32 isPlayerInWall;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    field<s32>(b110, 0x24) = (s32)sPlayerMgr2;
    if (sPlayerMgr2 && sPlayerMgr2->isPlayerScaled()) {
        isPlayerInWall = 1;
    } else {
        isPlayerInWall = 0;
    }
    updateWaitAngle(false);
    field<s32>(b110, 0x5C) = (s32)&mWallPosition;
    ((sead::Vector3f*)b110)->setSub(mWallPosition, mWallRing.mCenter);
    s32 ownAngle = angleOf(*(sead::Vector3f*)b110);
    ((sead::Vector3f*)((s32)b110 + 4))->setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
    s32 angleToPlayer = angleOf(*(sead::Vector3f*)((s32)b110 + 4)) - ownAngle;
    field<s32>(b110, 0x14) = (angleToPlayer ^ angleToPlayer >> 0x1F) - (angleToPlayer >> 0x1F);
    Animator* flatAnimator = mFlatAnimator;
    s32 isPlayerNear = 0;
    s32 anim = flatAnimator->mTracks->mAnim;
    if (mHasGuardedArrow == 1) {
        if (angleToPlayer < 0) mIsFlatMirrored = true;
        if (angleToPlayer >= 0) mIsFlatMirrored = false;
        mStep = 1;
        if (mIsFlatMirrored) {
            mWallSpeed = -0.25f;
        } else {
            mWallSpeed = 0.25f;
        }
    }
    f32 newSpeed = 0.175f;
    field<s32>(b110, 0x1C) = (s32)&mVsCameraTimer;
    if (anim == 6) {
        AnimTrack* tracks = flatAnimator->mTracks;
        newSpeed = 0.0f;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L67;
            } else if (frame != tracks->mEndFrame) {
                goto L67;
            }
            new ((void*)((s32)b110 + 0x74)) AnimRequest(0, 0, false);
            mFlatAnimator->play((AnimRequest*)((s32)b110 + 0x74));
            mStep = 0;
            goto L78;
        }
    L67:;
        f32* framePtr = &flatAnimator->mTracks->mFrame;
        bool isHitFrame = AnimTrack::isFramePassed(10.0f, *framePtr, framePtr[1], framePtr[3]);
        if (isHitFrame && isPlayerInWall != 0) {
            ((PlayerMgr*)field<s32>(b110, 0x24))->forceOutOfWall(-8);
            s32 vsCameraTimer = field<s32>(b110, 0x1C);
            field<s32>(vsCameraTimer, 0x4) = 0;
            field<f32>(vsCameraTimer, 0x8) = 0.0f;
            field<s32>(vsCameraTimer, 0x0) = 0;
        }
    }
L78:;
    s32 step = mStep;
    field<s32>(b110, 0x68) = (s32)&mWallSpeed;
    if (step == 0) {
        if (mVsCameraTimer.mDuration <= mVsCameraTimer.mTime && isPlayerInWall == 0) {
            u32 time = mStateTimer.mTime;
            if (mStateTimer.mDuration > time) {
                mStateTimer.mTime = (s32)time + 1;
            } else {
                s32 frames = (s32)sPadMgr->mRandom.getU32(0x1FE) + 0x5A;
                mStateTimer.mDuration = frames;
                if (frames == 0) {
                    mStateTimer.mRate = 0.0f;
                } else {
                    mStateTimer.mRate = 1.0f / (f32)(u32)frames;
                }
                mStateTimer.mTime = 0;
                mIsFlatMirrored = !mIsFlatMirrored ? 1 : 0;
            }
        } else {
            isPlayerNear = 1;
            s32 mirrorAngle = (s32)(mIsFlatMirrored ? (void*)0x38E38E3 : (void*)(s32)0xFC71C71D);
            if (angleToPlayer < mirrorAngle) {
                mIsFlatMirrored = true;
            } else {
                mIsFlatMirrored = false;
            }
            if (isPlayerInWall != 0 && sMediumGanonLastWallAttackRange > field<s32>(b110, 0x14) && anim != 6) {
                mWallSpeed = 0.3f;
                if (!mIsFlatMirrored) mWallSpeed = -0.3f;
                new (b110) AnimRequest(6, 0, false);
                mFlatAnimator->play((AnimRequest*)b110);
                playSEAt("SE_MediumGanonFlat_ATTACK", (sead::Vector3f*)field<s32>(b110, 0x5C), NULL);
            }
        }
        if (!mIsFlatMirrored) newSpeed = -newSpeed;
        f32* wallSpeed = (f32*)field<s32>(b110, 0x68);
        if (isPlayerNear != 0) newSpeed *= -0.3f;
        chaseRate(wallSpeed, newSpeed, 0.25f, 0.0f, 0.01f);
    } else if (step == 1) {
        chaseRate(&mWallSpeed, 0.0f, 0.25f, 0.0f, 0.01f);
        AnimTrack* tracks2 = mFlatAnimator->mTracks;
        if (!tracks2->mIsLoop) {
            f32 frame2 = tracks2->mFrame;
            if (!(tracks2->mSpeed >= 0.0f)) {
                if (!(frame2 <= 0.0f)) goto L11B;
            } else if (frame2 != tracks2->mEndFrame) {
                goto L11B;
            }
            new (b110) AnimRequest(0, 0, false);
            mFlatAnimator->play((AnimRequest*)b110);
            mStep = 0;
        }
    }
L11B:;
    ActorBase** it = (ActorBase**)mIsFlatMirrored;
    if ((u8)mStateMachine.mState == cState_WallWaitLast) {
        field<u8>(b110, 0xC) = (s32)it;
        field<s32>(b110, 0x8) = (s32)data_00698278;
        ActorTable* actorTable = &sActorMgr->mTable;
        it = actorTable->findNextIf((void*)((s32)b110 + 8), actorTable->mActors);
        if (it != sActorMgr->mTable.mEnd) {
            ActorBase* arrow = *it;
            if (arrow) {
                it = (ActorBase**)arrow->checkDerivedRuntimeTypeInfo(ObjFlatLightArrow::getRuntimeTypeInfoStatic());
                if (!it) arrow = NULL;
                if (arrow) {
                    it = (ActorBase**)((ObjFlatLightArrow*)arrow)->startEvent();
                    if (it) {
                        mEventArrowId = arrow->mId;
                        mStateMachine.change(cState_WallArrowEvent);
                        return;
                    }
                }
            }
        }
    }
    mVelocity.y = 0.0f;
}

void EnemyMediumGanon::executeWarpAwayDark()
{
    sead::Vector3f toPlayer;
    u32 time4;
    s32 angle;
    u32 duration2;
    u32 time5;
    f32 newAlpha;
    f32 moveRate;
    u32 time;
    u32 duration;
    u32 time3;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    sActorMgr->mTable.findById(mTridentId);
    sActorMgr->countActors(cActorId_ObjMediumGanonBallChild);
    u32 step = mStep;
    f32 rate = 0.0f;
    switch (step) {
    case 0:
        time = mStateTimer.mTime;
        duration = mStateTimer.mDuration;
        if (time < duration) mStateTimer.mTime = (s32)time + 1;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
        }
        setAlpha(1.0f - rate);
        step = mStateTimer.mTime;
        if (step >= mStateTimer.mDuration) {
            mStateTimer.mDuration = 0x1E;
            mStateTimer.mRate = 0.033333335f;
            mStateTimer.mTime = 0;
            mMoveTimer.mDuration = 0x4B;
            mMoveTimer.mRate = 0.013333334f;
            mMoveTimer.mTime = 0;
            step = mStep + 1;
            mStep = step;
        }
        break;
    case 1:
        time3 = mStateTimer.mTime;
        if (time3 >= mStateTimer.mDuration) {
            ObjMediumGanonMagicDark::startAttack();
            mStep++;
            return;
        }
        step = (s32)time3 + 1;
        mStateTimer.mTime = step;
        break;
    case 2:
        step = ObjMediumGanonMagicDark::isFinished();
        if ((s32)step != 0) {
            bool warpAwayPosition = getWarpAwayPosition(&mMoveTarget);
            if (warpAwayPosition) {
                lerp(&mPosition, &mPosition, &mMoveTarget, 0.5f);
                mMoveStart = mPosition;
            }
            mStateTimer.mDuration = 0x28;
            mStateTimer.mRate = 0.025f;
            mStateTimer.mTime = 0;
            mStep++;
            return;
        }
        break;
    case 3:
        time4 = mStateTimer.mTime;
        if (time4 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time4 + 1;
            goto LC2;
        }
        mStateTimer.mDuration = 0x23;
        mStateTimer.mRate = 0.028571429f;
        mStateTimer.mTime = 0;
        mEventPlayer.playNamed("WarpOutDark");
        toPlayer.setSub(*playerPosition, mMoveTarget);
        angle = angleOf(toPlayer);
        mTargetAngle = angle;
        mAngle = angle;
        mStep++;
        goto LC2;
    case 4:
        duration2 = mStateTimer.mDuration;
        time5 = mStateTimer.mTime;
        if (time5 < duration2) mStateTimer.mTime = (s32)time5 + 1;
        if ((s32)duration2 != 0) {
            u32 time6 = mStateTimer.mTime;
            if ((s32)time6 != 0) {
                newAlpha = duration2 <= time6 ? 1.0f : (f32)(u32)time6 * mStateTimer.mRate;
                goto LB2;
            }
        }
        newAlpha = rate;
    LB2:;
        setAlpha(newAlpha);
        if (mStateTimer.mTime < mStateTimer.mDuration) goto LC2;
        mStateMachine.change(cState_Wait);
        return;
    default:
        if (0 != 0) goto LC2;
        break;
    }
    return;
LC2:;
    u32 duration3 = mMoveTimer.mDuration;
    u32 time7 = mMoveTimer.mTime;
    if (time7 < duration3) mMoveTimer.mTime = (s32)time7 + 1;
    if ((s32)duration3 != 0) {
        u32 time8 = mMoveTimer.mTime;
        if ((s32)time8 != 0) {
            moveRate = duration3 <= time8 ? 1.0f : (f32)(u32)time8 * mMoveTimer.mRate;
            goto LD3;
        }
    }
    moveRate = rate;
LD3:;
    lerp(&mPosition, &mMoveStart, &mMoveTarget, hermite(rate, rate, 1.0f, rate, moveRate));
}

void EnemyMediumGanon::executeWarpToPlayer()
{
    sead::Vector3f target3;
    sead::Vector3f toPlayer;
    sead::Vector3f target2;
    sead::Vector3f fromPlayer;
    sead::Vector3f target;
    f32 moveRate;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    f32 rate = 0.0f;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    if ((s32)duration != 0) {
        u32 time2 = mMoveTimer.mTime;
        if ((s32)time2 != 0) {
            moveRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mMoveTimer.mRate;
            goto L19;
        }
    }
    moveRate = rate;
L19:;
    f32 curveRate = hermite(rate, rate, 1.0f, rate, moveRate);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    lerp(&mPosition, &mMoveStart, &mMoveTarget, curveRate);
    target = mMoveTarget;
    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
    fromPlayer.setSub(target, *playerPosition2);
    fromPlayer.y = rate;
    f32 x10 = fromPlayer.x;
    f32 z = fromPlayer.z;
    if (__builtin_sqrtf(x10 * x10 + z * z) < 3.75f) {
        setLength(&fromPlayer, 3.75f);
        target2.setAdd(fromPlayer, *playerPosition2);
        clampToCircle(&target2, &mWallRing.mCenter, 6.0f);
        chaseRate(&mMoveTarget, target2, 0.1f, rate, 0.1f);
    }
    s32 step = mStep;
    if (step == 0) {
        u32 time3 = mStateTimer.mTime;
        u32 duration2 = mStateTimer.mDuration;
        if (time3 < duration2) mStateTimer.mTime = (s32)time3 + 1;
        if ((s32)duration2 != 0) {
            u32 time4 = mStateTimer.mTime;
            if ((s32)time4 != 0) rate = duration2 <= time4 ? 1.0f : (f32)(u32)time4 * mStateTimer.mRate;
        }
        setAlpha(1.0f - rate);
        if (mStateTimer.mTime >= mStateTimer.mDuration) {
            mStateTimer.mDuration = 0x28;
            mStateTimer.mRate = 0.025f;
            mStateTimer.mTime = 0;
            mStep++;
        }
    } else if (step == 1) {
        u32 time5 = mStateTimer.mTime;
        u32 duration3 = mStateTimer.mDuration;
        if (time5 < duration3) {
            time5 = (s32)time5 + 1;
            mStateTimer.mTime = time5;
        }
        if (time5 >= duration3) {
            mStateTimer.mDuration = 0x23;
            mStateTimer.mRate = 0.028571429f;
            mStateTimer.mTime = 0;
            mEventPlayer.playNamed("WarpOut");
            target3.setSub(*playerPosition, mMoveTarget);
            s32 angle = angleOf(target3);
            mTargetAngle = angle;
            mAngle = angle;
            playAnim(0xA, 0, 0);
            setAnimSpeed(rate);
            mStep++;
        }
    } else if (step == 2) {
        u32 time6 = mStateTimer.mTime;
        u32 duration4 = mStateTimer.mDuration;
        if (time6 < duration4) mStateTimer.mTime = (s32)time6 + 1;
        if ((s32)duration4 != 0) {
            u32 time7 = mStateTimer.mTime;
            if ((s32)time7 != 0) rate = duration4 <= time7 ? 1.0f : (f32)(u32)time7 * mStateTimer.mRate;
        }
        setAlpha(rate);
        if (mStateTimer.mTime < mStateTimer.mDuration) {
            toPlayer.setSub(*playerPosition, mMoveTarget);
            s32 angle2 = angleOf(toPlayer);
            mTargetAngle = angle2;
            chaseRate(&mAngle, angle2, 0, sMediumGanonWarpTurnSpeed, 0.1f);
            return;
        }
        mStateMachine.change(cState_AttackHarai);
    }
}

// Of four points around the player it takes the one farthest away that lies in the arena.
bool EnemyMediumGanon::getFarWarpPosition(sead::Vector3f* out)
{
    s32 b90[15];
    s32 sMediumGanonWarpCorners2 = bits(sMediumGanonWarpCorners[0]);
    s32 sMediumGanonWarpCorners4 = bits(sMediumGanonWarpCorners[1]);
    s32 sMediumGanonWarpCorners5 = bits(sMediumGanonWarpCorners[2]);
    s32 sMediumGanonWarpCorners3 = bits(sMediumGanonWarpCorners[3]);
    s32 sMediumGanonWarpCorners6 = bits(sMediumGanonWarpCorners[4]);
    s32 sMediumGanonWarpCorners7 = bits(sMediumGanonWarpCorners[5]);
    s32 sMediumGanonWarpCorners8 = bits(sMediumGanonWarpCorners[6]);
    field<s32>(b90, 0x34) = bits(sMediumGanonWarpCorners[7]);
    field<s32>(b90, 0x18) = sMediumGanonWarpCorners2;
    field<s32>(b90, 0x1C) = sMediumGanonWarpCorners4;
    field<s32>(b90, 0x20) = sMediumGanonWarpCorners5;
    field<s32>(b90, 0x24) = sMediumGanonWarpCorners3;
    field<s32>(b90, 0x28) = sMediumGanonWarpCorners6;
    field<s32>(b90, 0x2C) = sMediumGanonWarpCorners7;
    field<s32>(b90, 0x30) = sMediumGanonWarpCorners8;
    sead::Vector3f* playerPositionPtr = Actor::getPlayerPosition();
    f32 maxDistance = 0.0f;
    f32 x2 = maxDistance;
    s32 candidateNum = 0;
    f32 bestX = mWallRing.mCenter.x;
    f32 y = mWallRing.mCenter.y;
    f32 bestZ = mWallRing.mCenter.z;
    sead::Vector3f* playerPosition2 = playerPositionPtr;
    s32 corner = candidateNum;
    do {
        f32 x4 = playerPosition2->x;
        f32 y2 = playerPosition2->y;
        f32 z2 = playerPosition2->z;
        s32 cornerOffset = (s32)b90 + (corner << 3) + 0x18;
        field<f32>(b90, 0x0) = x4;
        field<f32>(b90, 0x4) = y2;
        field<f32>(b90, 0x8) = z2;
        field<f32>(b90, 0x0) = x4 + field<f32>(cornerOffset, 0x0) * 8.0f;
        field<f32>(b90, 0x8) = field<f32>(b90, 0x8) + field<f32>(cornerOffset, 0x4) * 4.5f;
        field<f32>(b90, 0x4) = x2;
        ((sead::Vector3f*)((s32)b90 + 0xC))->setSub(*(sead::Vector3f*)b90, mWallRing.mCenter);
        field<f32>(b90, 0x10) = x2;
        f32 fromCenterX = field<f32>(b90, 0xC);
        f32 fromCenterZ = field<f32>(b90, 0x14);
        if (__builtin_sqrtf(fromCenterX * fromCenterX + fromCenterZ * fromCenterZ) > 6.0f) {
            setLength((sead::Vector3f*)((s32)b90 + 0xC), 6.0f);
            ((sead::Vector3f*)b90)->setAdd(*(sead::Vector3f*)((s32)b90 + 0xC), mWallRing.mCenter);
        }
        f32 candidateX = field<f32>(b90, 0x0);
        f32 candidateZ = field<f32>(b90, 0x8);
        f32 dx = candidateX - playerPosition2->x;
        f32 dz = candidateZ - playerPosition2->z;
        f32 distance = __builtin_sqrtf(dx * dx + dz * dz);
        if (distance >= maxDistance) {
            if (distance != maxDistance) {
                bestX = candidateX;
                bestZ = candidateZ;
                y = field<f32>(b90, 0x4);
                candidateNum = 1;
            } else {
                candidateNum++;
                if (candidateNum == 1) {
                    bestX = candidateX;
                    bestZ = candidateZ;
                    y = field<f32>(b90, 0x4);
                } else if (1.0f / (f32)candidateNum > sPadMgr->mRandom.getF32() * 1.0f) {
                    bestX = field<f32>(b90, 0x0);
                    y = field<f32>(b90, 0x4);
                    bestZ = field<f32>(b90, 0x8);
                }
            }
            maxDistance = distance;
        }
        corner++;
    } while (corner < 4);
    out->x = bestX;
    out->y = y;
    out->z = bestZ;
    return true;
}

void EnemyMediumGanon::onEventCalc(Event* event)
{
    s32 location[4];
    if (mStageChangeStep == 1) {
        ((StageLocation*)location)->mEntrance = 0;
        ((StageLocation*)location)->mCourse = cCourse_FieldLight;
        ((StageLocation*)location)->mStage = 0;
        ((StageLocation*)location)->mHasEntrance = false;
        if (!mIsSecondBattle) {
            ((StageLocation*)location)->mCourse = cCourse_Demo;
            ((StageLocation*)location)->mStage = 6;
            ((StageLocation*)location)->mHasEntrance = true;
        }
        if (sStageMgr->requestChange(((StageLocation*)location), cFaderKind_Loading, false)) mStageChangeStep = 2;
    }
}

void EnemyMediumGanon::updateInWall()
{
    s32 bf0[46];
    f32 y;
    f32 z;
    f32 x;
    f32 m;
    f32 textureOffsetU;
    ActorModel* actorModel;
    f32 textureOffset;
    bool isPlayerScaled;
    s32 v54;
    bool isInWall = mIsInWall;
    field<s32>(bf0, 0xB0) = (s32)&mWallModel;
    field<s32>(bf0, 0xB4) = (s32)&mFlatTexture;
    if (!isInWall) {
        mIsOnWall = false;
        y = mStartPosition.y;
        z = mPosition.z;
        x = mPosition.x;
        mWallTarget.x = x;
        mWallTarget.y = y;
        mWallTarget.z = z;
        mPrevWallTarget.x = x;
        mPrevWallTarget.y = y;
        mPrevWallTarget.z = z;
        mWallPosition.x = x;
        mWallPosition.y = y;
        mWallPosition.z = z;
        mPrevWallPosition.x = x;
        mPrevWallPosition.y = y;
        mPrevWallPosition.z = z;
        ActorModel* wallModel = mWallModel;
        if (wallModel) {
            wallModel->mFlags |= 1;
            mWallModel->setVisible(false);
        }
        Actor* cameraTag = sActorMgr->mTable.findById(mCameraTagId);
        if (cameraTag) field<u8>(cameraTag, 0x40E) = 0;
        mVsCameraTimer.mDuration = 0;
        mVsCameraTimer.mRate = 0.0f;
        mVsCameraTimer.mTime = 0;
        mIsFlatVisible = false;
        mWallTracer->clearActor();
        ModelTexture* flatTexture = mFlatTexture;
        if (flatTexture) flatTexture->cancelDraw();
        xlink::EventELink* event = mRushEffect.mEvent;
        if (event) {
            if (event->mId == mRushEffect.mId) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
            }
            mRushEffect.mEvent = NULL;
            mRushEffect.mId = 0;
        }
        return;
    }
    ModelTexture* flatTexture2 = mFlatTexture;
    field<s32>(bf0, 0xA8) = (s32)sPlayerMgr;
    if (flatTexture2) {
        f32 x2 = 0.95f - mWallJumpHeight;
        flatTexture2->mCenter.x = 0.0f;
        flatTexture2->mCenter.y = x2;
        flatTexture2->mCenter.z = 0.0f;
        s32 v7 = field<s32>(field<s32>(bf0, 0xB4), 0x0);
        if (field<f32>(v7, 0x164) != 1.05f) field<s32>(v7, 0x188) |= 8;
        field<f32>(v7, 0x164) = 1.05f;
        mFlatTexture->unk168 = 0x7FFFFF80;
    }
    bool isOnWall = mIsOnWall;
    field<s32>(bf0, 0xAC) = isOnWall;
    f32 moveSpeed = !isOnWall ? 0.0f : mWallSpeed;
    if (moveSpeed != 0.0f) moveSpeed = mWallSpeed * 0.25f;
    field<f32>(bf0, 0x4C) = 0.0f;
    field<f32>(bf0, 0x5C) = 1.0f;
    field<f32>(bf0, 0x60) = 1.0f;
    field<f32>(bf0, 0x64) = 1.0f;
    field<s32>(bf0, 0x68) = 0;
    field<s32>(bf0, 0x6C) = 0;
    field<f32>(bf0, 0x74) = 1.0f;
    field<s32>(bf0, 0x78) = 0;
    field<s32>(bf0, 0x7C) = 4;
    field<u8>(bf0, 0x98) = 0;
    field<u8>(bf0, 0x99) = 0;
    field<u8>(bf0, 0x9A) = 0;
    field<s32>(bf0, 0x94) = 0;
    field<u8>(bf0, 0x9B) = 0;
    field<s32>(bf0, 0x9C) = 0;
    field<s32>(bf0, 0xA0) = 0;
    field<s32>(bf0, 0xA4) = 0;
    field<s32>(bf0, 0x80) = (s32)bf0 + 0x84;
    field<f32>(bf0, 0x34) = moveSpeed;
    field<f32>(bf0, 0x38) = 0.0f;
    field<s32>(bf0, 0x3C) = bits(sead::Vector3f::zero.x);
    field<s32>(bf0, 0x40) = bits(sead::Vector3f::zero.y);
    field<s32>(bf0, 0x44) = bits(sead::Vector3f::zero.z);
    s32 wasOnWall = field<s32>(bf0, 0xAC);
    field<f32>(bf0, 0x50) = 6.5f;
    field<f32>(bf0, 0x54) = 3.25f;
    field<s32>(bf0, 0x0) = (s32)&mFlatAnimator;
    field<f32>(bf0, 0x58) = 3.25f;
    field<f32>(bf0, 0x70) = 2.0f;
    field<f32>(bf0, 0x48) = 1.5f;
    if (wasOnWall == 0) {
        s32 z2 = bits(mPosition.z);
        f32 x4 = mStartPosition.y + 0.05f;
        field<s32>(bf0, 0x4) = bits(mPosition.x);
        field<f32>(bf0, 0x8) = x4;
        field<s32>(bf0, 0xC) = z2;
        ActorModel* model = mModel;
        m = model->mMatrix.m[1][0];
        f32 m2 = model->mMatrix.m[2][0];
        field<s32>(bf0, 0x10) = bits(model->mMatrix.m[0][0]);
        field<f32>(bf0, 0x14) = m;
        field<f32>(bf0, 0x18) = m2;
        f32 m3 = model->mMatrix.m[1][1];
        f32 m4 = model->mMatrix.m[2][1];
        field<s32>(bf0, 0x1C) = bits(model->mMatrix.m[0][1]);
        field<f32>(bf0, 0x20) = m3;
        field<f32>(bf0, 0x24) = m4;
        f32 m5 = model->mMatrix.m[1][2];
        s32 m6 = bits(model->mMatrix.m[2][2]);
        field<s32>(bf0, 0x28) = bits(model->mMatrix.m[0][2]);
        field<f32>(bf0, 0x2C) = m5;
        field<s32>(bf0, 0x30) = m6;
    } else {
        field<s32>(bf0, 0x6C) = (s32)mWallModel;
        sead::Matrix33f* matrix33f = &mWallTracer->mAxes;
        field<s32>(bf0, 0x10) = bits(matrix33f->m[0][0]);
        field<s32>(bf0, 0x14) = bits(matrix33f->m[0][1]);
        field<s32>(bf0, 0x18) = bits(matrix33f->m[0][2]);
        field<s32>(bf0, 0x1C) = bits(matrix33f->m[1][0]);
        field<s32>(bf0, 0x20) = bits(matrix33f->m[1][1]);
        field<s32>(bf0, 0x24) = bits(matrix33f->m[1][2]);
        field<s32>(bf0, 0x28) = bits(matrix33f->m[2][0]);
        field<s32>(bf0, 0x2C) = bits(matrix33f->m[2][1]);
        field<s32>(bf0, 0x30) = bits(matrix33f->m[2][2]);
        field<s32>(bf0, 0xA0) = (s32)&mWallTracer->mActorId;
        field<s32>(bf0, 0xA4) = (s32)&mWallTracer->mPolygonIndex;
        sead::Vector3f* vector3f = &mWallTracer->mPosition;
        field<s32>(bf0, 0x4) = bits(vector3f->x);
        field<s32>(bf0, 0x8) = bits(vector3f->y);
        field<s32>(bf0, 0xC) = bits(vector3f->z);
        ActorModel* flatModel = mFlatModel;
        flatModel->mFlags |= 0x40000000;
        flatModel->mMatrix.m[0][0] = field<f32>(bf0, 0x10);
        flatModel->mMatrix.m[0][1] = field<f32>(bf0, 0x1C);
        flatModel->mMatrix.m[0][2] = field<f32>(bf0, 0x28);
        flatModel->mMatrix.m[0][3] = mWallPosition.x;
        flatModel->mMatrix.m[1][0] = field<f32>(bf0, 0x14);
        flatModel->mMatrix.m[1][1] = field<f32>(bf0, 0x20);
        flatModel->mMatrix.m[1][2] = field<f32>(bf0, 0x2C);
        flatModel->mMatrix.m[1][3] = mWallPosition.y;
        flatModel->mMatrix.m[2][0] = field<f32>(bf0, 0x18);
        flatModel->mMatrix.m[2][1] = field<f32>(bf0, 0x24);
        flatModel->mMatrix.m[2][2] = field<f32>(bf0, 0x30);
        flatModel->mMatrix.m[2][3] = mWallPosition.z;
        Animator* flatAnimator = mFlatAnimator;
        if (flatAnimator) {
            flatAnimator->update();
            ((Animator*)field<s32>(field<s32>(bf0, 0x0), 0x0))->apply(mFlatModel, 0);
        }
        field<s32>(bf0, 0x0) = (s32)&mFlatLineAnimator;
        Animator* flatLineAnimator = mFlatLineAnimator;
        if (flatLineAnimator) {
            flatLineAnimator->update();
            ((Animator*)field<s32>(field<s32>(bf0, 0x0), 0x0))->apply(mFlatModel, 0);
        }
        mFlatModel->updateMatrix();
    }
    ActorModel* wallModel2 = mWallModel;
    if (wallModel2) {
        if (!mIsFlatMirrored) {
            wallModel2->setTextureScaleU(1.0f);
            textureOffsetU = 0.0f;
            actorModel = (ActorModel*)field<s32>(field<s32>(bf0, 0xB0), 0x0);
        } else {
            wallModel2->setTextureScaleU(-1.0f);
            textureOffsetU = 1.0f;
            actorModel = (ActorModel*)field<s32>(field<s32>(bf0, 0xB0), 0x0);
        }
        actorModel->setTextureOffsetU(textureOffsetU);
        ActorModel* wallModel3 = mWallModel;
        u32 flags = wallModel3->mFlags;
        wallModel3->mFlags = (mIsFlatVisible ^ 1) != 0 ? (s32)(flags | 1) : (s32)(flags & ~1);
        mWallModel->setVisible(mIsFlatVisible);
        if (mIsFlatVisible) {
            f32 dx = mWallPosition.x - mPrevWallPosition.x;
            f32 dz = mWallPosition.z - mPrevWallPosition.z;
            f32 distance = __builtin_sqrtf(dx * dx + dz * dz);
            f32 wallTextureOffset = mWallTextureOffset;
            if (!mIsFlatMirrored) {
                textureOffset = wallTextureOffset + distance * 0.2f;
                mWallTextureOffset = textureOffset;
                if (textureOffset < 1.0f) goto L16F;
                textureOffset -= 1.0f;
            } else {
                textureOffset = wallTextureOffset - distance * 0.2f;
                mWallTextureOffset = textureOffset;
                if (!(textureOffset <= 0.0f)) goto L16F;
                textureOffset += 1.0f;
            }
            mWallTextureOffset = textureOffset;
        L16F:;
            s32 i = 0;
            for (;;) {
                H3dMaterialStates* materialStates = mWallModel->mMaterialStates;
                if ((u32)materialStates->mNum <= (u32)i) break;
                s32 v24 = i * 0x11;
                s32 v25 = (s32)((u8*)materialStates->mStates + v24 * 20);
                if (field<s32>(v25, 0x148) != 0) {
                    s32 v26 = field<s32>(v25, 0x114);
                    field<f32>(v25, 0x110) = textureOffset;
                    field<s32>(v25, 0x114) = v26;
                }
                i++;
            }
            s32 j = 0;
            for (;;) {
                ActorModel* wallModel4 = mWallModel;
                if (wallModel4->mMaterialStates->mNum <= j) break;
                s32 v27 = j * 0x11;
                j++;
                s32 v28 = (s32)((u8*)wallModel4->mMaterialStates->mStates + v27 * 20 + 0x100);
                field<f32>(v28, 0x4) = 1.0f;
                field<f32>(v28, 0x8) = 1.0f;
            }
        }
    }
    ActorModel* flatModel2 = mFlatModel;
    if (flatModel2) flatModel2->setVisible(true);
    ModelTexture* flatTexture3 = mFlatTexture;
    if (flatTexture3) {
        flatTexture3->addModel(mFlatModel, true);
        ((ModelTexture*)field<s32>(field<s32>(bf0, 0xB4), 0x0))->requestDraw();
    }
    mWallTracer->trace((WallTraceArg*)((s32)bf0 + 4));
    s32 k = 0;
    field<s32>(bf0, 0x0) = (s32)mWallTracer;
    WallTracerWork* sWallTracerWork2 = sWallTracerWork;
    if (sWallTracerWork2->mPolygons.mPtrNum > 0) {
        do {
            WallPolygon* p = sWallTracerWork2->mPolygons.unsafeAt(k);
            k++;
            (f32&)p->mOwnerId = flt((s32)sWallTracerWork2->mFreePolygons);
            sWallTracerWork2->mFreePolygons = p;
        } while (sWallTracerWork2->mPolygons.mPtrNum > k);
    }
    sWallTracerWork2->mPolygons.mPtrNum = 0;
    s32 j2 = 0;
    if (sWallTracerWork2->mBodyPolygons.mPtrNum > 0) {
        do {
            WallPolygon* p2 = sWallTracerWork2->mBodyPolygons.unsafeAt(j2);
            j2++;
            (f32&)p2->mOwnerId = flt((s32)sWallTracerWork2->mFreeBodyPolygons);
            sWallTracerWork2->mFreeBodyPolygons = p2;
        } while (sWallTracerWork2->mBodyPolygons.mPtrNum > j2);
    }
    sWallTracerWork2->mBodyPolygons.mPtrNum = 0;
    sWallTracerWork2->mClipTriangleNum = 0;
    ((sead::ListImpl*)(field<s32>(bf0, 0x0) + 8))->clear();
    ((sead::ListImpl*)(field<s32>(bf0, 0x0) + 0x18))->clear();
    u8 result = mWallTracer->mResult;
    if (result == 1 || (mIsFlatVisible == 1 && result == 2)) {
        mIsFlatVisible = true;
        f32 y2 = mStartPosition.y;
        mIsOnWall = true;
        mPrevWallPosition = mWallPosition;
        sead::Vector3f* vector3f2 = &mWallTracer->mPosition;
        mWallPosition.x = vector3f2->x;
        mWallPosition.y = vector3f2->y;
        mWallPosition.z = vector3f2->z;
        mPrevWallTarget = mWallTarget;
        WallTracer* wallTracer = mWallTracer;
        ((sead::Vector3f*)((s32)bf0 + 0xC))->setMul(*(sead::Vector3f*)wallTracer->mAxes.m[2], 0.1f);
        copy<3>(bf0, (void*)((s32)bf0 + 0xC));
        ((sead::Vector3f*)((s32)bf0 + 0xC))->setAdd(wallTracer->mPosition, *(sead::Vector3f*)bf0);
        f32 x45 = field<f32>(bf0, 0x14);
        mWallTarget.x = field<f32>(bf0, 0xC);
        mWallTarget.z = x45;
        mWallTarget.y = y2;
        isPlayerScaled = Actor::isPlayerScaled();
        if (isPlayerScaled) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 playerDx = mWallPosition.x - playerPosition->x;
            f32 playerDz = mWallPosition.z - playerPosition->z;
            if (__builtin_sqrtf(playerDx * playerDx + playerDz * playerDz) < 1.5f && mWallJumpHeight < 0.5f) {
                s32 v39 = field<s32>(bf0, 0xA8);
                if (v39 != 0 && ((PlayerMgr*)v39)->forceOutOfWall(-8)) {
                    mVsCameraTimer.mDuration = 0;
                    mVsCameraTimer.mRate = 0.0f;
                    mVsCameraTimer.mTime = 0;
                }
            }
        }
    } else if (field<s32>(bf0, 0xAC) == 0) {
        mIsOnWall = false;
        f32 x48 = mPosition.x;
        f32 y3 = mStartPosition.y;
        f32 z3 = mPosition.z;
        mWallTarget.x = x48;
        mWallTarget.y = y3;
        mWallTarget.z = z3;
        mPrevWallTarget.x = x48;
        mPrevWallTarget.y = y3;
        mPrevWallTarget.z = z3;
        mWallPosition.x = x48;
        mWallPosition.y = y3;
        mWallPosition.z = z3;
        mPrevWallPosition.x = x48;
        mPrevWallPosition.y = y3;
        mPrevWallPosition.z = z3;
    }
    Animator* flatAnimator2 = mFlatAnimator;
    s32 anim = flatAnimator2->mTracks->mAnim;
    if (anim == 0) {
        f32* p3 = &flatAnimator2->mTracks->mFrame;
        bool isStepFrame = AnimTrack::isFramePassed(10.0f, *p3, p3[1], p3[3]);
        if (!isStepFrame) {
            f32* p4 = &mFlatAnimator->mTracks->mFrame;
            bool isStepFrame2 = AnimTrack::isFramePassed(38.0f, *p4, p4[1], p4[3]);
            if (!isStepFrame2) goto L28B;
        }
        new (bf0) sead::SafeString("SE_MediumGanonFlat_FS_WALK");
        playSEAt("SE_MediumGanonFlat_FS_WALK", &mWallPosition, NULL);
    } else if (anim == 1) {
        f32* p5 = &flatAnimator2->mTracks->mFrame;
        bool isStepFrame3 = AnimTrack::isFramePassed(9.0f, *p5, p5[1], p5[3]);
        if (!isStepFrame3) {
            f32* p6 = &mFlatAnimator->mTracks->mFrame;
            bool isStepFrame4 = AnimTrack::isFramePassed(20.0f, *p6, p6[1], p6[3]);
            if (!isStepFrame4) goto L28B;
        }
        s32 state = (u8)mStateMachine.mState;
        field<s32>(bf0, 0x0) = (s32)data_006F5988;
        if (state == 0x19) {
            field<s32>(bf0, 0x4) = (s32)"SE_MediumGanonFlat_FS_RUSH";
            playSEAt("SE_MediumGanonFlat_FS_RUSH", &mWallPosition, NULL);
        } else {
            field<s32>(bf0, 0x4) = (s32)"SE_MediumGanonFlat_FS_RUN";
            playSEAt("SE_MediumGanonFlat_FS_RUN", &mWallPosition, NULL);
        }
    }
L28B:;
    Actor* cameraTag2 = sActorMgr->mTable.findById(mCameraTagId);
    if (cameraTag2) {
        PlayerMgr* playerMgr = (PlayerMgr*)field<s32>(bf0, 0xA8);
        if (playerMgr) {
            bool isPlayerInWall = playerMgr->isPlayerScaled();
            if (!isPlayerInWall) {
                bool v51 = ((PlayerMgr*)field<s32>(bf0, 0xA8))->isPlayerState(0);
                if (!v51 && !((PlayerMgr*)field<s32>(bf0, 0xA8))->isPlayerState(1) && !((PlayerMgr*)field<s32>(bf0, 0xA8))->isPlayerState(0x68) && !((PlayerMgr*)field<s32>(bf0, 0xA8))->isCutting() && !((PlayerMgr*)field<s32>(bf0, 0xA8))->isBracingSword()) {
                    mVsCameraTimer.mDuration = 0;
                    mVsCameraTimer.mRate = 0.0f;
                    mVsCameraTimer.mTime = 0;
                }
                bool isInView = isSphereInView(sWorldRenderer, &mWallPosition, -1.0f);
                if (!isInView) {
                    mVsCameraTimer.mDuration = 0;
                    mVsCameraTimer.mRate = 0.0f;
                    mVsCameraTimer.mTime = 0;
                }
                ((sead::Vector3f*)bf0)->setSub(*(sead::Vector3f*)field<s32>(field<s32>(bf0, 0xA8), 0x1C), mWallRing.mCenter);
                f32 playerX = field<f32>(bf0, 0x0);
                f32 playerZ = field<f32>(bf0, 0x8);
                if (playerX * playerX + playerZ * playerZ >= 0.25f) goto L29F;
                mVsCameraTimer.mDuration = 0;
                v54 = 0;
                mVsCameraTimer.mRate = 0.0f;
            } else {
                mVsCameraTimer.mDuration = 0xF0;
                v54 = 0;
                mVsCameraTimer.mRate = 0.004166667f;
            }
            mVsCameraTimer.mTime = v54;
        L29F:;
            u32 time = mVsCameraTimer.mTime;
            if (time < mVsCameraTimer.mDuration) mVsCameraTimer.mTime = (s32)time + 1;
        }
    }
    updateRushEffect();
}

void EnemyMediumGanon::startQuake(s32 frames, f32 height, f32 degreesPerFrame)
{
    mTargetQuakeHeight = height;
    mQuakeSpeed = degToAngle(degreesPerFrame);
    mQuakeTimer.mDuration = frames;
    if (frames == 0) {
        mQuakeTimer.mRate = 0.0f;
    } else {
        mQuakeTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mQuakeTimer.mTime = 0;
}

void EnemyMediumGanon::executeWallArrowEvent()
{
    s32 nextStep;
    ObjFlatLightArrow* arrow = castToFlatLightArrow(sActorMgr->mTable.findById(mEventArrowId));
    mEvent.update();
    s32 step = mStep;
    if (step == 0) {
        u32 time = mArrowEventTimer.mTime;
        if (mArrowEventTimer.mDuration > time) {
            mArrowEventTimer.mTime = (s32)time + 1;
            return;
        }
        sPlayerMgr->setPlayerActiveInEvents();
        if (arrow) arrow->mFlags |= 2;
        nextStep = mStep + 1;
    } else {
        if (step != 1) {
            if (step != 2) {
                if (step != 3) return;
                mStateMachine.change(cState_WallOutLast);
                return;
            }
            u32 time2 = mStateTimer.mTime;
            if (time2 < mStateTimer.mDuration) {
                mStateTimer.mTime = (s32)time2 + 1;
                if (mFlatAnimator->mTracks->mAnim != 2) return;
            }
            mStep = 3;
            return;
        }
        nextStep = 2;
    }
    mStep = nextStep;
    return;
}

void EnemyMediumGanon::executeAttackLongTsuki()
{
    sead::Vector3f toPlayer;
    s32 handle[2];
    u32 time3;
    xlink::UserInstanceELink* effectUser;
    bool isThrustEnd;
    s32 holdFrames;
    u32 time4;
    bool isReturnEnd;
    bool isStartEnd;
    u32 time;
    f32 timeRate;
    f32 x = getLifeRate();
    s32 lifeLevel = 1;
    if (x > 0.8f) {
        lifeLevel = 0;
    } else if (x <= 0.5f) {
        lifeLevel = 2;
    }
    Actor* foundTrident = sActorMgr->mTable.findById(mTridentId);
    if (!foundTrident) foundTrident = NULL;
    Actor* trident = foundTrident;
    EnemyMediumGanonJointCallback* enemyMediumGanonJointCallback = (EnemyMediumGanonJointCallback*)(getAnim() - 3);
    switch ((s32)enemyMediumGanonJointCallback) {
    case 0:
        isStartEnd = isAnimEnd();
        if (isStartEnd) {
            playAnim(4, 0, 0);
            s32 chargeFrames = (s32)sPadMgr->mRandom.getU32(0) + 0x28;
            mAttackTimer.mDuration = chargeFrames;
            if (chargeFrames == 0) {
                mAttackTimer.mRate = 0.0f;
            } else {
                mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
            }
            mAttackTimer.mTime = 0;
        }
        break;
    case 1:
        break;
    case 2:
        isThrustEnd = isAnimEnd();
        if (!isThrustEnd) goto L13B;
        playAnim(6, 0, 0);
        if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
        holdFrames = lerpByLife(0, 0xC);
        mAttackTimer.mDuration = holdFrames;
        if (holdFrames == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)holdFrames;
        }
        mAttackTimer.mTime = 0;
        goto L13B;
    case 3:
        time4 = mAttackTimer.mTime;
        if (mAttackTimer.mDuration > time4) {
            mAttackTimer.mTime = (s32)time4 + 1;
            goto L13B;
        }
        if (mHasBlockedSword && lifeLevel >= 1) {
            u32 roll = sPadMgr->mRandom.getU32(0x64);
            s32 swingChance = lerpByLife(0x19, 0x4B);
            if (swingChance > (s32)roll) {
                mHasBlockedSword = false;
                mStateMachine.change(cState_AttackHarai);
                return;
            }
        }
        playAnim(7, 0x18, 0);
        goto L13B;
    case 4:
        isReturnEnd = isAnimEnd();
        if (!isReturnEnd) goto L13B;
        if (mHasBlockedSword) {
            mHasBlockedSword = false;
            f32 lifeRate7 = getLifeRate();
            if (lifeRate7 <= 0.8f) {
                mStateMachine.change(chooseWarpState());
                goto L13B;
            }
        }
        mStateMachine.change(cState_Wait);
        goto L13B;
    default:
        if (0 == 0) return;
        goto L13B;
    }
    time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        u32 duration = mStateTimer.mDuration;
        sead::Vector3f* vector3f = playerPosition;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                timeRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L5F;
            }
        }
        timeRate = 0.0f;
    L5F:;
        s32 angle = mAngle;
        f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
        s32 turnSpeed = toInt((1.0f + -0.19999999f * ((1.0f - (p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f))) * 0.5f)) * 59652324.0f);
        updateDirections();
        toPlayer.setSub(*vector3f, mPosition);
        toPlayer.y = 0.0f;
        chaseRate(&mAngle, angleOf(toPlayer), 0, turnSpeed, (1.0f - timeRate) * 0.5f);
    }
    time3 = mAttackTimer.mTime;
    if (mAttackTimer.mDuration > time3) {
        mAttackTimer.mTime = (s32)time3 + 1;
        chaseRate(&mVelocity, sead::Vector3f::zero, 0.1f, 0.0f, 0.002f);
        return;
    }
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_SecondThrust, 0x1E);
    playSE(sead::SafeString("SE_MediumGanon_ATTACK_TSUKI_2"), NULL);
    makeVector(&mVelocity, mAngle, 0.3f);
    mVelocity.y = 0.0f;
    playAnim(5, 2, 0);
    effectUser = mEventPlayer.mEffects;
    if (effectUser) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)handle, effectUser, "AttackTsuki2");
    enemyMediumGanonJointCallback = &mJointCallback;
    enemyMediumGanonJointCallback->setMode(0);
    return;
L13B:;
    chaseRate(&mVelocity, sead::Vector3f::zero, 0.25f, 0.0f, 0.008f);
    if (trident) {
        enemyMediumGanonJointCallback = (EnemyMediumGanonJointCallback*)field<u8>(trident, 0x509);
        if (enemyMediumGanonJointCallback) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
        }
    }
}

void EnemyMediumGanon::exitAttackHarai(s32 next)
{
    if (next == 0x21) return;
    mJointCallback.setMode(2);
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
    setAnimSpeed(1.0f);
}

void EnemyMediumGanon::exitAttackMagic(s32 next)
{
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
}

void EnemyMediumGanon::exitAttackTsuki(s32 next)
{
    if (next == 0x21) return;
    mJointCallback.setMode(2);
    mJointCallback.mArmMode = 0;
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
    setAnimSpeed(1.0f);
}

void EnemyMediumGanon::exitWallOutLast(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
    mEnemyFlags |= 7;
    mIsInWall = false;
    mVsCameraTimer.mDuration = 0;
    mVsCameraTimer.mRate = 0.0f;
    mVsCameraTimer.mTime = 0;
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident) ((StateMachine<ObjMediumGanonTrident>*)((u8*)trident + 0x40C))->change(ObjMediumGanonTrident::cState_Parent);
    s32 v5 = data_006981CC;
    s32 v6 = data_006981D0;
    mBodyHitDelegate.mOwner = this;
    mBodyHitDelegate.mFunction[0] = v5;
    mBodyHitDelegate.mFunction[1] = v6;
    s32 v7 = data_006981D4;
    s32 v8 = data_006981D8;
    mBodyFilterDelegate.mOwner = this;
    mBodyFilterDelegate.mFunction[0] = v7;
    mBodyFilterDelegate.mFunction[1] = v8;
}

void EnemyMediumGanon::exitWallSummons(s32 next)
{
    mWallSpeed = 0.0f;
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::exitWarpAway2nd(s32 next)
{
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
    mGravity = getGravity();
}

void EnemyMediumGanon::enterAttackHarai()
{
    s32 v11;
    s32 chargeFrames;
    f32 x;
    mEnemyFlags |= 0x87;
    s8 prevState = mStateMachine.mPrevState;
    if (prevState != 0x21) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        if (prevState != 8) {
            s32 v7 = prevState;
            s32 v8 = 5;
            if (v7 != v8) {
                v7 = prevState;
                v8 = 6;
            }
            if (v7 == v8) {
                playAnim(8, 0, 0);
                mStateTimer.mDuration = 0x1E;
                mStateTimer.mRate = 0.033333335f;
                mStateTimer.mTime = 0;
                v11 = 0;
                chargeFrames = toInt(getAnimFrameMax()) + 0x1E;
                mAttackTimer.mDuration = chargeFrames;
                if (chargeFrames == 0) goto L63;
            } else {
                playAnim(9, -1, 0);
                mStateTimer.mDuration = 0x41;
                mStateTimer.mRate = 0.015384615f;
                mStateTimer.mTime = 0;
                v11 = 0;
                chargeFrames = toInt(getAnimFrameMax()) + 0x1E;
                mAttackTimer.mDuration = chargeFrames;
                if (chargeFrames == 0) goto L63;
            }
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
            goto L64;
        L63:;
            mAttackTimer.mRate = 0.0f;
        L64:;
            mAttackTimer.mTime = v11;
            setAnimSpeed(1.4f);
            return;
        }
        mStateTimer.mDuration = 0;
        mStateTimer.mRate = 0.0f;
        mStateTimer.mTime = 0;
        changeAnim(0xA, -1, 0);
        setAnimSpeed(1.0f);
        s32 chargeFrames2 = lerpByLife(0x14, 0xC);
        mAttackTimer.mDuration = chargeFrames2;
        if (chargeFrames2 == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames2;
        }
        mAttackTimer.mTime = 0;
    }
}

void EnemyMediumGanon::enterAttackMagic()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0x84 | 1;
    playAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mMoveTarget = mPosition;
    mMoveStart = mPosition;
    toPlayer.setSub(*playerPosition, mMoveTarget);
    mTargetAngle = angleOf(toPlayer);
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
    mEventPlayer.playNamed("WarpIn");
    mMoveTimer.mDuration = 0x55;
    mMoveTimer.mRate = 0.011764706f;
    mMoveTimer.mTime = 0;
    mStep = 0;
    mWalkSpeed = 0.0f;
    mIsDodging = false;
}

void EnemyMediumGanon::enterAttackTsuki()
{
    f32 x;
    mEnemyFlags |= 0x87;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    playAnim(3, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStateTimer.mDuration = 0x34;
    mStateTimer.mRate = 0.01923077f;
    mJointCallback.mArmMode = 1;
    mStateTimer.mTime = 0;
    s32 chargeFrames = toInt(getAnimFrameMax()) + 0x1E;
    mAttackTimer.mDuration = chargeFrames;
    if (chargeFrames == 0) {
        mAttackTimer.mRate = 0.0f;
    } else {
        mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
    }
    mAttackTimer.mTime = 0;
    setAnimSpeed(1.1f);
}

void EnemyMediumGanon::enterWallOutLast()
{
    sead::Vector3f center;
    sead::Vector3f toCenter;
    sead::Vector3f start;
    sead::Vector3f fromCenter;
    f32 x;
    killMediumFires();
    AnimRequest request(2, 0, false);
    mFlatAnimator->play(&request);
    mWallSpeed = 0.0f;
    disableContact();
    mIsInWall = true;
    center = mWallRing.mCenter;
    toCenter.setSub(center, mWallPosition);
    toCenter.normalize();
    fromCenter.setSub(mWallPosition, mWallRing.mCenter);
    mAngle = angleOf(fromCenter) + (s32)(s32)0x80000000;
    mWallOutPosition = mWallPosition;
    mWallOutPosition.setMulAdd(3.5f, toCenter, mWallOutPosition);
    start = mWallPosition;
    start.setMulAdd(-1.0f, toCenter, start);
    mPosition = start;
    mWallMoveStart = mPosition;
    lerp(&mWallMoveMiddle, &mWallMoveStart, &mWallOutPosition, 0.5f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = 0;
    mJointCallback.setMode(0);
    mWallOutTimer.mDuration = 0x8C;
    mWallOutTimer.mRate = 0.007142857f;
    mWallOutTimer.mTime = 0;
    mMoveTimer.mDuration = 0x14;
    mMoveTimer.mRate = 0.05f;
    mMoveTimer.mTime = 0;
}

void EnemyMediumGanon::enterWallSummons()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    mStep = 0;
    AnimRequest request(2, 0, false);
    mFlatAnimator->play(&request);
}

void EnemyMediumGanon::enterWarpAway2nd()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0x84 | 1;
    playAnim(0x18, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mMoveTarget = mPosition;
    mMoveStart = mPosition;
    toPlayer.setSub(*playerPosition, mMoveTarget);
    mTargetAngle = angleOf(toPlayer);
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
    mEventPlayer.playNamed("WarpIn");
    mMoveTimer.mDuration = 0x55;
    mMoveTimer.mRate = 0.011764706f;
    mMoveTimer.mTime = 0;
    mStep = 0;
    mWalkSpeed = 0.0f;
    mIsDodging = false;
    mGravity = 0.0f;
}

// Follows the player around the arena, slower near the middle.
s32 EnemyMediumGanon::updateWaitAngle(bool isImmediate)
{
    sead::Vector3f fromCenter;
    f32 fromCenter2;
    sead::Vector3f vector;
    sead::Vector3f playerFromCenter;
    sead::Vector3f fromCenter3;
    f32 x;
    s32 playerAngle;
    s32 waitAngle;
    if (!sPlayerMgr) {
        waitAngle = mWaitAngle;
    } else {
        playerFromCenter.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
        f32 x5 = playerFromCenter.x;
        f32 z = playerFromCenter.z;
        f32 playerDistance = __builtin_sqrtf(x5 * x5 + z * z);
        fromCenter3.setSub(mWallPosition, mWallRing.mCenter);
        angleOf(fromCenter3);
        if (!isImmediate) {
            f32 speedRate = 0.0f;
            if (!(playerDistance <= 3.0f)) speedRate = playerDistance >= 3.5f ? 1.0f : 1.0f * (playerDistance - 3.0f) / 0.5f + speedRate;
            vector.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            s32 targetAngle = angleOf(vector);
            s32 waitAngle2 = mWaitAngle;
            s32 targetDiff = targetAngle - waitAngle2;
            s32 currentDiff = mPlayerAngle - waitAngle2;
            f32 targetDegrees = (f32)(u32)targetDiff * 8.381903e-8f;
            if (targetDiff < 0) targetDegrees -= 360.0f;
            f32 currentDegrees = currentDiff < 0 ? (f32)(u32)currentDiff * 8.381903e-8f - 360.0f : (f32)(u32)currentDiff * 8.381903e-8f;
            fromCenter2 = currentDegrees;
            if (targetDegrees * currentDegrees < 0.0f) targetDegrees = targetDegrees > 0.0f ? targetDegrees - 360.0f : targetDegrees + 360.0f;
            s32 angleSpeed = sMediumGanonPlayerAngleSpeed;
            chaseRate(&fromCenter2, targetDegrees, 0.2f, 0.0f, (angleSpeed >= 0 ? (f32)(u32)angleSpeed * 8.381903e-8f : (f32)(u32)angleSpeed * 8.381903e-8f - 360.0f) * speedRate);
            playerAngle = degToAngle(fromCenter2) + mWaitAngle;
            mPlayerAngle = playerAngle;
        } else {
            fromCenter.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            playerAngle = angleOf(fromCenter);
        }
        s32 oppositeAngle = playerAngle + (s32)(s32)0x80000000;
        waitAngle = mWaitAngle;
        s32 angleRange = sMediumGanonWaitAngleRange;
        s32 angleDiff = waitAngle - oppositeAngle;
        if (angleDiff > angleRange) {
            waitAngle = oppositeAngle + angleRange;
        } else if (-angleRange > angleDiff) {
            waitAngle = oppositeAngle - angleRange;
        }
        mWaitAngle = waitAngle;
    }
    return waitAngle;
}

void EnemyMediumGanon::createFlat()
{
    s32 createArg[15];
    f32 x;
    sead::Heap* oldHeap;
    sead::Heap* oldHeap2;
    f32 z;
    f32 y;
    mFlatHeap.create(false);
    sead::Heap* flatHeap = mFlatHeap.mHeap;
    if (!flatHeap) {
        oldHeap = (sead::Heap*)1;
    } else {
        oldHeap = sHeapMgr->setCurrentHeap(flatHeap);
    }
    mFlatTexture = new ModelTexture();
    sead::Heap* currentHeap = sGameResourceMgr->mCurrentHeap;
    void* p2 = currentHeap->tryAlloc((sMediumGanonFlatTextureWidth << 1) * sMediumGanonFlatTextureHeight, 128);
    mFlatTexture->create(sMediumGanonFlatTextureWidth, sMediumGanonFlatTextureHeight, 1, true, NULL, (s32)p2);
    sead::Vector3f* center = &mFlatTexture->mCenter;
    center->x = 0.0f;
    center->y = 0.95f;
    center->z = 0.0f;
    ModelTexture* flatTexture = mFlatTexture;
    if (flatTexture->mScale != 1.05f) flatTexture->mFlags |= 8;
    flatTexture->mScale = 1.05f;
    mFlatTexture->unk168 = 0x7FFFFF80;
    ModelResource* flatResource = mProfile->findModelResource_00527934("FlatMediumGanon");
    ModelResource* modelData = (ModelResource*)flatResource->findModelIndex("FlatMediumGanonSide");
    s32 modelNum = flatResource->mModels.mPtrNum;
    ModelResource* modelIndex = modelData;
    if ((u32)modelNum > (u32)(s32)modelIndex) modelData = flatResource->mModels.unsafeAt((s32)modelData);
    field<s32>(((ModelCreateArg*)createArg), 0x0) = (s32)data_006F5988;
    if ((u32)modelNum <= (u32)(s32)modelIndex) modelData = NULL;
    ((ModelCreateArg*)createArg)->mPath.mStringTop = (const char*)data_006C57E0;
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)modelData;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->unk1D = 1;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* flatModel = createActorModel(((ModelCreateArg*)createArg));
    mFlatModel = flatModel;
    flatModel->mFlags |= 1;
    s32 lightSet = sLightMgr->getSlot3Index();
    mFlatModel->setLightSet((u16)lightSet, false, false);
    void* p4 = operator new(0xA8);
    void* flatAnimatorMemory = p4;
    if (flatAnimatorMemory) {
        new (flatAnimatorMemory) Animator(0xC, "\203\113\203\155\203\223\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213" /* ガノン裏描画スケルタル */, 1);
        p4 = flatAnimatorMemory;
    }
    mFlatAnimator = (Animator*)p4;
    for (s32 i = 0; i < 0xC; i++) {
        mFlatAnimator->loadResource_00169688(i, sEnemyMediumGanonFlatAnimNames[i], flatResource);
        mFlatAnimator->bind(0, mFlatModel);
    }
    mFlatAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(2, 0, false);
    mFlatAnimator->play(&request);
    mFlatLineAnimator = new Animator(1, "\203\113\203\155\203\223\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213" /* ガノン裏描画マテリアル */, 1);
    mFlatLineAnimator->loadResource(0, "FlatMediumGanonSide_linevibrate", flatResource);
    mFlatLineAnimator->bind(0, mFlatModel);
    mFlatLineAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0, false);
    mFlatLineAnimator->play(&request2);
    ModelResource* frescoResource = mProfile->findModelResource_00527934("EnemyFrescoBase");
    if (frescoResource->mIsInVram) frescoResource->reload(sGameResourceMgr->mCurrentHeap);
    ModelResource* frescoModelData = (ModelResource*)frescoResource->mModels.mPtrNum;
    ModelResource* frescoModelNum = frescoModelData;
    if (frescoModelNum) frescoModelData = *frescoResource->mModels.ptrs();
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(((ModelCreateArg*)createArg), 0x8) = (s32)data_006F5988;
    if (!frescoModelNum) frescoModelData = NULL;
    ((ModelCreateArg*)createArg)->mName.mStringTop = (const char*)data_006C57E0;
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)frescoModelData;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mModelKind = 2;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->unk1D = 1;
    ActorModel* frescoModel = createActorModel(((ModelCreateArg*)createArg));
    ActorModel* actorModel3 = frescoModel;
    if (!sead::IsDerivedFrom<DynamicMeshModel>(frescoModel)) actorModel3 = NULL;
    mWallModel = actorModel3;
    field<s32>(field<s32>(actorModel3, 0x1E8), 0x0) = (u32)nngxGetPhysicalAddr((void*)mFlatTexture->mRenderBuffer.mColorAddress) >> 3;
    field<s32>(field<s32>(mWallModel, 0x1EC), 0x0) = (u16)sMediumGanonFlatTextureHeight | sMediumGanonFlatTextureWidth << 16;
    mWallModel->setMeshLayer(0);
    ActorModel* wallModel = mWallModel;
    wallModel->setPriority(0xEF);
    s32 lightSet2 = sLightMgr->getSlot3Index();
    mWallModel->setLightSet((u16)lightSet2, false, false);
    ActorModel* wallModel2 = mWallModel;
    wallModel2->mFlags |= 1;
    mWallModel->setVisible(false);
    sead::Heap* heap3 = oldHeap;
    if ((u32)(s32)oldHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mTracerHeap.create(false);
    sead::Heap* tracerHeap = mTracerHeap.mHeap;
    if (!tracerHeap) {
        oldHeap2 = (sead::Heap*)1;
    } else {
        oldHeap2 = sHeapMgr->setCurrentHeap(tracerHeap);
    }
    WallTracer* wallTracer_ = new WallTracer();
    mWallTracer = wallTracer_;
    (wallTracer_)->clearActor();
    mIsOnWall = false;
    z = mPosition.z;
    f32 x85 = mPosition.x;
    y = mStartPosition.y;
    mPrevWallTarget.z = z;
    mPrevWallTarget.x = x85;
    mPrevWallTarget.y = y;
    mWallTarget.z = z;
    mWallTarget.x = x85;
    mWallTarget.y = y;
    mWallPosition.z = z;
    mWallPosition.x = x85;
    mWallPosition.y = y;
    sead::Heap* heap7 = oldHeap2;
    if ((u32)(s32)oldHeap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap7);
}

void EnemyMediumGanon::enableContact()
{
    enableAttack();
    mEnemyFlags = mEnemyFlags & ~0x4000 | 0xB0;
}

// Picks the next state by chance; the weights change with the life that is left. 0x23 is none.
s32 EnemyMediumGanon::chooseAction(s32 state)
{
    s32 weights[3];
    s32 warpAwayWeight;
    u32 roll;
    sead::Vector3f* playerPosition;
    f32 dx2;
    f32 dy2;
    f32 dz2;
    s32 nextState;
    s32 warpToPlayerWeight2;
    f32 x;
    s32 warpToPlayerWeight;
    s32 sMediumGanonWarpAwayDarkWeights2;
    s32 sMediumGanonWarpAwayDarkWeights3;
    s32 warpAwayDarkWeight;
    s8 prevState;
    s32 v3;
    s32 v4;
    s32 attackWeight;
    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
    s32 v = 2;
    if (state != v) v = 3;
    s32 lifeLevel = 0;
    if (state != v) {
        if (state != 4) {
            nextState = 0x23;
            return nextState;
        }
        f32 lifeRate_ = getLifeRate();
        if (lifeRate_ > 0.8f) {
            warpToPlayerWeight2 = 0;
        } else {
            warpToPlayerWeight2 = lerpByLife(0, 0x1E);
        }
        s32 attackWeight2 = lerpByLife(0x1E, 0x32);
        s32 walkWeight = lerpByLife(0x46, 0x14);
        u32 roll2 = sPadMgr->mRandom.getU32(warpToPlayerWeight2 + attackWeight2 + walkWeight);
        if ((s32)roll2 < warpToPlayerWeight2) goto L32;
        s32 rollLeft2 = roll2 - warpToPlayerWeight2;
        if (rollLeft2 < attackWeight2) {
            f32 dx = mPosition.x - playerPosition2->x;
            f32 dy = mPosition.y - playerPosition2->y;
            f32 dz = mPosition.z - playerPosition2->z;
            if (dx * dx + dy * dy + dz * dz > 72.25f) goto L7F;
            bool isNear = isInFront(playerPosition2, 4.0f);
            if (isNear) goto L88;
            bool isInReach = isInFront(playerPosition2, 6.5f);
            if (isInReach) goto L91;
        }
        if (rollLeft2 - attackWeight2 >= walkWeight) goto LCB;
        goto LC2;
    }
    x = getLifeRate();
    if (x <= 0.8f) lifeLevel = x > 0.5f ? 1 : 2;
    copy<3>(weights, (void*)sMediumGanonAttackWeights);
    attackWeight = weights[lifeLevel];
    copy<3>(weights, (void*)sMediumGanonWarpToPlayerWeights);
    warpToPlayerWeight = weights[lifeLevel];
    copy<3>(weights, (void*)sMediumGanonWarpAwayWeights);
    sMediumGanonWarpAwayDarkWeights2 = sMediumGanonWarpAwayDarkWeights[0];
    sMediumGanonWarpAwayDarkWeights3 = sMediumGanonWarpAwayDarkWeights[1];
    warpAwayWeight = weights[lifeLevel];
    weights[2] = sMediumGanonWarpAwayDarkWeights[2];
    weights[0] = sMediumGanonWarpAwayDarkWeights2;
    weights[1] = sMediumGanonWarpAwayDarkWeights3;
    warpAwayDarkWeight = weights[lifeLevel];
    prevState = mStateMachine.mPrevState;
    v3 = prevState;
    v4 = 8;
    if (v3 != v4) {
        v3 = prevState;
        v4 = 9;
    }
    if (v3 == v4 || prevState == 0xA || prevState == 0xB) {
        if (prevState == 7) {
            warpToPlayerWeight >>= 1;
        } else {
            if (prevState != 9) {
                if (prevState == 0xB) {
                    warpAwayDarkWeight = 0;
                    goto L66;
                }
                if (prevState != 0xC) goto L66;
            }
            warpAwayWeight = 0;
        }
    }
L66:;
    roll = sPadMgr->mRandom.getU32(warpToPlayerWeight + attackWeight + warpAwayWeight + warpAwayDarkWeight);
    if ((s32)roll >= attackWeight) {
        if ((s32)(roll - attackWeight) < warpToPlayerWeight) goto L32;
        s32 rollLeft = roll - attackWeight - warpToPlayerWeight;
        if (rollLeft < warpAwayWeight) {
            nextState = 9;
            return nextState;
        }
        if (rollLeft - warpAwayWeight >= warpAwayDarkWeight) goto LCB;
        nextState = 0xB;
        return nextState;
    }
    playerPosition = Actor::getPlayerPosition();
    dx2 = mPosition.x - playerPosition->x;
    dy2 = mPosition.y - playerPosition->y;
    dz2 = mPosition.z - playerPosition->z;
    if (dx2 * dx2 + dy2 * dy2 + dz2 * dz2 <= 72.25f) {
        bool isNear2 = isInFront(playerPosition, 4.0f);
        if (isNear2) goto L88;
        bool isInReach2 = isInFront(playerPosition, 6.5f);
        if (!isInReach2) goto LC2;
        goto L91;
    }
L7F:;
    nextState = 6;
    return nextState;
L88:;
    nextState = 7;
    return nextState;
L91:;
    nextState = 5;
    return nextState;
LCB:;
    nextState = 2;
    return nextState;
LC2:;
    nextState = 3;
    return nextState;
L32:;
    nextState = 8;
    return nextState;
}

void EnemyMediumGanon::updateWallCamera(CameraParam* param, sead::Vector3f* at)
{
    sead::Vector3f toCenter;
    if (!param || !at) return;
    *at = mPosition;
    at->setAdd(*at, mQuakeOffset);
    toCenter.setSub(mWallRing.mCenter, mPosition);
    param->mAngleY = angleOf(toCenter);
}

void EnemyMediumGanon::exitWallWaitFirst(s32 next)
{
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::enterWallWaitFirst()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    s32 frames = (s32)sPadMgr->mRandom.getU32(0x1FE) + 0x5A;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    mIsFlatMirrored = false;
    mWallSpeed = 0.0f;
    mStep = 0;
    unkC24 = 0;
    AnimRequest request(0, 0, false);
    mFlatAnimator->play(&request);
}

void EnemyMediumGanon::updateDie2ndCamera(CameraParam* param, sead::Vector3f* at)
{
    sead::Vector3f target;
    sead::Vector3f toCenter;
    if (!param || !at) return;
    toCenter.setSub(mWallRing.mCenter, mPosition);
    param->mAngleY = angleOf(toCenter);
    target = *&sMediumGanonDie2ndCameraOffset;
    rotateY(&target, mAngle);
    target.setAdd(target, mPosition);
    s32 cameraStep = mCameraStep;
    f32 rate = 1.0f;
    if (cameraStep == 0) {
        *at = target;
        mCameraAt = target;
        mCameraTimer.mDuration = 0x64;
        mCameraTimer.mRate = 0.01f;
        mCameraTimer.mTime = 0;
        mCameraAngle = param->mAngleX;
        mCameraStep++;
    } else if (cameraStep == 1) {
        chaseRate(&mCameraAt, target, 0.1f, 0.0f, 0.04f);
        *at = mCameraAt;
        u32 time = mCameraTimer.mTime;
        if (time < mCameraTimer.mDuration) {
            mCameraTimer.mTime = (s32)time + 1;
        } else {
            mCameraTimer.mDuration = 0xA0;
            mCameraTimer.mRate = 0.00625f;
            mCameraTimer.mTime = 0;
            mCameraStep++;
        }
    } else if (cameraStep == 2) {
        u32 time2 = mCameraTimer.mTime;
        u32 duration = mCameraTimer.mDuration;
        if (time2 < duration) mCameraTimer.mTime = (s32)time2 + 1;
        if ((s32)duration != 0) {
            u32 time3 = mCameraTimer.mTime;
            if ((s32)time3 != 0) {
                if (duration <= time3) goto L65;
                rate = (f32)(u32)time3 * mCameraTimer.mRate;
                goto L65;
            }
        }
        rate = 0.0f;
    L65:;
        hermiteAngle(&param->mAngleX, mCameraAngle, sMediumGanonDie2ndCameraAngle, 0.2f, 0.0f, rate);
        chaseRate(&mCameraAt, target, 0.1f, 0.0f, 0.04f);
        *at = mCameraAt;
    }
    at->setAdd(*at, mQuakeOffset);
}

void EnemyMediumGanon::exitWallArrowEvent(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
    mEnemyFlags |= 7;
    mIsInWall = false;
}

void EnemyMediumGanon::enterWallArrowEvent()
{
    f32 x;
    mEvent.mEventCameraParam = 0x2A;
    mCameraStep = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mArrowCameraDelegate;
    mEvent.start(0x1E, 0, false);
    mArrowEventTimer.mDuration = 0x1E;
    mArrowEventTimer.mRate = 0.033333335f;
    mArrowEventTimer.mTime = 0;
    mWallSpeed = 0.0f;
    disableContact();
    mIsInWall = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStateTimer.mDuration = 0x4B0;
    mStateTimer.mRate = 0.00083333335f;
    mStateTimer.mTime = 0;
    mStep = 0;
    mJointCallback.setMode(0);
    ObjFlatLightArrow* arrow = castToFlatLightArrow(sActorMgr->mTable.findById(mEventArrowId));
    if (arrow) {
        arrow->mFlags &= ~2;
        sPlayerMgr->clearPlayerActiveInEvents();
    }
    sSoundMgr->stopBgm(0xA);
}

// Puts Hilda behind it for the last scene.
void EnemyMediumGanon::placeHilda()
{
    sead::Vector3f position;
    ActorBase* hilda;
    s32 i = 0;
    if (mLinkCount > 0) {
        for (;;) {
            s16 placementId = mLinks[i * 3];
            if (placementId > 0) {
                hilda = sActorMgr->mTable.findByPlacementId(placementId, 0);
                if (hilda) {
                    hilda = sead::DynamicCast<Actor>(hilda);
                    s32 actorId = ((Actor*)hilda)->getActorId();
                    if (actorId == cActorId_NpcHilda) break;
                }
            }
            i++;
            if (mLinkCount <= i) return;
        }
        hilda = sead::DynamicCast<NpcHilda>(hilda);
        makeVector(&position, mAngle, -1.5f);
        position.y = 0.0f;
        position.setAdd(position, mPosition);
        field<s32>(hilda, 0x3E8) = mAngle;
        copy<3>((u8*)hilda + 0x368, &position);
        copy<3>((u8*)hilda + 0x3D0, &position);
    }
}

void EnemyMediumGanon::updateDie1stCamera(CameraParam* param, sead::Vector3f* at)
{
    sead::Vector3f target;
    if (!param || !at) return;
    target.setAdd(mPosition, sMediumGanonDie1stCameraOffset);
    *at = target;
    at->setAdd(*at, mQuakeOffset);
}

void EnemyMediumGanon::exitAttackLongTsuki(s32 next)
{
    if (next == 0x21) return;
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    mJointCallback.mArmMode = 0;
    mJointCallback.setMode(2);
    if (trident) ((ObjMediumGanonTrident*)trident)->setAttack(cTridentAttack_None, 0);
    setAnimSpeed(1.0f);
}

void EnemyMediumGanon::enterAttackLongTsuki()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags |= 0x87;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        playAnim(3, -1, 0);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mStateTimer.mDuration = 0x55;
        mStateTimer.mRate = 0.011764706f;
        mJointCallback.mArmMode = 1;
        mStateTimer.mTime = 0;
        s32 chargeFrames = toInt(getAnimFrameMax()) + 0x1E;
        mAttackTimer.mDuration = chargeFrames;
        if (chargeFrames == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)chargeFrames;
        }
        mAttackTimer.mTime = 0;
        setAnimSpeed(1.0f);
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        toPlayer.y = 0.0f;
        makeVector(&mVelocity, angleOf(toPlayer), -0.12f);
        mVelocity.y = 0.0f;
        mEventPlayer.playNamed("ChargeTsuki");
        mEvent.shakeCamera(2);
    }
}

// The same as updateWaitAngle for the last phase, with other limits.
s32 EnemyMediumGanon::updateLastWaitAngle(bool isImmediate)
{
    sead::Vector3f toPlayer2;
    sead::Vector3f playerFromCenter;
    sead::Vector3f toPlayer;
    f32 x;
    s32 playerAngle;
    s32 waitAngle;
    if (!sPlayerMgr) {
        waitAngle = mWaitAngle;
    } else {
        playerFromCenter.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
        f32 x5 = playerFromCenter.x;
        f32 z = playerFromCenter.z;
        f32 playerDistance = __builtin_sqrtf(x5 * x5 + z * z);
        if (!isImmediate) {
            f32 speedRate = 1.0f;
            if (playerDistance <= speedRate) {
                speedRate = 0.0f;
            } else if (!(playerDistance >= 3.5f)) {
                speedRate = speedRate * (playerDistance - speedRate) / 2.5f + 0.0f;
            }
            toPlayer.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            s32 targetAngle = angleOf(toPlayer);
            chaseRate(&mPlayerAngle, targetAngle, 0, toInt((f32)sMediumGanonLastPlayerAngleSpeed * speedRate), 0.2f);
            playerAngle = mPlayerAngle;
        } else {
            toPlayer2.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
            playerAngle = angleOf(toPlayer2);
        }
        s32 oppositeAngle = playerAngle + (s32)(s32)0x80000000;
        waitAngle = mWaitAngle;
        s32 angleRange = sMediumGanonLastWaitAngleRange;
        s32 angleDiff = waitAngle - oppositeAngle;
        if (angleDiff > angleRange) {
            waitAngle = oppositeAngle + angleRange;
        } else if (-angleRange > angleDiff) {
            waitAngle = oppositeAngle - angleRange;
        }
        mWaitAngle = waitAngle;
    }
    return waitAngle;
}

bool EnemyMediumGanon::onFlatContact(ContactInfo* contact)
{
    Actor* other = sActorMgr->mTable.findById(contact->mOtherId);
    if (other) {
        s32 otherActorId = other->getActorId();
        if (mIsOnWall && otherActorId == cActorId_ObjFlatLightArrow) {
            ObjFlatLightArrow* arrow = castToFlatLightArrow(other);
            if (arrow) {
                f32 arrowSpeed = arrow->getWallSpeed();
                bool isFlatMirrored = mIsFlatMirrored;
                if (isFlatMirrored == 1) {
                    if (!(arrowSpeed > 0.0f)) goto L28;
                } else if (isFlatMirrored || !(arrowSpeed < 0.0f)) {
                    goto L28;
                }
                mIsArrowBehind = true;
                return false;
            L28:;
                mIsArrowInFront = true;
            }
        }
    }
    return false;
}

void EnemyMediumGanon::updateAppear1stCamera(CameraParam* param, sead::Vector3f* at)
{
    sead::Vector3f target;
    sead::Vector3f toCenter;
    if (!param || !at) return;
    target = mPosition;
    target.setAdd(target, mQuakeOffset);
    *at = target;
    toCenter.setSub(mWallRing.mCenter, mPosition);
    param->mAngleY = angleOf(toCenter);
    param->mDistance += 3.0f;
}

void EnemyMediumGanon::updateAppear2ndCamera(CameraParam* param, sead::Vector3f* at)
{
    sead::Vector3f target;
    if (!param || !at) return;
    target = mPosition;
    target.setAdd(target, sMediumGanonAppear2ndCameraOffset);
    s32 cameraStep = mCameraStep;
    f32 rate = 1.0f;
    if (cameraStep == 0) {
        *at = target;
        mCameraAt = target;
        mCameraTimer.mDuration = 0x6E;
        mCameraTimer.mRate = 0.009090909f;
        mCameraTimer.mTime = 0;
        mCameraAngle = param->mAngleX;
        mCameraStep++;
    } else if (cameraStep == 1) {
        chaseRate(&mCameraAt, target, 0.1f, 0.0f, 0.04f);
        *at = mCameraAt;
        u32 time = mCameraTimer.mTime;
        if (time < mCameraTimer.mDuration) {
            mCameraTimer.mTime = (s32)time + 1;
        } else {
            mCameraTimer.mDuration = 0x64;
            mCameraTimer.mRate = 0.01f;
            mCameraTimer.mTime = 0;
            mCameraStep++;
        }
    } else if (cameraStep == 2) {
        u32 time2 = mCameraTimer.mTime;
        u32 duration = mCameraTimer.mDuration;
        if (time2 < duration) mCameraTimer.mTime = (s32)time2 + 1;
        if ((s32)duration != 0) {
            u32 time3 = mCameraTimer.mTime;
            if ((s32)time3 != 0) {
                if (duration <= time3) goto L5B;
                rate = (f32)(u32)time3 * mCameraTimer.mRate;
                goto L5B;
            }
        }
        rate = 0.0f;
    L5B:;
        hermiteAngle(&param->mAngleX, mCameraAngle, sMediumGanonAppear2ndCameraAngle, 0.2f, 0.0f, rate);
        chaseRate(&mCameraAt, target, 0.1f, 0.0f, 0.04f);
        *at = mCameraAt;
    }
    at->setAdd(*at, mQuakeOffset);
}

void EnemyMediumGanon::updateArrowCamera(CameraParam* param, sead::Vector3f* at)
{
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
    s32 nextStep;
    u32 duration;
    u32 time;
    f32 x;
    f32 y;
    f32 z;
    if (!param || !at) return;
    ObjFlatLightArrow* arrow = castToFlatLightArrow(sActorMgr->mTable.findById(mEventArrowId));
    if (!arrow || (u8)mStateMachine.mState != cState_WallArrowEvent) {
        vector8.setSub(mWallPosition, mWallRing.mCenter);
        s32 ganonAngle = angleOf(vector8) + (s32)(s32)0x80000000;
        switch (mCameraStep) {
        case 0: case 1: case 2: case 3:
            mCameraStep = 4;
            mCameraTimer.mDuration = 0x3C;
            mCameraTimer.mRate = 0.016666668f;
            mCameraTimer.mTime = 0;
            break;
        case 4:
            duration = mCameraTimer.mDuration;
            time = mCameraTimer.mTime;
            if (time >= duration) {
                mCameraAt = mPosition;
            } else {
                s32 framesLeft = duration - ((s32)time + 1);
                if (framesLeft <= 1) framesLeft = 1;
                mCameraTimer.mTime = (s32)time + 1;
                f32 y2 = mPosition.y;
                f32 z2 = mPosition.z;
                vector7.x = mPosition.x;
                vector7.y = y2;
                vector7.z = z2;
                vector6.setSub(vector7, mCameraAt);
                f32 y3 = vector6.y;
                f32 z3 = vector6.z;
                vector11.x = vector6.x;
                vector11.y = y3;
                vector11.z = z3;
                vector10.setMul(vector11, 1.0f / (f32)framesLeft);
                f32 y4 = vector10.y;
                f32 z4 = vector10.z;
                vector4.x = vector10.x;
                vector4.y = y4;
                vector4.z = z4;
                mCameraAt.setAdd(mCameraAt, vector4);
                s32 framesLeft2 = mCameraTimer.mDuration - mCameraTimer.mTime;
                if (framesLeft2 <= 1) framesLeft2 = 1;
                f32 cameraDistance = mCameraDistance;
                mCameraDistance = cameraDistance + (24.0f - cameraDistance) * (1.0f / (f32)framesLeft2);
                approachIn(&mCameraAngle, ganonAngle, mCameraTimer.mDuration - mCameraTimer.mTime);
            }
            break;
        default:
            break;
        }
        *at = mCameraAt;
        at->setAdd(*at, mQuakeOffset);
        vector9.setSub(mWallRing.mCenter, mPosition);
        angleOf(vector9);
        param->mAngleY = mCameraAngle;
        param->mDistance = mCameraDistance;
        return;
    }
    y = arrow->mPosition.y;
    z = arrow->mPosition.z;
    vector3.x = arrow->mPosition.x;
    vector3.y = y;
    vector3.z = z;
    f32 arrowSpeed = arrow->getWallSpeed();
    vector2.setSub(mWallRing.mCenter, vector3);
    s32 v3 = angleOf(vector2);
    vector.setSub(mWallPosition, mWallRing.mCenter);
    s32 ganonAngle2 = angleOf(vector) + (s32)(s32)0x80000000;
    vector5.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
    s32 playerAngle = angleOf(vector5) + (s32)(s32)0x80000000;
    f32 playerDegrees = (f32)(u32)playerAngle * 8.381903e-8f;
    if (playerAngle < 0) playerDegrees -= 360.0f;
    f32 arrowDegrees = v3 < 0 ? (f32)(u32)v3 * 8.381903e-8f - 360.0f : (f32)(u32)v3 * 8.381903e-8f;
    f32 ganonDegrees = ganonAngle2 < 0 ? (f32)(u32)ganonAngle2 * 8.381903e-8f - 360.0f : (f32)(u32)ganonAngle2 * 8.381903e-8f;
    if (!(arrowSpeed < 0.0f)) {
        f32 x30 = playerDegrees;
        f32 x31 = ganonDegrees;
        if (arrowDegrees > playerDegrees) arrowDegrees -= 360.0f;
        if (x30 < x31) ganonDegrees -= 360.0f;
    } else {
        f32 x32 = playerDegrees;
        f32 x33 = ganonDegrees;
        if (playerDegrees > arrowDegrees) arrowDegrees += 360.0f;
        if (x32 > x33) ganonDegrees += 360.0f;
    }
    f32 arrowOffset = arrowDegrees - playerDegrees;
    s32 cameraStep = mCameraStep;
    f32 progress = arrowOffset / (ganonDegrees - playerDegrees);
    if (cameraStep == 0) {
        mTargetCameraAngle = playerAngle;
        mCameraAngle = playerAngle;
        mCameraDistance = param->mDistance;
        mCameraStartDistance = param->mDistance;
        mCameraStep = 1;
    } else {
        if (cameraStep == 1) {
            f32 rate = 1.0f * (progress - 0.0f) / 0.15f + 0.0f;
            mTargetCameraAngle = degToAngle(playerDegrees + arrowOffset * rate);
            mCameraDistance = hermite(mCameraStartDistance, 0.0f, 30.0f, 0.0f, rate);
            if (progress <= 0.15f) goto LCE;
            nextStep = mCameraStep + 1;
        } else {
            if (cameraStep != 2) {
                if (cameraStep != 3) goto LCE;
                f32 rate2 = 1.0f * (progress - 0.14999998f) / 0.85f + 0.0f;
                mTargetCameraAngle = degToAngle(arrowDegrees + (ganonDegrees - arrowDegrees) * hermite(0.0f, 0.0f, 1.0f, 2.5f, rate2));
                mCameraDistance = hermite(30.0f, 0.0f, 14.0f, 0.0f, rate2);
                goto LCE;
            }
            mTargetCameraAngle = v3;
            mCameraDistance = 30.0f;
            if (progress <= 0.14999998f) goto LCE;
            nextStep = 3;
        }
        mCameraStep = nextStep;
    }
LCE:;
    chaseRate(&mCameraAngle, mTargetCameraAngle, 0, 0x2222222, 0.25f);
    param->mAngleY = mCameraAngle;
    param->mDistance = mCameraDistance;
    *at = mWallRing.mCenter;
    at->y = vector3.y;
    moveByAngle(at, mCameraAngle, -9.0f);
    mCameraAt = *at;
}

void EnemyMediumGanon::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mIsBallHit) {
        playAnim(0x1F, -1, 0);
        return;
    }
    s8 state = mStateMachine.mState;
    if (state == 0x1E) {
        mShake.reset();
        playAnim(0x25, -1, 0);
        return;
    }
    if ((state != 2 && state != 3 && (state != 0xC || mStep != 4 || getAnim() == 0x14)) || damage->mDamage == 0) return;
    mShake.reset();
    changeAnim(0x16, -1, 0);
}

EnemyReactionKind EnemyMediumGanon::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result;
    if (!mIsSecondBattle && mPrevLife > 0x100 && mLife <= 0x100) mWarpsInDark = true;
    if (!mIsDodging) {
        s32 shapeMaterial = getShapeMaterial(mHitBody != 0 ? mBody2Shape : mBodyShape);
        if (shapeMaterial == 7) {
            s32 ballId = mBallIds[0];
            if (damage->mAttackerId != ballId || ballId == 0) return (EnemyReactionKind)33;
        }
        s8 kind = damage->mKind;
        PlayerMgr* playerMgr = sPlayerMgr;
        s32 isHitReaction = (u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3 ? 1 : 0;
        if (reaction != cRT_AttackBack && kind != 6) {
            if (isHitReaction != 0) {
                s8 state = mStateMachine.mState;
                if (state == 0x1E && mStunStartLife - mLife >= 0x60) {
                    mStateTimer.mDuration = 0;
                    mStateTimer.mRate = 0.0f;
                    mStateTimer.mTime = 0;
                    return (EnemyReactionKind)33;
                }
                if (kind == 0) {
                    if (state != 0x12) {
                        s32 ballId2 = mBallIds[0];
                        if (ballId2 == 0 || damage->mAttackerId != ballId2) return (EnemyReactionKind)33;
                        mStateMachine.change(cState_ToWall);
                        result = (EnemyReactionKind)33;
                        return result;
                    }
                } else if (kind == 5) {
                    playerMgr->startSwordRecoil(&mPosition, false, mIsSecondBattle == 1 ? 0.1f : 0.3f);
                    mHasBlockedSword = true;
                    unkB30.mDuration = 8;
                    unkB30.mRate = 0.125f;
                    unkB30.mTime = 0;
                    goto L6C;
                }
                if (damage->mDamage == 0) {
                    if (kind == 0xA) {
                        startInvalidEffect(mHit);
                        playSE(sead::SafeString("SE_Boomerang_REFLECT"), NULL);
                        return cRT_ZeroKnockBack;
                    }
                    if (kind != 9) return cRT_ZeroKnockBack;
                    startInvalidEffect(mHit);
                    playSE(sead::SafeString("SE_HookShot_REFLECT"), NULL);
                    return cRT_ZeroKnockBack;
                }
            L6C:;
                mShake.start(&damage->mAttackDirection);
                return cRT_ZeroKnockBack;
            }
            result = reaction;
            return result;
        }
    }
    return (EnemyReactionKind)33;
}

void EnemyMediumGanon::startDie()
{
    mStateMachine.change(cState_Die);
}

ObjMediumGanonBall* EnemyMediumGanon::getBall(s32 index)
{
    s32 ballId = 0;
    if (index == 0) {
        ballId = mBallIds[0];
    } else if (index == 1) {
        ballId = mBallIds[1];
    }
    return (ObjMediumGanonBall*)sActorMgr->mTable.findById(ballId);
}

void EnemyMediumGanon::calc()
{
    s32 pulseKind;
    f32 targetQuakeHeight;
    f32 rate;
    f32 minStep;
    f32 maxStep;
    mIsFloating = false;
    f32 x = 0.0f;
    u32 time = unkB30.mTime;
    if (time < unkB30.mDuration) unkB30.mTime = (s32)time + 1;
    u32 time2 = mGuardCheckTimer.mTime;
    if (time2 < mGuardCheckTimer.mDuration) mGuardCheckTimer.mTime = (s32)time2 + 1;
    u32 time3 = mQuakeTimer.mTime;
    if (time3 >= mQuakeTimer.mDuration) {
        targetQuakeHeight = x;
        rate = 0.25f;
        minStep = targetQuakeHeight;
        maxStep = 0.01f;
    } else {
        minStep = 0.1f;
        rate = x;
        mQuakeTimer.mTime = (s32)time3 + 1;
        targetQuakeHeight = mTargetQuakeHeight;
        maxStep = 3.40282347e38f;
    }
    chaseRate(&mQuakeHeight, targetQuakeHeight, rate, minStep, maxStep);
    mQuakeAngle = mQuakeSpeed + mQuakeAngle;
    mQuakeOffset.x = x;
    s32 quakeAngle = mQuakeAngle;
    f32* sinCos = &sSinCosTable[((u32)quakeAngle >> 0x18) * 4];
    mQuakeOffset.y = (*sinCos + sinCos[1] * ((f32)(u32)(quakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * mQuakeHeight;
    mQuakeOffset.z = x;
    if (!mIsSecondBattle) {
        Actor* trident = sActorMgr->mTable.findById(mTridentId);
        if (trident && field<u8>(trident, 0x410) == 0) ((ObjMediumGanonTrident*)trident)->checkSwordContact();
        clampToCircle(&mPosition, &mWallRing.mCenter, 6.0f);
        if (mLife <= 0) {
            mPulseKind = 0;
        } else {
            if (getLifeRate() > 0.2f) {
                if (getLifeRate() > 0.5f) {
                    pulseKind = 0;
                    if (mLife > 0) goto L5C;
                } else {
                    pulseKind = 1;
                    if (mLife > 0) goto L5C;
                }
            } else {
                pulseKind = 2;
                if (mLife > 0) goto L5C;
            }
            pulseKind = 0;
        L5C:;
            mPulseKind = pulseKind;
        }
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 0x21 && state != 0x22 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    f32 dx = mWallRing.mCenter.x - mPosition.x;
    f32 dz = mWallRing.mCenter.z - mPosition.z;
    f32 edgeDistance = 8.5f - __builtin_sqrtf(dx * dx + dz * dz);
    mEdgeDistance = edgeDistance;
    if (edgeDistance > x) x = edgeDistance;
    mEdgeDistance = x;
    if (mIsSecondBattle == 1) {
        mPosition.setAdd(mPosition, mRecoilVelocity);
        mRecoilVelocity.setMul(mRecoilVelocity, mRecoilRate);
    }
    mJointCallback.update();
    s32 armMode = mJointCallback.mArmMode;
    if (armMode == 0) {
        chaseRate(&mJointCallback.mArmAngle, 0, 0xB60B60, 0x7FFFFFFF, 0.1f);
    } else if (armMode == 1) {
        EnemyMediumGanon* owner = mJointCallback.mOwner;
        s32 tridentJoint = owner->mTridentJoint;
        approach(&mJointCallback.mArmAngle, toInt((f32)sMediumGanonArmTwist * owner->mModel->mSkeletonState->mMatrices[tridentJoint].m[2][2]), 0.25f);
    }
    mShake.update();
    f32 offsetY = mShake.mOffset.y;
    f32 offsetZ = mShake.mOffset.z;
    f32 offsetX = mShake.mOffset.x;
    if (!mIsSecondBattle) offsetY += 0.25f;
    mModelOffset.x = offsetX;
    mModelOffset.y = offsetY;
    mModelOffset.z = offsetZ;
    if ((mEnemyFlags & 16) != 0 && !mIsFloating) {
        applyGravity(&mVelocity.y, true, mGravity);
        stopFall(&mVelocity.y);
    }
    move();
    mHasGuardedArrow = false;
    updateCollision();
    updateInWall();
    updateModel(NULL, 0);
    updateShapes();
    updateShadows();
    updateWarpAwayBase();
}

void EnemyMediumGanon::setAlpha(f32 alpha)
{
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    mAlpha = alpha;
    mModel->mAlpha = alpha;
    if (trident) ((ObjMediumGanonTrident*)trident)->setAlpha(alpha);
    mShadowScale = alpha;
}

void EnemyMediumGanon::executeDie()
{
    u32 time2;
    u32 time;
    Actor* trident;
    if (mIsSecondBattle) {
        bool isEventEnd = mEvent.update();
        switch (mStep) {
        case 0:
            if (getAnim() != 0x29 || !isAnimEnd()) goto LAD;
            playAnim(0x2A, 0, 0);
            mStateTimer.mDuration = 0x3C;
            mStateTimer.mRate = 0.016666668f;
            mStateTimer.mTime = 0;
            mStep++;
            goto LAD;
        case 1:
            time = mStateTimer.mTime;
            if (time < mStateTimer.mDuration) {
                mStateTimer.mTime = (s32)time + 1;
                goto LB0;
            }
            mEnemyFlags &= ~3;
            trident = sActorMgr->mTable.findById(mTridentId);
            if (trident) ((StateMachine<ObjMediumGanonTrident>*)((u8*)trident + 0x40C))->change(ObjMediumGanonTrident::cState_Hide);
            if (mFlagNums[1] != 0) setFlag(1, true);
            stopSE(sead::SafeString("SE_EN_BOSS_DIE_FX"), 0);
            playSE(sead::SafeString("SE_EN_BOSS_DIE_FX_LAST"), NULL);
            ((EventPlayerHost&)*this).playBreak();
            mStep++;
            mStateTimer.mDuration = 0x12C;
            mStateTimer.mRate = 0.0033333334f;
            mStateTimer.mTime = 0;
            goto LAD;
        case 2:
            time2 = mStateTimer.mTime;
            if (time2 >= mStateTimer.mDuration) {
                mStep = 3;
                mStateTimer.mDuration = 0x3C;
                mStateTimer.mRate = 0.016666668f;
                mStateTimer.mTime = 0;
                mFade.start(0x3C, 0x1E, 0x3C, cColorFadeColor_Black, 3, true);
                goto LAD;
            }
            break;
        case 3:
            time2 = mStateTimer.mTime;
            if (time2 >= mStateTimer.mDuration) {
                mEvent.end();
                mEvent.clearActorsActive(cActorId_NpcHilda);
                mStep++;
                goto LAD;
            }
            break;
        case 4:
            if (mFade.mOutFrames != 0) return;
            if (isEventEnd) mStep = 5;
            return;
        default:
            goto LAD;
        }
        mStateTimer.mTime = (s32)time2 + 1;
        return;
    LAD:;
        if (mStep >= 2) return;
    LB0:;
        startQuake(0x3C, 0.12f, 110.0f);
        return;
    }
    mEvent.update();
    f32 frame = getAnimFrame();
    if (frame > getAnimFrameMax() - 30.0f && mStageChangeStep == 0) mStageChangeStep = 1;
}

void EnemyMediumGanon::executeStun()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        if (getAnim() == 0x25 && isAnimEnd()) changeAnim(0x24, -1, 0);
    } else {
        mStateMachine.change(cState_AttackMagic);
    }
}

void EnemyMediumGanon::executeWait()
{
    s32 chances[3];
    s32 nextState;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        Actor::getPlayerPosition();
        if (mIsSecondBattle == 1) {
            nextState = mPhase == 2 ? 0x11 : 0xE;
            goto L17;
        }
        nextState = chooseAction(2);
        if (nextState != 0x23) goto L17;
    }
    if (!mIsDodging) {
        bool isPlayerNear = isInFront(Actor::getPlayerPosition(), 4.0f);
        if (!isPlayerNear || mGuardCheckTimer.mDuration > mGuardCheckTimer.mTime) return;
        PlayerMgr* playerMgr = sPlayerMgr;
        if (!playerMgr || !playerMgr->isCutting()) return;
        f32 lifeRate_ = getLifeRate();
        s32 lifeLevel = lifeRate_ > 0.8f ? 0 : (lifeRate_ > 0.5f ? 1 : 2);
        u32 roll = sPadMgr->mRandom.getU32(0x64);
        copy<3>(chances, (void*)sMediumGanonGuardChances);
        if ((s32)roll < chances[lifeLevel]) {
            mStateMachine.change(cState_Guard);
            return;
        }
        mGuardCheckTimer.mDuration = 0xC;
        mGuardCheckTimer.mRate = 0.083333336f;
        mGuardCheckTimer.mTime = 0;
        return;
    }
    nextState = chooseWarpState();
L17:;
    mStateMachine.change(nextState);
}

void EnemyMediumGanon::executeWalk()
{
    sead::Vector3f target;
    s32 chances[4];
    s32 nextState;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    walkTo(&target, 0x2222222, mWalkSpeed, 0.1f);
    f32 walkSpeed = mWalkSpeed;
    mWalkSpeed = walkSpeed + (0.08f - walkSpeed) * 0.1f;
    bool isStepFrame = isAnimFrame(20.0f);
    if (isStepFrame || isAnimFrame(50.0f) || isAnimFrame(80.0f) || isAnimFrame(110.0f)) mWalkSpeed *= 0.2f;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        Actor::getPlayerPosition();
        if (mIsSecondBattle == 1) {
            nextState = mPhase == 2 ? 0x11 : 0xE;
            goto L46;
        }
        nextState = chooseAction(3);
        if (nextState != 0x23) goto L46;
        s32 frames = lerpByLife(0x3C, 0x19);
        mStateTimer.mDuration = frames;
        if (frames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStateTimer.mTime = 0;
    }
    if (!mIsDodging) {
        bool isPlayerNear = isInFront(Actor::getPlayerPosition(), 4.0f);
        if (!isPlayerNear || mGuardCheckTimer.mDuration > mGuardCheckTimer.mTime) return;
        PlayerMgr* playerMgr = sPlayerMgr;
        if (!playerMgr || !playerMgr->isCutting()) return;
        f32 lifeRate_ = getLifeRate();
        s32 lifeLevel = lifeRate_ > 0.8f ? 0 : (lifeRate_ > 0.5f ? 1 : 2);
        u32 roll = sPadMgr->mRandom.getU32(0x64);
        copy<3>(chances, (void*)sMediumGanonGuardChances);
        if ((s32)roll < chances[lifeLevel]) {
            mStateMachine.change(cState_Guard);
            return;
        }
        mGuardCheckTimer.mDuration = 0xC;
        mGuardCheckTimer.mRate = 0.083333336f;
        mGuardCheckTimer.mTime = 0;
        return;
    }
    nextState = chooseWarpState();
L46:;
    mStateMachine.change(nextState);
}

// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

static Shadow* createShadow(Actor* actor)
{
    void* memory = operator new(0x20);
    return memory != NULL ? new (memory) Shadow(actor, 0) : NULL;
}

// Another shadow, below this joint.
static void addShadow(EnemyMediumGanon* ganon, const char* jointName)
{
    Shadow* shadow = createShadow(ganon);
    s32 joint = ganon->mModel->findJoint(jointName);
    if (ganon->mShadowNum >= ganon->mShadowNumMax) return;
    EnemyMediumGanonShadow* entry = (EnemyMediumGanonShadow*)ganon->mFreeShadows;
    if (entry != NULL) {
        ganon->mFreeShadows = *(void**)entry;
        entry->mJoint = joint;
        entry->mShadow = shadow;
    }
    if (ganon->mShadowNum < ganon->mShadowNumMax) ganon->mShadows[ganon->mShadowNum++] = entry;
}

// Lets the joint callback turn this joint.
static void enableCallback(EnemyMediumGanon* ganon, s32 joint)
{
    ganon->mModel->mSkeletonState->mTransforms[joint].mFlags |= 0x10;
    ganon->mModel->mJointCallback = (JointCallback*)&ganon->mJointCallback;
}

EnemyMediumGanon::EnemyMediumGanon(ActorParam* param)
    : EnemyBase(param, &sEnemyMediumGanonParam),
      mEvent(this, true, &EnemyMediumGanon::startDie),
      mWait(this),
      mArrowEventTimer(0xFFFF),
      unkB60(6, 1.0f),
      mLightChangeTimer(30, 1.0f),
      mLightSet(-1),
      mStep(0),
      mTridentJoint(-1),
      mHandJoint(-1),
      mWalkSpeed(0.0f),
      mAlpha(1.0f),
      mFlatShapeHalfHeight(0.0f),
      mGravity(getGravity()),
      mMoveStart(mStartPosition),
      mMoveTarget(mStartPosition),
      mWarpAwayBase(mStartPosition),
      mRecoilVelocity(sead::Vector3f::zero),
      mWallMoveStart(sead::Vector3f::zero),
      mWallMoveMiddle(sead::Vector3f::zero),
      mCameraFocus(mPosition),
      mCameraAddDistance(0.0f),
      unkC0C(sead::Vector3f::zero),
      mEdgeDistance(0.0f),
      mRecoilRate(0.0f),
      mStunStartLife(getLifeMax()),
      unkC24(0),
      mCameraStep(0),
      mCameraAngle(0),
      mTargetCameraAngle(0),
      unkC34(0),
      mCameraDistance(0.0f),
      mCameraStartDistance(0.0f),
      mCameraAt(sead::Vector3f::zero),
      mQuakeOffset(sead::Vector3f::zero),
      mQuakeAngle(0),
      mQuakeSpeed(0),
      mQuakeHeight(0.0f),
      mTargetQuakeHeight(0.0f),
      unkC80(0),
      unkC84(0),
      mTargetAngle(0),
      mFloatPhase(0),
      mTridentId(0),
      mGuardedArrowId(0),
      mEventArrowId(0),
      mCameraTagId(0),
      mBodyHitDelegate(this, &EnemyMediumGanon::onBodyHit),
      mBodyFilterDelegate(this, &EnemyMediumGanon::filterBodyHit),
      mFlatContactDelegate(this, &EnemyMediumGanon::onFlatContact),
      mWallCameraDelegate(this, &EnemyMediumGanon::updateWallCamera),
      mDieCameraDelegate(this, &EnemyMediumGanon::updateDie1stCamera),
      mArrowCameraDelegate(this, &EnemyMediumGanon::updateArrowCamera),
      mShadowNum(0),
      mShadowNumMax(0),
      mShadows(NULL),
      mFreeShadows(NULL),
      mShadowBuffer(NULL),
      mIsBallHit(false),
      mIsDodging(false),
      mWarpsInDark(false),
      mHasBlockedSword(false),
      unkD41(0),
      unkD42(0),
      mIsFloating(false),
      mHasGuardedArrow(false),
      mIsSecondBattle(false),
      mStageChangeStep(0),
      mSwingsRight(false),
      mPhase(0),
      mFloatHeight(2.0f),
      mFireTimer(0xFFFF),
      mFade(3),
      mFlatAnimator(NULL),
      mFlatLineAnimator(NULL),
      mFlatModel(NULL),
      mFlatTexture(NULL),
      mWallModel(NULL),
      mWallTextureOffset(0.0f),
      mWallTracer(NULL),
      mPrevWallPosition(mPosition),
      mWallPosition(mPosition),
      mWallTarget(mPosition),
      mPrevWallTarget(mPosition),
      mWallOutPosition(mPosition),
      mIsOnWall(false),
      mIsInWall(false),
      mWallJumpHeight(0.0f),
      mWallJumpSpeed(0.0f),
      mRunSpeed(0.0f),
      mWallSpeed(0.0f),
      mWalkPhase(0),
      mWaitAngle(0),
      mPlayerAngle(0),
      mIsFlatMirrored(false),
      mIsArrowInFront(false),
      mIsArrowBehind(false),
      mWall(0)
{
    mJointCallback.mOwner = this;
    mJointCallback.mModel = NULL;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mAngle = 0;
    mJointCallback.mTargetAngle = 0;
    mJointCallback.mTargetActorId = 0;
    mJointCallback.mMode = 0;
    mJointCallback.mArmAngle = 0;
    mJointCallback.mTargetHeadRate = 0.7f;
    mJointCallback.mHeadRate = 0.7f;
    mShake.mSpring = sead::Vector3f::zero;
    mShake.mOffset = sead::Vector3f::zero;
    mShake.mVelocity = sead::Vector3f::zero;
    mShake.mAngle = 0;
    mBallIds[0] = 0;
    mBallIds[1] = 0;
    mRushEffect.mEvent = NULL;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mModelHeap.create(false);
    sead::Heap* modelHeap = mModelHeap.mHeap;
    sead::Heap* previousHeap = modelHeap != NULL ? sHeapMgr->setCurrentHeap(modelHeap) : cUnchanged;
    ModelResource* resource = mProfile->mModelResources[sEnemyMediumGanonParam.mModelIndex];
    s32 resourceIndex = sEnemyMediumGanonParam.mResourceIndex;
    if (resourceIndex < 0) resourceIndex = resource->findModelIndex(sEnemyMediumGanonParam.mResourceName);
    createModel(sEnemyMediumGanonParam.mModelFlags, sEnemyMediumGanonParam.mModelIndex, resourceIndex, sEnemyMediumGanonParam.mPartFlags);
    mJointCallback.mModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mGuardHitAttr = getHitAttr(1);
    if (mArgs[1] == 1) {
        setShapeAttribute(mBodyShape, 7, 0, 1);
        setShapeAttribute(mBody2Shape, 7, 0, 1);
        changeHitAttr(mGuardHitAttr);
        disableAttack();
        mIsSecondBattle = true;
        setLife(0x120);
        mAppearCameraDelegate = EnemyMediumGanonCameraDelegate(this, &EnemyMediumGanon::updateAppear2ndCamera);
        setMediumGanonBgm2nd();
    } else {
        mIsSecondBattle = false;
        sPlayerMgr->setWallInDisabled(true);
        s32 id = mId;
        spawnMediumGanonTrident(&mPosition, &id);
        mAppearCameraDelegate = EnemyMediumGanonCameraDelegate(this, &EnemyMediumGanon::updateAppear1stCamera);
        setMediumGanonBgm1st();
    }
    sPlayerMgr->setEscapeDisabled(true);
    mJointCallback.mTargetHeadRate = 1.0f;

    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    mFlatShape = createShape(1);
    mFlatShapeHalfHeight = getShapeHalfSize(1, 1);
    mFlatShape->mPosition.x = mWallPosition.x;
    mFlatShape->mPosition.y = mWallPosition.y + mFlatShapeHalfHeight;
    mFlatShape->mPosition.z = mWallPosition.z;
    mFlatShape->update();

    // room for 8 shadows, followed by the array of pointers to them
    u8* buffer = (u8*)operator new[](0x180, NULL, 4);
    if (buffer != NULL) {
        mFreeShadows = linkBlocks(buffer, 0x2C, 8);
        mShadowBuffer = buffer;
        ((sead::PtrArrayImpl*)&mShadowNum)->setBuffer(8, buffer + 0x160);
    }
    addShadow(this, "chest");
    addShadow(this, "arm_l1");
    addShadow(this, "arm_l2");
    addShadow(this, "wrist_l");
    addShadow(this, "arm_r1");
    addShadow(this, "arm_r2");
    addShadow(this, "wrist_r");
    for (s32 i = 0; i < 7; i++) {
        EnemyMediumGanonShadow* shadow = (u32)i < (u32)mShadowNum ? mShadows[i] : NULL;
        shadow->mOffset = sMediumGanonShadowParams[i * 3];
        shadow->mDirection = sMediumGanonShadowParams[i * 3 + 1];
        shadow->mScale = sMediumGanonShadowParams[i * 3 + 2];
    }
    for (EnemyMediumGanonShadow **it = mShadows, **end = mShadows + mShadowNum; it != end; it++) {
        EnemyMediumGanonShadow* entry = *it;
        entry->mShadow->mScale = sead::Vector3f::ones;
        entry->mShadow->updateScale2();
        mParts.addShadow(entry->mShadow);
    }
    createAnim(43);
    for (s32 i = 0; i < 43; i++) addAnim(i, sEnemyMediumGanonAnimNames[i]);
    startAnim();
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mMaterialAnimHeap.create(false);
    sead::Heap* materialAnimHeap = mMaterialAnimHeap.mHeap;
    previousHeap = materialAnimHeap != NULL ? sHeapMgr->setCurrentHeap(materialAnimHeap) : cUnchanged;
    createMaterialAnim(4);
    for (s32 i = 0; i < 4; i++) addMaterialAnim(i, sEnemyMediumGanonMaterialAnimNames[i]);
    startMaterialAnim();
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    s32 joint = mModel->findJoint("head");
    if (joint != 0xFFFF) {
        mJointCallback.mHeadJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("chest");
    if (joint != 0xFFFF) {
        mJointCallback.mChestJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("arm_r1");
    if (joint != 0xFFFF) {
        mJointCallback.mArmJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("trident");
    if (joint != 0xFFFF) mTridentJoint = joint;
    joint = mModel->findJoint("wrist_l");
    if (joint != 0xFFFF) mHandJoint = joint;
    joint = mModel->findJoint("skl_root");
    if (joint != 0xFFFF) mRootJoint = joint;
    updateModel(NULL, false);
    updateShapes();
    updateShadows();
    mWallRing.set(param->mRails[0], mPosition.y);
    mWarpAwayBase = mWallRing.mCenter;

    mStateMachine.initialize(this, 35);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 35;
    mStateMachine.registerState(cState_Appear1st, "cState_Appear1st", &EnemyMediumGanon::enterAppear1st, &EnemyMediumGanon::executeAppear1st, NULL);
    mStateMachine.registerState(cState_Appear2nd, "cState_Appear2nd", &EnemyMediumGanon::enterAppear2nd, &EnemyMediumGanon::executeAppear2nd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyMediumGanon::enterWait, &EnemyMediumGanon::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyMediumGanon::enterWalk, &EnemyMediumGanon::executeWalk, NULL);
    mStateMachine.registerState(cState_Guard, "cState_Guard", &EnemyMediumGanon::enterGuard, &EnemyMediumGanon::executeGuard, NULL);
    mStateMachine.registerState(cState_AttackTsuki, "cState_AttackTsuki", &EnemyMediumGanon::enterAttackTsuki, &EnemyMediumGanon::executeAttackTsuki, &EnemyMediumGanon::exitAttackTsuki);
    mStateMachine.registerState(cState_AttackLongTsuki, "cState_AttackLongTsuki", &EnemyMediumGanon::enterAttackLongTsuki, &EnemyMediumGanon::executeAttackLongTsuki, &EnemyMediumGanon::exitAttackLongTsuki);
    mStateMachine.registerState(cState_AttackHarai, "cState_AttackHarai", &EnemyMediumGanon::enterAttackHarai, &EnemyMediumGanon::executeAttackHarai, &EnemyMediumGanon::exitAttackHarai);
    mStateMachine.registerState(cState_WarpToPlayer, "cState_WarpToPlayer", &EnemyMediumGanon::enterWarpToPlayer, &EnemyMediumGanon::executeWarpToPlayer, &EnemyMediumGanon::exitWarpToPlayer);
    mStateMachine.registerState(cState_WarpAway, "cState_WarpAway", &EnemyMediumGanon::enterWarpAway, &EnemyMediumGanon::executeWarpAway, &EnemyMediumGanon::exitWarpAway);
    mStateMachine.registerState(cState_WarpAway2nd, "cState_WarpAway2nd", &EnemyMediumGanon::enterWarpAway2nd, &EnemyMediumGanon::executeWarpAway2nd, &EnemyMediumGanon::exitWarpAway2nd);
    mStateMachine.registerState(cState_WarpAwayDark, "cState_WarpAwayDark", &EnemyMediumGanon::enterWarpAwayDark, &EnemyMediumGanon::executeWarpAwayDark, &EnemyMediumGanon::exitWarpAwayDark);
    mStateMachine.registerState(cState_ThrowTrident, "cState_ThrowTrident", &EnemyMediumGanon::enterThrowTrident, &EnemyMediumGanon::executeThrowTrident, &EnemyMediumGanon::exitThrowTrident);
    mStateMachine.registerState(cState_RallyWait, "cState_RallyWait", &EnemyMediumGanon::enterRallyWait, &EnemyMediumGanon::executeRallyWait, &EnemyMediumGanon::exitRallyWait);
    mStateMachine.registerState(cState_ShootBall, "cState_ShootBall", &EnemyMediumGanon::enterShootBall, &EnemyMediumGanon::executeShootBall, &EnemyMediumGanon::exitShootBall);
    mStateMachine.registerState(cState_PreHitBall, "cState_PreHitBall", &EnemyMediumGanon::enterPreHitBall, &EnemyMediumGanon::executePreHitBall, &EnemyMediumGanon::exitPreHitBall);
    mStateMachine.registerState(cState_HitBall, "cState_HitBall", &EnemyMediumGanon::enterHitBall, &EnemyMediumGanon::executeHitBall, &EnemyMediumGanon::exitHitBall);
    mStateMachine.registerState(cState_ShootMBall, "cState_ShootMBall", &EnemyMediumGanon::enterShootMBall, &EnemyMediumGanon::executeShootMBall, &EnemyMediumGanon::exitShootMBall);
    mStateMachine.registerState(cState_RallyMBall, "cState_RallyMBall", &EnemyMediumGanon::enterRallyMBall, &EnemyMediumGanon::executeRallyMBall, &EnemyMediumGanon::exitRallyMBall);
    mStateMachine.registerState(cState_ToWall, "cState_ToWall", &EnemyMediumGanon::enterToWall, &EnemyMediumGanon::executeToWall, &EnemyMediumGanon::exitToWall);
    mStateMachine.registerState(cState_WallIn, "cState_WallIn", &EnemyMediumGanon::enterWallIn, &EnemyMediumGanon::executeWallIn, &EnemyMediumGanon::exitWallIn);
    mStateMachine.registerState(cState_WallWaitFirst, "cState_WallWaitFirst", &EnemyMediumGanon::enterWallWaitFirst, &EnemyMediumGanon::executeWallWaitFirst, &EnemyMediumGanon::exitWallWaitFirst);
    mStateMachine.registerState(cState_WallWait2, "cState_WallWait2", &EnemyMediumGanon::enterWallWait2, &EnemyMediumGanon::executeWallWait2, &EnemyMediumGanon::exitWallWait2);
    mStateMachine.registerState(cState_WallWaitLast, "cState_WallWaitLast", &EnemyMediumGanon::enterWallWaitLast, &EnemyMediumGanon::executeWallWaitLast, &EnemyMediumGanon::exitWallWaitLast);
    mStateMachine.registerState(cState_WallSummons, "cState_WallSummons", &EnemyMediumGanon::enterWallSummons, &EnemyMediumGanon::executeWallSummons, &EnemyMediumGanon::exitWallSummons);
    mStateMachine.registerState(cState_WallAttack, "cState_WallAttack", &EnemyMediumGanon::enterWallAttack, &EnemyMediumGanon::executeWallAttack, &EnemyMediumGanon::exitWallAttack);
    mStateMachine.registerState(cState_WallJump, "cState_WallJump", &EnemyMediumGanon::enterWallJump, &EnemyMediumGanon::executeWallJump, &EnemyMediumGanon::exitWallJump);
    mStateMachine.registerState(cState_WallOut, "cState_WallOut", &EnemyMediumGanon::enterWallOut, &EnemyMediumGanon::executeWallOut, &EnemyMediumGanon::exitWallOut);
    mStateMachine.registerState(cState_WallOutLast, "cState_WallOutLast", &EnemyMediumGanon::enterWallOutLast, &EnemyMediumGanon::executeWallOutLast, &EnemyMediumGanon::exitWallOutLast);
    mStateMachine.registerState(cState_WallArrowEvent, "cState_WallArrowEvent", &EnemyMediumGanon::enterWallArrowEvent, &EnemyMediumGanon::executeWallArrowEvent, &EnemyMediumGanon::exitWallArrowEvent);
    mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemyMediumGanon::enterStun, &EnemyMediumGanon::executeStun, &EnemyMediumGanon::exitStun);
    mStateMachine.registerState(cState_StunLast, "cState_StunLast", &EnemyMediumGanon::enterStunLast, &EnemyMediumGanon::executeStunLast, &EnemyMediumGanon::exitStunLast);
    mStateMachine.registerState(cState_AttackMagic, "cState_AttackMagic", &EnemyMediumGanon::enterAttackMagic, &EnemyMediumGanon::executeAttackMagic, &EnemyMediumGanon::exitAttackMagic);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyMediumGanon::enterReaction, &EnemyMediumGanon::executeReaction, &EnemyMediumGanon::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyMediumGanon::enterDie, &EnemyMediumGanon::executeDie, NULL);
    if (mIsSecondBattle) {
        mStateMachine.change(cState_Appear2nd);
    } else {
        mStateMachine.change(cState_Appear1st);
    }

    createFlat();
    mEnemyFlags |= 0x68000;
    disablePush();
    mHitCallback = (EnemyBaseDelegate*)&mBodyHitDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mBodyFilterDelegate;
    setExtraSphere(&sMediumGanonExtraSphereOffset, 0, 2.2f);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    disableAttack();
    mAttackShape->mFlags |= 0x10000;
    mEnemyFlags |= 0x100000;
    ActorModel* model = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    model->mFlags |= 0x90000;
    mIceReaction = 5;
    setFreezeFrames(-1, -1);
    setPulseColor(getDefaultPulseColor());
    setPulseFrames(0, 0, 0);
    setFastPulseFrames(0, 0, 0);
    registerEventReceiver();
}

EnemyMediumGanon::~EnemyMediumGanon()
{

}

bool ObjFlatLightArrow::hit()
{
    s32 isHit;
    if ((u8)mStateMachine.mState != cState_Shot) {
        isHit = 0;
    } else {
        playSE(sead::SafeString("SE_LightArrow_DAMAGE"), NULL);
        sSoundMgr->stopSound(sead::SafeString("SE_LightArrow_REFLECT"), 3);
        mStateMachine.change(cState_Hit);
        isHit = 1;
    }
    return isHit;
}

bool ObjFlatLightArrow::startBalance()
{
    s32 isStarted;
    if ((u8)mStateMachine.mState != cState_Shot) {
        isStarted = 0;
    } else {
        mStateMachine.change(cState_Balance);
        isStarted = 1;
    }
    return isStarted;
}

bool ObjFlatLightArrow::reflect()
{
    s32 isReflected;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 3) {
        isReflected = 0;
    } else {
        if ((sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_LightArrow_DAMAGE")) ^ 1) != 0) playSE(sead::SafeString("SE_LightArrow_REFLECT"), NULL);
        mStateMachine.change(cState_Reflect);
        isReflected = 1;
    }
    return isReflected;
}

bool ObjFlatLightArrow::endEvent()
{
    mFlags &= ~2;
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
    return true;
}

void EnemyMediumGanonShake::start(sead::Vector3f* direction)
{
    sead::Vector3f shakeDirection;
    f32 x = direction->x;
    f32 y = direction->y;
    f32 z = direction->z;
    shakeDirection.z = z;
    shakeDirection.x = x;
    shakeDirection.y = y;
    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        shakeDirection.x = sPadMgr->mRandom.getF32() * 2.0f + -1.0f;
        shakeDirection.z = sPadMgr->mRandom.getF32() * 2.0f + -1.0f;
        shakeDirection.y = sPadMgr->mRandom.getF32() * 0.4f + -0.2f;
        shakeDirection.normalize();
    }
    mVelocity.setMulAdd(0.25f, shakeDirection, mVelocity);
    mAngle = 0;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
}

void EnemyMediumGanonShake::reset()
{
    mTimer.mDuration = 0;
    mTimer.mRate = 0.0f;
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngle = 0;
    mSpring.x = 0.0f;
    mSpring.y = 0.0f;
    mSpring.z = 0.0f;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
}

void EnemyMediumGanonShake::update()
{
    sead::Vector3f pull;
    f32 x;
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mSpring.x = 0.0f;
        mSpring.y = 0.0f;
        mSpring.z = 0.0f;
        mOffset.x = 0.0f;
        mOffset.y = 0.0f;
        mOffset.z = 0.0f;
        return;
    }
    mTimer.mTime = (s32)time + 1;
    pull.setSub(sead::Vector3f::zero, mSpring);
    mVelocity.setMulAdd(0.5f, pull, mVelocity);
    mVelocity.setMul(mVelocity, 0.7f);
    ((sead::Vector3f*)this)->setAdd(mSpring, mVelocity);
    f32 offsetX = mSpring.x;
    if (offsetX < -0.15f) {
        offsetX = -0.15f;
    } else if (offsetX > 0.15f) {
        offsetX = 0.15f;
    }
    mOffset.x = offsetX;
    f32 offsetY = mSpring.y;
    if (offsetY < -0.15f) {
        offsetY = -0.15f;
    } else if (offsetY > 0.15f) {
        offsetY = 0.15f;
    }
    mOffset.y = offsetY;
    f32 offsetZ = mSpring.z;
    if (offsetZ < -0.15f) {
        offsetZ = -0.15f;
    } else if (offsetZ > 0.15f) {
        offsetZ = 0.15f;
    }
    mOffset.z = offsetZ;
    rotateY(&mOffset, mAngle);
    mAngle = sMediumGanonShakeTurnSpeed + mAngle;
}

void spawnMediumGanonTrident(sead::Vector3f* position, s32* parentId)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonTrident);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mParentId = *parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjMediumGanonTrident::setAlpha(f32 alpha)
{
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 3) {
        mModel->mAlpha = alpha;
        mChecksContacts = alpha < 1.0f ? 0 : 1;
    }
}

void ObjMediumGanonTrident::checkSwordContact()
{
    if ((u8)mStateMachine.mState == cState_Hide) return;
    if (!mChecksContacts) return;
    checkHitInRoom(mShape, &mSwordDelegate, 0x1F00, &mFilterDelegate, NULL);
}

void EnemyMediumGanonJointCallback::update()
{
    sead::Vector3f target;
    PlayerMgr* playerMgr;
    f32 x;
    f32 y;
    s32 mode = mMode;
    if (mode == 0) {
        mTargetAngle = mode;
    } else if (mode == 1) {
        u32 time = mSwingTimer.mTime;
        u32 duration = mSwingTimer.mDuration;
        if (time < duration) mSwingTimer.mTime = (s32)time + 1;
        u32 time2 = mSwingTimer.mTime;
        f32* sinCos = &sSinCosTable[(time2 * 0x2222222 >> 0x18) * 4];
        mTargetAngle = toInt((*sinCos + sinCos[1] * ((f32)(u32)(time2 * 0x2222222 & 0xFFFFFF) * 5.9604645e-8f)) * (f32)sMediumGanonMaxLookAngle);
        if (time2 >= duration) mMode = 0;
    } else if (mode == 2) {
        s32 targetActorId = mTargetActorId;
        if (targetActorId != 0) {
            Actor* targetActor = sActorMgr->mTable.findById(targetActorId);
            if (targetActor) {
                target = targetActor->mPosition;
                goto L4B;
            }
        }
        playerMgr = sPlayerMgr;
        if (!playerMgr) {
            EnemyMediumGanon* owner = mOwner;
            x = owner->mPosition.x;
            y = owner->mPosition.y;
            target.z = owner->mPosition.z;
            target.x = x;
            target.y = y;
        } else {
            sead::Vector3f* playerPosition = playerMgr->mPlayerPosition;
            f32 x2 = playerPosition->x;
            f32 y2 = playerPosition->y;
            target.z = playerPosition->z;
            target.x = x2;
            target.y = y2;
        }
    L4B:;
        target.setSub(target, mOwner->mPosition);
        s32 angle = angleOf(target);
        mTargetAngle = angle - mOwner->mAngle;
        s32 maxAngle = sMediumGanonMaxLookAngle;
        clampAngle(&mTargetAngle, -maxAngle, maxAngle);
    }
    chaseRate(&mAngle, mTargetAngle, 0, sMediumGanonLookTurnSpeed, 0.05f);
    f32 headRate = mHeadRate;
    mHeadRate = headRate + (mTargetHeadRate - headRate) * 0.125f;
}

void EnemyMediumGanonJointCallback::setMode(s32 mode)
{
    if (mode != 0 && mode == 1) {
        mSwingTimer.mDuration = 0x78;
        mSwingTimer.mRate = 0.008333334f;
        mSwingTimer.mTime = 0;
    }
    mMode = mode;
}

// The sequences read from variable 5 how far the battle is.
void setMediumGanonBgm1st()
{
    nw::snd::SequenceSoundHandle::writeGlobalVariable(5, 0);
}

void setMediumGanonBgm2nd()
{
    nw::snd::SequenceSoundHandle::writeGlobalVariable(5, 1);
}

void CameraMgr::setVsGanonAddDistance(f32 distance)
{
    mCamera->setVsGanonAddDistance(distance);
}

void CameraMgr::setGanonPosition(sead::Vector3f* position)
{
    mCamera->setGanonPosition(position);
}

PulseColor* getDefaultPulseColor()
{
    return &sDefaultPulseColor;
}

bool EnemyMediumGanon::isInFront(sead::Vector3f* position, f32 range)
{
    sead::Vector3f direction;
    sead::Vector3f toPosition;
    f32 x;
    s32 result;
    toPosition.setSub(*position, mPosition);
    direction = toPosition;
    direction.normalize();
    s32 lookAngle = mAngle + mJointCallback.mAngle;
    f32* sinCos = &sSinCosTable[((u32)lookAngle >> 0x18) * 4];
    f32 lookX = *sinCos + sinCos[1] * ((f32)(u32)(lookAngle & 0xFFFFFF) * 5.9604645e-8f);
    f32 lookZ = sinCos[2] + sinCos[3] * ((f32)(u32)(lookAngle & 0xFFFFFF) * 5.9604645e-8f);
    if (isInHeight(position->y, 0.0f)) {
        f32 dx = toPosition.x;
        f32 dz = toPosition.z;
        if (range * range > dx * dx + dz * dz) {
            s32 frontAngle = sMediumGanonFrontAngle;
            f32* frontSinCos = &sSinCosTable[((u32)frontAngle >> 0x18) * 4];
            if (lookX * direction.x + 0.0f * direction.y + lookZ * direction.z > frontSinCos[2] + frontSinCos[3] * ((f32)(u32)(frontAngle & 0xFFFFFF) * 5.9604645e-8f)) {
                result = 1;
                return result;
            }
        }
    }
    result = 0;
    return result;
}

f32 EnemyMediumGanon::getFloatHeight()
{
    return mStartPosition.y + mFloatHeight;
}

void EnemyMediumGanon::getRushEffectPosition(sead::Vector3f* position, sead::Vector3f* normal, sead::Vector3f* direction)
{
    sead::Vector3f center;
    s32 wall;
    sead::Vector3f rayDirection;
    sead::Vector3f fromCenter;
    f32 x;
    s32 v;
    F3 q1;
    bool isFlatMirrored = mIsFlatMirrored;
    center = mWallRing.mCenter;
    center.y = mWallPosition.y;
    fromCenter.setSub(mWallPosition, center);
    f32 z = fromCenter.z;
    rayDirection.x = fromCenter.x;
    rayDirection.z = z;
    rayDirection.y = 0.0f;
    rayDirection.normalize();
    if (!mIsFlatMirrored) {
        rotateY(&rayDirection, sMediumGanonRushEffectAngle);
    } else {
        rotateY(&rayDirection, -sMediumGanonRushEffectAngle);
    }
    s32 rayAngle = angleOf(rayDirection);
    wall = 0;
    q1 = mWallRing.castRayFromCenter(rayAngle, &wall);
    f32 hitX = q1.v[0];
    f32 hitY = q1.v[1];
    f32 hitZ = q1.v[2];
    if (position) {
        position->x = hitX;
        position->y = hitY;
        position->z = hitZ;
        position->y = mWallPosition.y + 2.4f;
    }
    if (normal) {
        sead::Vector3f* wallNormal = mWallRing.getNormal(wall);
        normal->x = wallNormal->x;
        normal->y = wallNormal->y;
        normal->z = wallNormal->z;
    }
    if (direction) {
        sead::Vector3f* wallNormal2 = mWallRing.getNormal(wall);
        direction->x = wallNormal2->x;
        direction->y = wallNormal2->y;
        direction->z = wallNormal2->z;
        if (!isFlatMirrored) {
            rotateY(direction, (s32)(s32)0xC0000000);
            return;
        }
        rotateY(direction, 0x40000000);
    }
}

bool EnemyMediumGanon::getHandPosition(sead::Vector3f* out)
{
    s32 handJoint = mHandJoint;
    transformPoint(out, &mModel->mSkeletonState->mMatrices[handJoint], &sMediumGanonBallOffset);
    return true;
}

// Between two values by the life: the first with full life, the second with none.
s32 EnemyMediumGanon::lerpByLife(s32 full, s32 empty)
{
    f32 lostRate = 1.0f - getLifeRate();
    return toInt((1.0f - lostRate) * (f32)full + lostRate * (f32)empty);
}

bool isMediumGanonFireObj(void* arg, Actor* actor)
{
    s32 actorId = actor->getActorId();
    return actorId == cActorId_ObjMediumGanonFireObj ? 1 : 0;
}

bool EnemyMediumGanon::isSummonedSoldier(void* arg, ActorBase* actor)
{
    EnemySoldierType* soldier = sead::DynamicCast<EnemySoldierType>(actor);
    return soldier ? 1 : 0;
}

MediumGanonSummon* MediumGanonSummonArray::add(s32 wallOffset, u16 kind)
{
    MediumGanonSummon* summon;
    if (mNum >= mNumMax) {
        summon = NULL;
    } else {
        summon = mFree;
        if (summon) {
            mFree = (MediumGanonSummon*)summon->mWallOffset;
            summon->mWallOffset = wallOffset;
            summon->mKind = kind;
        }
        s32 num = mNum;
        if (num < mNumMax) {
            mPtrs[num] = summon;
            mNum++;
        }
    }
    return summon;
}
