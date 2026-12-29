#include "Actor/Player/PlayerStateSwordParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateHammer.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateSword.hpp"
#include "Actor/Player/PlayerStateSwordDelegate.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/PlayerSword.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/Material.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/Course.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern s32 data_006A3670;
extern s32 data_006A3674;
extern u8 data_006A3678[];
extern u8 data_006A3680[];
extern f32 data_006A3684[];
extern f32 data_006A369C[];
extern u8 data_006EB14C[];
extern u8 data_006F4A64[];

void reflectContactWeapon(ContactInfo* contact, s32 hitFlags)
{
    if ((contact->mOtherFlags & 16) == 0) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) actor->reflectWeapon(contact, hitFlags);
    }
}

bool PlayerObject::fireSwordBeam()
{
    s32 param[178];
    if (mStateMgr->mModelEffect.mSwordBeamWait > 0x1E && mItems.getSwordKind() != 0) {
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSwordBeam);
        ((ActorParam*)param)->mPosition = mPosition;
        ((ActorParam*)param)->mAngleY = mAngle;
        ((ActorParam*)param)->mArgs[0] = mItems.getSwordKind();
        if (sActorMgr->spawn(((ActorParam*)param), 0)) {
            mStateMgr->mModelEffect.mSwordBeamWait = 0;
            return true;
        }
    }
    return false;
}

void PlayerStateSword::enter(PlayerStateChange* change)
{
    s32 angleDifference;
    s32 angle;
    s32 isNewGroup;
    mCut = 0xFF;
    mAnimRate = 0.0f;
    mPrevAnimRate = 0.0f;
    mHitFrames = 0;
    if (change->mPrevGroup != change->mGroup) {
        angle = change->mArg[0];
        isNewGroup = 1;
    } else {
        isNewGroup = 0;
        angle = mInput->getStickAngle(*mAngle);
    }
    mTargetAngle = angle;
    angleDifference = *mAngle - mTargetAngle;
    absAngle(&angleDifference);
    if (isNewGroup != 0) *mAngle = mTargetAngle;
    s32 attackFlags = 0;
    switch (change->mState - 0x2A) {
    case 0:
        mCut = 0;
        mCancelsBrace = false;
        if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) makeVector(mMoveInput, mTargetAngle, 0.0f);
        if ((u8)mCut == 0) {
            PlayerObject* player = mPlayer;
            player->mEventPlayer.setVariation(player->mItems.getSwordKind());
            mPlayer->mEventPlayer.startEffect(&mCutEffect, "SwordCut");
            updateCutEffect();
        }
        sSoundMgr->playSwordSwing();
        mHitStopTimer = 0;
        mChargeTimer = 0;
        mPlayer->mSwordReach = 3.40282347e38f;
        break;
    case 1:
        attackFlags = 0x10000000;
        mChargeTimer = 0;
        break;
    case 2: case 3:
        attackFlags = 0x10000000;
        break;
    case 4:
        mChargeTimer = 0;
        sSoundMgr->playSystemSE("SE_PL_Sword_SWING_360", NULL);
        sSoundMgr->playRandomVoice("SE_PV_SW_SWING_360", NULL);
        mPlayer->mEventPlayer.startEffect(&mRollCutEffect, "RollCut");
        attackFlags = 0x20000000;
        break;
    case 5:
        mChargeTimer = 0;
        sSoundMgr->playSystemSE("SE_PL_Sword_SWING_360_Lv2", NULL);
        sSoundMgr->playRandomVoice("SE_PV_SW_SWING_360_Lv2", NULL);
        attackFlags = 0x40000000;
        mRollSize.mValue = 0.1f;
        mRollSize.mVelocity = 0.0f;
        break;
    case 6:
        mModel->setFace(3);
        break;
    default:
        break;
    }
    unk11C = attackFlags | mPlayer->mItems.getSwordKind() << 0x1A;
    s32 damage = (mPlayer->mItems.getSwordKind() + 1) * 4;
    Course course = sStageMgr->mLocation.mCourse;
    Course v26 = course;
    s32 v27 = 7;
    if (v26 != v27) {
        v26 = course;
        v27 = 0x25;
    }
    s16 state = change->mState;
    if (v26 == v27) damage = (u32)damage >> 1;
    if (state == 0x2E) {
        damage = 0xFFFF & damage << 1;
    } else if (state == 0x2F) {
        damage = 0xFFFF & damage << 2;
    }
    unk114 = damage;
}

void PlayerStateSword::setColliderOn(bool isOn)
{
    bool isColliderOn = mIsColliderOn;
    CollisionMgr* sCollisionMgr2 = sCollisionMgr;
    if (!isOn) {
        if (isColliderOn) {
            mIsColliderOn = false;
            sCollisionMgr2->removeCollider((Collider*)((u8*)this + 0xE4));
        }
    } else if (!isColliderOn) {
        mIsColliderOn = true;
        sCollisionMgr2->addGlobalCollider((Collider*)((u8*)this + 0xE4), 9);
    }
}

void PlayerStateSword::updateChargeEffect()
{
    sead::Matrix34f matrix;
    sead::Matrix34f scaleMatrix;
    f32 x;
    if (mChargeEffect.isAlive()) {
        nn::math::MTX34Copy(&matrix, mModel->getLeftHandMatrix());
        f32 scale = mCurrentScale.x / mSwordScale.x;
        scaleMatrix.m[0][0] = scale;
        scaleMatrix.m[0][1] = 0.0f;
        scaleMatrix.m[0][2] = 0.0f;
        scaleMatrix.m[1][0] = 0.0f;
        scaleMatrix.m[1][1] = scale;
        scaleMatrix.m[1][2] = 0.0f;
        scaleMatrix.m[2][0] = 0.0f;
        scaleMatrix.m[2][1] = 0.0f;
        scaleMatrix.m[0][3] = 0.0f;
        scaleMatrix.m[1][3] = 0.0f;
        scaleMatrix.m[2][2] = scale;
        scaleMatrix.m[2][3] = 0.0f;
        multiplyMatrix(&matrix, &matrix, &scaleMatrix);
        xlink::EventELink* event = mChargeEffect.mEvent;
        if (event && event->mId == mChargeEffect.mId) event->setMatrix(&matrix);
        PlayerObject* player = mPlayer;
        player->mEventPlayer.setVariation(player->mItems.getSwordKind());
    }
}

void PlayerStateSword::updateCutEffect()
{
    sead::Matrix34f matrix3;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Matrix34f matrix;
    f32 b48;
    f32 b44;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 m;
    f32 x;
    if (mCutEffect.isAlive()) {
        sinCos(&b48, &b44, mPlayer->mAngle);
        f32 x5 = b44;
        f32 x6 = b48;
        matrix.m[1][1] = 1.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[0][1] = 0.0f;
        sead::Matrix34f* leftShoulderMatrix = mModel->getLeftShoulderMatrix();
        m = leftShoulderMatrix->m[1][3];
        f32 m2 = leftShoulderMatrix->m[2][3];
        matrix.m[0][3] = leftShoulderMatrix->m[0][3];
        matrix.m[1][3] = m;
        matrix.m[2][3] = m2;
        PlayerModel* model = mModel;
        f32 x7 = model->mGroundNormal.x;
        matrix.m[0][1] = x7;
        f32 y = model->mGroundNormal.y;
        matrix.m[1][1] = y;
        f32 z = model->mGroundNormal.z;
        matrix.m[2][1] = z;
        vector4.x = x7;
        vector4.y = y;
        vector4.z = z;
        vector2.x = x5;
        vector2.y = 0.0f;
        vector2.z = -x6;
        vector.x = x6;
        vector.y = 0.0f;
        vector.z = x5;
        vector4.normalize();
        crossProduct(&vector, &vector2, &vector4);
        vector.normalize();
        crossProduct(&vector3, &vector4, &vector);
        matrix.m[0][1] = vector4.x;
        matrix.m[1][1] = vector4.y;
        matrix.m[2][1] = vector4.z;
        matrix.m[0][0] = vector3.x;
        matrix.m[1][0] = vector3.y;
        matrix.m[2][0] = vector3.z;
        matrix.m[0][2] = vector.x;
        matrix.m[1][2] = vector.y;
        matrix.m[2][2] = vector.z;
        f32 scale = mCurrentScale.x / mSwordScale.x;
        matrix3.m[0][0] = scale;
        matrix3.m[0][1] = 0.0f;
        matrix3.m[0][2] = 0.0f;
        matrix3.m[1][0] = 0.0f;
        matrix3.m[1][1] = scale;
        matrix3.m[1][2] = 0.0f;
        matrix3.m[2][0] = 0.0f;
        matrix3.m[2][1] = 0.0f;
        matrix3.m[2][2] = scale;
        matrix3.m[0][3] = 0.0f;
        matrix3.m[1][3] = 0.0f;
        matrix3.m[2][3] = 0.0f;
        multiplyMatrix(&matrix, &matrix, &matrix3);
        xlink::EventELink* event = mCutEffect.mEvent;
        if (event && event->mId == mCutEffect.mId) event->setMatrix(&matrix);
        PlayerObject* player = mPlayer;
        player->mEventPlayer.setVariation(player->mItems.getSwordKind());
    }
}

bool PlayerStateSword::onContact(ContactInfo* contact)
{
    sead::DynamicCast<Actor>(sActorMgr->mTable.findById(contact->mOtherId));    // the result isn't used
    if (contact->mOtherId == mMover->mGround.mActorId && (contact->mOtherFlags & 0x800000)) return false;

    s16 state = mStateMgr->mState;
    if (state == cPlayerState_CutRF || state == cPlayerState_SwordBrace || state == cPlayerState_SwordWalk || state == cPlayerState_SwordCompete) {
        sead::Vector3f toOther;
        toOther.setSub(contact->mOtherPosition, *mPosition);
        sead::Vector3f direction = toOther;
        direction.normalize();
        sead::Vector3f forward;
        makeVector(&forward, *mAngle, 1.0f);
        forward.y = 0.0f;
        if (direction.x * forward.x + direction.y * forward.y + direction.z * forward.z < 0.0f) return false;
    }

    mPlayer->mWallMaterial = (contact->mAttribute & 0x7E0) >> 5;
    s32 material = (contact->mAttribute & 0x7E0) >> 5;
    if (material != cMaterial_Default && material != cMaterial_Grass) reflectContactWeapon(contact, unk11C);

    switch (mStateMgr->mState) {
    case cPlayerState_CutRF:
        mCancelsBrace = true;
        mCancelsBrace = !(contact->mOtherFlags & 1);
        break;
    case cPlayerState_SwordBrace:
    case cPlayerState_SwordWalk:
        mCancelsBrace = !(contact->mOtherFlags & 1);
        if (contact->mOtherFlags & 4) break;
        if (mCancelsBrace) {
            mChargeEffect.fade();
            mTerritoryEffect.fade();
        }
        changeState(cPlayerState_SwordCompete);
        break;
    }
    return true;
}

bool PlayerStateSword::startRecoil(sead::Vector3f* position, bool spins, f32 speed)
{
    sead::Vector3f direction2;
    sead::Vector3f vector2;
    sead::Vector3f direction;
    sead::Vector3f vector;
    f32 x15;
    f32 x16;
    f32 z;
    sead::Vector3f* vector3f;
    f32 recoilSpeed = speed;
    if (mRecoilTimer == 0) {
        mSpinsInRecoil = spins;
        if (recoilSpeed > 0.0f) {
            switch (mStateMgr->mState - 0x2A) {
            case 0: case 1: case 2: case 3:
                mRecoilTimer = 0x14;
                break;
            case 4:
                mRecoilTimer = 0x14;
                if (!mRollCutEffect.isAlive()) mPlayer->mEventPlayer.startEffect(&mRollCutEffect, "RollCut");
                recoilSpeed *= 1.25f;
                break;
            case 5:
                mRecoilTimer = 0x14;
                mRollCutEffect.isAlive();
                recoilSpeed *= 1.25f;
                break;
            default:
                break;
            }
            if (!position) {
                direction.setSub(*mPosition, mShape.mPosition);
                f32 x10 = direction.x;
                if (x10 != 0.0f || direction.z != 0.0f) {
                    f32 x17 = 0.0f;
                    f32 z2 = direction.z;
                    f32 x18 = recoilSpeed * 0.4f;
                    f32 x19 = __builtin_sqrtf(x10 * x10 + 0.0f * 0.0f + z2 * z2);
                    if (x19 > 0.0f) {
                        f32 x20 = x18 / x19;
                        direction.x = x10 * x20;
                        x17 = 0.0f * x20;
                        direction.z = z2 * x20;
                    }
                    x15 = direction.x;
                    x16 = x17;
                    z = direction.z;
                    vector3f = &mRecoilVelocity;
                } else {
                    makeVector(&vector, *mAngle + (s32)(s32)0x80000000, recoilSpeed * 0.4f);
                    vector.y = 0.0f;
                    x15 = vector.x;
                    z = vector.z;
                    vector3f = &mRecoilVelocity;
                    x16 = 0.0f;
                }
                vector3f->x = x15;
                vector3f->y = x16;
                vector3f->z = z;
            } else {
                vector2.setSub(*mPosition, *position);
                direction2 = vector2;
                direction2.normalize();
                direction2.setMul(direction2, recoilSpeed * 0.4f);
                mRecoilVelocity = direction2;
            }
            mHasRecoiled = true;
            mStartY = mPosition->y;
            return true;
        }
    }
    return false;
}

bool PlayerStateSword::startCompete()
{
    s32 v;
    s16 state = mStateMgr->mState;
    if (state != 0x2B && state != 0x2C) {
        v = 0;
    } else {
        changeState(cPlayerState_SwordCompete);
        v = 1;
    }
    return v;
}

bool PlayerStateSword::onPickupItemTouch()
{
    mTouchesPickupItem = true;
    return true;
}

void PlayerStateSword::execute(PlayerStateId state, bool isInEvent)
{
    s32 bc8[24];
    xlink::HandleELink* handleELink;
    sead::Matrix34f* rootMatrix;
    f32 rollRate;
    f32 x176;
    f32 m;
    bool v7;
    bool v95;
    sead::Matrix34f* rootMatrix3;
    f32 bigRollRate;
    f32 x191;
    s32 isRollColliderOn;
    sead::Vector3f* position;
    sead::Vector3f* velocity3;
    bool v119;
    PlayerObject* player;
    PlayerInput* input;
    f32 animRate;
    f32 x30;
    f32 x;
    s32 x5;
    s32 y;
    s32 z;
    PlayerModel* model;
    s32 v25;
    bool v38;
    sead::Matrix34f* matrix34f4;
    s32 swordKind2;
    sead::Matrix34f* matrix34f3;
    s32 hitJoint2;
    f32 x89;
    f32 x90;
    f32 braceSize;
    bool v44;
    bool v48;
    s32* angle;
    sead::Matrix34f* matrix34f5;
    s32 hitJoint3;
    sead::Matrix34f* matrix34f6;
    s32 swordKind3;
    f32 x127;
    f32 x128;
    f32 walkSize;
    s32* angle2;
    bool v78;
    s32 v121;
    bool v82;
    s32 isColliderOn = 0;
    s32 hitFrames = mHitFrames;
    if (hitFrames > 0) mHitFrames = hitFrames - 1;
    mTouchesPickupItem = isColliderOn;
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
        sead::Vector3f* velocity = mVelocity;
        f32 sSwordAirFriction2 = sSwordAirFriction;
        velocity->x *= sSwordAirFriction2;
        sead::Vector3f* velocity2 = mVelocity;
        velocity2->z *= sSwordAirFriction2;
    }
    s32 recoilTimer = mRecoilTimer;
    if (recoilTimer != 0) mRecoilTimer = recoilTimer - 1;
    bool v2 = isWallAhead(1.0f);
    if (!v2) {
        x5 = bits(mSwordScale.x);
        y = bits(mSwordScale.y);
        z = bits(mSwordScale.z);
    } else {
        ((sead::Vector3f*)bc8)->setMul(mSwordScale, 0.3f);
        x5 = field<s32>(bc8, 0x0);
        y = field<s32>(bc8, 0x4);
        z = field<s32>(bc8, 0x8);
    }
    field<s32>(bc8, 0x20) = x5;
    field<s32>(bc8, 0x24) = y;
    field<s32>(bc8, 0x28) = z;
    ((sead::Vector3f*)((s32)bc8 + 4))->setSub(*(sead::Vector3f*)((s32)bc8 + 32), mCurrentScale);
    copy<3>((void*)((s32)bc8 + 16), (void*)((s32)bc8 + 4));
    ((sead::Vector3f*)((s32)bc8 + 4))->setMul(*(sead::Vector3f*)((s32)bc8 + 16), 0.3f);
    copy<3>((void*)((s32)bc8 + 0x30), (void*)((s32)bc8 + 4));
    mCurrentScale.setAdd(mCurrentScale, *(sead::Vector3f*)((s32)bc8 + 0x30));
    mSword->setModelScale(&mCurrentScale);
    bool v6 = mPlayer->hasItemOnButton(cItem_Sword);
    if (!v6) {
        changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
    } else {
        f32 x20 = 0.4f;
        switch (state - 0x2A) {
        case 0:
            v7 = checkFall();
            if (v7) goto L380;
            if (mHitStopTimer == 0 && !isInEvent && mRecoilTimer == 0 && mStateMgr->mState == 0x2A) {
                f32 frame2 = mModel->mUpperAnim.getFrame();
                if (data_006A369C[mCut * 8] <= frame2 && (s32)(mInput->mPad->mPadTrig & 2) != 0) {
                    PlayerMover* mover2 = mMover;
                    u8 flags2 = mover2->mGround.mFlags;
                    if ((flags2 & 1) != 0 || (flags2 & 8) != 0 || mover2->mCountsAsOnGround || bits(mPlayer->mWallInfo.mScale) != 0x3F800000) {
                        f32 speed2 = mModel->mUpperAnim.getSpeed();
                        mModel->mUpperAnim.setFrame(0.0f, speed2);
                        f32 speed4 = mModel->mUpperAnim.getSpeed();
                        mModel->mLowerAnim.setFrame(0.0f, speed4);
                        sEffectSystem->setGroupVisible(true, 4);
                        mCutEffect.fade();
                        changeState(cPlayerState_CutRF);
                        goto L380;
                    }
                }
            }
            player = mPlayer;
            if (player->mLife.mLife == player->mLife.mLifeMax && toInt(mModel->mUpperAnim.getFrame()) == 0) mPlayer->fireSwordBeam();
            if (mHitStopTimer == 0 && mInput->mStickPower > 0.0f) {
                f32 x29 = mModel->mLowerAnim.getEndFrame();
                f32 frame4 = mModel->mLowerAnim.getFrame();
                if (x29 - frame4 <= 2.0f) {
                    if ((s32)(mInput->mPad->mPadHold & 2) != 0 && !mCancelsBrace) {
                        changeState(cPlayerState_SwordBrace);
                    } else {
                        changeState(cPlayerState_Move);
                    }
                    sEffectSystem->setGroupVisible(true, 4);
                    handleELink = &mCutEffect;
                    goto L475;
                }
            }
            if (mRecoilTimer == 0 && mModel->mUpperAnim.isFinished()) {
                if (!mHasRecoiled) {
                    input = mInput;
                    if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                } else {
                    PlayerMover* mover3 = mMover;
                    u8 flags3 = mover3->mGround.mFlags;
                    if ((flags3 & 1) != 0) {
                        input = mInput;
                        if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                    } else if ((flags3 & 8) == 0) {
                        if (mover3->mCountsAsOnGround) {
                            input = mInput;
                            if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                        } else {
                            PlayerObject* player2 = mPlayer;
                            bool v27 = player2->hasNoGround(&player2->mPosition, true, 1.0f);
                            if (!v27) {
                                input = mInput;
                                if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                            } else {
                                f32 fallHeight = mStartY - mPosition->y;
                                if (!(fallHeight > 0.0f)) fallHeight = -fallHeight;
                                if (fallHeight < 0.1f) {
                                    changeState(cPlayerState_Flutter);
                                    goto L14F;
                                }
                                input = mInput;
                                if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                            }
                        }
                    } else {
                        input = mInput;
                        if ((s32)(input->mPad->mPadHold & 2) == 0) goto L142;
                    }
                }
                if (!mCancelsBrace) {
                    changeState(cPlayerState_SwordBrace);
                    goto L14F;
                }
            L142:;
                changeState((PlayerStateId)(input->mStickPower > 0.0f ? 1 : 0));
            L14F:;
                sEffectSystem->setGroupVisible(true, 4);
                mCutEffect.fade();
                goto L380;
            }
            chase(mAngle, mTargetAngle, sSwordTurnSpeed);
            animRate = mAnimRate;
            if (animRate >= 0.5f) {
                x30 = 1.0f;
                if (!(animRate <= 0.5f)) x30 = animRate >= x30 ? 0.0f : -1.0f * (animRate - 0.5f) / 0.5f + x30;
            } else {
                x30 = 0.0f;
                f32 x31 = x30;
                if (!(animRate <= x30)) x30 = animRate >= 0.5f ? 1.0f : 1.0f * (animRate - x31) / 0.5f + x30;
            }
            mMover->mBodyCheckAhead = x30 * 0.05f;
            mMover->mGripRate = 0.64000005f;
            if (!isInEvent) {
                f32 x32 = mModel->mUpperAnim.getFrame();
                f32 cutRate = x32 / mModel->mUpperAnim.getEndFrame();
                mAnimRate = cutRate;
                s32 cutData = (mCut << 5) + (s32)data_006A3680;
                if (!(field<f32>(cutData, 0x8) <= cutRate) || !(cutRate < field<f32>(cutData, 0xC))) {
                    f32 x34 = field<f32>(cutData, 0xC);
                    if (cutRate > x34) cutRate = x34;
                    mAnimRate = cutRate;
                } else {
                    mHitFrames = field<u8>(cutData, 0x10);
                }
                if (mCut != -1 && mHitFrames > 0) {
                    sead::Matrix34f* matrix34f = mModel->getLeftHandMatrix();
                    s32 hitJoint = mHitJoint;
                    sead::Matrix34f* matrix34f2 = &mSword->mModel->mSkeletonState->mMatrices[hitJoint];
                    field<s32>(bc8, 0x10) = bits(matrix34f->m[0][3]);
                    field<s32>(bc8, 0x14) = bits(matrix34f->m[1][3]);
                    field<s32>(bc8, 0x18) = bits(matrix34f->m[2][3]);
                    field<s32>(bc8, 0x40) = bits(matrix34f2->m[0][3]);
                    field<s32>(bc8, 0x44) = bits(matrix34f2->m[1][3]);
                    field<s32>(bc8, 0x48) = bits(matrix34f2->m[2][3]);
                    ((sead::Vector3f*)((s32)bc8 + 0x1C))->setSub(*(sead::Vector3f*)((s32)bc8 + 64), *(sead::Vector3f*)((s32)bc8 + 16));
                    copy<3>((void*)((s32)bc8 + 0x34), (void*)((s32)bc8 + 0x1C));
                    ((sead::Vector3f*)((s32)bc8 + 0x34))->normalize();
                    field<s32>(bc8, 0x8) = (s32)bc8 + 16;
                    s32 swordKind = mPlayer->mItems.getSwordKind();
                    if (swordKind == 0 || (swordKind != 1 && swordKind != 2 && swordKind != 3)) x20 = 0.275f;
                    ((sead::Vector3f*)((s32)bc8 + 0x4C))->setMul(*(sead::Vector3f*)((s32)bc8 + 0x34), x20);
                    copy<3>((void*)((s32)bc8 + 0x28), (void*)((s32)bc8 + 0x4C));
                    ((sead::Vector3f*)((s32)bc8 + 0x4C))->setAdd(*(sead::Vector3f*)field<s32>(bc8, 0x8), *(sead::Vector3f*)((s32)bc8 + 0x28));
                    f32 x50 = field<f32>(bc8, 0x54);
                    f32 x51 = field<f32>(bc8, 0x50);
                    mShape.mPosition.x = field<f32>(bc8, 0x4C);
                    mShape.mPosition.y = x51;
                    mShape.mPosition.z = x50;
                    mShape.mPosition.y = x51 + -0.25f;
                    f32 cutSize = data_006A3684[mCut * 8] * mCurrentScale.x * 2.0f;
                    mShape.mSize.x = cutSize;
                    mShape.mSize.y = cutSize;
                    mShape.mSize.z = cutSize;
                    mShape.update();
                    isColliderOn = 1;
                }
                setColliderOn(isColliderOn);
            }
            updateCutEffect();
            model = mModel;
            if (mHitStopTimer <= 0) {
                model->mLowerAnim.setSpeed(1.0f);
                mModel->mUpperAnim.setSpeed(1.0f);
                sEffectSystem->setGroupVisible(true, 4);
                goto L380;
            }
            model->mLowerAnim.setSpeed(0.0f);
            mModel->mUpperAnim.setSpeed(0.0f);
            v25 = mHitStopTimer - 1;
            mHitStopTimer = v25;
            if (v25 == 0) mHitStopTimer = -1;
            sEffectSystem->setGroupVisible(false, 4);
            goto L380;
        case 1:
            v38 = checkFall();
            if (v38 || mRecoilTimer != 0) goto L380;
            matrix34f3 = mModel->getLeftHandMatrix();
            hitJoint2 = mHitJoint;
            matrix34f4 = &mSword->mModel->mSkeletonState->mMatrices[hitJoint2];
            field<s32>(bc8, 0x30) = bits(matrix34f3->m[0][3]);
            field<s32>(bc8, 0x34) = bits(matrix34f3->m[1][3]);
            field<s32>(bc8, 0x38) = bits(matrix34f3->m[2][3]);
            field<s32>(bc8, 0x18) = bits(matrix34f4->m[0][3]);
            field<s32>(bc8, 0x1C) = bits(matrix34f4->m[1][3]);
            field<s32>(bc8, 0x20) = bits(matrix34f4->m[2][3]);
            ((sead::Vector3f*)((s32)bc8 + 0xC))->setSub(*(sead::Vector3f*)((s32)bc8 + 0x18), *(sead::Vector3f*)((s32)bc8 + 0x30));
            copy<3>((void*)((s32)bc8 + 0x24), (void*)((s32)bc8 + 0xC));
            ((sead::Vector3f*)((s32)bc8 + 0x24))->normalize();
            swordKind2 = mPlayer->mItems.getSwordKind();
            if (swordKind2 == 0 || (swordKind2 != 1 && swordKind2 != 2 && swordKind2 != 3)) x20 = 0.275f;
            ((sead::Vector3f*)((s32)bc8 + 4))->setMul(*(sead::Vector3f*)((s32)bc8 + 0x24), x20);
            copy<3>((void*)((s32)bc8 + 64), (void*)((s32)bc8 + 4));
            ((sead::Vector3f*)((s32)bc8 + 4))->setAdd(*(sead::Vector3f*)((s32)bc8 + 0x30), *(sead::Vector3f*)((s32)bc8 + 64));
            x89 = field<f32>(bc8, 0xC);
            x90 = field<f32>(bc8, 0x8) + -0.25f;
            mShape.mPosition.x = field<f32>(bc8, 0x4);
            mShape.mPosition.z = x89;
            mShape.mPosition.y = x90;
            braceSize = mCurrentScale.x * 1.2f;
            mShape.mSize.x = braceSize;
            mShape.mSize.y = braceSize;
            mShape.mSize.z = braceSize;
            mShape.update();
            setColliderOn(true);
            v44 = mModel->mUpperAnim.isFinished();
            if (!v44) goto L380;
            break;
        case 2:
            updateChargeEffect();
            if (mRecoilTimer != 0 || checkFall()) goto L380;
            v48 = checkDrop();
            if (v48) {
                handleELink = &mTerritoryEffect;
                goto L475;
            }
            angle = mAngle;
            approach(angle, (u32)(degToAngle(22.5f) + *angle) >> 0x1D << 0x1D, 0.2f);
            moveByStick(1.2f);
            matrix34f5 = mModel->getLeftHandMatrix();
            hitJoint3 = mHitJoint;
            matrix34f6 = &mSword->mModel->mSkeletonState->mMatrices[hitJoint3];
            field<s32>(bc8, 0x30) = bits(matrix34f5->m[0][3]);
            field<s32>(bc8, 0x34) = bits(matrix34f5->m[1][3]);
            field<s32>(bc8, 0x38) = bits(matrix34f5->m[2][3]);
            field<s32>(bc8, 0x3C) = bits(matrix34f6->m[0][3]);
            field<s32>(bc8, 0x40) = bits(matrix34f6->m[1][3]);
            field<s32>(bc8, 0x44) = bits(matrix34f6->m[2][3]);
            ((sead::Vector3f*)((s32)bc8 + 0x48))->setSub(*(sead::Vector3f*)((s32)bc8 + 0x3C), *(sead::Vector3f*)((s32)bc8 + 0x30));
            copy<3>((void*)((s32)bc8 + 8), (void*)((s32)bc8 + 0x48));
            ((sead::Vector3f*)((s32)bc8 + 8))->normalize();
            field<s32>(bc8, 0x4) = (s32)bc8 + 0x30;
            swordKind3 = mPlayer->mItems.getSwordKind();
            if (swordKind3 == 0 || (swordKind3 != 1 && swordKind3 != 2 && swordKind3 != 3)) x20 = 0.275f;
            ((sead::Vector3f*)((s32)bc8 + 0x48))->setMul(*(sead::Vector3f*)((s32)bc8 + 8), x20);
            copy<3>((void*)((s32)bc8 + 32), (void*)((s32)bc8 + 0x48));
            ((sead::Vector3f*)((s32)bc8 + 0x48))->setAdd(*(sead::Vector3f*)field<s32>(bc8, 0x4), *(sead::Vector3f*)((s32)bc8 + 32));
            x127 = field<f32>(bc8, 0x50);
            x128 = field<f32>(bc8, 0x4C) + -0.25f;
            mShape.mPosition.x = field<f32>(bc8, 0x48);
            mShape.mPosition.z = x127;
            mShape.mPosition.y = x128;
            walkSize = mCurrentScale.x * 1.2f;
            mShape.mSize.x = walkSize;
            mShape.mSize.y = walkSize;
            mShape.mSize.z = walkSize;
            mShape.update();
            setColliderOn(true);
            if ((s32)(mInput->mPad->mPadHold & 2) == 0) {
                mSword->setModelScale(&mSwordScale);
                changeState((PlayerStateId)(mChargeTimer < 0x2D ? (!(0.0f < mInput->mStickPower) ? 0 : 1) : (mPlayer->mItems.mLevels[44] == 3 ? 0x2F : 0x2E)));
                mTerritoryEffect.fade();
                mChargeEffect.fade();
            } else if (mChargeTimer == 0x2D) {
                if (mPlayer->mItems.mLevels[44] == 3) {
                    sSoundMgr->playSystemSE("SE_PL_Sword_POWER_CHARGE_FIN_Lv2", NULL);
                } else {
                    sSoundMgr->playSystemSE("SE_PL_Sword_POWER_CHARGE_FIN", NULL);
                }
                PlayerObject* player3 = mPlayer;
                player3->mEventPlayer.setVariation(player3->mItems.getSwordKind());
                PlayerObject* player4 = mPlayer;
                if (player4->mItems.mLevels[44] == 3) {
                    player4->mEventPlayer.startEffect(&mTerritoryEffect, "ChargreTerritoryEX");
                } else {
                    player4->mEventPlayer.startEffect(&mTerritoryEffect, "ChargreTerritory");
                }
            }
            if (mChargeTimer == 0) {
                PlayerObject* player5 = mPlayer;
                player5->mEventPlayer.setVariation(player5->mItems.getSwordKind());
                mPlayer->mEventPlayer.startEffect(&mChargeEffect, "Chargre");
            }
            mChargeTimer++;
            goto L380;
        case 3:
            updateChargeEffect();
            if (mRecoilTimer != 0 || checkFall()) goto L380;
            angle2 = mAngle;
            approach(angle2, (u32)(degToAngle(22.5f) + *angle2) >> 0x1D << 0x1D, 0.2f);
            setColliderOn(false);
            v78 = mModel->mUpperAnim.isFinished();
            if (!v78) {
                if ((s32)(mInput->mPad->mPadTrig & 2) == 0) goto L380;
                xlink::EventELink* event = mChargeEffect.mEvent;
                if (event && event->mId == mChargeEffect.mId) {
                    event->mFlags = event->mFlags & ~0x44 | 8;
                    event->killEmitterSet();
                }
                changeState(cPlayerState_CutRF);
                goto L380;
            }
            if (mCancelsBrace) {
                if (!(mInput->mStickPower > 0.0f)) goto L37D;
                goto L37B;
            }
            break;
        case 4:
            v82 = checkFall();
            if (v82) goto L380;
            if (mRecoilTimer == 0) {
                f32 x170 = mModel->mUpperAnim.getEndFrame();
                f32 frame7 = mModel->mUpperAnim.getFrame();
                if (toInt(x170 - frame7) != 0x19) goto L412;
            } else {
                if (mSpinsInRecoil) {
                    s32* angle3 = mAngle;
                    *angle3 += 0xCC3B2A0;
                }
                if (mRecoilTimer != 4) goto L412;
            }
            mRollCutEffect.fade();
        L412:;
            if (mRecoilTimer == 0 && mModel->mUpperAnim.isFinished()) {
                mPlayer->mModel->mTiltRate = 1.0f;
                PlayerInput* input2 = mInput;
                if ((s32)(input2->mPad->mPadHold & 2) == 0) {
                    changeState((PlayerStateId)(input2->mStickPower > 0.0f ? 1 : 0));
                } else {
                    changeState(cPlayerState_SwordBrace);
                }
                handleELink = &mRollCutEffect;
                goto L475;
            }
            if (mHasRecoiled) {
                PlayerObject* player6 = mPlayer;
                bool v85 = player6->hasNoGround(&player6->mPosition, true, 1.0f);
                if (v85) {
                    mVelocity->y = 0.0f;
                    mModel->mLowerAnim.setSpeed(6.0f);
                    PlayerAnim* playerAnim = &mModel->mLowerAnim;
                    field<s32>(bc8, 0x0) = 6;
                    playerAnim->play(cPlayerAnim_Dash, true, true, field<s32>(bc8, 0x0));
                }
            }
            rootMatrix = mModel->getRootMatrix();
            field<s32>(bc8, 0x8) = bits(rootMatrix->m[0][2]);
            field<s32>(bc8, 0xC) = bits(rootMatrix->m[1][2]);
            mPlayer->mModel->mTiltRate = sWorldRenderer->getTiltRate((sead::Vector3f*)((s32)bc8 + 8), 1.0f, 0.5f);
            if (mRecoilTimer == 0) {
                f32 x175 = mModel->mUpperAnim.getEndFrame();
                f32 frame9 = mModel->mUpperAnim.getFrame();
                if (x175 - frame9 <= 24.0f && mInput->mStickPower > 0.0f) {
                    mPlayer->mModel->mTiltRate = 1.0f;
                    changeState(cPlayerState_Move);
                    handleELink = &mRollCutEffect;
                    goto L475;
                }
            }
            mMover->mGripRate = 0.64000005f;
            if (isInEvent) goto L380;
            x176 = mModel->mUpperAnim.getFrame();
            rollRate = x176 / mModel->mUpperAnim.getEndFrame();
            mAnimRate = rollRate;
            if ((u32)(bits(rollRate) + (s32)(s32)0xC2333333) < 0x1666666) {
                mHitFrames = 6;
            } else {
                if (rollRate > 0.1f) rollRate = 0.1f;
                mAnimRate = rollRate;
            }
            if (mHitFrames > 0 && (u32)mStateMgr->mStateTimer < 0x1E) {
                s32 hitJoint4 = mHitJoint;
                sead::Matrix34f* matrix34f7 = &mSword->mModel->mSkeletonState->mMatrices[hitJoint4];
                mShape.mPosition.x = matrix34f7->m[0][3];
                m = matrix34f7->m[1][3];
                mShape.mPosition.y = m;
                mShape.mPosition.z = matrix34f7->m[2][3];
                mShape.mPosition.y = m + -0.25f;
                mShape.mSize.x = 3.0f;
                mShape.mSize.y = 1.0f;
                mShape.mSize.z = 3.0f;
                mShape.update();
                isColliderOn = 1;
            }
            setColliderOn(isColliderOn);
            goto L380;
        case 5:
            v95 = checkFall();
            if (v95) goto L380;
            if (mRecoilTimer == 0) {
                mModel->mUpperAnim.getEndFrame();
                mModel->mUpperAnim.getFrame();
                if (mRecoilTimer == 0 && mModel->mUpperAnim.isFinished()) {
                    mPlayer->mModel->mTiltRate = 1.0f;
                    PlayerInput* input3 = mInput;
                    if ((s32)(input3->mPad->mPadHold & 2) != 0) {
                        changeState(cPlayerState_SwordBrace);
                        goto L380;
                    }
                    if (!(input3->mStickPower > 0.0f)) goto L37D;
                    goto L37B;
                }
            }
            if (mHasRecoiled) {
                PlayerObject* player7 = mPlayer;
                bool v97 = player7->hasNoGround(&player7->mPosition, true, 1.0f);
                if (v97) {
                    mVelocity->y = 0.0f;
                    mModel->mLowerAnim.setSpeed(6.0f);
                    PlayerAnim* playerAnim2 = &mModel->mLowerAnim;
                    field<s32>(bc8, 0x0) = 6;
                    playerAnim2->play(cPlayerAnim_Dash, true, true, field<s32>(bc8, 0x0));
                }
            }
            rootMatrix3 = mModel->getRootMatrix();
            field<s32>(bc8, 0xC) = bits(rootMatrix3->m[0][2]);
            mPlayer->mModel->mTiltRate = sWorldRenderer->getTiltRate((sead::Vector3f*)((s32)bc8 + 0xC), 1.0f, 0.5f);
            if (mRecoilTimer == 0) {
                f32 x190 = mModel->mUpperAnim.getEndFrame();
                f32 frame14 = mModel->mUpperAnim.getFrame();
                if (x190 - frame14 <= 34.0f && mInput->mStickPower > 0.0f) {
                    mPlayer->mModel->mTiltRate = 1.0f;
                    changeState(cPlayerState_Move);
                    goto L380;
                }
            }
            mMover->mGripRate = 0.64000005f;
            if (isInEvent) goto L380;
            x191 = mModel->mUpperAnim.getFrame();
            bigRollRate = x191 / mModel->mUpperAnim.getEndFrame();
            mAnimRate = bigRollRate;
            if ((u32)(bits(bigRollRate) + (s32)(s32)0xC2333333) < 0x1666666) {
                mHitFrames = 6;
            } else {
                if (bigRollRate > 0.1f) bigRollRate = 0.1f;
                mAnimRate = bigRollRate;
                if (mHitFrames <= 0) {
                    isRollColliderOn = 0;
                    goto L55D;
                }
            }
            position = mPosition;
            mShape.mPosition.x = position->x;
            mShape.mPosition.y = position->y;
            mShape.mPosition.z = position->z;
            mShape.mPosition.y += 0.5f;
            mShape.mSize.x = mRollSize.mValue * 3.0f;
            mShape.mSize.y = 1.0f;
            mShape.mSize.z = mRollSize.mValue * 3.0f;
            mShape.update();
            isRollColliderOn = 1;
        L55D:;
            mRollSize.update(3.25f, 0.03f, 0.8f);
            setColliderOn(isRollColliderOn);
            goto L380;
        case 6:
            velocity3 = mVelocity;
            velocity3->x = 0.0f;
            velocity3->y = 0.0f;
            velocity3->z = 0.0f;
            if (mStateMgr->mStateTimer == 1) {
                field<s32>(bc8, 0x18) = isColliderOn;
                mPlayer->mEventPlayer.startEffect((xlink::HandleELink*)((s32)bc8 + 0x18), "DrinkP");
                sSoundMgr->playSystemSE("SE_PL_MEDICINE_PURPRE_START", NULL);
            }
            if (mStateMgr->mStateTimer == 0x2B) {
                field<s32>(bc8, 0x0) = isColliderOn;
                mPlayer->mEventPlayer.startEffect((xlink::HandleELink*)bc8, "Drink");
            }
            if (mStateMgr->mStateTimer == 0x2D) {
                sEnemyMgr->usePotion(NULL, -1);
                sSoundMgr->playSystemSE("SE_PL_MEDICINE_PURPRE_EXPLOSION", NULL);
                sSoundMgr->playRandomVoice("SE_PV_MEDICINE_PURPRE", NULL);
            }
            v119 = mModel->mUpperAnim.isFinished();
            if (!v119) goto L380;
            if (!(mInput->mStickPower > 0.0f)) goto L37D;
            goto L37B;
        default:
            goto L380;
        }
        changeState(cPlayerState_SwordWalk);
        goto L380;
    L475:;
        handleELink->fade();
        goto L380;
    L37D:;
        v121 = 0;
        goto L37E;
    L37B:;
        v121 = 1;
    L37E:;
        changeState((PlayerStateId)v121);
    L380:;
        mPrevAnimRate = mAnimRate;
    }
    if (mHasRecoiled) {
        f32 heightChange = mStartY - mPosition->y;
        if (!(heightChange > 0.0f)) heightChange = -heightChange;
        if (heightChange < 0.1f) {
            PlayerObject* player8 = mPlayer;
            bool v122 = player8->hasNoGround(&player8->mPosition, true, 1.0f);
            if (v122) {
                if (state != cPlayerState_CutRF) {
                    sead::Vector3f* velocity4 = mVelocity;
                    f32 x231 = velocity4->x;
                    if (-0.05f <= x231 && x231 <= 0.05f) {
                        f32 z2 = velocity4->z;
                        if (-0.05f <= z2 && z2 <= 0.05f) {
                            changeState(cPlayerState_Flutter);
                            return;
                        }
                    }
                }
                mVelocity->y = 0.0f;
                mModel->mLowerAnim.setSpeed(6.0f);
                PlayerAnim* playerAnim3 = &mModel->mLowerAnim;
                field<s32>(bc8, 0x0) = 6;
                playerAnim3->play(cPlayerAnim_Dash, true, true, field<s32>(bc8, 0x0));
            }
        }
    }
    if (mRecoilTimer != 0) {
        sead::Vector3f* velocity5 = mVelocity;
        velocity5->setAdd(*velocity5, mRecoilVelocity);
        mRecoilVelocity.x = 0.0f;
        mRecoilVelocity.y = 0.0f;
        mRecoilVelocity.z = 0.0f;
        mMover->mGripRate = 0.1f;
    }
}

PlayerStateSword::PlayerStateSword(PlayerStateArg* arg)
    : PlayerState(arg)
{
    s32 b1030;
    s32 b30[1];
    f32 x;
    f32 y;
    f32 z;
    mSword = (PlayerSword*)mPlayer->mParts[0];
    mCut = -1;
    mShape.mPosition.x = 0.0f;
    mShape.mPosition.y = 0.0f;
    mShape.mPosition.z = 0.0f;
    mShape.mPrevPosition.x = 0.0f;
    mShape.mPrevPosition.y = 0.0f;
    mShape.mPrevPosition.z = 0.0f;
    mShape.mLastPosition.x = 0.0f;
    mShape.mLastPosition.y = 0.0f;
    mShape.mLastPosition.z = 0.0f;
    field<s32>(b30, 0x0) = 0;
    mShape.mAttribute = field<u16>(b30, 0x0);
    mShape.mFlags = 0;
    mShape.mIsPlaced = false;
    mShape.mMin.x = 3.40282347e38f;
    mShape.mMin.y = 3.40282347e38f;
    mShape.mMin.z = 3.40282347e38f;
    mShape.mMax.x = -3.40282347e38f;
    mShape.mMax.y = -3.40282347e38f;
    mShape.mMax.z = -3.40282347e38f;
    mShape.unk4C = 0;
    mShape.unk50 = 0;
    mShape.mType = cCollisionShapeType_Cylinder;
    mShape.mRadius = 1.0f;
    mShape.mHalfHeight = 1.0f;
    new ((u8*)this + 0xE4) Collider();
    mAnimRate = 0.0f;
    mPrevAnimRate = 0.0f;
    mHitJoint = -1;
    mIsColliderOn = false;
    mHasRecoiled = false;
    mCancelsBrace = false;
    mTouchesPickupItem = false;
    mSpinsInRecoil = false;
    mHitFrames = 0;
    mRecoilTimer = 0;
    sead::Vector3f* modelScale = mSword->getModelScale();
    x = modelScale->x;
    y = modelScale->y;
    z = modelScale->z;
    mSwordScale.x = x;
    mSwordScale.y = y;
    mSwordScale.z = z;
    mCurrentScale.x = x;
    mCurrentScale.y = y;
    mCurrentScale.z = z;
    mChargeTimer = 0;
    mRecoilVelocity.x = 0.0f;
    mRecoilVelocity.y = 0.0f;
    mRecoilVelocity.z = 0.0f;
    mCutEffect.mEvent = NULL;
    mRollCutEffect.mEvent = NULL;
    mChargeEffect.mEvent = NULL;
    mTerritoryEffect.mEvent = NULL;
    mContactDelegate.mOwner = NULL;
    copy<2>((void*)mContactDelegate.mFunction, (void*)data_006A3678);
    field<s32>(this, 0x1AC) = (s32)data_006F4A64;
    mHitStopTimer = 0;
    mRollSize.reset(0.01f);
    mStartY = mPosition->y;
    mShape.mFlags |= 8;
    field<s32>(this, 0xF4) = (s32)&mShape;
    field<u16>(this, 0xFC) = -1;
    unk100 = (PlayerStateSwordDelegate*)&mContactDelegate;
    b1030 = mPlayer->mId;
    ((Collider*)((u8*)this + 0xE4))->setOwner(&b1030);
    unk105 = 5;
    unk106 = 0;
    unk114 = 0;
    s32 v3 = data_006A3670;
    s32 v4 = data_006A3674;
    mContactDelegate.mOwner = this;
    mContactDelegate.mFunction[0] = v3;
    mContactDelegate.mFunction[1] = v4;
    mHitJoint = mSword->mModel->findJoint("Hit");
}

PlayerStateSword::~PlayerStateSword()
{
    mSword->setModelScale(&mSwordScale);
    mMover->mBodyCheckAhead = 0.0f;
    xlink::EventELink* event = mChargeEffect.mEvent;
    if (event && event->mId == mChargeEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    mCutEffect.fade();
    xlink::EventELink* event2 = mRollCutEffect.mEvent;
    if (event2 && event2->mId == mRollCutEffect.mId) {
        event2->mFlags = event2->mFlags & ~0x44 | 8;
        event2->killEmitterSet();
    }
    xlink::EventELink* event3 = mTerritoryEffect.mEvent;
    if (event3 && event3->mId == mTerritoryEffect.mId) {
        event3->mFlags = event3->mFlags & ~0x44 | 8;
        event3->killEmitterSet();
    }
    mPlayer->mSwordReach = 3.40282347e38f;
    (((Collider*)(Collider*)((u8*)this + 0xE4)))->Collider::~Collider();
}

void SoundMgr::playSwordSwing()
{
    if (mPlayerActor) {
        const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_PL_Sword_SWING"))->cstr();
        s32 v = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
        s32 v2 = ((PlayerItems*)((u8*)mPlayerActor + 0x40C))->getSwordKind() + v;
        ActorBase* playerActor = mPlayerActor;
        if (playerActor) ((Actor*)playerActor)->playSE(v2, NULL);
    }
}

sead::Matrix34f* PlayerModel::getHeadMatrix()
{
    s32 headJoint = mHeadJoint;
    return &mModel->mSkeletonState->mMatrices[headJoint];
}

sead::Matrix34f* PlayerModel::getRootMatrix()
{
    s32 rootJoint = mRootJoint;
    return &mModel->mSkeletonState->mMatrices[rootJoint];
}

sead::Matrix34f* PlayerModel::getLeftShoulderMatrix()
{
    s32 leftShoulderJoint = mLeftShoulderJoint;
    return &mModel->mSkeletonState->mMatrices[leftShoulderJoint];
}

f32 PlayerAnim::getEndFrame()
{
    return mAnimator->mTracks->mEndFrame;
}

sead::Vector3f* PlayerPart::getModelScale()
{
    return &mModel->mScale;
}

bool PlayerState::checkWallAhead(ContactDelegate* onContact, f32 distance)
{
    s32 b68[11];
    sead::Vector3f start;
    sead::Vector3f end;
    s32 b24[4];
    s32 z;
    f32 x;
    s32 m;
    sead::Matrix34f* headMatrix = mPlayer->mModel->getHeadMatrix();
    start.x = headMatrix->m[0][3];
    m = bits(headMatrix->m[1][3]);
    start.y = flt(m);
    start.z = headMatrix->m[2][3];
    z = bits(start.z);
    field<s32>(b24, 0x0) = bits(start.x);
    field<s32>(b24, 0x4) = m;
    field<s32>(b24, 0x8) = z;
    makeVector(&end, *mAngle, distance);
    end.y = 0.0f;
    end.setAdd(end, start);
    field<s32>(b68, 0x0) = 0;
    field<s32>(b68, 0x8) = 0;
    field<s32>(b68, 0xC) = 0;
    field<s16>(b68, 0x10) = -1;
    field<s32>(b68, 0x18) = 0;
    field<f32>(b68, 0x24) = 0.0f;
    field<u8>(b68, 0x28) = 0;
    field<s32>(b68, 0x20) = (s32)b24;
    field<s32>(b68, 0x1C) = (s32)&end;
    field<u8>(b68, 0x29) = 1;
    field<s32>(b68, 0x14) = 0x19;
    field<s32>(b68, 0x4) = (s32)onContact;
    return sCollisionMgr->checkLine((SweepQuery*)b68, 0xF);
}

bool PlayerStateSword::isWallAhead(f32 distance)
{
    s32 b18;
    ContactDelegate contactDelegate;
    field<s32>(&contactDelegate, 0x0) = (s32)data_006F4D7C;
    s32 v = data_006A3390;
    s32 v2 = data_006A3394;
    contactDelegate.mOwner = &b18;
    contactDelegate.mFunction[0] = v;
    contactDelegate.mFunction[1] = v2;
    b18 = (s32)data_006EB14C;
    return checkWallAhead(&contactDelegate, distance);
}

s32 PlayerStateSword::getCameraTarget(sead::Vector3f* outPosition)
{
    s32 cameraTarget = PlayerState::getCameraTarget(outPosition);
    PlayerStateMgr* stateMgr = mStateMgr;
    s16 state = stateMgr->mState;
    if (state == 0x2C) {
        if ((u32)stateMgr->mStateTimer < 0x2D) return cameraTarget;
    } else if (state != 0x2E && state != 0x2F) {
        return cameraTarget;
    }
    cameraTarget = 8;
    return cameraTarget;
}
