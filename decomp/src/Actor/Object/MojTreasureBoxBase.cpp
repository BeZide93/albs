#include "Actor/Object/MojTreasureBoxBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/SandDiver.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojHeart.hpp"
#include "Actor/Object/MojTreasureBoxDelegate.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Object/TreasureBoxState.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

s32 MojTreasureBoxBase::startAction(ActionInfo* info)
{
    s32 v;
    if (unk475 != 0) {
        v = 0;
    } else {
        Animator* animator = mAnimator;
        unk475 = 1;
        if (animator) {
            AnimTrack* tracks = animator->mTracks;
            if (tracks->mFrame != 0.0f) {
                tracks->mFrame = 0.0f;
                tracks->mIsFrameSet = true;
            }
        }
        mModel->setMeshVisible(false, 0);
        mModel->setMeshVisible(false, 1);
        setFlag(1, true);
        removeInteractCollider();
        if (mIsTalkRequested == 1) {
            MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
            sMiniGameMgr2->mTreasureNum = (u8)sMiniGameMgr2->mTreasureNum + 1;
        }
        s32 actorId = getActorId();
        if (actorId != cActorId_MojTreasureBoxL) {
            playSE(sead::SafeString("SE_TreasureBox_OPEN"), NULL);
        } else {
            playSE(sead::SafeString("SE_TreasureBoxL_OPEN"), NULL);
        }
        if (mIsTalkRequested != 1) {
            info->mItemId = mArgs[0];
        } else {
            s32 treasureItem = sMiniGameMgr->getTreasureItem(mArgs[0]);
            info->mItemId = treasureItem;
            if (treasureItem == 8) sEventMgr->setFlag(0x3E1, true);
        }
        v = 1;
    }
    return v;
}

bool MojTreasureBoxBase::preCalc()
{
    s32 result;
    s32 isReady = Actor::preCalc();
    if (mIsTalkRequested == 1 && !sPlayerMgr->isGetDemoRunning()) {
        result = 1;
    } else {
        result = isReady;
    }
    return result;
}

void MojTreasureBoxBase::changeState(TreasureBoxState state)
{
    s32 b40;
    sead::Vector3f lightPosition;
    sead::Vector3f vector;
    sead::Vector3f lightOffset;
    Actor* actor;
    f32 x;
    switch (state) {
    case cTreasureBoxState_Hidden:
        mPosition.y += 3.0f;
        mCollisionBody->mIsEnabled = false;
        mModel->setVisible(false);
        break;
    case cTreasureBoxState_Fall:
        mCollisionBody->mIsEnabled = true;
        mModel->setVisible(true);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        if (unk477 == 0) unk477 = 1;
        break;
    case cTreasureBoxState_OnActor:
        actor = sActorMgr->mTable.findById(mBaseActorId);
        if (actor) {
            Actor* actor2 = sead::DynamicCast<Actor>(actor);
            if (actor2) mBaseOffset.setSub(mPosition, actor2->mPosition);
        }
        mCollisionBody->mIsEnabled = true;
        mModel->setVisible(true);
        break;
    case cTreasureBoxState_Land:
        mLandTimer = 0;
        break;
    case cTreasureBoxState_Wait:
        mCollisionBody->mIsEnabled = true;
        mModel->setVisible(true);
        mBaseActorId = 0;
        break;
    case cTreasureBoxState_Buried:
        mCollisionBody->mIsEnabled = false;
        mModel->setVisible(true);
        mSandDiver.mIgnoredActorId = cActorId_MassRockLDark;
        mSandDiver.hide();
        break;
    case cTreasureBoxState_PlacedInSand:
        mCollisionBody->mIsEnabled = true;
        mModel->setVisible(true);
        mSandDiver.startInSand();
        break;
    case cTreasureBoxState_MiniGame:
        removeInteractCollider();
        mCollisionBody->mIsEnabled = false;
        mModel->setVisible(false);
        break;
    default:
        break;
    }
    ActorModel* model = mModel;
    if (model->mIsVisible && mHasLight) {
        rotateVector(&lightOffset, &model->mMatrix, &sMojTreasureBoxLightOffset);
        vector.setAdd(lightOffset, mPosition);
        lightPosition = vector;
        EffectLight* secondEffectLight = sLightMgr->mSecondEffectLight;
        b40 = mId;
        secondEffectLight->start(cEffectLightKind_TreasureBox, &b40, &lightPosition);
    }
    mState = state;
}

void MojTreasureBoxBase::executeFall()
{
    sead::Vector3f offset;
    CameraEvent* cameraEvent = mCameraEvent;
    Event* current = sEventMgr->mCurrent;
    if (current && current == cameraEvent) {
        cameraEvent = (CameraEvent*)mInteractShape;
        if (cameraEvent) {
            f32 fallSpeed = mVelocity.y - 0.005f;
            mVelocity.y = fallSpeed;
            if (-0.2f > fallSpeed) fallSpeed = -0.2f;
            mPosition.y = fallSpeed + mPosition.y;
            f32 halfHeight = mHalfHeight;
            offset.x = 0.0f;
            offset.y = halfHeight;
            offset.z = 0.0f;
            moveAndCollide(&mPosition, &offset, 0xDDF, mHalfHeight);
            cameraEvent = (CameraEvent*)isOnGround();
            if (cameraEvent) {
                playSE(sead::SafeString("SE_TreasureBox_BOUND"), NULL);
                changeState(cTreasureBoxState_Land);
            }
        }
    }
}

void MojTreasureBoxBase::executeLand()
{
    if (!isPlayingSE("SE_TreasureBox_BOUND")) {
        if (mLandTimer == 0x14) {
            s32 floatArg = bits(mFloatArg);
            if (floatArg == 0x3F800000) {
                sSoundMgr->playRiddleSound(1);
            } else {
                if (floatArg != 0x40000000) goto L3A;
                sSoundMgr->playRiddleSound(0);
            }
        }
        if (mLandTimer > 0x14 && (mFloatArg == 0.0f || !sSoundMgr->isReadingRiddle())) {
            mCameraEvent->requestEnd(mCameraEndFrames);
            registerInteractCollider();
            unk477 = 3;
            changeState(cTreasureBoxState_Wait);
        }
    L3A:;
        mLandTimer++;
    }
}

void MojTreasureBoxBase::findBaseActor()
{
    sead::Vector3f offset;
    f32 halfHeight;
    f32 halfHeight2;
    f32 movedHeight;
    f32 startX;
    f32 startZ;
    f32 startY;
    s32 isFirstTry;
L0_0:;
    s32 args = (u16)mArgs[1];
    mBaseActorId = 0;
    if (args == 0) goto L53;
L9:;
    isFirstTry = 1;
    movedHeight = 0.0f;
L15:;
    halfHeight = mHalfHeight;
    offset.x = 0.0f;
    offset.y = halfHeight;
    offset.z = 0.0f;
    moveAndCollide(&mPosition, &offset, 0xDDF, mHalfHeight);
    if (mPosition.x == mStartPosition.x && mPosition.z == mStartPosition.z) goto L2B;
    goto L29;
L2B:;
    if (mBaseActorId == 0) goto L35;
L2E:;
    changeState(cTreasureBoxState_OnActor);
    mFlags &= ~9;
    goto L4F;
L29:;
    mBaseActorId = 0;
L35:;
    halfHeight2 = mHalfHeight;
    movedHeight = movedHeight + halfHeight2 * 0.25f;
    mPosition.y = mPosition.y - halfHeight2 * 0.25f;
    if (isFirstTry == 0 || movedHeight < 7.5f) goto L4C;
L3F:;
    startX = mStartPosition.x;
    startZ = mStartPosition.z;
    startY = mStartPosition.y + 7.5f;
    mPrevPosition.x = startX;
    movedHeight = 0.0f;
    isFirstTry = 0;
    mPrevPosition.y = startY;
    mPrevPosition.z = startZ;
    mPosition.x = startX;
    mPosition.y = startY;
    mPosition.z = startZ;
L12:;
    if (mBaseActorId != 0) goto L4C;
    goto L15;
L4C:;
    if (movedHeight < 7.5f) goto L12;
L4F:;
    if (movedHeight >= 7.5f) goto L51_1;
    goto L53;
L51_1:;
    mPosition.y = mStartPosition.y;
L53:;
}

void MojTreasureBoxBase::postCalc(s32 result)
{
    sead::Vector3f lightPosition;
    sead::Vector3f vector;
    sead::Vector3f lightOffset;
    s32 b1c[2];
    Actor* actor;
    if (!sPlayerMgr->isGetDemoRunning()) {
        switch (mState) {
        case cTreasureBoxState_Hidden:
            if (!isFlagOn(0)) goto L60;
            break;
        case cTreasureBoxState_Fall:
            executeFall();
            goto L60;
        case cTreasureBoxState_OnActor:
            actor = sActorMgr->mTable.findById(mBaseActorId);
            if (actor) {
                Actor* actor2 = sead::DynamicCast<Actor>(actor);
                if (!actor2) goto L60;
                mPosition.setAdd(mBaseOffset, actor2->mPosition);
                goto L60;
            }
            break;
        case cTreasureBoxState_Land:
            executeLand();
            goto L60;
        case cTreasureBoxState_Buried: case cTreasureBoxState_PlacedInSand:
            mSandDiver.update();
            mSandDiver.collide(NULL);
            goto L60;
        case cTreasureBoxState_MiniGame:
            executeMiniGame();
            goto L60;
        case cTreasureBoxState_Wait: default:
            goto L60;
        }
        changeState(cTreasureBoxState_Fall);
    L60:;
        updateModel();
    }
    if (mModel->mIsVisible && mHasLight) {
        EffectLight* secondEffectLight = sLightMgr->mSecondEffectLight;
        s32 currentRoom = sMapMgr->getCurrentRoom();
        if (currentRoom == mRoom) {
            rotateVector(&lightOffset, &mModel->mMatrix, &sMojTreasureBoxLightOffset);
            field<s32>(b1c, 0x0) = mId;
            secondEffectLight->start(cEffectLightKind_TreasureBox, (s32*)b1c, &lightOffset);
            vector.setAdd(lightOffset, mPosition);
            lightPosition = vector;
            field<s32>(b1c, 0x0) = mId;
            secondEffectLight->setPosition(cEffectLightKind_TreasureBox, (s32*)b1c, &lightPosition);
        }
    }
    Actor::postCalc(result);
}

void MojTreasureBoxBase::updateModel()
{
    Shadow* shadow;
    s32 isShadowVisible;
    Shadow* shadow2;
    Animator* animator = mAnimator;
    if (animator && unk475 == 0) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    TreasureBoxState state = mState;
    if (state == cTreasureBoxState_Hidden) {
        shadow = mShadow;
        if (!shadow) goto L2A;
        isShadowVisible = 0;
    } else {
        if (state == cTreasureBoxState_MiniGame) goto L26;
        shadow = mShadow;
        if (!shadow) goto L2A;
        isShadowVisible = 1;
    }
    shadow->setVisible(isShadowVisible);
L26:;
    shadow2 = mShadow;
    if (shadow2) shadow2->setPosition(&mPosition);
L2A:;
    CollisionShape* interactShape = mInteractShape;
    if (!interactShape) return;
    interactShape->mPosition = mPosition;
    CollisionShape* interactShape2 = mInteractShape;
    interactShape2->mPosition.y += mHalfHeight;
    CollisionShape* interactShape3 = mInteractShape;
    interactShape3->mPosition.z -= 0.1f;
    mCollisionBody->update();
}

void MojTreasureBoxBase::executeMiniGame()
{
    s32 param[177];
    sead::Vector3f demonPosition;
    s32 demonKind;
    f32 y;
    f32 z;
    f32 x;
    s32 rupeeKind;
    bool v = sMenuMgr->isWipeClosed();
    u8 isOpen = unk475;
    if (v) {
        if (isOpen == 1) {
            unk475 = 0;
            mModel->setMeshVisible(true, 0);
            mModel->setMeshVisible(true, 1);
            setFlag(1, false);
        } else {
            Shadow* shadow = mShadow;
            if (shadow) shadow->setVisible(true);
            mCollisionBody->mIsEnabled = true;
            mModel->setVisible(true);
        }
        registerInteractCollider();
        return;
    }
    if (isOpen == 0) {
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        if (sMiniGameMgr2->mKind == cMiniGameKind_Treasure && sMiniGameMgr2->mTreasureNumMax <= sMiniGameMgr2->mTreasureNum) {
            Animator* animator = mAnimator;
            unk475 = 1;
            if (animator) {
                AnimTrack* tracks = animator->mTracks;
                if (tracks->mFrame != 0.0f) {
                    tracks->mFrame = 0.0f;
                    tracks->mIsFrameSet = true;
                }
            }
            mModel->setMeshVisible(false, 0);
            mModel->setMeshVisible(false, 1);
            setFlag(1, true);
            removeInteractCollider();
            s32 treasureItem = sMiniGameMgr->getTreasureItem(mArgs[0]);
            if (treasureItem == 0x2E) {
                rupeeKind = 4;
            } else {
                if (treasureItem > 0x2E) {
                    if (treasureItem == 0x3A) {
                        demonKind = 1;
                    } else if (treasureItem == 0x3B) {
                        demonKind = 0;
                    } else {
                        if (treasureItem != 0x3C) return;
                        demonKind = 2;
                    }
                    y = mPosition.y;
                    z = mPosition.z;
                    demonPosition.x = mPosition.x;
                    demonPosition.y = y;
                    demonPosition.z = z;
                    demonPosition.z = z - 0.1f;
                    demonPosition.y = y + 0.5f;
                    ObjDemonBase::create(&demonPosition, (u8)demonKind, 2, -1);
                    return;
                }
                if (treasureItem == 5) {
                    rupeeKind = 2;
                } else if (treasureItem == 6) {
                    rupeeKind = 0;
                } else {
                    if (treasureItem == 8) {
                        ((ActorParam*)param)->mAngleY = 0;
                        ((ActorParam*)param)->mAngleZ = 0;
                        ((ActorParam*)param)->mAngleX = 0;
                        ((ActorParam*)param)->mPlacementType = 0;
                        ((ActorParam*)param)->mParentId = 0;
                        field<s32>(((ActorParam*)param), 0x2C0) = 0;
                        ((ActorParam*)param)->reset();
                        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MojHeartPiece);
                        ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
                        f32 y2 = mPosition.y;
                        f32 z2 = mPosition.z;
                        ((ActorParam*)param)->mPosition.x = mPosition.x;
                        ((ActorParam*)param)->mPosition.y = y2;
                        ((ActorParam*)param)->mPosition.z = z2;
                        ((ActorParam*)param)->mPosition.y = y2 + 0.2f;
                        ((ActorParam*)param)->mPosition.z = z2 - 0.05f;
                        ((ActorParam*)param)->mAngleY = 0;
                        sActorMgr->requestSpawn(((ActorParam*)param));
                        return;
                    }
                    if (treasureItem != 0x2D) return;
                    rupeeKind = 5;
                }
            }
            spawnRupee(&mPosition, (u8)rupeeKind, 3, (sead::Vector3f*)&sead::Vector3f::zero, -1);
        }
    }
}

void MojTreasureBoxBase::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f cameraTarget;
    if (unk477 == 1) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 angleX = flt(sCameraParams[7].mAngleX);
        f32 angleY = flt(sCameraParams[7].mAngleY);
        f32 distance = sCameraParams[7].mDistance;
        f32 levelDistance = sCameraParams[7].mStereoParam.mLevelDistance;
        f32 factor = sCameraParams[7].mStereoParam.mFactor;
        f32 x = data_00708BEC;
        f32 x2 = sCameraParams[7].mAtOffset.x;
        cameraParam.mFovy = sCameraParams[7].mFovy;
        (f32&)cameraParam.mAngleX = angleX;
        (f32&)cameraParam.mAngleY = angleY;
        cameraParam.mDistance = distance;
        cameraParam.mStereoParam.mLevelDistance = levelDistance;
        cameraParam.mStereoParam.mFactor = factor;
        field<f32>(&cameraParam, 0x18) = x;
        cameraParam.mAtOffset.x = x2;
        s32 v = data_00708BFC;
        copy<2>(&cameraParam.mAtOffset.y, (void*)data_00708BF4);
        field<s32>(&cameraParam, 0x28) = v;
        cameraParam.mAngleY = camera->mAngleY;
        cameraTarget.setAdd(mPosition, cameraParam.mAtOffset);
        if (sCameraMgr->hasDistance()) {
            cameraParam.mStartFrames = 0;
            if (hasCameraFocusOnFlag()) {
                cameraParam.mEndFrames = 1;
                sCameraMgr->mIsNextFocusWaiting = true;
            } else {
                cameraParam.mEndFrames = 0;
            }
            cameraParam.mAngleY = 0;
        }
        mCameraEndFrames = cameraParam.mEndFrames;
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&cameraTarget, &cameraParam, false)) unk477 = 2;
    }
}

bool MojTreasureBoxBase::isInRange()
{
    s32 result;
    if (mIsAlwaysInRange) {
        result = 1;
    } else {
        s32 isNear = InteractActor::isInRange();
        TreasureBoxState state = mState;
        if (state != cTreasureBoxState_Hidden && state != cTreasureBoxState_MiniGame) {
            mModel->setVisible(isNear);
            mCollisionBody->mIsEnabled = isNear;
        }
        result = isNear;
    }
    return result;
}

bool MojTreasureBoxBase::onBodyContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjSandPillar) return false;
    }
    if ((contact->mAttribute & 0x7E0) != 0x160) {
        recordContact(&mContactFlags, contact);
        Actor* actor2 = (Actor*)mBaseActorId;
        s32 v3 = 0;
        if ((u32)(s32)actor2 == (u32)v3) {
            actor2 = (Actor*)isOnGround();
            v3 = 0;
            if ((u32)(s32)actor2 != (u32)v3) {
                actor2 = (Actor*)contact->mOtherId;
                v3 = 0;
                if ((u32)(s32)actor2 != (u32)v3) {
                    actor2 = actor;
                    v3 = 0;
                    if ((u32)(s32)actor2 != (u32)v3) {
                        Actor* actor3 = sead::DynamicCast<Actor>(actor);
                        actor2 = actor3;
                        v3 = 0;
                        if ((u32)(s32)actor2 != (u32)v3) mBaseActorId = contact->mOtherId;
                    }
                }
            }
        }
        s32 isSolid = lsl(1, contact->mAttribute & 0x1F) & 0x5F;
        if (isSolid != 0) isSolid = 1;
        return isSolid;
    }
    return false;
}

void MojTreasureBoxBase::calc()
{
    if (mState != cTreasureBoxState_Wait) return;
    findBaseActor();
}

MojTreasureBoxBase::MojTreasureBoxBase(ActorParam* param, const char* animName)
    : InteractActor(param),
      mLandTimer(0),
      mHasLight(false),
      mIsAlwaysInRange(false),
      mState(cTreasureBoxState_Wait),
      mModel(NULL),
      mAnimator(NULL),
      mHalfHeight(1.0f),
      mCollisionBody(new CollisionBody()),
      mCameraEvent(new CameraEvent("\225\363\224\240\203\103\203\170\203\223\203\147" /* 宝箱イベント */, mId, 7, true)),
      mBaseActorId(0),
      mSandDiver((EnemyBase*)this, &mPosition, false, 0.7f, 0.5f),
      mCameraEndFrames(0),
      mShadow(NULL)
{
    unk475 = 0;
    mIsTalkRequested = (sMiniGameMgr->mFlags & 8) != 0;
    unk477 = 0;

    if (animName == NULL) {
        mModel = createModel(0, 0, 0, true, 0, 0);
    } else {
        mModel = createModel(1, 0, 0, true, 0, 0);
        mAnimator = new Animator(1, sEmptyString, 1);
        mAnimator->loadResource(0, animName, mProfile->mModelResources[0]);
        mAnimator->createBuffers(-1, -1, NULL);
        AnimRequest request(0, 10, false);
        mAnimator->play(&request);
    }

    mContactDelegate = (ContactDelegate*)&mBodyDelegate;
    createInteractShape(0);
    registerInteractCollider();
    if (mInteractShape != NULL) mHalfHeight = getShapeHalfSize(0, 1);
    mInteractShape->mAttribute = 0x60;
    mInteractShape->mFlags = mInteractShape->mFlags & ~0x700 | 0x200;
    mInteractShape->mFlags = mInteractShape->mFlags & ~0x1800 | 0x1000;
    mInteractShape->mFlags |= 0x80;
    mCollisionBody->mShape = mInteractShape;
    s32 ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->update();
    mCollisionBody->mRoom = mRoom;
    sCollisionMgr->addBody(mCollisionBody, 1);

    mHasLight = mArgs[2] == 1;
    TreasureBoxState state = cTreasureBoxState_Wait;
    bool hasAppearFlag = mFlagNums[0] != 0;
    bool isAppearFlagOn = isFlagOn(0);
    if (mArgs[3] == 1) {
        state = cTreasureBoxState_Buried;
        removeInteractCollider();
    } else if (mArgs[3] == 2) {
        state = cTreasureBoxState_PlacedInSand;
    }
    if (mIsTalkRequested) {
        state = cTreasureBoxState_MiniGame;
    } else if (state == cTreasureBoxState_Wait) {
        if (hasAppearFlag && !isAppearFlagOn) state = cTreasureBoxState_Hidden;
    } else if (hasAppearFlag && isAppearFlagOn) {
        // Out of the sand already.
        if (state == cTreasureBoxState_Buried) {
            registerInteractCollider();
        } else {
            mPosition.y += 2.5f;
        }
        state = cTreasureBoxState_Wait;
    }
    changeState(state);

    if (isFlagOn(1)) {
        // It has been opened.
        unk475 = 1;
        if (mAnimator != NULL) {
            AnimTrack* track = mAnimator->mTracks;
            if (track->mFrame != 0.0f) {
                track->mFrame = 0.0f;
                track->mIsFrameSet = true;
            }
        }
        mModel->setMeshVisible(false, 0);
        mModel->setMeshVisible(false, 1);
        setFlag(1, true);
        removeInteractCollider();
        if (mIsTalkRequested) sMiniGameMgr->mTreasureNum++;
    }
    updateModel();

    mBaseActorId = 0;
    mBodyDelegate = MojTreasureBoxDelegate(this, &MojTreasureBoxBase::onBodyContact);
    registerEventReceiver();
    if (mArgs[1] != 2) mFlags |= 9;
    if (mArgs[3] == 1) mIsAlwaysInRange = true;
}

void SandDiver::startInSand()
{
    if (mState == cSandDiverState_Above) {
        f32 maxDepth = mMaxDepth;
        mState = (SandDiverState)5;
        mDepth = maxDepth;
    }
}

s32 MiniGameMgr::getTreasureItem(s32 index)
{
    s32 item;
    sead::PtrArrayImpl* treasureItems = mTreasureItems;
    if (treasureItems) {
        s32 itemNum = treasureItems->mPtrNum;
        if (itemNum > index) {
            item = field<s16>((u32)itemNum > (u32)index ? treasureItems->mPtrs[index] : NULL, 0x0);
            return item;
        }
    }
    item = -1;
    return item;
}

s32 MojTreasureBoxBase::getAction(ActionInfo* info)
{
    s32 v;
    s32 args;
    if (unk475 != 0) {
        v = 0;
    } else {
        if (mIsTalkRequested != 1) {
            args = mArgs[0];
        } else {
            args = sMiniGameMgr->getTreasureItem(mArgs[0]);
        }
        info->mItemId = args;
        v = 1;
    }
    return v;
}
