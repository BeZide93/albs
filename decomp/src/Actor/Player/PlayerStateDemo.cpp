#include "Actor/Player/PlayerStateDemo.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/ObjMaple.hpp"
#include "Actor/Object/AreaWarpTile.hpp"
#include "Actor/Object/MojWarpSages.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/WarpHoleBase.hpp"
#include "Actor/Player/DemoAnimEnd.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTalkParts.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/RailWalkStep.hpp"
#include "Actor/Player/WarpFloorFade.hpp"
#include "Actor/S_00725B50.hpp"
#include "Collision/Material.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/Course.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Library/VramArea.hpp"
#include "Math/Interpolation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern s32 data_00725E84;
extern S_00725B50* data_00725E88;

void AreaWarpTile::playGoEvent()
{
    s32 effect[3];
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (!effects) return;
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Go");
}

sead::Vector3f* ObjMaple::updateBroomPosition()
{
    f32 x = mBroomCallback.mPosition.x;
    f32 y = mBroomCallback.mPosition.y;
    mBroomPosition.z = mBroomCallback.mPosition.z;
    mBroomPosition.x = x;
    mBroomPosition.y = y;
    return &mBroomPosition;
}

void PlayerObject::setHidden(bool isHidden)
{
    PlayerModel* model = mModel;
    if (!isHidden) {
        mIsHidden = false;
        model->setVisible(true);
        mModel->setVisible(false);
        mMover->setFrescoVisible(false);
        for (s32 i = 0; i < 0x19; i++) {
            PlayerPart* parts = mParts[i];
            if (parts) parts->setVisible(false);
        }
        mShadow->setVisible(true);
        setSilhouetteEnabled(true);
        return;
    }
    mIsHidden = true;
    model->setVisible(false);
    mModel->setVisible(false);
    mMover->setFrescoVisible(false);
    for (s32 j = 0; j < 0x19; j++) {
        PlayerPart* parts2 = mParts[j];
        if (parts2) parts2->setVisible(false);
    }
    mShadow->setVisible(false);
    setSilhouetteEnabled(false);
}

void PlayerStateMgr::clearHeldItem()
{
    mHeldItem = 0xFF;
}

static void playAnim(PlayerModel* model, PlayerAnimId anim, bool isBlended, s32 blendFrames)
{
    model->mUpperAnim.play(anim, true, isBlended, blendFrames);
    model->mLowerAnim.play(anim, true, isBlended, blendFrames);
}

static void emitEffect(const EventPlayer& events, const char* name)
{
    if (events.mEffects == NULL) return;
    xlink::HandleELink effect;
    xlink::UserInstanceELink::searchAndEmit(&effect, events.mEffects, name);
}

static Rail* getRail(u8 index)
{
    if (!sMapMgr->hasRails()) return NULL;
    return ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(index);
}

static RailPoint* getFirstPoint(Rail* rail)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(0) : NULL;
}

static void jumpLightsTo(sead::Vector3f position)
{
    const sead::PtrArray<LightTransition>& transitions = (const sead::PtrArray<LightTransition>&)sLightMgr->mTransitions;
    for (s32 i = 0; i < transitions.size(); i++) {
        LightTransition* transition = transitions.at(i);
        if (transition->mDarkLights != NULL) transition->mDarkLights->jumpTo(&position);
        if (transition->mPlayerLights != NULL) transition->mPlayerLights->jumpTo(&position);
    }
}

void PlayerStateDemo::enter(PlayerStateChange* change)
{
    const PlayerDemoArg* arg = (const PlayerDemoArg*)change->mArg;

    mModel->mTiltRate = 1.0f;
    switch (change->mState) {
    case cPlayerState_OneAnm: {
        mTargetAngle = *mAngle;
        if (change->mPrevState == cPlayerState_DemoNoMainGame) mPlayer->setHidden(false);
        PlayerAnimId anim = arg->mAnim;
        switch (anim) {
        case cPlayerAnim_Wait:
            playAnim(mModel, anim, true, 25);
            mAnimEnd = cDemoAnimEnd_Stay;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_DieEd:
            playAnim(mModel, anim, false, 6);
            mAnimEnd = cDemoAnimEnd_StayDown;
            mMover->mIsBodyCheckEnabled = false;
            break;
        case cPlayerAnim_ItemGetB:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            mModel->setFace(1);
            sSoundMgr->playSystemSE("SE_PL_EVENT_TRIFORCE_UP", NULL);
            if (arg->mHoldsSword) mStateMgr->holdSword();
            mTargetAngle = *mAngle + 0x80000000;
            break;
        case cPlayerAnim_WaitTelepathy:
            if ((mMover->mGround.mCodes & 0x80) && mMover->mGround.mMaterial == cMaterial_Water) {
                playAnim(mModel, cPlayerAnim_SwimWait, true, 24);
                mAnimEnd = cDemoAnimEnd_Stay;
            } else {
                playAnim(mModel, anim, true, 24);
                mAnimEnd = cDemoAnimEnd_Leave;
            }
            if (arg->mHoldsSword) mStateMgr->holdSword();
            mModel->mTiltRate = 0.0f;
            break;
        case cPlayerAnim_Dance: {
            sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP", NULL);
            mModel->setFace(3);
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            sead::Vector3f throwSpeed = { 0.0f, 0.0f, 0.0f };
            mPlayer->throwCarried(&throwSpeed, 1);
            break;
        }
        case cPlayerAnim_TurnBack:
            playAnim(mModel, anim, false, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            if (*mCarriedId != 0) mModel->mUpperAnim.play(cPlayerAnim_GrabWait, true, true, 6);
            break;
        case cPlayerAnim_Skyward:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            mModel->setFace(3);
            sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP_AFTER_TRIFORCE", NULL);
            sSoundMgr->stopBgm(15);
            if (arg->mHoldsSword) mStateMgr->holdSword();
            emitEffect(mPlayer->mEventPlayer, "TriForceGet");
            emitEffect(mPlayer->mEventPlayer, "TriForceGetPose");
            break;
        case cPlayerAnim_WaitCross:
        case cPlayerAnim_WaitCrossS:
        case cPlayerAnim_WaitTriForce:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_MSdraw:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_PlayNext;
            mNextAnim = cPlayerAnim_MSdrawWait;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_MSreplace:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            break;
        case cPlayerAnim_MMabsorb:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            mMover->mIsBodyCheckEnabled = false;
            mPlayer->mIsCollisionOff = true;
            break;
        }
        break;
    }

    case cPlayerState_RailWalk:
        mRail = getRail(arg->mRail);
        mIsRailReversed = arg->mIsRailReversed;
        if (mRail != NULL) {
            mRailStart = getFirstPoint(mRail)->mPosition;
            mRailLength = calcRailLength(mRail);
        }
        mRailStep = cRailWalkStep_ToStart;
        mRailFrame = 0;
        break;

    case cPlayerState_Pullup:
        mActorId = arg->mActorId;
        break;

    case cPlayerState_TakeAlong:
        mActorId = arg->mActorId;
        mMovesToTarget = false;
        break;

    case cPlayerState_TakeAlongBandolero: {
        mActorId = arg->mActorId;
        mMovesToTarget = false;
        InteractActor* actor = sead::DynamicCast<InteractActor>(sActorMgr->mTable.findById(arg->mActorId));
        if (actor != NULL) {
            sead::Vector3f toActor;
            toActor.setSub(actor->mPosition, *mPosition);
            mTargetAngle = angleOf(toActor) + 0x80000000;
        }
        break;
    }

    case cPlayerState_WarpHoleOut: {
        mIsStageChangeWanted = false;
        mActorId = arg->mActorId;
        mTargetPosition = *mPosition;
        Actor* actor = sead::DynamicCast<Actor>(sActorMgr->mTable.findById(mActorId));
        if (actor != NULL) mTargetPosition = actor->mPosition;
        mTargetPosition.z += 0.15f;
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        WarpHoleBase* warpHole = sead::DynamicCast<WarpHoleBase>(sActorMgr->mTable.findById(mActorId));
        if (warpHole != NULL) warpHole->onPlayerLand();
        MojWarpSages* sagesWarp = sead::DynamicCast<MojWarpSages>(sActorMgr->mTable.findById(mActorId));
        mIsSageWarp = sagesWarp != NULL;
        mIsLongFade = false;
        if (sagesWarp != NULL) mIsLongFade = sagesWarp->unk478 == 1;
        mIsWarpHoleWaitWanted = true;
        break;
    }

    case cPlayerState_WarpHoleIn:
    case cPlayerState_WarpSagesIn:
        mPosition->z += 0.15f;
        sSoundMgr->enableAllSounds();
        mPlayer->setGlowEnabled(true);
        break;

    case cPlayerState_WarpFloorOut: {
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mActorId = arg->mActorId;
        mAnimSpeed = mModel->mUpperAnim.getSpeed();
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        mWarpsInStage = arg->mWarpsInStage;
        if (mWarpsInStage) mFade.mDestination = arg->mDestination;
        AreaWarpTile* tile = sead::DynamicCast<AreaWarpTile>(sActorMgr->mTable.findById(mActorId));
        if (tile != NULL) tile->playGoEvent();
        mIsWarpFloorWaitWanted = true;
        break;
    }

    case cPlayerState_WarpFloorIn: {
        mTimer = 0;
        mPlayer->mIsVisible = true;
        *mAngle = mStartAngle;
        sead::Vector3f halfOffset;
        halfOffset.setMul(mWarpOffset, 0.5f);
        mPosition->setSub(*mPosition, halfOffset);
        sSoundMgr->enableAllSounds();
        break;
    }

    case cPlayerState_WarpSagesOut:
        mIsStageChangeWanted = false;
        mActorId = 0;
        mPosition->z += 0.15f;
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        sSoundMgr->playSE("SE_S_WARP_HOLE_SAGE_IN", NULL);
        break;

    case cPlayerState_BroomRide:
        mBroomPosition = *mPosition;
        mActorId = arg->mActorId;
        mPositionSpring.mValue = *mPosition;
        mModel->setFace(0);
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        break;

    case cPlayerState_BroomTransferIn: {
        mBroomPosition = *mPosition;
        mActorId = arg->mActorId;
        sead::Vector3f up;
        sead::Vector3f lightPosition;
        up.setMul(sead::Vector3f::ey, 25.0f);
        lightPosition.setAdd(mPlayer->mPosition, up);
        jumpLightsTo(lightPosition);
        if (mStateMgr->mRoomChangeEvent != NULL) mStateMgr->mRoomChangeEvent->finish(true);
        break;
    }

    case cPlayerState_BroomLandA:
        mHasLanded = false;
        break;

    case cPlayerState_CrossResult:
        mResultAnim = arg->mAnim;
        playAnim(mModel, mResultAnim, true, 6);
        mAnimEnd = cDemoAnimEnd_Leave;
        if (mResultAnim == cPlayerAnim_Skyward) {
            sSoundMgr->playSystemSE("SE_PL_EVENT_CROSS_SWORD_UP", NULL);
            mModel->setFace(3);
        } else if (mResultAnim == cPlayerAnim_Dejected) {
            mModel->setFace(4);
            mStateMgr->clearHeldItem();
        } else if (mResultAnim == cPlayerAnim_Sad) {
            mModel->setFace(5);
            mStateMgr->clearHeldItem();
        }
        break;

    case cPlayerState_DemoWalkToTarget:
        mHasArrived = false;
        mTargetPosition = arg->mTargetPosition;
        mTargetAngle = arg->mTargetAngle;
        mArrivalTimer = -1;
        break;

    case cPlayerState_DemoNoMainGame:
        mPlayer->setHidden(true);
        break;
    }
}

void PlayerStateDemo::onEventCalc(Event* event)
{
    if (mIsStageChangeWanted) {
        PlayerStateMgr* stateMgr = mStateMgr;
        sead::FaderTaskBase* faderTaskBase = NULL;
        s32 v = 3;
        s16 state = stateMgr->mState;
        StageMgr* sStageMgr2 = sStageMgr;
        if (state == 0x83) {
            Course course = stateMgr->mWarpLocation.mCourse;
            Course v2 = (Course)(course - 9);
            Course v3 = cCourse_DungeonCastle;
            if ((u32)v2 <= (u32)v3) {
                v2 = course;
                v3 = sStageMgr2->mLocation.mCourse;
            }
            bool isLongFade = mIsLongFade;
            v = v2 != v3 ? 8 : 0xA;
            if (isLongFade) {
                v = 0;
                sead::FaderTaskBase* faderTaskBase2 = sFaderMgr->startFader((FaderKind)v);
                if (faderTaskBase2) {
                    faderTaskBase = sead::IsDerivedFrom<FaderBase>(faderTaskBase2) ? faderTaskBase2 : NULL;
                    if (faderTaskBase) ((LoadingFader*)faderTaskBase)->setFrames(0x96, 0x1E, 0x78);
                }
            }
        } else if (state == 0x85) {
            Course course2 = stateMgr->mWarpLocation.mCourse;
            v = (u32)(course2 - 9) > 0xC || course2 != sStageMgr2->mLocation.mCourse ? 7 : 9;
        }
        bool v6 = sStageMgr->requestChange(&mStateMgr->mWarpLocation, (FaderKind)v, false);
        if (v6) mIsStageChangeWanted = false;
        if (mIsLongFade && faderTaskBase) ((LoadingFader*)faderTaskBase)->resetFrames();
        mIsLongFade = false;
    }
    if (mIsWarpFloorWaitWanted) {
        Event* current = sEventMgr->mCurrent;
        WaitEvent* waitEvent = mStateMgr->mWaitEvent;
        if (!current || current != waitEvent) {
            waitEvent->request(0x3D);
            mIsWarpFloorWaitWanted = false;
            sSoundMgr->playSE(sead::SafeString("SE_S_WARP_FLOOR"), NULL);
        }
    }
    if (mIsWarpHoleWaitWanted) {
        Event* current2 = sEventMgr->mCurrent;
        WaitEvent* waitEvent2 = mStateMgr->mWaitEvent;
        if (!current2 || current2 != waitEvent2) {
            waitEvent2->request(0x78);
            mIsWarpHoleWaitWanted = false;
            bool v16 = sSoundMgr->isEnvSoundKind(cStageSoundKind_SagePlace);
            if (!v16) {
                sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE"), NULL);
                return;
            }
            sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_SAGE_OUT"), NULL);
        }
    }
}

// Where the player has to be for the right hand to be at a position.
void PlayerStateDemo::calcPositionBelowHand(sead::Vector3f* outPosition, sead::Vector3f* handPosition)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    sead::Matrix34f* rightHandMatrix = mModel->getRightHandMatrix();
    vector2.x = rightHandMatrix->m[0][3];
    vector2.y = rightHandMatrix->m[1][3];
    vector2.z = rightHandMatrix->m[2][3];
    vector.setSub(vector2, *mPosition);
    f32 x5 = -vector.z;
    f32 x6 = -vector.y;
    vector3.x = -vector.x;
    vector3.y = x6;
    vector3.z = x5;
    vector4.setAdd(vector3, *handPosition);
    *outPosition = vector4;
}

void PlayerStateDemo::execute(PlayerStateId state, bool isInEvent)
{
    s32 bc0[36];
    f32 arriveRate;
    bool v84;
    bool v85;
    f32 stopRate;
    s32 timer2;
    f32 stopSpeed;
    Actor* actor6;
    Actor* actor7;
    s32 v127;
    s32 timer3;
    s32 timer4;
    f32 riseRate;
    s32 timer5;
    PlayerModel* model4;
    s32 v14;
    PlayerStateMgr* stateMgr;
    f32 sageInRate;
    sead::Vector3f* velocity3;
    Actor* actor8;
    ObjMaple* objMaple;
    RailPoint* p32;
    sead::Vector3f* position7;
    bool v182;
    sead::Vector3f* velocity4;
    Actor* actor9;
    ObjMaple* objMaple2;
    Actor* actor10;
    sead::Vector3f* position9;
    f32* p13;
    f32 p132;
    PlayerMover* mover;
    u8 flags;
    sead::Vector3f* position10;
    f32 x340;
    s32 v196;
    xlink::UserInstanceELink* effects;
    s32 isThere;
    f32 distance;
    f32 x357;
    f32 x358;
    f32 x359;
    f32 step;
    sead::Vector3f* position11;
    RailPoint* p2;
    f32 x;
    s32 y;
    s32 z;
    Actor* actor2;
    PlayerModel* model;
    PlayerAnimId nextAnim;
    Actor* actor3;
    InteractActor* interactActor2;
    Actor* actor4;
    InteractActor* interactActor3;
    s32 stateTimer;
    sead::Vector3f* position5;
    f32 x146;
    s32 isAtTarget;
    f32 x147;
    s32 isAtX;
    f32 y2;
    f32* p7;
    f32 p72;
    f32 x148;
    s32 isAtY;
    f32 z2;
    f32* p8;
    f32 p82;
    s32 isAtZ;
    sead::Vector3f* position6;
    s32 angleToTarget;
    s32 isReady;
    s32 nextState;
    bool isSageWarp;
    s32 goFrame;
    sead::Color4u8* endColor;
    sead::Color4u8* startColor;
    RailWalkStep railStep;
    s32 v76;
    s32 animEnd = state - 0x7E;
    switch (animEnd) {
    case 0:
        approach(mAngle, mTargetAngle, 0.2f);
        animEnd = mAnimEnd;
        if (animEnd == 0) {
            animEnd = mModel->mLowerAnim.isFinished();
            if (animEnd == 0) return;
            if (!(mInput->mStickPower > 0.0f)) goto L4F;
            goto L4D;
        }
        if (animEnd == 1 || animEnd == 2 || animEnd != 3) return;
        animEnd = mModel->mLowerAnim.isFinished();
        if (animEnd == 0) return;
        model = mModel;
        nextAnim = mNextAnim;
        field<s32>(bc0, 0x0) = 6;
        model->mUpperAnim.play(nextAnim, true, false, field<s32>(bc0, 0x0));
        field<s32>(bc0, 0x0) = 6;
        model->mLowerAnim.play(nextAnim, true, false, field<s32>(bc0, 0x0));
        animEnd = 1;
        mAnimEnd = (DemoAnimEnd)animEnd;
        return;
    case 1:
        railStep = mRailStep;
        if (railStep == cRailWalkStep_ToStart) {
            ((sead::Vector3f*)((s32)bc0 + 16))->setSub(mRailStart, *mPosition);
            s32 toStartZ = field<s32>(bc0, 0x18);
            field<s32>(bc0, 0x4) = field<s32>(bc0, 0x10);
            field<s32>(bc0, 0xC) = toStartZ;
            field<f32>(bc0, 0x8) = 0.0f;
            ((sead::Vector3f*)((s32)bc0 + 4))->normalize();
            ((sead::Vector3f*)((s32)bc0 + 4))->setMul(*(sead::Vector3f*)((s32)bc0 + 4), 0.05f);
            sead::Vector3f* velocity = mVelocity;
            velocity->x = field<f32>(bc0, 0x4);
            velocity->y = field<f32>(bc0, 0x8);
            velocity->z = field<f32>(bc0, 0xC);
            s32 angleToStart = angleOf(*(sead::Vector3f*)((s32)bc0 + 4));
            approach(mAngle, angleToStart, 0.08f);
            playMoveAnim(false, cPlayerAnim_Walk, 0.05f);
            sead::Vector3f* position = mPosition;
            f32 x27 = position->x - mRailStart.x;
            f32 x28 = position->z - mRailStart.z;
            if (__builtin_sqrtf(x27 * x27 + x28 * x28) <= 0.1f) {
                v14 = 0;
                mRailStep = cRailWalkStep_OnRail;
                goto L160;
            }
        } else if (railStep == cRailWalkStep_OnRail) {
            if (mRailLength != 0.0f) {
                sead::Vector3f* velocity2 = mVelocity;
                velocity2->x = 0.0f;
                velocity2->y = 0.0f;
                velocity2->z = 0.0f;
                f32 ratePerFrame = 0.05f / mRailLength;
                s32 frame_ = mRailFrame + 1;
                copy<3>((void*)((s32)bc0 + 0x54), mPosition);
                Rail* rail = mRail;
                sead::Vector3f* position2 = mPosition;
                RailPoint** p = rail->mPoints.ptrs();
                f32 rate = (f32)frame_ * ratePerFrame;
                RailPoint* railPoint = p && rail->mPoints.mPtrNum != 0 ? *p : NULL;
                if (p) {
                    s32 ptrNum = rail->mPoints.mPtrNum;
                    if ((u32)ptrNum > (u32)(ptrNum - 1)) {
                        p2 = p[ptrNum - 1];
                        goto LC8;
                    }
                }
                p2 = NULL;
            LC8:;
                f32 x31 = rate * 3.0f;
                f32 restRate = 1.0f - rate;
                f32 endWeight = rate * rate * rate;
                f32 lateWeight = x31 * rate * restRate;
                f32 startWeight = restRate * restRate * restRate;
                f32 earlyWeight = x31 * restRate * restRate;
                if (!mIsRailReversed) {
                    ((sead::Vector3f*)((s32)bc0 + 128))->setMul(railPoint->mPosition, startWeight);
                    copy<3>((void*)((s32)bc0 + 4), (void*)((s32)bc0 + 128));
                    ((sead::Vector3f*)((s32)bc0 + 128))->setMul(railPoint->mControlPoints[1], earlyWeight);
                    copy<3>((void*)((s32)bc0 + 32), (void*)((s32)bc0 + 128));
                    ((sead::Vector3f*)((s32)bc0 + 128))->setAdd(*(sead::Vector3f*)((s32)bc0 + 4), *(sead::Vector3f*)((s32)bc0 + 32));
                    copy<3>((void*)((s32)bc0 + 0x74), (void*)((s32)bc0 + 128));
                    ((sead::Vector3f*)((s32)bc0 + 128))->setMul(p2->mControlPoints[0], lateWeight);
                    copy<3>((void*)((s32)bc0 + 0x3C), (void*)((s32)bc0 + 128));
                    ((sead::Vector3f*)((s32)bc0 + 128))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x74), *(sead::Vector3f*)((s32)bc0 + 0x3C));
                    copy<3>((void*)((s32)bc0 + 0x2C), (void*)((s32)bc0 + 128));
                    ((sead::Vector3f*)((s32)bc0 + 0x48))->setMul(p2->mPosition, endWeight);
                    copy<3>((void*)((s32)bc0 + 0x14), (void*)((s32)bc0 + 0x48));
                    ((sead::Vector3f*)((s32)bc0 + 0x48))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x2C), *(sead::Vector3f*)((s32)bc0 + 0x14));
                    copy<3>(position2, (void*)((s32)bc0 + 0x48));
                } else {
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setMul(railPoint->mPosition, startWeight);
                    copy<3>((void*)((s32)bc0 + 4), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setMul(railPoint->mControlPoints[0], earlyWeight);
                    copy<3>((void*)((s32)bc0 + 0x74), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setAdd(*(sead::Vector3f*)((s32)bc0 + 4), *(sead::Vector3f*)((s32)bc0 + 0x74));
                    copy<3>((void*)((s32)bc0 + 32), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setMul(p2->mControlPoints[1], lateWeight);
                    copy<3>((void*)((s32)bc0 + 128), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setAdd(*(sead::Vector3f*)((s32)bc0 + 32), *(sead::Vector3f*)((s32)bc0 + 128));
                    copy<3>((void*)((s32)bc0 + 0x14), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setMul(p2->mPosition, endWeight);
                    copy<3>((void*)((s32)bc0 + 0x2C), (void*)((s32)bc0 + 0x38));
                    ((sead::Vector3f*)((s32)bc0 + 0x38))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x14), *(sead::Vector3f*)((s32)bc0 + 0x2C));
                    copy<3>(position2, (void*)((s32)bc0 + 0x38));
                }
                ((sead::Vector3f*)((s32)bc0 + 4))->setSub(*mPosition, *(sead::Vector3f*)((s32)bc0 + 0x54));
                copy<3>((void*)((s32)bc0 + 0x64), (void*)((s32)bc0 + 4));
                s32 railAngle = angleOf(*(sead::Vector3f*)((s32)bc0 + 0x64));
                approach(mAngle, railAngle, 0.08f);
                playMoveAnim(false, cPlayerAnim_Walk, 0.05f);
                if (rate < 1.0f) goto L15E;
            } else {
                Rail* rail2 = mRail;
                sead::Vector3f* position3 = mPosition;
                RailPoint** p3 = rail2->mPoints.ptrs();
                if (p3) {
                    s32 ptrNum2 = rail2->mPoints.mPtrNum;
                    if ((u32)ptrNum2 > (u32)(ptrNum2 - 1)) {
                        p32 = p3[ptrNum2 - 1];
                        goto LA1;
                    }
                }
                p32 = NULL;
            LA1:;
                position3->x = p32->mPosition.x;
                position3->y = p32->mPosition.y;
                position3->z = p32->mPosition.z;
            }
            changeState(cPlayerState_Wait);
        }
    L15E:;
        v14 = mRailFrame + 1;
    L160:;
        mRailFrame = v14;
        return;
    case 2:
        if (mStateMgr->mStateTimer == 0xF) {
            Actor* actor = sActorMgr->mTable.findById(mActorId);
            InteractActor* interactActor = sead::DynamicCast<InteractActor>(actor);
            if (interactActor) {
                field<s32>(bc0, 0x0) = 0;
                field<s32>(bc0, 0x4) = 0;
                field<s32>(bc0, 0x14) = -1;
                interactActor->startAction((ActionInfo*)bc0);
            }
        }
        if (mMovesToTarget) {
            approach(mAngle, mTargetAngle, 0.1f);
            sead::Vector3f* position4 = mPosition;
            y = bits(mTargetPosition.y);
            z = bits(mTargetPosition.z);
            field<s32>(bc0, 0x4) = bits(mTargetPosition.x);
            field<s32>(bc0, 0x8) = y;
            field<s32>(bc0, 0xC) = z;
            ((sead::Vector3f*)((s32)bc0 + 0x2C))->setSub(*(sead::Vector3f*)((s32)bc0 + 4), *position4);
            copy<3>((void*)((s32)bc0 + 32), (void*)((s32)bc0 + 0x2C));
            ((sead::Vector3f*)((s32)bc0 + 0x2C))->setMul(*(sead::Vector3f*)((s32)bc0 + 32), 0.1f);
            copy<3>((void*)((s32)bc0 + 0x14), (void*)((s32)bc0 + 0x2C));
            position4->setAdd(*position4, *(sead::Vector3f*)((s32)bc0 + 0x14));
        }
        actor2 = sActorMgr->mTable.findById(mActorId);
        animEnd = (s32)data_00726A60;
        if ((animEnd & 1) == 0) {
            animEnd = __cxa_guard_acquire((s32*)&data_00726A60);
            if (animEnd != 0) {
                data_00726A64 = (S_00725B50*)data_006F5D5C;
                animEnd = (s32)&data_00726A60;
            }
        }
        if (!actor2) return;
        actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)InteractActor::getRuntimeTypeInfoStatic());
        return;
    case 3:
        actor3 = sActorMgr->mTable.findById(mActorId);
        interactActor2 = sead::DynamicCast<InteractActor>(actor3);
        if (interactActor2) {
            ((sead::Vector3f*)((s32)bc0 + 0x14))->setSub(interactActor2->mPosition, *mPosition);
            copy<3>((void*)((s32)bc0 + 8), (void*)((s32)bc0 + 0x14));
            s32 angleToActor = angleOf(*(sead::Vector3f*)((s32)bc0 + 8));
            approach(mAngle, angleToActor, 0.1f);
        }
        if (mStateMgr->mStateTimer == 0xF) {
            if (!interactActor2) {
                if (!(mInput->mStickPower > 0.0f)) goto L4F;
                goto L4D;
            }
            field<s32>(bc0, 0x8) = 0;
            field<s32>(bc0, 0xC) = 0;
            field<s32>(bc0, 0x1C) = -1;
            interactActor2->startAction((ActionInfo*)((s32)bc0 + 8));
        }
        animEnd = mModel->mLowerAnim.isFinished();
        if (animEnd == 0) return;
        if (!(mInput->mStickPower > 0.0f)) goto L4F;
        goto L4D;
    case 4:
        actor4 = sActorMgr->mTable.findById(mActorId);
        interactActor3 = sead::DynamicCast<InteractActor>(actor4);
        if ((u32)mStateMgr->mStateTimer < 0x1E) approach(mAngle, mTargetAngle, 0.135f);
        stateTimer = mStateMgr->mStateTimer;
        if ((u32)stateTimer > 0x14 && mInput->mStickPower > 0.0f) {
            changeState(cPlayerState_Move);
            return;
        }
        if (stateTimer == 0xF) {
            if (!interactActor3) {
                if (!(mInput->mStickPower > 0.0f)) goto L4F;
                goto L4D;
            }
            field<s32>(bc0, 0x8) = 0;
            field<s32>(bc0, 0xC) = 0;
            field<s32>(bc0, 0x1C) = -1;
            interactActor3->startAction((ActionInfo*)((s32)bc0 + 8));
        }
        animEnd = mModel->mLowerAnim.isFinished();
        if (animEnd == 0) return;
        if (!(mInput->mStickPower > 0.0f)) goto L4F;
        goto L4D;
    case 5:
        if (mIsSageWarp) {
            u16* p6 = &sMenuMgr->mFlags;
            *p6 |= 4;
        }
        position5 = mPosition;
        x146 = mTargetPosition.x;
        isAtTarget = 0;
        x147 = position5->x;
        if (!(x146 - x147 > 0.05f)) {
            if (!(x146 - x147 < -0.05f)) {
                isAtX = 1;
                position5->x = x146;
            } else {
                isAtX = 0;
                position5->x = x147 - 0.05f;
            }
        } else {
            isAtX = 0;
            position5->x = x147 + 0.05f;
        }
        y2 = mTargetPosition.y;
        p7 = &mPosition->y;
        p72 = *p7;
        x148 = y2 - p72;
        if (!(x148 > 0.05f)) {
            if (!(x148 < -0.05f)) {
                isAtY = 1;
            } else {
                isAtY = 0;
                y2 = p72 - 0.05f;
            }
            *p7 = y2;
        } else {
            isAtY = 0;
            *p7 = p72 + 0.05f;
        }
        z2 = mTargetPosition.z;
        p8 = &mPosition->z;
        p82 = *p8;
        if (!(z2 - p82 > 0.05f)) {
            if (z2 - p82 < -0.05f) {
                isAtZ = 0;
                *p8 = p82 - 0.05f;
            } else {
                isAtZ = 1;
                *p8 = z2;
            }
        } else {
            isAtZ = 0;
            *p8 = p82 + 0.05f;
        }
        position6 = mPosition;
        if ((isAtX & isAtY & isAtZ) != 0) isAtTarget = 1;
        ((sead::Vector3f*)((s32)bc0 + 0x1C))->setSub(mTargetPosition, *position6);
        copy<3>((void*)((s32)bc0 + 16), (void*)((s32)bc0 + 0x1C));
        angleToTarget = angleOf(*(sead::Vector3f*)((s32)bc0 + 16));
        approach(mAngle, angleToTarget, 0.1f);
        if (isAtTarget == 0) {
            playMoveAnim(false, cPlayerAnim_Walk, 0.04f);
            isReady = 0;
        } else {
            isReady = chaseRate(mAngle, 0, 0xB60B60, 0x7FFFFFFF, 0.07f);
            if (isReady != 0) goto L312;
        }
        if (!mIsSageWarp) {
            f32 glowRate = (f32)(u32)mStateMgr->mStateTimer * 0.033333335f;
            if (glowRate < 0.0f) {
                glowRate = 0.0f;
            } else if (glowRate > 1.0f) {
                glowRate = 1.0f;
            }
            new ((void*)((s32)bc0 + 4)) sead::Color4u8();
            lerpColor((sead::Color4u8*)((s32)bc0 + 4), (sead::Color4u8*)((u8*)mModel + 0x10C), &sWarpHoleColor, glowRate);
            mPlayer->setColor(1, (sead::Color4u8*)((s32)bc0 + 4));
        }
    L312:;
        mMover->mIsBodyCheckEnabled = false;
        isSageWarp = mIsSageWarp;
        goFrame = isSageWarp ? 0xAA : 1;
        if (isReady != 0) {
            if (!isSageWarp || mTimer < 0x28) {
                PlayerModel* model2 = mModel;
                field<s32>(bc0, 0x0) = 0x1E;
                model2->mUpperAnim.play(cPlayerAnim_Warp, true, true, field<s32>(bc0, 0x0));
                field<s32>(bc0, 0x0) = 0x1E;
                model2->mLowerAnim.play(cPlayerAnim_Warp, true, true, field<s32>(bc0, 0x0));
            }
            s32 timer = mTimer;
            if (goFrame <= timer) {
                f32 whiteRate = (f32)(timer - goFrame) * 0.016666668f;
                if (whiteRate < 0.0f) {
                    whiteRate = 0.0f;
                } else if (whiteRate > 1.0f) {
                    whiteRate = 1.0f;
                }
                new (bc0) sead::Color4u8();
                f32 x174 = whiteRate;
                if (mIsSageWarp) {
                    endColor = &sSageWarpColor;
                    startColor = (sead::Color4u8*)((u8*)mModel + 0x10C);
                } else {
                    startColor = &sWarpHoleColor;
                    endColor = &sWarpHoleEndColor;
                }
                lerpColor((sead::Color4u8*)bc0, startColor, endColor, x174);
                mPlayer->setColor(1, (sead::Color4u8*)bc0);
            }
            s32 nextTimer = mTimer + 1;
            bool v64 = mIsSageWarp;
            mTimer = nextTimer;
            if (v64) {
                if (nextTimer == 0x28) {
                    PlayerModel* model3 = mModel;
                    field<s32>(bc0, 0x0) = 6;
                    model3->mUpperAnim.play(cPlayerAnim_Dance, true, true, field<s32>(bc0, 0x0));
                    field<s32>(bc0, 0x0) = 6;
                    model3->mLowerAnim.play(cPlayerAnim_Dance, true, true, field<s32>(bc0, 0x0));
                    mStateMgr->holdSword();
                    sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP_SAGE_PLACE", NULL);
                    if (!mIsSageWarp) goto L393;
                }
                if (mTimer == 0x50) NpcBase::startAllSagePoses(0);
            }
        L393:;
            if (mTimer == goFrame) {
                Actor* actor5 = sActorMgr->mTable.findById(mActorId);
                WarpHoleBase* warpHoleBase = sead::DynamicCast<WarpHoleBase>(actor5);
                if (warpHoleBase) warpHoleBase->onPlayerGo();
            }
        }
        animEnd = mTimer;
        if (animEnd != goFrame + 0x3C) return;
        break;
    case 6:
        animEnd = (s32)mStateMgr;
        v76 = field<s32>(animEnd, 0x70);
        if (v76 == 0) return;
        if ((u32)field<s32>(animEnd, 0x44) >= 0x78 && ((RoomChangeEvent*)v76)->finish(false)) {
            mPlayer->restoreColor(1);
            mPlayer->setGlowEnabled(false);
            if (!(mInput->mStickPower > 0.0f)) goto L4F;
            goto L4D;
        }
        arriveRate = (f32)(u32)mStateMgr->mStateTimer * 0.008333334f;
        if (arriveRate < 0.0f) {
            arriveRate = 0.0f;
        } else if (arriveRate > 1.0f) {
            arriveRate = 1.0f;
        }
        new ((void*)((s32)bc0 + 4)) sead::Color4u8();
        lerpColor((sead::Color4u8*)((s32)bc0 + 4), mIsSageWarp ? &sSageWarpColor : &sWarpHoleEndColor, (sead::Color4u8*)((u8*)mModel + 0x10C), arriveRate);
        mPlayer->setGlowEnabled(true);
        mPlayer->setColor(1, (sead::Color4u8*)((s32)bc0 + 4));
        animEnd = mStateMgr->mStateTimer;
        if (animEnd != 1) return;
        v84 = sSoundMgr->isEnvSoundKind(cStageSoundKind_SagePlace);
        if (v84) {
            sSoundMgr->stopSound(sead::SafeString("SE_S_WARP_HOLE_SAGE_OUT"), 0x3C);
            return;
        }
        v85 = sSoundMgr->wasEnvSoundKind(cStageSoundKind_SagePlace);
        if (!v85) {
            new (bc0) SoundHandle();
            sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_END"), (SoundHandle*)bc0);
            ((SoundHandle*)bc0)->setStartDelay(0xF);
            sSoundMgr->stopSE(sead::SafeString("SE_S_WARP_HOLE"), 0xF, 0xF);
            (((SoundHandle*)(SoundHandle*)bc0))->SoundHandle::~SoundHandle();
            return;
        }
        new (bc0) SoundHandle();
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_END_SAGE_OUT"), (SoundHandle*)bc0);
        ((SoundHandle*)bc0)->setStartDelay(0xF);
        sSoundMgr->stopSE(sead::SafeString("SE_S_WARP_HOLE_SAGE_OUT"), 0xF, 0xF);
        (((SoundHandle*)(SoundHandle*)bc0))->SoundHandle::~SoundHandle();
        return;
    case 7:
        stopRate = (f32)mTimer * 0.2f;
        if (stopRate < 0.0f) {
            stopRate = 0.0f;
        } else if (stopRate > 1.0f) {
            stopRate = 1.0f;
        }
        stopSpeed = (1.0f - stopRate) * mAnimSpeed;
        mModel->mUpperAnim.setSpeed(stopSpeed);
        mModel->mLowerAnim.setSpeed(stopSpeed);
        timer2 = mTimer;
        if (timer2 >= 0xA) {
            f32 sinkRate = (f32)(timer2 - 0xA) * 0.033333335f;
            if (sinkRate < 0.0f) {
                sinkRate = 0.0f;
            } else if (sinkRate > 1.0f) {
                sinkRate = 1.0f;
            }
            new (bc0) sead::Color4u8();
            lerpColor((sead::Color4u8*)bc0, (sead::Color4u8*)((u8*)mModel + 0x10C), &sWarpFloorColor, sinkRate);
            mPlayer->setColor(1, (sead::Color4u8*)bc0);
            if (mTimer >= 0x28) mPlayer->mIsVisible = false;
        }
        animEnd = mTimer + 1;
        mTimer = animEnd;
        if (animEnd != 0x3C) return;
        if (!mWarpsInStage) {
            mIsStageChangeWanted = true;
        } else {
            field<s32>(bc0, 0x0) = 1;
            field<s32>(bc0, 0x4) = 1;
            field<s32>(bc0, 0x8) = 1;
            mFade.start(0xF, 0x14, 0x1E, (ColorFadeColor)field<s32>(bc0, 0x0), field<s32>(bc0, 0x4), field<s32>(bc0, 0x8));
        }
        actor6 = sActorMgr->mTable.findById(mActorId);
        actor7 = actor6;
        animEnd = data_00725E84;
        if ((animEnd & 1) == 0) {
            animEnd = __cxa_guard_acquire((s32*)&data_00725E84);
            if (animEnd != 0) {
                data_00725E88 = (S_00725B50*)data_006F5D5C;
                animEnd = (s32)&data_00725E84;
            }
        }
        if (actor7) {
            animEnd = actor7->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725E88);
            if (animEnd != 0) goto L4BA;
        }
        actor6 = NULL;
    L4BA:;
        if (!actor6) return;
        ((sead::Vector3f*)((s32)bc0 + 4))->setSub(actor6->mPosition, *mPosition);
        copy<3>(&mWarpOffset, (void*)((s32)bc0 + 4));
        mStartAngle = *mAngle;
        return;
    case 8:
        if (mStateMgr->mStateTimer == 1) {
            new ((void*)((s32)bc0 + 8)) SoundHandle();
            sSoundMgr->playSE(sead::SafeString("SE_S_WARP_FLOOR_END"), (SoundHandle*)((s32)bc0 + 8));
            ((SoundHandle*)((s32)bc0 + 8))->setStartDelay(0xF);
            sSoundMgr->stopSE(sead::SafeString("SE_S_WARP_FLOOR"), 0xF, 0xF);
            (((SoundHandle*)(SoundHandle*)((s32)bc0 + 8)))->SoundHandle::~SoundHandle();
        }
        mVelocity->y = 0.0f;
        animEnd = (s32)mStateMgr;
        if ((u32)field<s32>(animEnd, 0x44) <= 0x1E) return;
        v127 = field<s32>(animEnd, 0x70);
        if (!mWarpsInStage && v127 == 0) return;
        timer3 = mTimer;
        if (timer3 >= 0x1E) {
            f32 startRate = (f32)(timer3 - 0x1E) * 0.2f;
            if (startRate < 0.0f) {
                startRate = 0.0f;
            } else if (startRate > 1.0f) {
                startRate = 1.0f;
            }
            f32 startSpeed = startRate * mAnimSpeed;
            mModel->mUpperAnim.setSpeed(startSpeed);
            mModel->mLowerAnim.setSpeed(startSpeed);
        }
        timer4 = mTimer;
        if (!mWarpsInStage) {
            if (timer4 >= 0x23 && ((RoomChangeEvent*)v127)->finish(false)) {
                mPlayer->restoreColor(1);
                mPlayer->setGlowEnabled(false);
                mStateMgr->mWaitEvent->requestEnd();
                if (!(mInput->mStickPower > 0.0f)) goto L4F;
                goto L4D;
            }
        } else if (timer4 >= 0x23) {
            mPlayer->restoreColor(1);
            mPlayer->setGlowEnabled(false);
            changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
            mStateMgr->mWaitEvent->requestEnd();
            return;
        }
        riseRate = (f32)mTimer * 0.033333335f;
        if (riseRate < 0.0f) {
            riseRate = 0.0f;
        } else if (riseRate > 1.0f) {
            riseRate = 1.0f;
        }
        new ((void*)((s32)bc0 + 4)) sead::Color4u8();
        lerpColor((sead::Color4u8*)((s32)bc0 + 4), &sWarpFloorColor, (sead::Color4u8*)((u8*)mModel + 0x10C), riseRate);
        mPlayer->setColor(1, (sead::Color4u8*)((s32)bc0 + 4));
        mTimer++;
        return;
    case 9:
        mMover->mIsBodyCheckEnabled = false;
        model4 = mModel;
        field<s32>(bc0, 0x0) = 0x1E;
        model4->mUpperAnim.play(cPlayerAnim_Warp, true, true, field<s32>(bc0, 0x0));
        field<s32>(bc0, 0x0) = 0x1E;
        model4->mLowerAnim.play(cPlayerAnim_Warp, true, true, field<s32>(bc0, 0x0));
        timer5 = mTimer;
        if (timer5 >= 0x3D) {
            f32 sageOutRate = (f32)(timer5 - 0x3D) * 0.033333335f;
            if (sageOutRate < 0.0f) {
                sageOutRate = 0.0f;
            } else if (sageOutRate > 1.0f) {
                sageOutRate = 1.0f;
            }
            new (bc0) sead::Color4u8();
            lerpColor((sead::Color4u8*)bc0, &sWarpHoleColor, &sWarpHoleEndColor, sageOutRate);
            mPlayer->setColor(1, (sead::Color4u8*)bc0);
        }
        animEnd = mTimer + 1;
        mTimer = animEnd;
        if (animEnd != 0x5B) return;
        break;
    case 10:
        stateMgr = mStateMgr;
        animEnd = (s32)stateMgr->mRoomChangeEvent;
        if (animEnd == 0) return;
        if ((u32)stateMgr->mStateTimer >= 0x78 && ((RoomChangeEvent*)animEnd)->finish(false)) {
            mPlayer->restoreColor(1);
            mPlayer->setGlowEnabled(false);
            if (!(mInput->mStickPower > 0.0f)) goto L4F;
            goto L4D;
        }
        sageInRate = (f32)(u32)mStateMgr->mStateTimer * 0.008333334f;
        if (sageInRate < 0.0f) {
            sageInRate = 0.0f;
        } else if (sageInRate > 1.0f) {
            sageInRate = 1.0f;
        }
        new ((void*)((s32)bc0 + 4)) sead::Color4u8();
        lerpColor((sead::Color4u8*)((s32)bc0 + 4), &sWarpHoleEndColor, (sead::Color4u8*)((u8*)mModel + 0x10C), sageInRate);
        mPlayer->setGlowEnabled(true);
        mPlayer->setColor(1, (sead::Color4u8*)((s32)bc0 + 4));
        animEnd = mStateMgr->mStateTimer;
        if (animEnd != 1) return;
        new (bc0) SoundHandle();
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_END_SAGE_IN"), (SoundHandle*)bc0);
        ((SoundHandle*)bc0)->setStartDelay(0xF);
        sSoundMgr->stopSE(sead::SafeString("SE_S_WARP_HOLE_SAGE_IN"), 0xF, 0xF);
        (((SoundHandle*)(SoundHandle*)bc0))->SoundHandle::~SoundHandle();
        return;
    case 11:
        velocity3 = mVelocity;
        velocity3->x = 0.0f;
        velocity3->y = 0.0f;
        velocity3->z = 0.0f;
        actor8 = sActorMgr->mTable.findById(mActorId);
        objMaple = sead::DynamicCast<ObjMaple>(actor8);
        if (objMaple) {
            calcPositionBelowHand((sead::Vector3f*)((s32)bc0 + 8), objMaple->updateBroomPosition());
            mPositionSpring.update((sead::Vector3f*)((s32)bc0 + 8), 0.1f, 0.6f);
            approach(mAngle, objMaple->mAngle, 0.1f);
        }
        position7 = mPosition;
        position7->x = mPositionSpring.mValue.x;
        position7->y = mPositionSpring.mValue.y;
        position7->z = mPositionSpring.mValue.z;
        v182 = mModel->mLowerAnim.isFinished();
        if (v182) goto L693;
        return;
    case 12:
        velocity4 = mVelocity;
        velocity4->x = 0.0f;
        velocity4->y = 0.0f;
        velocity4->z = 0.0f;
        actor9 = sActorMgr->mTable.findById(mActorId);
        objMaple2 = sead::DynamicCast<ObjMaple>(actor9);
        if (objMaple2) {
            calcPositionBelowHand((sead::Vector3f*)bc0, objMaple2->updateBroomPosition());
            approach(mAngle, objMaple2->mAngle, 0.1f);
            sead::Vector3f* position8 = mPosition;
            position8->x = field<f32>(bc0, 0x0);
            position8->y = field<f32>(bc0, 0x4);
            position8->z = field<f32>(bc0, 0x8);
        }
        animEnd = mModel->mLowerAnim.isFinished();
        if (animEnd == 0) return;
        goto L693;
    case 13:
        actor10 = sActorMgr->mTable.findById(mActorId);
        actor10 = sead::DynamicCast<ObjMaple>(actor10);
        if (!actor10) goto L705;
        goto L6CF;
    case 14:
        actor10 = sActorMgr->mTable.findById(mActorId);
        actor10 = sead::DynamicCast<ObjMaple>(actor10);
        if (actor10) goto L6CF;
        goto L705;
    case 15:
        approach(mAngle, mTargetAngle, 0.2f);
        position10 = mPosition;
        x340 = position10->x;
        position10->x = x340 + (mBroomPosition.x - x340) * 0.2f;
        p13 = &mPosition->z;
        p132 = *p13;
        *p13 = p132 + (mBroomPosition.z - p132) * 0.2f;
        mover = mMover;
        flags = mover->mGround.mFlags;
        if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) {
            animEnd = (s32)mModel;
            field<u8>(animEnd, 0xC8) = 1;
            return;
        }
        if (!mHasLanded) sSoundMgr->playLandingSound();
        v196 = bits(mModel->mLowerAnim.getFrame());
        if (v196 >= 0x40400000) {
            if (!(mInput->mStickPower > 0.0f)) {
                v196 = mModel->mLowerAnim.isFinished();
                if (v196 != 0) changeState(cPlayerState_Wait);
            } else {
                changeState(cPlayerState_Move);
            }
        }
        mHasLanded = true;
        return;
    case 16:
        approach(mAngle, 0, 0.125f);
        animEnd = mResultAnim;
        if (animEnd != 0x89) return;
        animEnd = mStateMgr->mStateTimer;
        if (animEnd != 0x2B) return;
        effects = mPlayer->mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)bc0, effects, "Kime2");
        return;
    case 17:
        isThere = 0;
        ((sead::Vector3f*)((s32)bc0 + 0x18))->setSub(mTargetPosition, *mPosition);
        x357 = field<f32>(bc0, 0x20);
        x358 = field<f32>(bc0, 0x18);
        x359 = field<f32>(bc0, 0x1C);
        step = 0.05f;
        field<f32>(bc0, 0x8) = x357;
        field<f32>(bc0, 0x0) = x358;
        field<f32>(bc0, 0x4) = x359;
        distance = __builtin_sqrtf(x358 * x358 + x359 * x359 + x357 * x357);
        if (step > distance) {
            step = distance;
            isThere = 1;
        }
        ((sead::Vector3f*)bc0)->normalize();
        position11 = mPosition;
        ((sead::Vector3f*)((s32)bc0 + 0x2C))->setMul(*(sead::Vector3f*)bc0, step);
        copy<3>((void*)((s32)bc0 + 0xC), (void*)((s32)bc0 + 0x2C));
        ((sead::Vector3f*)((s32)bc0 + 0x2C))->setAdd(*position11, *(sead::Vector3f*)((s32)bc0 + 0xC));
        copy<3>(position11, (void*)((s32)bc0 + 0x2C));
        if (isThere == 0) {
            playMoveAnim(false, cPlayerAnim_Walk, 0.05f);
            if (mArrivalTimer == -1 && !mHasArrived) {
                ((sead::Vector3f*)((s32)bc0 + 0xC))->setSub(mTargetPosition, *mPosition);
                copy<3>(bc0, (void*)((s32)bc0 + 0xC));
                s32 walkAngle = angleOf(*(sead::Vector3f*)bc0);
                approach(mAngle, walkAngle, 0.1f);
                return;
            }
        } else {
            playMoveAnim(false, cPlayerAnim_Walk, 0.0f);
            s32 arrivalTimer = mArrivalTimer;
            if (arrivalTimer > 0) {
                arrivalTimer--;
                mArrivalTimer = arrivalTimer;
                if (arrivalTimer == 0) {
                    mHasArrived = true;
                    goto L7A8;
                }
            }
            if (arrivalTimer == -1) mArrivalTimer = 0xF;
        }
    L7A8:;
        approach(mAngle, mTargetAngle, 0.15f);
        return;
    default:
        return;
    }
    mIsStageChangeWanted = true;
    return;
L4F:;
    nextState = 0;
    goto L50;
L4D:;
    nextState = 1;
L50:;
    changeState((PlayerStateId)nextState);
    return;
L693:;
    changeState(cPlayerState_BroomTransferOut);
    return;
L6CF:;
    calcPositionBelowHand((sead::Vector3f*)((s32)bc0 + 0xC), ((ObjMaple*)actor10)->updateBroomPosition());
    approach(mAngle, actor10->mAngle, 0.1f);
    position9 = mPosition;
    position9->x = field<f32>(bc0, 0xC);
    position9->y = field<f32>(bc0, 0x10);
    position9->z = field<f32>(bc0, 0x14);
    mPlayer->mIsVisible = true;
L705:;
    u16* p12 = &sMenuMgr->mFlags;
    *p12 |= 4;
    return;
}

PlayerStateDemo::PlayerStateDemo(PlayerStateArg* arg)
    : PlayerState(arg), mFade(2)
{
    f32 x;
    f32 y;
    mRail = NULL;
    mIsRailReversed = false;
    mIsStageChangeWanted = false;
    mMovesToTarget = false;
    mHasLanded = false;
    mRailStep = cRailWalkStep_None;
    mRailFrame = 0;
    mRailStart.x = 0.0f;
    mRailStart.y = 0.0f;
    mRailStart.z = 0.0f;
    mRailLength = 0.0f;
    mActorId = 0;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mTimer = 0;
    mAnimSpeed = 0.0f;
    mWarpOffset.x = 0.0f;
    mWarpOffset.y = 0.0f;
    mWarpOffset.z = 0.0f;
    mStartAngle = *mAngle;
    f32 stateMgr = flt((s32)mStateMgr);
    (f32&)mFade.mStateMgr = stateMgr;
    mFade.mDestination = NULL;
    mWarpsInStage = false;
    mIsSageWarp = false;
    mIsLongFade = false;
    mIsWarpFloorWaitWanted = false;
    mIsWarpHoleWaitWanted = false;
    mAnimEnd = cDemoAnimEnd_Leave;
    mBroomPosition = *mPosition;
    sead::Vector3f* position = mPosition;
    x = position->x;
    y = position->y;
    mPositionSpring.mValue.z = position->z;
    mPositionSpring.mValue.x = x;
    mPositionSpring.mValue.y = y;
    mPositionSpring.mVelocity.x = 0.0f;
    mPositionSpring.mVelocity.y = 0.0f;
    mPositionSpring.mVelocity.z = 0.0f;
    mResultAnim = (PlayerAnimId)-1;
    mArrivalTimer = -1;
    mHasArrived = false;
}

PlayerStateDemo::~PlayerStateDemo()
{
    if (!mStateMgr->mIsDestroying) {
        mMover->mIsBodyCheckEnabled = true;
        mPlayer->mIsCollisionOff = false;
        mModel->mTiltRate = 1.0f;
        if ((u16)mStateMgr->mState == 0x90) mPlayer->setHidden(false);
    }
}

void SoundMgr::stopSE(const sead::SafeString& name, s32 delay, s32 fadeFrames)
{
    mSndObjPool->stop(name, delay, fadeFrames);
}

void SoundMgr::enableAllSounds()
{
    SEPlayer* sEPlayer = mSEPlayer;
    sEPlayer->mIsEnabled = true;
    sEPlayer->unk85 = 1;
    sEPlayer->mIsTalkEnabled = true;
    mSourceMgr->enableAll();
}

bool chaseRate(s32* value, s32 target, s32 min, s32 max, f32 rate)
{
    s32 isReached;
    s32 newValue;
    s32 value2 = *value;
    s32 scaled = toInt((f32)(target - value2) * rate);
    s32 step = (scaled ^ scaled >> 0x1F) - (scaled >> 0x1F);
    if (step == (s32)(s32)0x80000000) step = max;
    if (step < min) {
        step = min;
    } else if (max < step) {
        step = max;
    }
    if (step != (s32)(s32)0x80000000) {
        isReached = 0;
        if (target - value2 > step) {
            newValue = value2 + step;
        } else {
            if (-step <= target - value2) goto L1D;
            newValue = value2 - step;
        }
        *value = newValue;
        return isReached;
    }
L1D:;
    isReached = 1;
    *value = target;
    return isReached;
}

void clampAngle(s32* angle, s32 min, s32 max)
{
    s32 angle2 = *angle;
    if (angle2 < min) {
        *angle = min;
    } else {
        if (max >= angle2) max = angle2;
        *angle = max;
    }
}

void approachIn(s32* value, s32 target, s32 frames)
{
    if (frames <= 1) frames = 1;
    s32 value2 = *value;
    *value = toInt((f32)(target - value2) * (1.0f / (f32)frames)) + value2;
}

void initAngle(s32* angle)
{
    *angle = 0;
}

void lerpColor(sead::Color4u8* out, sead::Color4u8* start, sead::Color4u8* end, f32 rate)
{
    out->r = toUInt(hermite(rate, 0.0f, (f32)(u32)start->r, 0.0f, 1.0f, (f32)(u32)end->r, 1.0f));
    out->g = toUInt(hermite(rate, 0.0f, (f32)(u32)start->g, 0.0f, 1.0f, (f32)(u32)end->g, 1.0f));
    out->b = toUInt(hermite(rate, 0.0f, (f32)(u32)start->b, 0.0f, 1.0f, (f32)(u32)end->b, 1.0f));
    out->a = toUInt(hermite(rate, 0.0f, (f32)(u32)start->a, 0.0f, 1.0f, (f32)(u32)end->a, 1.0f));
}

// Adds up 20 pieces of the Bezier curve between the first and the last point.
f32 PlayerStateDemo::calcRailLength(Rail* rail)
{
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
    f32 nextX;
    f32 nextY;
    f32 nextZ;
    RailPoint* p22;
    s32 piecesLeft = 0x14;
    Rail* rail2 = mRail;
    f32 length = 0.0f;
    RailPoint** p = rail2->mPoints.ptrs();
    f32 rate = 0.05f;
    sead::Vector3f* vector3f = &(p && rail2->mPoints.mPtrNum != 0 ? *p : NULL)->mPosition;
    f32 lastX = vector3f->x;
    f32 lastY = vector3f->y;
    f32 lastZ = vector3f->z;
    do {
        RailPoint** p2 = rail->mPoints.ptrs();
        RailPoint* railPoint = p2 && rail->mPoints.mPtrNum != 0 ? *p2 : NULL;
        if (p2) {
            s32 ptrNum = rail->mPoints.mPtrNum;
            if ((u32)ptrNum > (u32)(ptrNum - 1)) {
                p22 = p2[ptrNum - 1];
                goto L24;
            }
        }
        p22 = NULL;
    L24:;
        f32 restRate = 1.0f - rate;
        f32 x5 = rate * 3.0f;
        f32 endWeight = rate * rate * rate;
        f32 startWeight = restRate * restRate * restRate;
        f32 earlyWeight = x5 * restRate * restRate;
        f32 lateWeight = x5 * rate * restRate;
        if (!mIsRailReversed) {
            vector.setMul(railPoint->mPosition, startWeight);
            vector7 = vector;
            vector14.setMul(railPoint->mControlPoints[1], earlyWeight);
            vector6 = vector14;
            vector15.setAdd(vector7, vector6);
            vector5 = vector15;
            vector16.setMul(p22->mControlPoints[0], lateWeight);
            vector4 = vector16;
            vector17.setAdd(vector5, vector4);
            vector3 = vector17;
            vector18.setMul(p22->mPosition, endWeight);
            vector2 = vector18;
            vector19.setAdd(vector3, vector2);
            nextX = vector19.x;
            nextY = vector19.y;
            nextZ = vector19.z;
        } else {
            vector20.setMul(railPoint->mPosition, startWeight);
            vector13 = vector20;
            vector21.setMul(railPoint->mControlPoints[0], earlyWeight);
            vector12 = vector21;
            vector22.setAdd(vector13, vector12);
            vector11 = vector22;
            vector23.setMul(p22->mControlPoints[1], lateWeight);
            vector10 = vector23;
            vector24.setAdd(vector11, vector10);
            vector9 = vector24;
            vector25.setMul(p22->mPosition, endWeight);
            vector8 = vector25;
            vector26.setAdd(vector9, vector8);
            nextX = vector26.x;
            nextY = vector26.y;
            nextZ = vector26.z;
        }
        rate += 0.05f;
        piecesLeft--;
        f32 stepX = nextX - lastX;
        f32 stepY = nextY - lastY;
        f32 stepZ = nextZ - lastZ;
        lastX = nextX;
        lastY = nextY;
        lastZ = nextZ;
        length = length + __builtin_sqrtf(stepX * stepX + stepY * stepY + stepZ * stepZ);
    } while (piecesLeft > 0);
    return length;
}

s32 PlayerStateDemo::getCameraTarget(sead::Vector3f* outPosition)
{
    if ((u32)(mStateMgr->mState - 0x89) > 4) return PlayerState::getCameraTarget(outPosition);
    outPosition->x = mBroomPosition.x;
    outPosition->y = mBroomPosition.y;
    outPosition->z = mBroomPosition.z;
    return 0;
}

bool SoundMgr::wasEnvSoundKind(StageSoundKind kind)
{
    return mEnvSoundMgr->mPrevKind == kind ? 1 : 0;
}
