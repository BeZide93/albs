#include "Actor/Player/PlayerStateDamage.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerDamageArg.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Material.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Angle.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "Types.hpp"

void PlayerObject::setPartsShown(bool isShown)
{
    s32 v = 1;
    mParts[0]->mIsShown = isShown;
    do {
        s32 v2 = (s32)((u8*)this + v * 4);
        v += 2;
        field<u8>(field<s32>(v2, 0x630), 0x18) = isShown;
        field<u8>(field<s32>(v2, 0x634), 0x18) = isShown;
    } while (v < 0x19);
}

void PlayerModel::setTransform(sead::Matrix34f* matrix, sead::Vector3f* scale)
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, matrix);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = scale->x;
    model2->mScale.y = scale->y;
    model2->mScale.z = scale->z;
}

void PlayerKnockDown::start(bool isFromBehind, f32 speed)
{
    mIsFromBehind = isFromBehind;
    mHasLanded = false;
    mTurnRate = 0.0f;
    sead::Vector3f* velocity = mVelocity;
    s32* angle = mAngle;
    if (!isFromBehind) speed = -speed;
    moveByAngle(velocity, *angle, speed);
    sead::Vector3f* velocity2 = mVelocity;
    f32 y = velocity2->y;
    if (!(y > 0.0f)) y = 0.0f;
    velocity2->y = y;
    mVelocity->y = y + 0.25f;
    mModel->mAngleX = 0;
}

bool PlayerKnockDown::update()
{
    s32 b28;
    s32 b24;
    PlayerModel* model = mModel;
    f32 frame2 = model->mLowerAnim.getFrame();
    model->mTiltRate = frame2 <= 55.0f ? 0.0f : 1.0f;
    if (!mHasLanded) {
        PlayerModel* model2 = mModel;
        s32 angleX = model2->mAngleX;
        if (mVelocity->y > 0.0f) {
            model2->mAngleX = mIsFromBehind ? angleX + 0x16C16C0 : angleX + (s32)(s32)0xFE93E940;
            return true;
        }
        bool v = mPlayer->isDead();
        if (v) {
            mVelocity->y = 0.0f;
            return false;
        }
        PlayerMover* mover = mMover;
        u8 flags = mover->mGround.mFlags;
        if ((flags & 1) == 0) {
            if ((flags & 8) != 0) {
                if ((mover->mGround.mCodes & 128) == 0) goto L40;
            } else {
                if (!mover->mCountsAsOnGround) {
                    f32 floorHeight = sMapMgr->getGroundHeightAt(mPosition, -1);
                    bool isFromBehind = mIsFromBehind;
                    f32 height = mPosition->y - floorHeight;
                    f32 turnRate = mTurnRate;
                    s32 goalAngle = (s32)(isFromBehind ? (void*)0x40000000 : (void*)(s32)0xC0000000);
                    if (turnRate == 0.0f) {
                        if (!(height > 0.0f)) {
                            mModel->mAngleX = goalAngle;
                            return true;
                        }
                        s32 v3 = isFromBehind ? angleX + 0x16C16C0 : angleX + (s32)(s32)0xFE93E940;
                        mModel->mAngleX = v3;
                        mTurnRate = (f32)(v3 - goalAngle) / height;
                        return true;
                    }
                    b28 = angleX - goalAngle;
                    s32 v4 = toInt((f32)goalAngle + height * turnRate);
                    s32 v5 = absAngle(&b28);
                    b24 = v4 - goalAngle;
                    s32 v6 = absAngle(&b24);
                    if ((u32)v5 <= (u32)v6) return true;
                    mModel->mAngleX = v4;
                    return true;
                }
                if ((mover->mGround.mCodes & 128) == 0) goto L40;
            }
        } else if ((mover->mGround.mCodes & 128) == 0) {
            goto L40;
        }
        if (mover->mGround.mMaterial == cMaterial_Water) return false;
    L40:;
        s32 anim = mIsFromBehind ? 0x41 : 64;
        mModel->mAngleX = 0;
        PlayerModel* model3 = mModel;
        model3->mUpperAnim.play((PlayerAnimId)anim, true, false, 6);
        model3->mLowerAnim.play((PlayerAnimId)anim, true, false, 6);
        mHasLanded = true;
        return true;
    }
    bool v12 = mModel->mUpperAnim.isFinished();
    if (!v12) return true;
    return false;
}

void PlayerKnockDown::initialize(PlayerObject* player, PlayerMover* mover)
{
    mPlayer = player;
    mMover = mover;
    PlayerModel* model = player->mModel;
    mAngle = &player->mAngle;
    mPosition = &player->mPosition;
    mVelocity = &player->mVelocity;
    mModel = model;
    mHasLanded = false;
    mIsFromBehind = false;
    mTurnRate = 0.0f;
}

void PlayerKnockDown::finish()
{
    mModel->mAngleX = 0;
}

// The nearest of the eight directions.
static s32 roundToDirection(s32 angle)
{
    return (u32)(angle + degToAngle(22.5f)) >> 29 << 29;
}

void PlayerStateDamage::enter(PlayerStateChange* change)
{
    const PlayerDamageArg* arg = (const PlayerDamageArg*)change->mArg;

    mPlayer->throwCarried((sead::Vector3f*)&sead::Vector3f::zero, 0);
    mStateMgr->stopBlinking();
    mModel->stopGlow();
    mModel->setFace(2);
    mVelocity->x = 0.0f;
    mVelocity->z = 0.0f;
    mStartHeight = mPosition->y;
    mIsBlinkOff = arg->mIsBlinkOff;
    mIsHarmless = arg->mIsHarmless;
    f32 speed = arg->mSpeed;
    f32 upSpeed = 0.0f;
    mIsFromTornade = false;
    mBounceFrames = 0;
    if (change->mPrevGroup == cPlayerStateGroup_Tornade && change->mPrevState != cPlayerState_TornadeWinded) {
        speed = 0.0f;
        upSpeed = 0.3f;
        mIsFromTornade = true;
    }
    mTargetAngle = *mAngle;

    switch (change->mState) {
    case cPlayerState_DamageNormalF:
    case cPlayerState_DamageMiddleF:
    case cPlayerState_DamageSwimF:
    case cPlayerState_DamageFireF:
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, -speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageNormalB:
    case cPlayerState_DamageMiddleB:
    case cPlayerState_DamageSwimB:
    case cPlayerState_DamageFireB:
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageBigF:
        mTargetAngle = arg->mAngle;
        mKnockDown.start(false, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageBigB:
        mTargetAngle = arg->mAngle;
        *mAngle = roundToDirection(*mAngle);
        mKnockDown.start(true, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageFall:
        sLightMgr->mIsJumpingToPlayer = true;
        mModel->setFace(1);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        func_004EB77C(sSoundMgr);
        sSoundMgr->playSystemSE("SE_PV_FALL", NULL);
        sSoundMgr->playSystemSE("SE_PL_FALL_VALLEY", NULL);
        break;
    case cPlayerState_DamageDrown:
        mModel->setFace(5);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_DROWN", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_DROWN", NULL);
        break;
    case cPlayerState_DamageSandDrown:
        mModel->setFace(5);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        mVelocity->y = 0.0f;
        mPlayer->setSilhouetteEnabled(false);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_DROWN_SAND", NULL);
        sSoundMgr->playSystemSE("SE_PL_DROWN_SAND", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_DROWN_SAND", NULL);
        break;
    case cPlayerState_DamageLavaFall:
        sLightMgr->mIsJumpingToPlayer = true;
        mModel->setFace(5);
        unk97 = 0;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        mLavaFrames = 0;
        mCameraOffset = mPosition->z - sCameraMgr->mCamera->mAt.z;
        mCameraSpring.mValue = 0.0f;
        mCameraSpring.mVelocity = 0.0f;
        if (sCameraMgr->mCamera->mPosition.y - mPosition->y < 20.0f) mIsLavaJumpLow = true;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_LAVA", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FIRE", NULL);
        break;
    case cPlayerState_DamageBiriBiri:
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_ELEC", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE_ELEC", NULL);
        break;
    case cPlayerState_DamagePiyori:
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_FAINT", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FAINT", NULL);
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, -speed);
        if (!mIsHarmless) mModel->startGlow();
        break;
    case cPlayerState_DamageBoyoyon:
        mTargetAngle = arg->mAngle;
        *mAngle = roundToDirection(*mAngle);
        mBounceFrames = 0;
        makeVector(&mBounceVelocity, mTargetAngle, speed * -1.5f);
        mVelocity->y += upSpeed;
        mCanFlutter = arg->mCanFlutter;
        if (!mIsHarmless) {
            sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        }
        break;
    case cPlayerState_DamageFirePillar:
        mVelocity->y = 0.67f;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_FIRE", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FIRE", NULL);
        break;
    case cPlayerState_DamageHammer:
        mVelocity->y = 0.55f;
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        break;
    case cPlayerState_DamageTornade:
        mVelocity->y = 0.675f;
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mModel->setFace(4);
        sSoundMgr->playSystemSE("SE_PL_TORNADE_DRIVE_UP", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageTornadeWait:
        mModel->setFace(2);
        break;
    case cPlayerState_DamageBoomerangPull:
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mPullingActorId = arg->mActorId;
        mModel->setFace(1);
        break;
    case cPlayerState_DamageIce:
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_ICE", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_ICE", NULL);
        break;
    case cPlayerState_DamageGrab:
        sSoundMgr->playRandomVoice("SE_PV_GRABED", NULL);
        break;
    case cPlayerState_DamageGrabLikeLike:
        sSoundMgr->playRandomVoice("SE_PV_GRABED", NULL);
        mLikeLikeDamage = arg->mLikeLikeDamage;
        break;
    case cPlayerState_DamageBelchLikeLike:
        mVelocity->y += 0.65f;
        sCameraMgr->shake(4);
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_BELCH", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_BELCH", NULL);
        mPlayer->addLife(mPlayer->getDamage(-mLikeLikeDamage), 1);
        break;
    case cPlayerState_DamageChewUpLikeLike:
        *mAngle = 0;
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_CHEW_UP", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_CHEW_UP", NULL);
        break;
    case cPlayerState_DamageShield:
        moveByAngle(mVelocity, arg->mAngle, -speed);
        mVelocity->y += upSpeed;
        mTargetAngle = roundToDirection(*mAngle);
        mPlayer->onShieldGuard();
        mModel->setFace(0);
        mWasShieldDamage = change->mPrevState == cPlayerState_DamageShield;
        break;
    case cPlayerState_DamageSceneChange:
        mIsReturnWanted = false;
        mIsStageChanging = false;
        break;
    }

    if (mPlayer->isDead()) {
        switch (change->mState) {
        case cPlayerState_DamageFall:
        case cPlayerState_DamageDrown:
        case cPlayerState_DamageSandDrown:
        case cPlayerState_DamageLavaFall:
        case cPlayerState_DamageFirePillar:
        case cPlayerState_DamageTornade:
        case cPlayerState_DamageBelchLikeLike:
            break;
        default:
            mVelocity->y = 0.0f;
            break;
        }
    }
}

void PlayerStateDamage::onModelUpdate()
{
    sead::Vector3f scale2;
    sead::Vector3f scale;
    f32 x;
    if ((u16)mStateMgr->mState == 0x22 && mHasGrabMatrix) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        mPlayer->mModel->setTransform(&mGrabMatrix, &scale);
    }
    s16 state = mStateMgr->mState;
    if ((state == 0x23 || state == 0x26) && mHasLikeLikeMatrix) {
        scale2.x = 1.0f;
        scale2.y = 1.0f;
        scale2.z = 1.0f;
        mPlayer->mModel->setTransform(&mGrabMatrix, &scale2);
    }
}

void PlayerStateDamage::requestStageChange()
{
    if ((u16)mStateMgr->mState == 0x22 && !mIsStageChanging) mIsStageChangeWanted = true;
}

void PlayerStateDamage::onEventCalc(Event* event)
{
    s32 location[3];
    bool v;
    if (mIsStageChangeWanted) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2->mLocation.mCourse == cCourse_DungeonGanon) {
            ((StageLocation*)location)->mEntrance = 0x1A;
            ((StageLocation*)location)->mCourse = cCourse_DungeonGanon;
            ((StageLocation*)location)->mStage = 0;
            ((StageLocation*)location)->mHasEntrance = true;
            v = sStageMgr2->requestChange(((StageLocation*)location), cFaderKind_Wipe, false);
        } else {
            v = sStageMgr2->requestCourseStart(cFaderKind_Wipe);
        }
        mIsStageChanging = v;
        mIsStageChangeWanted = false;
    }
    if (mIsReturnWanted && !mIsStageChanging && sStageMgr->requestChange(&mMover->mSafePoint.mLocation, cFaderKind_SimpleBlack, false)) {
        mIsStageChanging = true;
        mIsReturnWanted = false;
    }
}

void PlayerStateDamage::setGrabMatrix(sead::Matrix34f* matrix)
{
    copyMatrix(&mGrabMatrix, matrix);
    mHasGrabMatrix = true;
    mModel->mTiltRate = 1.0f;
}

void PlayerStateDamage::setLikeLikeMatrix(sead::Matrix34f* matrix, bool struggles)
{
    PlayerModel* model;
    s32 v3;
    s32 v4;
    copyMatrix(&mGrabMatrix, matrix);
    mHasLikeLikeMatrix = true;
    if ((u16)mStateMgr->mState != 0x26) {
        if (struggles) {
            mStruggleFrames = 0xA;
        } else if (mStruggleFrames < 0) {
            model = mModel;
            model->mUpperAnim.play(cPlayerAnim_LLhold, true, true, 6);
            v3 = 6;
            v4 = 0x49;
            goto L27;
        }
        model = mModel;
        model->mUpperAnim.play(cPlayerAnim_LLstruggle, true, true, 6);
        v3 = 6;
        v4 = 0x4A;
    L27:;
        model->mLowerAnim.play((PlayerAnimId)v4, true, true, v3);
    }
}

void PlayerStateDamage::execute(PlayerStateId state, bool isInEvent)
{
    s32 color4u8[1];
    sead::Vector3f vector;
    s32 effect[2];
    bool v95;
    s32* p14;
    bool v98;
    bool v100;
    bool v102;
    bool v13;
    PlayerMover* mover6;
    PlayerCameraTarget* cameraTarget2;
    s32 holdFrames2;
    bool v104;
    Event* current;
    GameOverEvent* gameOverEvent;
    bool v107;
    EventMgr* sEventMgr2;
    GameOverEvent* gameOverEvent2;
    Event* current2;
    bool v15;
    bool v17;
    bool v19;
    bool v21;
    PlayerMover* mover;
    PlayerCameraTarget* cameraTarget;
    s32 holdFrames;
    s32 stateTimer;
    sead::Vector3f* velocity2;
    PlayerMover* mover3;
    StageMgr* sStageMgr2;
    sead::Vector3f* velocity4;
    StageMgr* sStageMgr3;
    PlayerMover* mover4;
    sead::Vector3f* velocity5;
    f32 shadowScale;
    PlayerObject* player;
    sead::Vector3f* velocity6;
    f32 lavaScale;
    sead::Vector3f* velocity8;
    f32 y;
    s32 lavaFrames;
    sead::Vector3f* velocity9;
    bool v;
    f32 x;
    bool v45;
    bool v47;
    bool v48;
    bool v4;
    bool v49;
    bool v51;
    bool v52;
    bool v53;
    bool v6;
    bool v59;
    s32* angle;
    s32 v103;
    Actor* actor;
    ObjBoomerangBase* objBoomerangBase;
    f32 y2;
    f32 z;
    bool v66;
    PlayerMover* mover5;
    bool v7;
    bool v68;
    bool v69;
    bool v72;
    bool v74;
    bool v10;
    bool v75;
    bool v91;
    sead::Vector3f* velocity13;
    bool v12;
    s32 struggleFrames;
    f32 belchScale;
    bool v93;
    mMover->mIsRadiusSmall = mIsFromTornade;
    switch (state - 0xB) {
    case 0: case 1:
        v = checkFall();
        if (v) goto L474;
        approach(mAngle, mTargetAngle, 0.125f);
        v4 = mModel->mLowerAnim.isFinished();
        if (!v4) goto L4D;
        v6 = mPlayer->isDead();
        if (v6) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 2: case 3:
        v7 = checkFall();
        if (v7) goto L474;
        approach(mAngle, mTargetAngle, 0.125f);
        v10 = mModel->mLowerAnim.isFinished();
        if (!v10) goto L4D;
        v12 = mPlayer->isDead();
        if (v12) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 4: case 5:
        v13 = checkFall();
        if (v13) {
            mModel->mAngleX = 0;
            goto L474;
        }
        mMover->mIgnoresMaterial = true;
        v15 = mPlayer->isDead();
        if (v15) {
            sead::Vector3f* velocity = mVelocity;
            if (0.0f > velocity->y) velocity->y = 0.0f;
        }
        approach(mAngle, mTargetAngle, 0.125f);
        v17 = mKnockDown.update();
        if (v17) {
            mMover->mGripRate = 0.25f;
            PlayerMover* mover2 = mMover;
            f32 startHeight = mStartHeight;
            mover2->mHasExtraCheck = true;
            mover2->mExtraCheckHeight = startHeight;
            mover2->mExtraCheckScale = 1.25f;
            goto L474;
        }
        v19 = checkFall();
        if (v19) goto L474;
        v21 = mPlayer->isDead();
        if (!v21) {
            changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
        } else {
            changeState(cPlayerState_DieBefore);
        }
        mover = mMover;
        mover->mHasExtraCheck = false;
        mover->mExtraCheckHeight = 0.0f;
        mover->mExtraCheckScale = 1.0f;
        goto L474;
    case 6:
        cameraTarget = mPlayer->mCameraTarget;
        holdFrames = cameraTarget->mHoldFrames;
        if ((u32)holdFrames <= 1) holdFrames = 1;
        cameraTarget->mHoldFrames = holdFrames;
        approach(mAngle, 0, 0.05f);
        velocity2 = mVelocity;
        velocity2->y += 0.02f;
        sLightMgr->mIsJumpingToPlayer = true;
        stateTimer = mStateMgr->mStateTimer;
        if ((u32)stateTimer < 0x78) {
            if (stateTimer != 0x3C) goto L474;
            xlink::UserInstanceELink* effects = mPlayer->mEventPlayer.mEffects;
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Valley");
            mPlayer->mIsVisible = false;
            goto L474;
        }
        mover3 = mMover;
        sStageMgr2 = sStageMgr;
        if (mover3->mSafePoint.mLocation.mCourse != sStageMgr2->mLocation.mCourse || mover3->mSafePoint.mLocation.mStage != sStageMgr2->mLocation.mStage) {
            changeState(cPlayerState_DamageSceneChange);
        } else {
            sead::Vector3f* velocity3 = mVelocity;
            velocity3->x = 0.0f;
            velocity3->y = 0.0f;
            velocity3->z = 0.0f;
            if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->fillUpMagic();
            changeState(cPlayerState_Wait);
            mPlayer->returnToSafePoint(*mAngle);
            mPlayer->mIsVisible = true;
        }
        func_004EB8A8(sSoundMgr);
        goto L474;
    case 7:
        velocity4 = mVelocity;
        velocity4->x = 0.0f;
        velocity4->y = 0.0f;
        velocity4->z = 0.0f;
        approach(mAngle, 0, 0.1f);
        if ((u32)mStateMgr->mStateTimer < 0x3C) goto L474;
        sStageMgr3 = sStageMgr;
        mover4 = mMover;
        if (mover4->mSafePoint.mLocation.mCourse != sStageMgr3->mLocation.mCourse || mover4->mSafePoint.mLocation.mStage != sStageMgr3->mLocation.mStage) {
            changeState(cPlayerState_DamageSceneChange);
            goto L474;
        }
        velocity5 = mVelocity;
        velocity5->x = 0.0f;
        velocity5->y = 0.0f;
        velocity5->z = 0.0f;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->fillUpMagic();
        break;
    case 8:
        approach(mAngle, 0, 0.125f);
        mVelocity->y = 0.0f;
        shadowScale = 1.0f + (f32)(u32)mStateMgr->mStateTimer * -0.01f;
        player = mPlayer;
        if (shadowScale < 0.01f) shadowScale = 0.01f;
        player->mShadowScale = shadowScale;
        if ((u32)mStateMgr->mStateTimer < 0x5A) goto L474;
        velocity6 = mVelocity;
        velocity6->x = 0.0f;
        velocity6->y = 0.0f;
        velocity6->z = 0.0f;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->fillUpMagic();
        mModel->mScaleRate = 1.0f;
        mPlayer->setSilhouetteEnabled(true);
        mPlayer->mShadowScale = 1.0f;
        break;
    case 9:
        sLightMgr->mIsJumpingToPlayer = true;
        approach(mAngle, 0, 0.125f);
        mModel->mTiltRate = 0.0f;
        lavaScale = 0.25f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        if (lavaScale < 1.0f) lavaScale = 1.0f;
        mModel->mScaleRate = lavaScale;
        mCameraSpring.update(mCameraOffset, 0.1f, 0.5f);
        if ((u32)mStateMgr->mStateTimer <= 3) {
            sead::Vector3f* velocity7 = mVelocity;
            velocity7->y = velocity7->y + (!mIsLavaJumpLow ? 0.275f : 0.1375f);
        }
        velocity8 = mVelocity;
        y = velocity8->y;
        if (y < 0.0f) {
            velocity8->y = y * 0.1f;
            mLavaFrames++;
        }
        lavaFrames = mLavaFrames;
        if (lavaFrames > 0) mLavaFrames = lavaFrames + 1;
        if (mLavaFrames < 0x4B) goto L474;
        velocity9 = mVelocity;
        velocity9->x = 0.0f;
        velocity9->y = 0.0f;
        velocity9->z = 0.0f;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->fillUpMagic();
        mModel->mScaleRate = 1.0f;
        mModel->resetTilt();
        mStateMgr->mHasFallenIntoLava = true;
        break;
    case 10:
        v45 = checkFall();
        if (v45) goto L474;
        v47 = mPlayer->isDead();
        if (v47) {
            sead::Vector3f* velocity10 = mVelocity;
            velocity10->x = 0.0f;
            velocity10->y = 0.0f;
            velocity10->z = 0.0f;
        }
        if ((u32)mStateMgr->mStateTimer < 0x3C) goto L4D;
        v48 = mPlayer->isDead();
        if (v48) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 11:
        v49 = checkFall();
        if (v49) goto L474;
        v51 = mPlayer->isDead();
        if (v51) {
            sead::Vector3f* velocity11 = mVelocity;
            velocity11->x = 0.0f;
            velocity11->y = 0.0f;
            velocity11->z = 0.0f;
        }
        if ((u32)mStateMgr->mStateTimer < 0x5A) goto L4D;
        mIsHarmless = false;
        v52 = mPlayer->isDead();
        if (v52) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 12:
        v53 = checkFall();
        if (v53) goto L474;
        approach(mAngle, mTargetAngle, 0.125f);
        if (mBounceFrames < 0xF) {
            sead::Vector3f* velocity12 = mVelocity;
            velocity12->setAdd(*velocity12, mBounceVelocity);
            mBounceVelocity.x = 0.0f;
            mBounceVelocity.y = 0.0f;
            mBounceVelocity.z = 0.0f;
            mMover->mGripRate = 0.1f;
        } else {
            bool v56 = mPlayer->isDead();
            if (v56) goto L38E;
            bool v57 = mMover->isOnGround();
            if (v57) {
                if (!(mInput->mStickPower > 0.0f)) goto L47;
                goto L45;
            }
            if (mCanFlutter) {
                f32 x83 = mStartHeight - mPosition->y;
                if (!(x83 > 0.0f)) x83 = -x83;
                if (x83 < 0.1f) {
                    changeState(cPlayerState_Flutter);
                    goto L474;
                }
            }
        }
        mBounceFrames++;
        goto L474;
    case 13:
        v59 = checkFall();
        if (v59) goto L474;
        approach(mAngle, 0, 0.075f);
        mModel->mScaleRate = 0.25f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        if (!(mVelocity->y <= 0.0f) || !mMover->isOnGround()) goto L474;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 14:
        mModel->mScaleRate = 0.25f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        if (!(mVelocity->y <= 0.0f) || !mMover->isOnGround()) goto L474;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 15:
        angle = mAngle;
        *angle = sDamageTornadeTurnStep + *angle;
        mModel->mScaleRate = 0.25f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        if (!(mVelocity->y <= 0.0f) || !mMover->isOnGround()) goto L474;
        changeState(cPlayerState_DamageTornadeWait);
        goto L474;
    case 16:
        approach(mAngle, 0, 0.15f);
        if (mStateMgr->mStateTimer != 0x28) goto L474;
        mIsHarmless = true;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 17:
        actor = sActorMgr->mTable.findById(mPullingActorId);
        objBoomerangBase = sead::DynamicCast<ObjBoomerangBase>(actor);
        if (!objBoomerangBase) {
            changeState(cPlayerState_DamagePiyori);
            goto L474;
        }
        y2 = objBoomerangBase->mPosition.y;
        z = objBoomerangBase->mPosition.z;
        vector.x = objBoomerangBase->mPosition.x;
        vector.y = y2;
        vector.z = z;
        vector.y = mPosition->y;
        chaseRate(mPosition, vector, 0.5f, 0.1f, 3.40282347e38f);
        goto L474;
    case 18: case 19:
        approach(mAngle, mTargetAngle, 0.15f);
        v66 = mModel->mLowerAnim.isFinished();
        if (!v66) goto L4D;
        mover5 = mMover;
        if ((mover5->mGround.mCodes & 128) == 0 || mover5->mGround.mMaterial != cMaterial_Water) {
            if (!(mInput->mStickPower > 0.0f)) goto L47;
            goto L45;
        }
        v68 = mPlayer->hasFlippers();
        if (!v68) {
            changeState(cPlayerState_DamageDrown);
            goto L474;
        }
        changeState(cPlayerState_SwimWait);
        goto L474;
    case 20: case 21:
        v69 = checkFall();
        if (v69) goto L474;
        mMover->mIgnoresMaterial = true;
        approach(mAngle, mTargetAngle, 0.125f);
        v72 = mModel->mLowerAnim.isFinished();
        if (!v72) goto L4D;
        v74 = mPlayer->isDead();
        if (v74) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 22:
        v75 = checkFall();
        if (v75) goto L474;
        mPlayer->setGlowEnabled(true);
        ((sead::Color4u8*)color4u8)->r = 128;
        ((sead::Color4u8*)color4u8)->g = 64;
        ((sead::Color4u8*)color4u8)->b = 128;
        ((sead::Color4u8*)color4u8)->a = 0xFF;
        mPlayer->setColor(0, ((sead::Color4u8*)color4u8));
        ((sead::Color4u8*)color4u8)->r = 0x93;
        ((sead::Color4u8*)color4u8)->g = 0xCC;
        ((sead::Color4u8*)color4u8)->b = 0xFF;
        ((sead::Color4u8*)color4u8)->a = 0xFF;
        mPlayer->setColor(1, ((sead::Color4u8*)color4u8));
        mPlayer->setPartsShown(true);
        if ((u32)mStateMgr->mStateTimer < 0x3C) goto L474;
        mPlayer->restoreColor(0);
        mPlayer->restoreColor(1);
        mPlayer->setGlowEnabled(false);
        mPlayer->setPartsShown(false);
        sSoundMgr->playRandomVoice("SE_PV_RECOVER_ICE", NULL);
        v91 = mPlayer->isDead();
        if (v91) goto L38E;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 23:
        velocity13 = mVelocity;
        velocity13->x = 0.0f;
        velocity13->y = 0.0f;
        velocity13->z = 0.0f;
        goto L474;
    case 24:
        struggleFrames = mStruggleFrames;
        if (struggleFrames < 0) goto L400;
        mStruggleFrames = struggleFrames - 1;
        goto L400;
    case 25:
        approach(mAngle, 0, 0.05f);
        belchScale = 0.5f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
        if (belchScale < 1.0f) belchScale = 1.0f;
        mModel->mScaleRate = belchScale;
        mModel->mTiltRate = 0.75f;
        if ((u32)mStateMgr->mStateTimer <= 5 || !mMover->isOnGround()) goto L474;
        mModel->mTiltRate = 0.0f;
        mModel->mScaleRate = 1.0f;
        changeState(cPlayerState_DamageBelchLikeLikeUp);
        goto L474;
    case 26:
        v93 = mModel->mUpperAnim.isFinished();
        if (!v93) goto L474;
        mModel->mTiltRate = 1.0f;
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 27:
        v95 = mModel->mUpperAnim.isFinished();
        if (!v95) goto L400;
        mModel->mTiltRate = 1.0f;
        p14 = changeState(cPlayerState_DamageGrabLikeLike);
        if (!p14) goto L474;
        p14[4] = mLikeLikeDamage;
        goto L474;
    case 28:
        approach(mAngle, mTargetAngle, 0.2f);
        v98 = checkFall();
        if (v98) goto L474;
        if (mWasShieldDamage) {
            PlayerInput* input = mInput;
            if (input->mStickPower > 0.0f && !input->isShieldHeld()) {
                changeState(cPlayerState_Move);
                goto L474;
            }
        }
        v100 = mModel->mUpperAnim.isFinished();
        if (!v100) {
            mover6 = mMover;
            if ((mover6->mGround.mCodes & 2) == 0 || mover6->mGround.mMaterial != cMaterial_Ice) goto L440;
            mover6->mSlipperyGripRate = 5.0f;
            goto L474;
        }
        v102 = mInput->isShieldHeld();
        if (v102) {
            changeState(cPlayerState_ShieldWait);
            goto L474;
        }
        if (!(mInput->mStickPower > 0.0f)) goto L47;
        goto L45;
    case 29:
        mIsReturnWanted = true;
        cameraTarget2 = mPlayer->mCameraTarget;
        holdFrames2 = cameraTarget2->mHoldFrames;
        if ((u32)holdFrames2 <= 1) holdFrames2 = 1;
        cameraTarget2->mHoldFrames = holdFrames2;
        mPlayer->mIsVisible = false;
        v104 = mMover->isOnGround();
        if (v104) goto L474;
        current = sEventMgr->mCurrent;
        gameOverEvent = mStateMgr->mGameOverEvent;
        if (!current || current != gameOverEvent) goto L474;
        gameOverEvent->requestEnd(0);
        goto L474;
    case 30:
        v107 = mMover->isOnGround();
        if (v107) goto L474;
        sEventMgr2 = sEventMgr;
        gameOverEvent2 = mStateMgr->mGameOverEvent;
        current2 = sEventMgr2->mCurrent;
        if (!current2 || current2 != gameOverEvent2) goto L474;
        sEventMgr2->endAndStartNext(gameOverEvent2);
        goto L474;
    default:
        goto L474;
    }
    changeState(cPlayerState_Wait);
    mPlayer->returnToSafePoint(*mAngle);
    goto L474;
L4D:;
    mover6 = mMover;
    goto L440;
L38E:;
    changeState(cPlayerState_DieBefore);
    goto L474;
L400:;
    mModel->mTiltRate = 0.0f;
    goto L474;
L440:;
    mover6->mGripRate = 0.25f;
    goto L474;
L47:;
    v103 = 0;
    goto L48;
L45:;
    v103 = 1;
L48:;
    changeState((PlayerStateId)v103);
L474:;
    bool v111 = mPlayer->isDead();
    if (v111 && state != cPlayerState_DamageFirePillar) {
        if (state > cPlayerState_DamageFirePillar) {
            if (state == cPlayerState_DamageTornade || state == cPlayerState_DamageBelchLikeLike || state == cPlayerState_DamageLayerChange) return;
        } else if (state == cPlayerState_DamageFall || state == cPlayerState_DamageDrown || state == cPlayerState_DamageSandDrown || state == cPlayerState_DamageLavaFall) {
            return;
        }
        mVelocity->y = 0.0f;
    }
}

PlayerStateDamage::PlayerStateDamage(PlayerStateArg* arg)
    : PlayerState(arg)
{
    f32 y;
    f32 x;
    mKnockDown.initialize(mPlayer, mMover);
    mBounceFrames = 0;
    mIsBlinkOff = false;
    mWasShieldDamage = false;
    mCanFlutter = false;
    unk97 = 0;
    mIsHarmless = false;
    mIsLavaJumpLow = false;
    mIsReturnWanted = false;
    mIsFromTornade = false;
    mPullingActorId = 0;
    mIsStageChangeWanted = false;
    mIsStageChanging = false;
    mHasGrabMatrix = false;
    mHasLikeLikeMatrix = false;
    mBounceVelocity.x = 0.0f;
    mBounceVelocity.y = 0.0f;
    mBounceVelocity.z = 0.0f;
    mStruggleFrames = -1;
    y = mPosition->y;
    mLikeLikeDamage = 0;
    mStartHeight = y;
    mLavaFrames = 0;
    mCameraOffset = 0.0f;
    mCameraSpring.reset(0.0f);
}

PlayerStateDamage::~PlayerStateDamage()
{
    if (!mStateMgr->mIsDestroying) {
        mPlayer->restoreColor(0);
        mPlayer->restoreColor(1);
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->setGlowEnabled(false);
        mPlayer->setPartsShown(false);
        if ((u16)mStateMgr->mState == 0x21) mModel->startGlow();
        if ((u16)mStateMgr->mState == 0x22) mModel->mScaleRate = 1.0f;
    }
    if (!mIsBlinkOff && mBounceFrames == 0 && !mIsHarmless) {
        PlayerStateMgr* stateMgr = mStateMgr;
        stateMgr->startBlinking((u16)stateMgr->mState != 0x21 ? 0 : 0x14);
    }
    mModel->mTiltRate = 1.0f;
    PlayerMover* mover = mMover;
    mover->mHasExtraCheck = false;
    mover->mExtraCheckHeight = 0.0f;
    mover->mExtraCheckScale = 1.0f;
    mPlayer->mIsVisible = true;
    mKnockDown.finish();
}

bool EventMgr::endAndStartNext(Event* event)
{
    s32 v2;
    if (cancel(event)) {
        v2 = 1;
    } else {
        Event* current = mCurrent;
        if (current != event) {
            v2 = 0;
        } else {
            current->end();
            mCurrent = NULL;
            startNext();
            v2 = 1;
        }
    }
    return v2;
}

void func_004EB77C(SoundMgr* a0)
{
    a0->m3DMgr->unkA1 = 0;
}

void func_004EB8A8(SoundMgr* a0)
{
    a0->m3DMgr->unkA1 = 1;
}

bool StageMgr::requestCourseStart(FaderKind fader)
{
    sMapMgr->clearRemoved();
    return requestChange(&mCourseStart, fader, false);
}

s32 PlayerStateDamage::getCameraTarget(sead::Vector3f* outPosition)
{
    f32 x;
    f32 y;
    f32 z;
    PlayerStateMgr* stateMgr = mStateMgr;
    s16 state = stateMgr->mState;
    if (mIsFromTornade) {
        switch (state - 0xB) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 10: case 11: case 12: case 20: case 21: case 22:
            outPosition->x = stateMgr->mTornadeCameraPosition.x;
            outPosition->y = stateMgr->mTornadeCameraPosition.y;
            outPosition->z = stateMgr->mTornadeCameraPosition.z;
            return 0;
        case 6: case 7: case 8: case 9: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default:
            break;
        }
    }
    if (state != 0x18) {
        if (state < 0x18) {
            if (state == 0x11) {
                if ((u32)stateMgr->mStateTimer < 0x69) return PlayerState::getCameraTarget(outPosition);
                PlayerMover* mover = mMover;
                x = mover->mSafePoint.mPosition.x;
                y = mover->mSafePoint.mPosition.y;
                outPosition->z = mover->mSafePoint.mPosition.z;
                outPosition->x = x;
                outPosition->y = y;
                return 1;
            }
            if (state != 0x14) return PlayerState::getCameraTarget(outPosition);
            sead::Vector3f* position3 = mPosition;
            if (!(position3->y > mStartHeight)) return PlayerState::getCameraTarget(outPosition);
            outPosition->x = position3->x;
            outPosition->y = position3->y;
            z = position3->z;
            outPosition->z = z;
            outPosition->z = z + mCameraSpring.mValue;
            outPosition->y = mStartHeight;
            return 0;
        }
        if (state != 0x24) {
            if (state != 0x27) return PlayerState::getCameraTarget(outPosition);
            sead::Vector3f* position2 = mPosition;
            outPosition->x = position2->x;
            outPosition->y = position2->y;
            outPosition->z = position2->z;
            return 5;
        }
    }
    sead::Vector3f* position = mPosition;
    if (position->y > mStartHeight) {
        outPosition->x = position->x;
        outPosition->y = position->y;
        outPosition->z = position->z;
        outPosition->y = mStartHeight;
        return 0;
    }
    return PlayerState::getCameraTarget(outPosition);
}
