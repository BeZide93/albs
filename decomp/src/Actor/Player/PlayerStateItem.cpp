#include "Actor/Player/PlayerStateItemParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Npc/NpcShopManKinStaStates.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerBottle.hpp"
#include "Actor/Player/PlayerFruitEscape.hpp"
#include "Actor/Player/PlayerFruitStop.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerKandelaar.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateItem.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/BellEvent.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Input/ControllerBase.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/SpeakerKind.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_006A33B0;
extern s32 data_006A33B4;
extern u8 data_006A33B8[];

bool BellEvent::endMiss()
{
    mStateMachine.change(cState_End);
    sMenuMgr->closeWarpMap();
    return true;
}

bool PlayerItems::emptyBottle(ItemId item)
{
    if ((u32)(item - 0x12) <= 4) {
        s32 v = (s32)((u8*)this + item * 4);
        if (field<s32>(v, 0x28) != 0) {
            field<s32>(v, 0x94) = 0;
            return true;
        }
    }
    return false;
}

void PlayerStateMgr::clearBellStarted()
{
    mHasStartedBell = false;
}

void PlayerMgr::setHeldItemRaised(bool isRaised)
{
    mStateMgr->setHeldItemRaised(isRaised);
}

void PlayerStateMgr::setHeldItemRaised(bool isRaised)
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Talk) {
        field<u8>(mCurrentState, 0x8B) = isRaised;
    } else if (!isRaised) {
        mIsHeldItemLowered = true;
    }
}

bool PlayerStateMgr::startEatingApple(bool isRed)
{
    s16 state = mState;
    if ((state == 0 || state == 1) && mPlayer->mCarriedId == 0) {
        mIsEatingApple = true;
        mIsAppleRed = isRed;
        mModel->mUpperAnim.play(cPlayerAnim_AppleBite, true, true, 6);
    }
    return true;
}

void ObjFlatLightArrow::spawn(sead::Vector3f* position, sead::Vector3f* direction)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFlatLightArrow);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mArgs[0] = toInt(direction->x * 10.0f);
    ((ActorParam*)param)->mArgs[1] = toInt(direction->y * 10.0f);
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void PlayerStateItem::enter(PlayerStateChange* change)
{
    s32 b1028[2];
    sead::Vector3f handPosition;
    PlayerPart* bottle;
    PlayerBottle* playerBottle;
    s32 bottleIndex;
    BottleContent bottleContent;
    PlayerPart* bottle2;
    PlayerBottle* playerBottle2;
    PlayerPart* kandelaar;
    PlayerPart* bottle3;
    PlayerBottle* playerBottle3;
    s32 hasRequested;
    sead::Vector3f* position;
    PlayerPart* fruitStop;
    PlayerKandelaar* playerKandelaar;
    PlayerFruitStop* playerFruitStop;
    s32 bottleIndex2;
    BottleContent bottleContent3;
    s32 isRed;
    PlayerStateMgr* stateMgr;
    sead::Vector3f* velocity;
    BottleContent bottleContent5;
    s32 bottleIndex3;
    PlayerModel* model;
    f32 x;
    EffectLight* effectLight;
    sead::Matrix34f* rightHandMatrix;
    switch (change->mState - 0x9C) {
    case 0:
        kandelaar = mKandelaar;
        playerKandelaar = sead::DynamicCast<PlayerKandelaar>(kandelaar);
        playerKandelaar->startSwing();
        playerKandelaar->mIsSwinging = true;
        rightHandMatrix = mModel->getRightHandMatrix();
        handPosition.x = rightHandMatrix->m[0][3];
        handPosition.y = rightHandMatrix->m[1][3];
        handPosition.z = rightHandMatrix->m[2][3];
        effectLight = sLightMgr->mEffectLight;
        field<s32>(b1028, 0x4) = mPlayer->mId;
        effectLight->start(cEffectLightKind_Kandelaar, (s32*)((s32)b1028 + 4), &handPosition);
        mTargetAngle = mInput->getStickAngle(*mAngle);
        if ((u32)mPlayer->mItems.mLevels[12] < 3) {
            sSoundMgr->playSystemSE("SE_PL_Kandelaar_SWING", NULL);
        } else {
            sSoundMgr->playSystemSE("SE_PL_Kandelaar_SWING_Lv2", NULL);
        }
        break;
    case 1:
        mNetHitJoint = mNet->mModel->findJoint("Hit");
        mHasCaught = false;
        mIsFirstContact = true;
        if ((u32)mPlayer->mItems.mLevels[13] < 3) {
            sSoundMgr->playSystemSE("SE_PL_Net_SWING", NULL);
        } else {
            sSoundMgr->playSystemSE("SE_PL_Net_SWING_Lv2", NULL);
        }
        mStateMgr->mCanPlayIdleAnim = false;
        return;
    case 2:
        bottle = mBottle;
        playerBottle = sead::DynamicCast<PlayerBottle>(bottle);
        bottleIndex = change->mArg[0];
        mBottleIndex = bottleIndex;
        bottleContent = mPlayer->mItems.getBottleContent((ItemId)(bottleIndex + 0x12));
        mBottleContent = bottleContent;
        mHasRequestedEvent = false;
        switch (bottleContent) {
        case cBottleContent_Empty: case cBottleContent_Message:
            playerBottle->startEmpty();
            break;
        case cBottleContent_PotionRed:
            playerBottle->startDrinkRed();
            break;
        case cBottleContent_PotionBlue:
            playerBottle->startDrinkBlue();
            break;
        case cBottleContent_PotionPurple:
            playerBottle->startDrinkPurple();
            mIsWaitEventWanted = true;
            break;
        case cBottleContent_PotionYellow:
            playerBottle->startDrinkYellow();
            break;
        case cBottleContent_Heart:
            playerBottle->startDrinkHeart();
            break;
        case cBottleContent_Milk: case cBottleContent_MilkMatured:
            playerBottle->startDrinkMilk();
            break;
        case cBottleContent_Fairy: case cBottleContent_Bee: case cBottleContent_GoldenBee: case cBottleContent_AppleRed: case cBottleContent_AppleGreen: default:
            break;
        }
        break;
    case 3:
        mBottleIndex = change->mArg[0];
        bottle2 = mBottle;
        playerBottle2 = sead::DynamicCast<PlayerBottle>(bottle2);
        playerBottle2->startReleaseFairy();
        break;
    case 4:
        mBottleIndex = change->mArg[0];
        bottle3 = mBottle;
        playerBottle3 = sead::DynamicCast<PlayerBottle>(bottle3);
        playerBottle3->startReleaseBee();
        break;
    case 5:
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_BELL"), NULL);
        hasRequested = 0;
        goto L155;
    case 6:
        hasRequested = 0;
        mIsBellEventWanted = true;
        goto L155;
    case 7:
        mStateMgr->mIsCameraEventWanted = true;
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_OPEN_MAP"), NULL);
        return;
    case 8:
        mTargetAngle = mInput->getStickAngle(*mAngle);
        return;
    case 9:
        mStateMgr->mIsUsingHintGlasses = true;
        sSoundMgr->playSystemSE("SE_PL_Glasses_ON", NULL);
        return;
    case 10:
        mIsEscapeWanted = false;
        position = mPosition;
        mEscapePosition.x = position->x;
        mEscapePosition.y = position->y;
        mEscapePosition.z = position->z;
        mStateMgr->mCanPlayIdleAnim = false;
        mIsEscapeEventWanted = true;
        mHasRequestedEvent = false;
        return;
    case 11:
        fruitStop = mFruitStop;
        playerFruitStop = sead::DynamicCast<PlayerFruitStop>(fruitStop);
        playerFruitStop->mIsUsed = false;
        sSoundMgr->playSystemSE("SE_PL_USE_FRUIT_DAHLIAN", NULL);
        sSoundMgr->playRandomVoice("SE_PV_USE_FRUIT_DAHLIAN", NULL);
        mStateMgr->mCanPlayIdleAnim = false;
        return;
    case 12:
        bottleIndex2 = change->mArg[0];
        mBottleIndex = bottleIndex2;
        bottleContent3 = mPlayer->mItems.getBottleContent((ItemId)(bottleIndex2 + 0x12));
        mBottleContent = bottleContent3;
        stateMgr = mStateMgr;
        if (bottleContent3 == cBottleContent_AppleRed) isRed = 1;
        if (bottleContent3 != cBottleContent_AppleRed) isRed = 0;
        stateMgr->startEatingApple(isRed);
        return;
    case 13:
        velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        bottleIndex3 = change->mArg[0];
        mBottleIndex = bottleIndex3;
        bottleContent5 = mPlayer->mItems.getBottleContent((ItemId)(bottleIndex3 + 0x12));
        mBottleContent = bottleContent5;
        mHasRequestedEvent = false;
        mIsMessageEventWanted = true;
        mIsEventStarted = false;
        if (bottleContent5 != cBottleContent_MilkMatured) return;
        model = mModel;
        model->mUpperAnim.play(cPlayerAnim_Wait, true, true, 6);
        model->mLowerAnim.play(cPlayerAnim_Wait, true, true, 6);
        return;
    case 14:
        mKinStaId = change->mArg[1];
        mModel->setFace(2);
        sSoundMgr->playRandomVoice("SE_PV_NOT_MOVE", NULL);
        mStartY = mPosition->y;
        return;
    case 15:
        sSoundMgr->playSystemSE("SE_LightArrow_SET", NULL);
        return;
    default:
        return;
    }
    mStateMgr->mCanPlayIdleAnim = false;
    return;
L155:;
    mHasRequestedEvent = hasRequested;
    return;
}

void PlayerStateItem::placeBomb(s32 angle)
{
    s32 query[15];
    s32 b94[11];
    sead::Vector3f bombPosition;
    sead::Vector3f ahead;
    sead::Vector3f aheadPosition;
    sead::Vector3f sum;
    s32 b2c;
    s32 b14;
    b14 = angle;
    mPlayer->mMagic->useBomb();
    bombPosition = *mPosition;
    makeVector(&ahead, b14, 1.0f);
    ahead.y = 0.0f;
    sum.setAdd(bombPosition, ahead);
    aheadPosition = sum;
    bool hasLanding = hasLandingAhead(&b14, 0.5f, 0.1f);
    field<s32>(b94, 0x0) = 0;
    field<s32>(b94, 0x4) = 0;
    field<s32>(b94, 0x8) = 0;
    field<s32>(b94, 0x14) = 0xFF;
    field<s32>(b94, 0xC) = 0;
    field<s16>(b94, 0x10) = -1;
    field<s32>(b94, 0x18) = 0;
    field<s32>(b94, 0x1C) = 0;
    field<s32>(b94, 0x20) = 0;
    field<f32>(b94, 0x24) = 0.0f;
    field<u8>(b94, 0x28) = 0;
    field<u8>(b94, 0x29) = 1;
    memcpy(query, b94, 0x2A);
    field<f32>(query, 0x2C) = 0.4f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.45000002f;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0x20) = (s32)mPosition;
    field<s32>(query, 0x1C) = (s32)&aheadPosition;
    field<s32>(query, 0x14) = 0xDDF;
    if (!sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f) && (hasLanding ^ 1) != 0) bombPosition = aheadPosition;
    s32 query2 = sPlayerMgr->getItemLevel(2);
    b2c = mPlayer->mId;
    setBomb(&bombPosition, b14, 0, &b2c, query2);
}

bool PlayerStateItem::onContact(ContactInfo* contact)
{
    s32 result;
    if ((u16)mStateMgr->mState == 0x9D) {
        HitAttr* queryAttr = contact->mQueryAttr;
        if (queryAttr && (u8)(u16)queryAttr->mDamages[14] != 0 && (contact->mOtherFlags & 0x200000) != 0) {
            bool isFirstContact = mIsFirstContact;
            mIsFirstContact = false;
            if (!isFirstContact) {
                result = 0;
                return result;
            }
        }
    }
    result = 1;
    return result;
}

void PlayerStateItem::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    if (mIsEscapeWanted && sStageMgr->requestEscape(cFaderKind_Wipe)) {
        mIsEscapeWanted = false;
        mStateMgr->mStateCameraEvent->requestEnd(0);
    }
    if (mIsMessageEventWanted) {
        cameraParam.mAngleX = 0;
        cameraParam.mAngleY = 0;
        sCameraMgr->mCamera->getParam(&cameraParam);
        CameraEvent* stateCameraEvent = mStateMgr->mStateCameraEvent;
        sead::Vector3f* at = sCameraMgr->getAt();
        stateCameraEvent->requestWithCamera(at, &cameraParam, false);
        mIsMessageEventWanted = false;
        mHasRequestedEvent = true;
    }
    if (mIsWaitEventWanted) {
        mStateMgr->mWaitEvent->request(0x46);
        mIsWaitEventWanted = false;
        mHasRequestedEvent = true;
    }
    if (mIsBellEventWanted) {
        BellEvent* bellEvent = mStateMgr->mBellEvent;
        bellEvent->mHasMissed = true;
        bellEvent->CameraEvent::requestWithoutCamera(false);
        mIsBellEventWanted = false;
        mHasRequestedEvent = true;
    }
    if (mIsEscapeEventWanted) {
        CameraEvent* stateCameraEvent2 = mStateMgr->mStateCameraEvent;
        stateCameraEvent2->requestWithoutCamera(false);
        mHasRequestedEvent = true;
        mIsEscapeEventWanted = false;
    }
}

void PlayerStateItem::setColliderActive(bool isActive)
{
    s32 v3;
    CollisionMgr* sCollisionMgr2 = sCollisionMgr;
    bool isColliderActive = mIsColliderActive;
    if (!isActive) {
        if (!isColliderActive) return;
        sCollisionMgr2->removeCollider(&mCollider);
        v3 = 0;
    } else {
        if (isColliderActive) return;
        sCollisionMgr2->addGlobalCollider(&mCollider, 0xC);
        v3 = 1;
    }
    mIsColliderActive = v3;
}

bool PlayerStateItem::startNetRecoil(sead::Vector3f* position, f32 power)
{
    sead::Vector3f knockBack;
    sead::Vector3f delta;
    sead::Vector3f toShape;
    if (mNetRecoilFrames != 0 || !(power > 0.0f)) return false;
    toShape.setSub(*mPosition, mShape.mPosition);
    delta.setSub(*mPosition, *position);
    knockBack = delta;
    knockBack.normalize();
    knockBack.setMul(knockBack, power * 0.4f);
    sead::Vector3f* velocity = mVelocity;
    velocity->setAdd(*velocity, knockBack);
    f32 upperSpeed = mModel->mUpperAnim.getSpeed();
    mModel->mUpperAnim.setSpeed(upperSpeed * 0.5f);
    f32 lowerSpeed = mModel->mLowerAnim.getSpeed();
    mModel->mLowerAnim.setSpeed(lowerSpeed * 0.5f);
    mNetRecoilFrames = 0x14;
    mHasNetRecoiled = true;
    mNetRecoilY = mPosition->y;
    return true;
}

void PlayerStateItem::execute(PlayerStateId state, bool isInEvent)
{
    s32 b8c[24];
    PlayerKandelaar* playerKandelaar;
    PlayerObject* player2;
    bool v130;
    Course course6;
    s32 isDone;
    bool v141;
    Course course7;
    ShadowLinkMgr* sShadowLinkMgr4;
    s32 bottleItem3;
    PlayerObject* player3;
    sead::Vector3f* velocity7;
    EventMgr* sEventMgr5;
    CameraEvent* stateCameraEvent2;
    Event* current4;
    BottleContent bottleContent4;
    Actor* actor;
    Actor* actor2;
    s32 targetAngle;
    bool v179;
    f32 speed;
    sead::Vector3f* moveInput;
    bool isReleased;
    bool isFalling2;
    s32 netRecoilFrames;
    bool isFalling;
    f32 x;
    bool isNetSwingDone;
    s32 nextState2;
    ShadowLinkMgr* sShadowLinkMgr2;
    s32 medalCondition;
    bool v78;
    PlayerMgr* sPlayerMgr2;
    s32 nextState;
    bool v85;
    s32 bottleItem2;
    PlayerItems* playerItems;
    BottleContent bottleContent2;
    PlayerModel* model;
    sead::Vector3f* velocity2;
    u16* menuFlags;
    sead::Vector3f* velocity3;
    EventMgr* sEventMgr3;
    BellEvent* bellEvent;
    Event* current2;
    sead::Vector3f* velocity4;
    bool v100;
    sead::Vector3f* velocity5;
    bool isSwingDone;
    bool v106;
    s32 upperFrame;
    f32 endFrame4;
    bool v112;
    bool v114;
    bool v116;
    sead::Vector3f* velocity6;
    EventMgr* sEventMgr4;
    CameraEvent* stateCameraEvent;
    Event* current3;
    bool v120;
    Course course5;
    F3 q1;
    switch (state - 0x9C) {
    case 0:
        isFalling = checkFall();
        if (isFalling) return;
        approach(mAngle, mTargetAngle, 0.2f);
        if (mInput->mStickPower > 0.0f) {
            f32 lowerEndFrame = mModel->mLowerAnim.getEndFrame();
            f32 frame2 = mModel->mLowerAnim.getFrame();
            if (lowerEndFrame - frame2 <= 4.0f) {
                sead::DynamicCast<PlayerKandelaar>(mKandelaar)->endSwing();
                setColliderActive(false);
                changeState(cPlayerState_Move);
                return;
            }
        }
        isSwingDone = mModel->mUpperAnim.isFinished();
        if (!isSwingDone) {
            s32 stateTimer = mStateMgr->mStateTimer;
            if ((u32)stateTimer >= 0xA && (u32)stateTimer <= 0xC) {
                sead::Matrix34f* rightHandMatrix = mModel->getRightHandMatrix();
                mShape.mPosition.x = rightHandMatrix->m[0][3];
                mShape.mPosition.y = rightHandMatrix->m[1][3];
                mShape.mPosition.z = rightHandMatrix->m[2][3];
                mShape.mRadius = 0.5f;
                mShape.update();
                mCollider.mAttr.mHitKind = cHitKind_Lantern;
                mCollider.mAttr.mDamageKind = 0;
                mCollider.mAttr.mElement = 1;
                s32 damage = mPlayer->mItems.mLevels[12] == 3 ? 16 : 2;
                mCollider.mAttr.mDamage = damage;
                Course course = sStageMgr->mLocation.mCourse;
                if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) mCollider.mAttr.mDamage = (u32)damage >> 1;
                setColliderActive(true);
            }
            sead::Matrix34f* rightHandMatrix3 = mModel->getRightHandMatrix();
            field<s32>(b8c, 0x4) = bits(rightHandMatrix3->m[0][3]);
            field<s32>(b8c, 0x8) = bits(rightHandMatrix3->m[1][3]);
            field<s32>(b8c, 0xC) = bits(rightHandMatrix3->m[2][3]);
            EffectLight* effectLight = sLightMgr->mEffectLight;
            field<s32>(b8c, 0x14) = mPlayer->mId;
            effectLight->setPosition(cEffectLightKind_Kandelaar, (s32*)((s32)b8c + 0x14), (sead::Vector3f*)((s32)b8c + 4));
            return;
        }
        playerKandelaar = sead::DynamicCast<PlayerKandelaar>(mKandelaar);
        playerKandelaar->endSwing();
        playerKandelaar->mIsSwinging = false;
        setColliderActive(false);
        if (mInput->mStickPower > 0.0f) goto L2BB;
        break;
    case 1:
        isFalling2 = checkFall();
        if (isFalling2) return;
        netRecoilFrames = mNetRecoilFrames;
        if (netRecoilFrames != 0) mNetRecoilFrames = netRecoilFrames - 1;
        if (mInput->mStickPower > 0.0f) {
            f32 lowerEndFrame2 = mModel->mLowerAnim.getEndFrame();
            f32 frame4 = mModel->mLowerAnim.getFrame();
            if (lowerEndFrame2 - frame4 <= 12.0f) {
                setColliderActive(false);
                changeState(cPlayerState_Move);
                return;
            }
        }
        isNetSwingDone = mModel->mUpperAnim.isFinished();
        if (!isNetSwingDone) {
            if (mNetRecoilFrames == 0) {
                if (mHasNetRecoiled) goto L10C;
            } else {
                mMover->mGripRate = 0.1f;
                if (mHasNetRecoiled) {
                    PlayerMover* mover = mMover;
                    u8 flags = mover->mGround.mFlags;
                    if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) {
                        mVelocity->y = 0.0f;
                        mModel->mLowerAnim.setSpeed(6.0f);
                        mModel->mLowerAnim.play(cPlayerAnim_Dash, true, true, 6);
                        if (mNetRecoilFrames == 0) {
                            f32 fallenHeight = mNetRecoilY - mPosition->y;
                            if (!(fallenHeight > 0.0f)) fallenHeight = -fallenHeight;
                            if (fallenHeight < 0.1f) changeState(cPlayerState_Flutter);
                        }
                    }
                }
            }
            if (!mHasCaught) {
                s32 netHitJoint = mNetHitJoint;
                sead::Matrix34f* netMatrix = &mNet->mModel->mSkeletonState->mMatrices[netHitJoint];
                mShape.mPosition.x = netMatrix->m[0][3];
                mShape.mPosition.y = netMatrix->m[1][3];
                mShape.mPosition.z = netMatrix->m[2][3];
                mShape.mRadius = 0.8f;
                mShape.update();
                mShape.mFlags |= 8;
                mCollider.mAttr.mHitKind = cHitKind_Net;
                mCollider.mAttr.mDamageKind = 0;
                s32 netDamage = mPlayer->mItems.mLevels[13] != 3 ? 2 : 16;
                mCollider.mAttr.mDamage = netDamage;
                Course course2 = sStageMgr->mLocation.mCourse;
                if (course2 == cCourse_CrossBattle || course2 == cCourse_TestCrossBattle) mCollider.mAttr.mDamage = (u32)netDamage >> 1;
                if ((u32)mStateMgr->mStateTimer > 0xA) {
                    setColliderActive(true);
                    return;
                }
            }
            setColliderActive(false);
            return;
        }
    L10C:;
        setColliderActive(false);
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 2:
        if (mBottleContent == cBottleContent_PotionPurple) {
            sead::Vector3f* velocity = mVelocity;
            velocity->x = 0.0f;
            velocity->y = 0.0f;
            velocity->z = 0.0f;
            if (!mHasRequestedEvent) return;
            EventMgr* sEventMgr2 = sEventMgr;
            PlayerStateMgr* stateMgr = mStateMgr;
            Event* current = sEventMgr2->mCurrent;
            if (!current || current != stateMgr->mWaitEvent) {
                sEventMgr2->cancel(stateMgr->mStateCameraEvent);
                if (!(mInput->mStickPower > 0.0f)) goto L116;
                goto L114;
            }
            bool v40 = checkFall();
            if (v40) return;
            Course course3 = sStageMgr->mLocation.mCourse;
            if ((course3 != cCourse_CrossBattle && course3 != cCourse_TestCrossBattle) || mBottleContent == cBottleContent_PotionPurple) approach(mAngle, 0, 0.15f);
            if (mStateMgr->mStateTimer == 0x14) {
                mPlayer->mItems.emptyBottle((ItemId)(mBottleIndex + 0x12));
                sead::DynamicCast<PlayerBottle>(mBottle)->hideContent();
            }
            s32 v47 = mBottleContent == cBottleContent_PotionPurple && mStateMgr->mStateTimer == 0x1B ? 1 : 0;
            bool v48 = mModel->mUpperAnim.isFinished();
            if ((v48 | v47) == 0) return;
        } else {
            bool v50 = checkFall();
            if (v50) return;
            Course course4 = sStageMgr->mLocation.mCourse;
            if ((course4 != cCourse_CrossBattle && course4 != cCourse_TestCrossBattle) || mBottleContent == cBottleContent_PotionPurple) approach(mAngle, 0, 0.15f);
            if (mStateMgr->mStateTimer == 0x14) {
                PlayerObject* player = mPlayer;
                BottleContent bottleContent = mBottleContent;
                s32 bottleItem = mBottleIndex + 0x12;
                if (bottleContent == cBottleContent_Heart) {
                    player->addLife(4, 1);
                } else {
                    if (bottleContent > cBottleContent_Heart) {
                        if (bottleContent == cBottleContent_Milk) {
                            player->addLife(0x14, 1);
                            sShadowLinkMgr2 = sShadowLinkMgr;
                            if (!sShadowLinkMgr2) goto L244;
                        } else {
                            if (bottleContent != cBottleContent_MilkMatured) goto L244;
                            player->addLife(0x14, 1);
                            sShadowLinkMgr2 = sShadowLinkMgr;
                            if (!sShadowLinkMgr2) goto L244;
                        }
                        medalCondition = 0x1F;
                    } else {
                        if (bottleContent != cBottleContent_PotionRed) {
                            if (bottleContent != cBottleContent_PotionBlue) {
                                if (bottleContent != cBottleContent_PotionYellow) goto L244;
                                player->fillUpMagic();
                                goto L244;
                            }
                            player->addLife(0x50, 1);
                            ShadowLinkMgr* sShadowLinkMgr3 = sShadowLinkMgr;
                            if (!sShadowLinkMgr3) goto L244;
                            sShadowLinkMgr3->setMedalCondition(0x1C);
                            goto L244;
                        }
                        player->addLife(32, 1);
                        sShadowLinkMgr2 = sShadowLinkMgr;
                        if (!sShadowLinkMgr2) goto L244;
                        medalCondition = 0x1B;
                    }
                    sShadowLinkMgr2->setMedalCondition(medalCondition);
                }
            L244:;
                player->mItems.emptyBottle((ItemId)bottleItem);
                sead::DynamicCast<PlayerBottle>(mBottle)->hideContent();
            }
            s32 v75 = mBottleContent == cBottleContent_PotionPurple && mStateMgr->mStateTimer == 0x1B ? 1 : 0;
            bool v76 = mModel->mUpperAnim.isFinished();
            if ((v76 | v75) == 0) return;
            switch (mBottleContent) {
            case cBottleContent_Empty: case cBottleContent_PotionRed: case cBottleContent_PotionBlue: case cBottleContent_Heart: case cBottleContent_Message: case cBottleContent_Milk: case cBottleContent_MilkMatured:
                if (!(mInput->mStickPower > 0.0f)) goto L116;
                goto L114;
            case cBottleContent_PotionPurple:
                break;
            case cBottleContent_PotionYellow:
                mStateMgr->mModelEffect.mIsInvincible = true;
                if (!(mInput->mStickPower > 0.0f)) goto L116;
                goto L114;
            case cBottleContent_Fairy: case cBottleContent_Bee: case cBottleContent_GoldenBee: case cBottleContent_AppleRed: case cBottleContent_AppleGreen: default:
                return;
            }
        }
        changeState(cPlayerState_SwordDrinkPurple);
        return;
    case 3:
        v78 = checkFall();
        if (v78 || !mModel->mUpperAnim.isFinished()) return;
        mPlayer->mItems.emptyBottle((ItemId)(mBottleIndex + 0x12));
        sPlayerMgr2 = sPlayerMgr;
        field<s32>(b8c, 0x0) = *sPlayerMgr2->mPlayerAngle;
        ObjFairy::spawn(sPlayerMgr2->mPlayerPosition, (s32*)b8c, cObjFairyKind_Heal, -1);
        if (mInput->mStickPower > 0.0f) goto L2BB;
        break;
    case 4:
        v85 = checkFall();
        if (v85 || !mModel->mUpperAnim.isFinished()) return;
        bottleItem2 = mBottleIndex + 0x12;
        playerItems = &mPlayer->mItems;
        bottleContent2 = playerItems->getBottleContent((ItemId)bottleItem2);
        model = mModel;
        if (bottleContent2 == cBottleContent_GoldenBee) {
            sead::Matrix34f* leftHandMatrix = model->getLeftHandMatrix();
            field<s32>(b8c, 0x8) = bits(leftHandMatrix->m[0][3]);
            field<s32>(b8c, 0xC) = bits(leftHandMatrix->m[1][3]);
            field<s32>(b8c, 0x10) = bits(leftHandMatrix->m[2][3]);
            EnemyBee::spawn((sead::Vector3f*)((s32)b8c + 8), 2, 1, 0);
        } else {
            sead::Matrix34f* leftHandMatrix3 = model->getLeftHandMatrix();
            field<s32>(b8c, 0x8) = bits(leftHandMatrix3->m[0][3]);
            field<s32>(b8c, 0xC) = bits(leftHandMatrix3->m[1][3]);
            field<s32>(b8c, 0x10) = bits(leftHandMatrix3->m[2][3]);
            EnemyBee::spawn((sead::Vector3f*)((s32)b8c + 8), 2, 0, 0);
        }
        playerItems->emptyBottle((ItemId)bottleItem2);
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 5:
        velocity2 = mVelocity;
        velocity2->x = 0.0f;
        velocity2->y = 0.0f;
        velocity2->z = 0.0f;
        approach(mAngle, 0, 0.1f);
        menuFlags = &sMenuMgr->mFlags;
        *menuFlags |= 4;
        return;
    case 6:
        velocity3 = mVelocity;
        velocity3->x = 0.0f;
        velocity3->y = 0.0f;
        velocity3->z = 0.0f;
        if (!mHasRequestedEvent) return;
        sEventMgr3 = sEventMgr;
        bellEvent = mStateMgr->mBellEvent;
        current2 = sEventMgr3->mCurrent;
        if (!current2 || current2 != bellEvent) {
            sEventMgr3->cancel(bellEvent);
            if (!(mInput->mStickPower > 0.0f)) goto L116;
            goto L114;
        }
        if (!mIsEventStarted) {
            mIsEventStarted = true;
            sSoundMgr->playSE(sead::SafeString("SE_S_WARP_BELL_MISS"), NULL);
            return;
        }
        velocity4 = mVelocity;
        velocity4->x = 0.0f;
        velocity4->y = 0.0f;
        velocity4->z = 0.0f;
        approach(mAngle, 0, 0.1f);
        v100 = mModel->mUpperAnim.isFinished();
        if (!v100) return;
        mStateMgr->mBellEvent->endMiss();
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 7:
        velocity5 = mVelocity;
        velocity5->x = 0.0f;
        velocity5->y = 0.0f;
        velocity5->z = 0.0f;
        approach(mAngle, 0, 0.1f);
        if (sEventMgr->mCurrent) return;
        mStateMgr->clearBellStarted();
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 8:
        v106 = checkFall();
        if (v106) return;
        approach(mAngle, mTargetAngle, 0.2f);
        upperFrame = toInt(mModel->mUpperAnim.getFrame());
        endFrame4 = mModel->mUpperAnim.getEndFrame();
        if (upperFrame == toInt(endFrame4 - 3.0f)) placeBomb(mTargetAngle);
        v112 = mModel->mUpperAnim.isFinished();
        if (!v112) return;
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 9:
        v114 = checkFall();
        if (v114) return;
        if (mInput->mStickPower > 0.0f) {
            f32 lowerEndFrame3 = mModel->mLowerAnim.getEndFrame();
            f32 frame7 = mModel->mLowerAnim.getFrame();
            if (lowerEndFrame3 - frame7 <= 20.0f) {
                if (!(mInput->mStickPower > 0.0f)) goto L116;
                goto L114;
            }
        }
        v116 = mModel->mUpperAnim.isFinished();
        if (!v116) return;
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 10:
        velocity6 = mVelocity;
        velocity6->x = 0.0f;
        velocity6->y = 0.0f;
        velocity6->z = 0.0f;
        if (!mHasRequestedEvent) return;
        sEventMgr4 = sEventMgr;
        stateCameraEvent = mStateMgr->mStateCameraEvent;
        current3 = sEventMgr4->mCurrent;
        if (!current3 || current3 != stateCameraEvent) {
            sEventMgr4->cancel(stateCameraEvent);
            if (!(mInput->mStickPower > 0.0f)) goto L116;
            goto L114;
        }
        v120 = checkFall();
        if (v120) return;
        course5 = sStageMgr->mLocation.mCourse;
        if (course5 != cCourse_CrossBattle && course5 != cCourse_TestCrossBattle) approach(mAngle, 0, 0.125f);
        if (mStateMgr->mStateTimer == 2) {
            sSoundMgr->playSystemSE("SE_PL_USE_FRUIT_DORON", NULL);
            sSoundMgr->playRandomVoice("SE_PV_USE_FRUIT_DORON", NULL);
            sead::DynamicCast<PlayerFruitEscape>(mFruitEscape)->mIsUsed = false;
        }
        if (mStateMgr->mStateTimer == 0x1F) sead::DynamicCast<PlayerFruitEscape>(mFruitEscape)->mIsUsed = true;
        if (mStateMgr->mStateTimer == 0x37) {
            mPlayer->mIsVisible = false;
            mPlayer->mIsCollisionOff = true;
            sSoundMgr->stopBgm(0xF);
        }
        if (mStateMgr->mStateTimer != 0x78) return;
        player2 = mPlayer;
        mIsEscapeWanted = true;
        player2->mItems.setLevel(cItem_EscapeFruit, 0);
        return;
    case 11:
        v130 = checkFall();
        if (v130) return;
        course6 = sStageMgr->mLocation.mCourse;
        if (course6 != cCourse_CrossBattle && course6 != cCourse_TestCrossBattle) approach(mAngle, 0, 0.125f);
        isDone = mModel->mUpperAnim.isFinished();
        if (mInput->mStickPower > 0.0f) {
            f32 lowerEndFrame4 = mModel->mLowerAnim.getEndFrame();
            f32 frame9 = mModel->mLowerAnim.getFrame();
            if (lowerEndFrame4 - frame9 <= 20.0f) goto L496;
        }
        if (isDone == 0) {
            if (mStateMgr->mStateTimer == 0x1F) sead::DynamicCast<PlayerFruitStop>(mFruitStop)->mIsUsed = true;
            if (mStateMgr->mStateTimer != 0x27) return;
            sEnemyMgr->useDalian(NULL);
            PlayerItemSlot* playerItemSlot = mPlayer->findItemSlot(cItem_StopFruit);
            if (playerItemSlot) playerItemSlot->setItem((ItemId)-1, false, false);
            mPlayer->mItems.setLevel(cItem_StopFruit, 0);
            return;
        }
    L496:;
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 12:
        v141 = checkFall();
        if (v141) return;
        course7 = sStageMgr->mLocation.mCourse;
        if (course7 != cCourse_CrossBattle && course7 != cCourse_TestCrossBattle) approach(mAngle, 0, 0.1f);
        if (mStateMgr->mIsEatingApple) return;
        sShadowLinkMgr4 = sShadowLinkMgr;
        bottleItem3 = mBottleIndex + 0x12;
        if (sShadowLinkMgr4) sShadowLinkMgr4->setMedalCondition(0x23);
        player3 = mPlayer;
        if (mBottleContent == cBottleContent_AppleRed) {
            player3->addLife(4, 1);
            mPlayer->mItems.emptyBottle((ItemId)bottleItem3);
        } else {
            player3->addLife(0xC, 1);
            mPlayer->mItems.emptyBottle((ItemId)bottleItem3);
            ShadowLinkMgr* sShadowLinkMgr5 = sShadowLinkMgr;
            if (sShadowLinkMgr5) sShadowLinkMgr5->setMedalCondition(0x24);
        }
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 13:
        velocity7 = mVelocity;
        velocity7->x = 0.0f;
        velocity7->y = 0.0f;
        velocity7->z = 0.0f;
        if (!mHasRequestedEvent) return;
        sEventMgr5 = sEventMgr;
        stateCameraEvent2 = mStateMgr->mStateCameraEvent;
        current4 = sEventMgr5->mCurrent;
        if (!current4 || current4 != stateCameraEvent2) {
            sEventMgr5->cancel(stateCameraEvent2);
            if (!(mInput->mStickPower > 0.0f)) goto L116;
            goto L114;
        }
        if (mIsEventStarted && !sMenuMgr->isMessageClosed()) {
            sead::Vector3f* velocity8 = mVelocity;
            velocity8->x = 0.0f;
            velocity8->y = 0.0f;
            velocity8->z = 0.0f;
            approach(mAngle, 0, 0.1f);
            bool v160 = sMenuMgr->isMessageDone();
            if (!v160) return;
            sMenuMgr->closeMessage();
            mStateMgr->mStateCameraEvent->requestEnd(0);
            if (!(mInput->mStickPower > 0.0f)) goto L116;
            goto L114;
        }
        bottleContent4 = mBottleContent;
        mIsEventStarted = true;
        if (bottleContent4 == cBottleContent_Message) {
            field<s32>(b8c, 0x14) = 0;
            field<s32>(b8c, 0x18) = -1;
            field<s32>(b8c, 0xC) = 0;
            field<s32>(b8c, 0x10) = 0;
            bool message = sMessageMgr->getMessage((MessageInfo*)((s32)b8c + 0xC), "Common", "cmn_messagebottle_use");
            if ((message ^ 1) != 0) return;
        } else {
            if (bottleContent4 != cBottleContent_MilkMatured) return;
            field<s32>(b8c, 0x14) = 0;
            field<s32>(b8c, 0x18) = -1;
            field<s32>(b8c, 0xC) = 0;
            field<s32>(b8c, 0x10) = 0;
            bool message7 = sMessageMgr->getMessage((MessageInfo*)((s32)b8c + 0xC), "Common", "cmn_special_milk_use");
            if ((message7 ^ 1) != 0) return;
        }
        sMenuMgr->setSpeakerKind(cSpeakerKind_Default);
        sMenuMgr->showMessage((MessageInfo*)((s32)b8c + 0xC));
        return;
    case 14:
        mModel->mTiltRate = 0.0f;
        actor = sActorMgr->mTable.findById(mKinStaId);
        actor2 = sead::DynamicCast<Actor>(actor);
        if (actor2) {
            makeVector((sead::Vector3f*)((s32)b8c + 0x18), actor2->mAngle, 1.0f);
            field<f32>(b8c, 0x1C) = 0.0f;
            Actor* actor3 = (Actor*)actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)ObjKinSta::getRuntimeTypeInfoStatic());
            if (actor3) actor3 = actor2;
            if (actor3) {
                q1 = ((ObjKinSta*)actor3)->getBackPosition();
                f32 backPosition3 = q1.v[0];
                f32 backPosition4 = q1.v[1];
                f32 backPosition5 = q1.v[2];
                field<f32>(b8c, 0x54) = backPosition3;
                field<f32>(b8c, 0x58) = backPosition4;
                field<f32>(b8c, 0x5C) = backPosition5;
                ((sead::Vector3f*)((s32)b8c + 8))->setMul(*(sead::Vector3f*)((s32)b8c + 0x18), -0.5f);
                copy<3>((void*)((s32)b8c + 0x48), (void*)((s32)b8c + 8));
                ((sead::Vector3f*)((s32)b8c + 8))->setAdd(*(sead::Vector3f*)((s32)b8c + 0x54), *(sead::Vector3f*)((s32)b8c + 0x48));
                f32 x181 = field<f32>(b8c, 0x20);
                f32 x182 = field<f32>(b8c, 0x8);
                f32 x183 = field<f32>(b8c, 0x10);
                f32 startY = mStartY;
                f32 x184 = field<f32>(b8c, 0x18);
                if (x181 == 0.0f && x184 == 0.0f) {
                    targetAngle = 0;
                } else if (!(x181 >= 0.0f)) {
                    if (!(x184 >= 0.0f)) {
                        if (!(x181 <= x184)) {
                            targetAngle = (s32)(s32)0xC0000000 - atanTable(x181 / x184);
                        } else {
                            targetAngle = atanTable(x184 / x181) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-x181 >= x184)) {
                        targetAngle = atanTable(-x181 / x184) + 0x40000000;
                    } else {
                        targetAngle = (s32)(s32)0x80000000 - atanTable(x184 / -x181);
                    }
                } else if (!(x184 >= 0.0f)) {
                    if (!(x181 >= -x184)) {
                        targetAngle = atanTable(x181 / -x184) + (s32)(s32)0xC0000000;
                    } else {
                        targetAngle = -atanTable(-x184 / x181);
                    }
                } else if (!(x181 >= x184)) {
                    targetAngle = 0x40000000 - atanTable(x181 / x184);
                } else {
                    targetAngle = atanTable(x184 / x181);
                }
                approach(mAngle, targetAngle, 0.2f);
                sead::Vector3f* position = mPosition;
                field<f32>(b8c, 0x24) = x182;
                field<f32>(b8c, 0x28) = startY;
                field<f32>(b8c, 0x2C) = x183;
                ((sead::Vector3f*)((s32)b8c + 8))->setSub(*(sead::Vector3f*)((s32)b8c + 0x24), *position);
                copy<3>((void*)((s32)b8c + 0x30), (void*)((s32)b8c + 8));
                ((sead::Vector3f*)((s32)b8c + 8))->setMul(*(sead::Vector3f*)((s32)b8c + 0x30), 0.2f);
                copy<3>((void*)((s32)b8c + 0x3C), (void*)((s32)b8c + 8));
                position->setAdd(*position, *(sead::Vector3f*)((s32)b8c + 0x3C));
            }
        }
        v179 = mModel->mUpperAnim.isFinished();
        if (!v179) return;
        if (!(mInput->mStickPower > 0.0f)) goto L116;
        goto L114;
    case 15:
        speed = mStateMgr->getWalkSpeed(true) * 0.5f;
        if (speed > 0.0f) {
            f32 x225 = mInput->mWallMove;
            if (x225 > 0.0f) {
                moveInput = mMoveInput;
            } else {
                if (!(x225 < 0.0f)) goto L67A;
                speed = -speed;
                moveInput = mMoveInput;
            }
            moveInput->x = speed;
        }
    L67A:;
        isReleased = mInput->isBowLightReleased();
        if (!isReleased) return;
        changeState(cPlayerState_BowLightShot);
        return;
    case 16:
        if (mStateMgr->mStateTimer == 4) {
            field<f32>(b8c, 0x0) = mPlayer->mWallInfo.mIsFlipped ? -1.0f : 1.0f;
            field<f32>(b8c, 0x4) = 0.35f;
            field<f32>(b8c, 0x8) = 0.0f;
            ObjFlatLightArrow::spawn(mPosition, (sead::Vector3f*)b8c);
        }
        if (mStateMgr->mStateTimer != 0x19) return;
        changeState(cPlayerState_Wait);
        return;
    default:
        return;
    }
    nextState = 0;
    goto L83;
L2BB:;
    nextState = 1;
L83:;
    changeState((PlayerStateId)nextState);
    return;
L116:;
    nextState2 = 0;
    goto L117;
L114:;
    nextState2 = 1;
L117:;
    changeState((PlayerStateId)nextState2);
    return;
}

void PlayerStateItem::onDamage()
{
    if ((u16)mStateMgr->mState == 0x9D) {
        if ((u32)mPlayer->mItems.mLevels[13] < 3) {
            mPlayer->stopSE(sead::SafeString("SE_PL_Net_SWING"), 0);
            return;
        }
        mPlayer->stopSE(sead::SafeString("SE_PL_Net_SWING_Lv2"), 0);
    }
}

PlayerStateItem::PlayerStateItem(PlayerStateArg* arg)
    : PlayerState(arg)
{
    s32 b1018;
    s32 b18[1];
    mShape.mPosition.x = 0.0f;
    mShape.mPosition.y = 0.0f;
    mShape.mPosition.z = 0.0f;
    mShape.mPrevPosition.x = 0.0f;
    mShape.mPrevPosition.y = 0.0f;
    mShape.mPrevPosition.z = 0.0f;
    mShape.mLastPosition.x = 0.0f;
    mShape.mLastPosition.y = 0.0f;
    mShape.mLastPosition.z = 0.0f;
    field<s32>(b18, 0x0) = 0;
    mShape.mAttribute = field<u16>(b18, 0x0);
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
    mShape.mType = cCollisionShapeType_Sphere;
    mShape.mRadius = 0.0f;
    mContactDelegate.mOwner = NULL;
    copy<2>((void*)mContactDelegate.mFunction, (void*)data_006A33B8);
    mIsColliderActive = false;
    mHasCaught = false;
    mIsEscapeWanted = false;
    mIsFirstContact = true;
    mIsMessageEventWanted = false;
    mIsWaitEventWanted = false;
    mIsBellEventWanted = false;
    mHasRequestedEvent = false;
    mIsEventStarted = false;
    mIsEscapeEventWanted = false;
    mKandelaar = mPlayer->mParts[11];
    mNet = mPlayer->mParts[12];
    mBottle = mPlayer->mParts[13];
    mFruitEscape = mPlayer->mParts[16];
    PlayerPart* parts = mPlayer->mParts[17];
    mNetHitJoint = -1;
    mFruitStop = parts;
    mBottleIndex = -1;
    mBottleContent = cBottleContent_Empty;
    mKinStaId = 0;
    mNetRecoilFrames = 0;
    mHasNetRecoiled = false;
    mNetRecoilY = mPosition->y;
    mStartY = mPosition->y;
    mCollider.mShape = &mShape;
    b1018 = mPlayer->mId;
    mCollider.setOwner(&b1018);
    mCollider.mContactDelegate = (ContactDelegate*)&mContactDelegate;
    mCollider.mAttr.mHitKind = cHitKind_Sword;
    mCollider.mAttr.mDamageKind = 0;
    mCollider.mAttr.mDamage = 0;
    s32 v3 = data_006A33B0;
    s32 v4 = data_006A33B4;
    mContactDelegate.mOwner = this;
    mContactDelegate.mFunction[0] = v3;
    mContactDelegate.mFunction[1] = v4;
}

PlayerStateItem::~PlayerStateItem()
{
    setColliderActive(false);
    mStateMgr->mCanPlayIdleAnim = true;
    mModel->mTiltRate = 1.0f;
}

void PlayerBottle::hideContent()
{
    mModel->setMeshVisible(false, 1);
}

void PlayerBottle::startReleaseBee()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
}

void PlayerBottle::startDrinkRed()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 1.0f) {
        tracks->mFrame = 1.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerBottle::startDrinkBlue()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 2.0f) {
        tracks->mFrame = 2.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerBottle::startDrinkMilk()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerBottle::startEmpty()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
}

void PlayerBottle::startReleaseFairy()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
}

void PlayerBottle::startDrinkHeart()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 1.0f) {
        tracks->mFrame = 1.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerBottle::startDrinkPurple()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 4.0f) {
        tracks->mFrame = 4.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerBottle::startDrinkYellow()
{
    mModel->setMeshVisible(true, 1);
    AnimRequest animRequest(0, 0xA, false);
    mContentAnimator->play(&animRequest);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 3.0f) {
        tracks->mFrame = 3.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    sSoundMgr->playSystemSE("SE_PL_DRINK", NULL);
}

void PlayerKandelaar::startSwing()
{
    AnimRequest animRequest(0, 0xA, false);
    mAnimator->play(&animRequest);
    Animator* animator = mAnimator;
    s32 i = 0;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)i) tracks = &tracks[i];
            f32* p = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                f32 p2 = p[3];
                p[1] = p2;
                *p = p2;
            } else {
                p[1] = 0.0f;
                *p = 0.0f;
            }
            i++;
            p[2] = 1.0f;
            p[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator->mTrackNum > i);
    }
}

// Where the Scoot Fruit takes the player.
bool StageMgr::requestEscape(FaderKind fader)
{
    return requestChange(&mEscapeLocation, fader, false);
}

F3 ObjKinSta::getBackPosition()
{
    sead::Vector3f offset;
    sead::Vector3f backPosition;
    f32 x;
    makeVector(&offset, mAngle, -0.15f);
    offset.y = 0.0f;
    backPosition.setAdd(mPosition, offset);
    return pack(backPosition.x, backPosition.y, backPosition.z);
}

bool PlayerInput::isBowLightReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_BowLight);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return itemButtonMask;
}

s32 PlayerStateItem::getCameraTarget(sead::Vector3f* outPosition)
{
    f32 z;
    s16 state = mStateMgr->mState;
    if (state == 0xA6) {
        outPosition->x = mEscapePosition.x;
        outPosition->y = mEscapePosition.y;
        z = mEscapePosition.z;
    } else {
        if (state == 0xAA) {
            sead::Vector3f* position = mPosition;
            outPosition->x = position->x;
            outPosition->y = position->y;
            outPosition->z = position->z;
            outPosition->y = mStartY;
            return 0;
        }
        sead::Vector3f* position2 = mPosition;
        outPosition->x = position2->x;
        outPosition->y = position2->y;
        z = position2->z;
    }
    outPosition->z = z;
    return 0;
}
