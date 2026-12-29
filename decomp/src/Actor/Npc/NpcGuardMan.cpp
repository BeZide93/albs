#include "Actor/Npc/NpcGuardMan.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGuardManCaughtStep.hpp"
#include "Actor/Npc/NpcGuardManStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Field/RailWalkResult.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/TextureHook.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern f32 data_0069F654;
extern f32 data_0069F658;
extern s32 sNpcGuardManSearchAngles[4];
extern s32 sNpcGuardManSearchSpeeds[4];
extern s32 sNpcGuardManSearchMinSpeeds[4];
extern s32 sNpcGuardManSearchPauses[4];

// 0 to 2 let the guard of this kind speak, 3 and 4 let all talking guards join and leave, 5 changes the scene, 6 and 7 let the other guards move during the event.
bool NpcGuardMan::updateTalkAction(s32 action)
{
    NpcGuardManCaughtStep caughtStep;
    ActorBase* guard;
    FlowPlayer* player;
    ActorMgr* sActorMgr2 = sActorMgr;
    switch (action) {
    case 0: case 1: case 2:
        if (mKind != action) {
            if (sActorMgr2) {
                ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcGuardMan, sActorMgr2->mTable.mActors);
                if (sActorMgr2->mTable.mEnd != entry) {
                    for (;;) {
                        guard = *entry;
                        if (guard && field<u8>(guard, 0x9F9) == action) {
                            player = sMessageMgr->mFlowMgr->mPlayer;
                            if (player) break;
                        }
                        entry = sActorMgr2->findNextActor(cActorId_NpcGuardMan, &entry[1]);
                        if (sActorMgr2->mTable.mEnd == entry) return true;
                    }
                    Talker* talker = player->mMainTalker;
                    player->mEventTalker = (Talker*)((u8*)guard + 0x75C);
                    if (!talker) player->mMainTalker = (Talker*)((u8*)guard + 0x75C);
                    player->mSpeaker = (Talker*)((u8*)guard + 0x75C);
                    vcall<void>(guard, 0x64);
                    return true;
                }
            }
        } else {
            FlowPlayer* player2 = sMessageMgr->mFlowMgr->mPlayer;
            if (player2) {
                Talker* talker2 = player2->mMainTalker;
                player2->mEventTalker = &mTalker;
                if (!talker2) player2->mMainTalker = &mTalker;
                player2->mSpeaker = &mTalker;
                onSpeakStart();
                return true;
            }
        }
        break;
    case 3:
        if (sActorMgr2) {
            ActorBase** entry2 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != entry2) {
                ActorBase* guard2 = *entry2;
                if (guard2 && field<u8>(guard2, 0x9F9) < 3) {
                    guard2->mFlags |= 2;
                    vcall<void>(guard2, 0x70);
                }
                entry2 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, &entry2[1]);
            }
        }
        break;
    case 4:
        if (sActorMgr2) {
            ActorBase** entry3 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != entry3) {
                ActorBase* guard3 = *entry3;
                if (guard3 && field<u8>(guard3, 0x9F9) < 3) {
                    guard3->mFlags &= ~2;
                    vcall<void>(guard3, 0x74);
                }
                entry3 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, &entry3[1]);
            }
        }
        break;
    case 5:
        caughtStep = mCaughtStep;
        if (caughtStep != cGuardCaughtStep_SceneChanged) {
            if (caughtStep == cGuardCaughtStep_Found && mChaseTimer == 0) mCaughtStep = cGuardCaughtStep_ChangeScene;
            return false;
        }
        break;
    case 6:
        if (sActorMgr2) {
            ActorBase** entry4 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != entry4) {
                ActorBase* guard4 = *entry4;
                if (guard4 && guard4 != this) guard4->mFlags |= 2;
                entry4 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, &entry4[1]);
            }
        }
        break;
    case 7:
        if (sActorMgr2) {
            ActorBase** entry5 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != entry5) {
                ActorBase* guard5 = *entry5;
                if (guard5 && guard5 != this) guard5->mFlags &= ~2;
                entry5 = sActorMgr2->findNextActor(cActorId_NpcGuardMan, &entry5[1]);
            }
        }
        break;
    default:
        break;
    }
    return true;
}

void NpcGuardMan::init()
{
    NpcBase::init();
    if (mKind >= 3) {
        mBeamJoint = mModel->findJoint("beam");
        updateLightPosition();
        mLightAnimator->apply(mLightModel, 0);
    }
}

void NpcGuardMan::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModelAndLight();
}

void NpcGuardMan::updateModelAndLight()
{
    sead::Vector3f position;
    f32 x;
    if ((u32)(mKind - 3) > 3 || mIsInRange) {
        position = mPosition;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &position);
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        Animator* textureAnimator = mTextureAnimator;
        if (textureAnimator) {
            u8 anim = mAnim;
            if (mAnimTable[anim].mTextureAnim != -1) {
                textureAnimator->update();
                mTextureAnimator->apply(mModel, 0);
            }
        }
        if (mKind >= 3) {
            if ((u8)mStateMachine.mState == cState_SearchPlayer) {
                turnHead(&mSearchDirection);
            } else {
                resetLook();
            }
        } else {
            updateLook();
        }
        mModel->updateMatrix();
        if (mKind >= 3) {
            if (mLightScaleAngle != 0) {
                chase(&mLightScaleAngle, 0, 0x38E38E3);
                s32 lightScaleAngle = mLightScaleAngle;
                f32* sinCos = &sSinCosTable[((u32)lightScaleAngle >> 0x18) * 4];
                f32 cosine = sinCos[2] + sinCos[3] * ((f32)(u32)(lightScaleAngle & 0xFFFFFF) * 5.9604645e-8f);
                f32 lightScale = cosine * cosine;
                if (lightScale < 0.2f) lightScale = 0.2f;
                ActorModel* lightModel = mLightModel;
                f32 lightScaleZ = mLightLength * lightScale;
                lightModel->mFlags |= 0x40000000;
                lightModel->mScale.x = lightScale;
                lightModel->mScale.y = lightScale;
                lightModel->mScale.z = lightScaleZ;
            }
            mLightAnimator->update();
            mLightAnimator->apply(mLightModel, 0);
            updateLightPosition();
        }
        updateRootPosition(&position, 0);
        updateShadow(0);
    }
}

void NpcGuardMan::updateSearchDirection()
{
    sead::Vector3f searchPosition;
    sead::Vector3f direction;
    f32 x;
    searchPosition = mPosition;
    s32 searchAngle = mSearchAngle;
    f32* sinCos = &sSinCosTable[((u32)searchAngle >> 0x18) * 4];
    searchPosition.x = *sinCos + sinCos[1] * ((f32)(u32)(searchAngle & 0xFFFFFF) * 5.9604645e-8f) + searchPosition.x;
    searchPosition.z = sinCos[2] + sinCos[3] * ((f32)(u32)(searchAngle & 0xFFFFFF) * 5.9604645e-8f) + searchPosition.z;
    direction.setSub(searchPosition, mPosition);
    mSearchDirection = direction;
}

void NpcGuardMan::executeCheckPlayer()
{
    u16 checkTimer;
    if (mIsStoppedByRail) {
        mIsStoppedByRail = false;
        mLightScaleAngle = (s32)(s32)0x80000000;
    }
    Rail* rail = mRail;
    if (rail) {
        s32 railPoint = (s8)mRailPoint;
        RailWalkResult result = walkRail(&mPosition, &mAngle, &mRailPoint, mSpeed, rail);
        if (result == cRailWalkResult_AtPoint || result == cRailWalkResult_AtEnd) {
            Rail* rail2 = mRail;
            RailPoint** p = rail2->mPoints.ptrs();
            if (p && (u32)rail2->mPoints.mPtrNum > (u32)railPoint) {
                RailPoint* point = p[railPoint];
                if (point && point->mArgs[3] == 1) {
                    mIsStoppedByRail = true;
                    goto L3C;
                }
            }
        }
        accelerate();
        goto L4A;
    }
    if (mAngle != mStartAngleY) {
        playAnim(2, -1);
        chaseRate(&mAngle, mStartAngleY, 0x16C16C1, 0x4444444, 0.5f);
        goto L4A;
    }
    playAnim(0, -1);
    checkTimer = mCheckTimer;
    if (checkTimer != 0) {
        mCheckTimer = checkTimer - 1;
        goto L4A;
    }
L3C:;
    changeState(7, 0);
    return;
L4A:;
    EventMgr* sEventMgr2 = sEventMgr;
    if ((sEventMgr2 && sEventMgr2->mCurrent) || !isPlayerInSight() || !NpcGuardMan::isPlayerCatchable() || isWallBefore(Actor::getPlayerPosition(), 0.6f) || (mKind != 8 && !isGroundUntil(Actor::getPlayerPosition()))) return;
    changeState(8, 0);
}

// Keeps where the player was every six frames, so that the guard can follow the way later.
void NpcGuardMan::recordTrail()
{
    s32 timer = (u16)(mTrailTimer + 1);
    mTrailTimer = timer;
    s32 v2 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)timer)) >> 32) >> 2;
    s32 v3 = v2 - (v2 << 2);
    s32 trailNum = timer + (v3 << 1);
    if (timer + (v3 << 1) == 0) {
        trailNum = mTrailNum;
        s32 v4 = trailNum;
        if (v4 < 0x1E) {
            sead::Vector2f* entry = &mTrail[((u32)v4 < 0x1E ? trailNum : 0)];
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 x = playerPosition->x;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 z = playerPosition2->z;
            entry->x = x;
            entry->y = z;
            trailNum = (u16)mTrailNum + 1;
            mTrailNum = trailNum;
        }
    }
}

void NpcGuardMan::executeGuardManWait()
{

}

void NpcGuardMan::executeSceneChange0()
{
    s32 b40[10];
    f32 x;
    if (mAnim == 5 && mSurpriseTimer == 0) {
        u16 chaseTimer = mChaseTimer;
        if (chaseTimer == 0) return;
        mChaseTimer = chaseTimer - 1;
    }
    recordTrail();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 x2 = bits(playerPosition->x);
    s32 y = bits(playerPosition->y);
    field<s32>(b40, 0x8) = bits(playerPosition->z);
    field<s32>(b40, 0x0) = x2;
    field<s32>(b40, 0x4) = y;
    u16 surpriseTimer = mSurpriseTimer;
    if (surpriseTimer == 0) {
        if (!mSnapsToGround) {
            f32 heightDiff = flt(y) - mPosition.y;
            if (heightDiff <= 0.1f && heightDiff >= -0.1f && !isWallBefore((sead::Vector3f*)b40, 0.4f)) {
                if (isPlayerInView((s32)(s32)0x80000000, 1.5f, 5.5f)) goto L6B;
                ((sead::Vector3f*)((s32)b40 + 0xC))->setSub(*(sead::Vector3f*)b40, mPosition);
                f32 x16 = field<f32>(b40, 0xC);
                f32 x17 = field<f32>(b40, 0x10);
                f32 x18 = field<f32>(b40, 0x14);
                f32 distance = __builtin_sqrtf(x16 * x16 + x17 * x17 + x18 * x18);
                if (distance <= 0.14f) {
                    copy<3>(&mPosition, b40);
                } else {
                    f32 x20 = 1.0f / distance;
                    field<f32>(b40, 0xC) = x16 * x20;
                    field<f32>(b40, 0x10) = x17 * x20;
                    field<f32>(b40, 0x14) = x18 * x20;
                    mPosition.setMulAdd(0.14f, *(sead::Vector3f*)((s32)b40 + 0xC), mPosition);
                }
                ((sead::Vector3f*)((s32)b40 + 0xC))->setSub(*(sead::Vector3f*)b40, mPosition);
                copy<3>((void*)((s32)b40 + 0x18), (void*)((s32)b40 + 0xC));
                chaseRate(&mAngle, angleOf(*(sead::Vector3f*)((s32)b40 + 0x18)), 0x16C16C1, 0x4444444, 0.5f);
                if (!mSnapsToGround) return;
                snapToGround(0.5f, -0.25f);
                return;
            }
        }
        if (mKind != 8) {
            changeState(9, 0);
            return;
        }
    L6B:;
        mChaseTimer = 0;
        return;
    }
    mSurpriseTimer = surpriseTimer - 1;
    if (mAnim == 4) {
        ((sead::Vector3f*)((s32)b40 + 0x18))->setSub(*(sead::Vector3f*)b40, mPosition);
        copy<3>((void*)((s32)b40 + 0xC), (void*)((s32)b40 + 0x18));
        chaseRate(&mAngle, angleOf(*(sead::Vector3f*)((s32)b40 + 0xC)), 0x71C71C7 >> 1, 0x71C71C7, 0.5f);
        if (isAnimEnd()) playAnim(5, -1);
    }
}

void NpcGuardMan::executeSceneChange1()
{
    s32 b48[10];
    sead::Vector2f* vector2f2;
    s32 isReached;
    f32 x;
    u16 chaseTimer = mChaseTimer;
    if (chaseTimer != 0) {
        mChaseTimer = chaseTimer - 1;
        recordTrail();
        NpcGuardMan::isPlayerCatchable();
        if (isPlayerInView((s32)(s32)0x80000000, 1.5f, 5.5f)) {
            mChaseTimer = 0;
        } else {
            s16 trailIndex = mTrailIndex;
            sead::Vector2f* vector2f = &mTrail[0];
            if ((u32)trailIndex < 0x1E) {
                vector2f2 = &vector2f[trailIndex];
                vector2f = &vector2f[trailIndex];
            } else {
                vector2f2 = vector2f;
            }
            s32 x10 = bits(vector2f2->x);
            s32 y = bits(mPosition.y);
            field<s32>(b48, 0x8) = bits(vector2f->y);
            field<s32>(b48, 0x0) = x10;
            field<s32>(b48, 0x4) = y;
            ((sead::Vector3f*)((s32)b48 + 0xC))->setSub(*(sead::Vector3f*)b48, mPosition);
            f32 x15 = field<f32>(b48, 0xC);
            f32 x16 = field<f32>(b48, 0x10);
            f32 x17 = field<f32>(b48, 0x14);
            f32 distance = __builtin_sqrtf(x15 * x15 + x16 * x16 + x17 * x17);
            if (!(distance <= 0.14f)) {
                f32 x19 = 1.0f / distance;
                field<f32>(b48, 0xC) = x15 * x19;
                field<f32>(b48, 0x10) = x16 * x19;
                field<f32>(b48, 0x14) = x17 * x19;
                mPosition.setMulAdd(0.14f, *(sead::Vector3f*)((s32)b48 + 0xC), mPosition);
                isReached = 0;
            } else {
                isReached = 1;
                copy<3>(&mPosition, b48);
            }
            ((sead::Vector3f*)((s32)b48 + 0xC))->setSub(*(sead::Vector3f*)b48, mPosition);
            copy<3>((void*)((s32)b48 + 0x18), (void*)((s32)b48 + 0xC));
            chaseRate(&mAngle, angleOf(*(sead::Vector3f*)((s32)b48 + 0x18)), 0xB60B60, 0x38E38E3, 0.5f);
            if (mSnapsToGround) snapToGround(0.5f, -0.25f);
            if (isReached != 0) {
                s32 nextIndex = (s16)((u16)mTrailIndex + 1);
                mTrailIndex = nextIndex;
                if (nextIndex >= 0x1E) {
                    mTrailIndex = 0x1D;
                    mChaseTimer = 0;
                }
            }
        }
    }
}

void NpcGuardMan::executeSearchPlayer()
{
    u8 searchStep = mSearchStep;
    if (searchStep >= 4) {
        changeState(6, 0);
        return;
    }
    u16 searchPauseTimer = mSearchPauseTimer;
    if (searchPauseTimer != 0) {
        mSearchPauseTimer = searchPauseTimer - 1;
    } else {
        s32 targetSearchAngle = mTargetSearchAngle;
        if (mSearchAngle != targetSearchAngle) {
            chaseRate(&mSearchAngle, targetSearchAngle, sNpcGuardManSearchMinSpeeds[mSearchKind], mSearchTurnSpeed, 0.2f);
        } else {
            s32 nextStep = (u8)(searchStep + 1);
            mSearchStep = nextStep;
            if ((nextStep & 1) != 0) mSearchPauseTimer = sNpcGuardManSearchPauses[mSearchKind];
            if ((u32)nextStep >= 4) return;
            if (nextStep == 3) {
                u8 searchKind = mSearchKind;
                mTargetSearchAngle = mSearchCenterAngle;
                mSearchTurnSpeed = sNpcGuardManSearchSpeeds[searchKind];
            } else {
                mSearchTurnSpeed = 0x4444444;
                s32 searchCenterAngle = mSearchCenterAngle;
                s32 swingAngle = sNpcGuardManSearchAngles[mSearchKind];
                mTargetSearchAngle = (nextStep & 1) == 0 ? swingAngle + searchCenterAngle : searchCenterAngle - swingAngle;
            }
        }
    }
    updateSearchDirection();
    EventMgr* sEventMgr2 = sEventMgr;
    if ((!sEventMgr2 || !sEventMgr2->mCurrent) && isPlayerInSight() && NpcGuardMan::isPlayerCatchable() && !isWallBefore(Actor::getPlayerPosition(), 0.6f) && (mKind == 8 || isGroundUntil(Actor::getPlayerPosition()))) changeState(8, 0);
}

void NpcGuardMan::updateLightPosition()
{
    sead::Vector3f lampPosition;
    f32 x;
    lampPosition.x = 0.0f;
    lampPosition.y = 0.0f;
    lampPosition.z = 0.0f;
    s32 beamJoint = mBeamJoint;
    sead::Matrix34f* beamMatrix = &mModel->mSkeletonState->mMatrices[beamJoint];
    lampPosition.x = beamMatrix->m[0][3];
    lampPosition.y = beamMatrix->m[1][3];
    lampPosition.z = beamMatrix->m[2][3];
    ActorModel* lightModel = mLightModel;
    s32 lookAngle = mAngle + mHeadYaw + mSpineYaw;
    lightModel->mFlags |= 0x40000000;
    makeMatrixY(&lightModel->mMatrix, lookAngle, &lampPosition);
    mLightModel->updateMatrix();
}

bool NpcGuardMan::isPlayerCatchable()
{
    sead::Vector3f playerMove;
    f32 x;
    f32 z;
    s32 isCatchable = 1;
    if (sPlayerMgr->isPlayerScaled()) {
        playerMove.x = 0.0f;
        playerMove.y = 0.0f;
        playerMove.z = 0.0f;
        sPlayerMgr->getMove(&playerMove);
        x = playerMove.x;
        z = playerMove.z;
        if (x * x + z * z < 1.0000001e-6f) isCatchable = 0;
    }
    bool isScaled = sPlayerMgr->isPlayerScaled();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (isScaled) isCatchable = 0;
    if (!sPlayerMgr2->isPlayerScaled() && !sPlayerMgr->isOnGround()) isCatchable = 0;
    return isCatchable;
}

void NpcGuardMan::onEventCalc(Event* event)
{
    if (mCaughtStep != cGuardCaughtStep_ChangeScene) {
        TalkActor::onEventCalc(event);
        return;
    }
    sStageMgr->mLocation.mEntrance = mEntrance;
    if (sStageMgr->requestReload(cFaderKind_Wipe)) mCaughtStep = cGuardCaughtStep_SceneChanged;
}

// In a circle of 1.1 around him, or ahead in the light that is 1 wide on each side and 2 from its end on.
bool NpcGuardMan::isPlayerInSight()
{
    sead::Vector3f turnedPosition2;
    sead::Vector3f position;
    sead::Vector3f toPlayer;
    sead::Vector3f turnedPosition;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 heightDiff = playerPosition->y - mPosition.y;
    if (heightDiff >= -0.25f && heightDiff <= 0.25f) {
        f32 x2 = mPosition.x - playerPosition->x;
        f32 x3 = mPosition.z - playerPosition->z;
        if (x2 * x2 + x3 * x3 >= 1.21f) {
            s32 lookAngle = mAngle + mHeadYaw + mSpineYaw;
            position = mPosition;
            turnedPosition.setSub(*playerPosition, position);
            toPlayer = turnedPosition;
            rotateY(&toPlayer, -lookAngle);
            turnedPosition2.setAdd(position, toPlayer);
            f32 ahead = turnedPosition2.z - position.z;
            f32 sightDistance = mSightDistance;
            f32 sideways = turnedPosition2.x - position.x;
            f32 rate = ahead / sightDistance;
            if (rate < 0.0f) {
                rate = 0.0f;
            } else if (rate > 1.0f) {
                rate = 1.0f;
            }
            f32 halfWidth = rate + 1.0f;
            if (sideways < -halfWidth || sideways > halfWidth || ahead < 0.0f || sightDistance < ahead) return false;
        }
        return true;
    }
    return false;
}

bool NpcGuardMan::isWallBefore(sead::Vector3f* position, f32 height)
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    sead::Vector3f correction;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 x = bits(mPosition.x);
    s32 y = bits(mPosition.y);
    field<s32>(start, 0x8) = bits(mPosition.z);
    field<s32>(start, 0x0) = x;
    field<s32>(start, 0x4) = y;
    f32 lineY = flt(y) + height;
    field<f32>(start, 0x4) = lineY;
    field<s32>(query, 0x20) = (s32)start;
    s32 x3 = bits(position->x);
    s32 y2 = bits(position->y);
    field<s32>(end, 0x8) = bits(position->z);
    field<s32>(end, 0x0) = x3;
    field<s32>(end, 0x4) = y2;
    field<f32>(end, 0x4) = lineY;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x14) = 0xDFF;
    correction = *&sead::Vector3f::zero;
    field<s32>(query, 0x0) = (s32)&correction;
    bool isHit = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (isHit) isHit = true;
    return isHit;
}

void NpcGuardMan::enterCheckPlayer()
{
    playAnim(3, -1);
    initRailWalker(false, false, false, mAnim == mRunAnim ? mRunSpeed : mWalkSpeed, false, mAngle, &mPosition);
    mCheckTimer = 0xC8;
}

bool NpcGuardMan::isInRange()
{
    ActorModel* lightModel;
    s32 isVisible;
    bool wasCulled = mIsCulled;
    mIsInRange = NpcBase::isInRange();
    bool isCulled2 = mIsCulled;
    if (!wasCulled) {
        if (!isCulled2) return (u32)(mKind - 3) > 3 ? mIsInRange : 1;
        lightModel = mLightModel;
        if (!lightModel) return (u32)(mKind - 3) > 3 ? mIsInRange : 1;
        isVisible = 0;
    } else {
        if (isCulled2) return (u32)(mKind - 3) > 3 ? mIsInRange : 1;
        lightModel = mLightModel;
        if (!lightModel) return (u32)(mKind - 3) > 3 ? mIsInRange : 1;
        isVisible = 1;
    }
    lightModel->setVisible(isVisible);
    return (u32)(mKind - 3) > 3 ? mIsInRange : 1;
}

void NpcGuardMan::enterGuardManWait()
{
    playAnim(0, -1);
}

void NpcGuardMan::enterSceneChange0()
{
    mChaseTimer = 0x78;
    playAnim(4, -1);
    mSpeed = 0.0f;
    mTrailTimer = 1;
    mTrailNum = 0;
    mTrailIndex = 0;
    recordTrail();
    if (mCaughtStep == cGuardCaughtStep_None) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2 && !sEventMgr2->mCurrent) {
            mCaughtStep = cGuardCaughtStep_Found;
            mIsTalkRequested = true;
        }
    }
    mSurpriseTimer = 0x64;
    sSoundMgr->playSE(sead::SafeString("SE_S_FOUND_WARNING"), NULL);
}

void NpcGuardMan::enterSceneChange1()
{
    sead::Vector3f trailPosition;
    s32 startIndex = 0;
    mSpeed = 0.0f;
    NpcGuardMan* trailNum = (NpcGuardMan*)mTrailNum;
    if ((s32)trailNum > 0) {
        s32 index = (s32)((u8*)trailNum + -0x1);
        if ((s32)((u8*)trailNum + -0x1) >= 0) {
            for (;;) {
                f32 y = mPosition.y;
                f32 y2 = mTrail[safeIndex(index, 0x1E)].y;
                trailPosition.x = mTrail[safeIndex(index, 0x1E)].x;
                trailPosition.y = y;
                trailPosition.z = y2;
                trailNum = this;
                f32 heightDiff = y - mPosition.y;
                if (heightDiff <= 0.1f && heightDiff >= -0.1f) {
                    trailNum = (NpcGuardMan*)trailNum->isWallBefore(&trailPosition, 0.4f);
                    if (!trailNum) {
                        trailNum = (NpcGuardMan*)isGroundUntil(&trailPosition);
                        if (trailNum) break;
                    }
                }
                index--;
                if (index < 0) goto L37;
            }
            startIndex = index;
        }
    }
L37:;
    mTrailIndex = startIndex;
}

void NpcGuardMan::enterSearchPlayer()
{
    mSpeed = 0.0f;
    playAnim(0, -1);
    mAnimator->mTracks->mSpeed = 1.0f;
    s32 angle = mAngle;
    mSearchCenterAngle = angle;
    mSearchAngle = angle;
    u8 searchKind = mSearchKind;
    mTargetSearchAngle = angle + sNpcGuardManSearchAngles[searchKind];
    mSearchStep = 0;
    mSearchTurnSpeed = sNpcGuardManSearchSpeeds[searchKind];
    mSearchPauseTimer = 0;
    updateSearchDirection();
}

// Tests nine points of the way there, for he doesn't look over holes.
bool NpcGuardMan::isGroundUntil(sead::Vector3f* position)
{
    s32 bb8[33];
    bool isHit;
    s32 i = 0;
    s32 v = i;
    f32 z = mPosition.z;
    f32 x = mPosition.x - position->x;
    f32 x2 = z - position->z;
    s32 x3 = bits(mPosition.x);
    s32 y = bits(mPosition.y);
    field<f32>(bb8, 0x14) = z;
    field<s32>(bb8, 0xC) = x3;
    field<s32>(bb8, 0x10) = y;
    field<s32>(bb8, 0x10) = bits(position->y);
    f32 stepLength = __builtin_sqrtf(x * x + x2 * x2) * 0.1f;
    for (;;) {
        ((sead::Vector3f*)((s32)bb8 + 0x50))->setSub(*position, *(sead::Vector3f*)((s32)bb8 + 0xC));
        f32 x9 = field<f32>(bb8, 0x50);
        f32 x10 = field<f32>(bb8, 0x54);
        f32 x11 = field<f32>(bb8, 0x58);
        f32 distance = __builtin_sqrtf(x9 * x9 + x10 * x10 + x11 * x11);
        if (!(distance <= stepLength)) {
            f32 x13 = 1.0f / distance;
            field<f32>(bb8, 0x50) = x9 * x13;
            field<f32>(bb8, 0x54) = x10 * x13;
            field<f32>(bb8, 0x58) = x11 * x13;
            ((sead::Vector3f*)((s32)bb8 + 0xC))->setMulAdd(stepLength, *(sead::Vector3f*)((s32)bb8 + 0x50), *(sead::Vector3f*)((s32)bb8 + 0xC));
        } else {
            s32 x17 = bits(position->x);
            s32 y2 = bits(position->y);
            field<s32>(bb8, 0x14) = bits(position->z);
            field<s32>(bb8, 0xC) = x17;
            field<s32>(bb8, 0x10) = y2;
        }
        field<s32>(bb8, 0x1C) = v;
        field<s32>(bb8, 0x20) = v;
        field<s16>(bb8, 0x28) = -1;
        field<s32>(bb8, 0x24) = v;
        field<s32>(bb8, 0x30) = v;
        field<f32>(bb8, 0x3C) = 0.0f;
        field<u8>(bb8, 0x40) = v;
        field<u8>(bb8, 0x41) = 1;
        s32 v2 = field<s32>(bb8, 0x10);
        s32 v3 = field<s32>(bb8, 0x14);
        field<s32>(bb8, 0x5C) = field<s32>(bb8, 0xC);
        field<s32>(bb8, 0x60) = v2;
        field<s32>(bb8, 0x64) = v3;
        field<f32>(bb8, 0x60) = flt(v2) + 0.1f;
        field<s32>(bb8, 0x38) = (s32)bb8 + 0x5C;
        s32 v4 = field<s32>(bb8, 0x10);
        s32 v5 = field<s32>(bb8, 0x14);
        field<s32>(bb8, 0x68) = field<s32>(bb8, 0xC);
        field<s32>(bb8, 0x6C) = v4;
        field<s32>(bb8, 0x70) = v5;
        field<f32>(bb8, 0x6C) = flt(v4) - 0.1f;
        field<s32>(bb8, 0x34) = (s32)bb8 + 0x68;
        s32 x18 = bits(sead::Vector3f::zero.x);
        s32 y3 = bits(sead::Vector3f::zero.y);
        s32 z2 = bits(sead::Vector3f::zero.z);
        field<s32>(bb8, 0x2C) = 7;
        field<s32>(bb8, 0x8) = z2;
        field<s32>(bb8, 0x18) = (s32)bb8;
        field<s32>(bb8, 0x0) = x18;
        field<s32>(bb8, 0x4) = y3;
        isHit = sCollisionMgr->checkLine((SweepQuery*)((s32)bb8 + 0x18), 3);
        if (isHit) {
            i++;
            if (i < 9) continue;
            break;
        }
        return isHit;
    }
    isHit = true;
    return isHit;
}

void NpcGuardMan::onSpeakStart()
{
    if (mKind >= 3) {
        TalkActor::onSpeakStart();
        return;
    }
    NpcGuardManStateBase::onSpeakStart();
}

NpcGuardMan::NpcGuardMan(ActorParam* param)
    : NpcGuardManStateBase(param, 0, 5, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    AnimRequest request;
    f32 x;
    mLightResource = NULL;
    mLightModel = NULL;
    mLightAnimator = NULL;
    mTextureHook0 = NULL;
    mTextureHook1 = NULL;
    unk9A0 = 0.0f;
    unk9A4 = 0.0f;
    unk9A8 = 0.0f;
    mSearchDirection.x = 0.0f;
    mSearchDirection.y = 0.0f;
    mSearchDirection.z = 0.0f;
    mLightScaleAngle = 0;
    mLightLength = 0.0f;
    mChaseTimer = 0;
    mTrailTimer = 0;
    mCheckTimer = 0;
    mCaughtStep = cGuardCaughtStep_None;
    mSnapsToGround = false;
    mIsStoppedByRail = false;
    mIsInRange = false;
    mSightDistance = 10.0f;
    mSearchAngle = 0;
    mTargetSearchAngle = 0;
    unk9D8 = 0;
    unk9DC = 0x5B05B0;
    mBeamJoint = 0xFFFF;
    unk9E0 = 0x5B05B0;
    mSearchTurnSpeed = 0x38E38E3;
    mSearchCenterAngle = 0;
    mSearchPauseTimer = 0;
    mSurpriseTimer = 0;
    mTrailNum = 0;
    mTrailIndex = 0;
    mSearchStep = 0;
    mTextureIndex = 0;
    mSearchKind = 0;
    mEntrance = 0;
    unkA00 = 0.0f;
    unkA04 = 0.0f;
    unkA08 = 0.0f;
    s32 kindArg = (u8)(u16)mArgs[3];
    mKind = kindArg;
    if ((u32)kindArg >= 0xA) mKind = 7;
    s32 entranceArg = (u8)(u16)mArgs[0];
    mEntrance = entranceArg;
    if (entranceArg == 0) mEntrance = 0xF;
    s32 v3 = (u8)(u16)mArgs[1];
    mSearchKind = v3;
    if ((u32)v3 >= 4) mSearchKind = 0;
    s32 v4 = (u8)(u16)mArgs[2];
    mTextureIndex = v4;
    if ((u32)v4 >= 16) mTextureIndex = 0;
    f32 floatArg = param->mFloatArg;
    mSightDistance = floatArg;
    if (floatArg <= 0.0f) mSightDistance = 10.0f;
    initAnim(6, 1, "\220\366\223\374\203\116\203\223" /* 潜入クン */, &sNpcGuardManAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGuardMan::enterWait, &NpcGuardMan::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGuardMan::enterWalk, &NpcGuardMan::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGuardMan::enterEvent, &NpcGuardMan::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGuardMan::enterEventEnd, &NpcGuardMan::executeEventEnd, &NpcGuardMan::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGuardMan::enterHide, &NpcGuardMan::executeHide, &NpcGuardMan::exitHide);
    mStateMachine.registerState(cState_GuardManWait, "cState_GuardManWait", &NpcGuardMan::enterGuardManWait, &NpcGuardMan::executeGuardManWait, NULL);
    mStateMachine.registerState(cState_CheckPlayer, "cState_CheckPlayer", &NpcGuardMan::enterCheckPlayer, &NpcGuardMan::executeCheckPlayer, NULL);
    mStateMachine.registerState(cState_SearchPlayer, "cState_SearchPlayer", &NpcGuardMan::enterSearchPlayer, &NpcGuardMan::executeSearchPlayer, NULL);
    mStateMachine.registerState(cState_SceneChange0, "cState_SceneChange0", &NpcGuardMan::enterSceneChange0, &NpcGuardMan::executeSceneChange0, NULL);
    mStateMachine.registerState(cState_SceneChange1, "cState_SceneChange1", &NpcGuardMan::enterSceneChange1, &NpcGuardMan::executeSceneChange1, NULL);
    setParam(&sNpcGuardManParam);
    u8 kind = mKind;
    if (kind >= 3) {
        if (kind == 5 || kind == 6) mSnapsToGround = true;
        if (kind == 4 || kind == 9 || kind == 6) mWalkSpeed *= 2.2f;
        mFirstState = 6;
        changeState(6, 0);
    } else {
        mFirstState = 5;
        changeState(5, 0);
    }
    mNpcFlags &= ~9;
    mRunSpeed = 0.06f;
    registerMovingBody();
    updateModel();
    if (mKind >= 3) {
        mLightModel = createActorModel(mProfile, 1, 1, 0, 0, 0);
        f32 lightLength = mSightDistance * 0.1f;
        mLightLength = lightLength;
        ActorModel* lightModel = mLightModel;
        lightModel->mFlags |= 0x40000000;
        lightModel->mScale.x = 1.0f;
        lightModel->mScale.y = 1.0f;
        lightModel->mScale.z = lightLength;
        mLightModel->mTiltBackRate = 0.0f;
        mLightResource = mProfile->mModelResources[1];
        mLightAnimator = new Animator(1, "SneakeLight", 1);
        mLightAnimator->loadResource(0, "SneakeLight", mLightResource);
        mLightAnimator->createBuffers(-1, -1, NULL);
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mLightAnimator->play(&request);
    }
    u8 textureIndex = mTextureIndex;
    void* hook0 = operator new(0x44);
    if (hook0) {
        new (hook0) sead::IDisposer();
        field<s32>(hook0, 0x10) = 0;
        field<s32>(hook0, 0x14) = 0;
        field<s32>(hook0, 0x18) = (s32)hook0;
        field<s32>(hook0, 0x1C) = 0;
        field<s32>(hook0, 0x20) = 0;
        field<u8>(hook0, 0x38) = 0;
        field<s32>(hook0, 0x0) = (s32)data_006E83AC;
        f32 x48 = data_0069F654;
        f32 x49 = data_0069F658;
        s32 v26 = (s32)((u8*)hook0 + 0x24);
        if ((s32)((u8*)hook0 + 0x24) != 0) {
            field<s32>(v26, 0x4) = (s32)hook0;
            field<f32>(v26, 0x8) = x48;
            field<f32>(v26, 0xC) = x49;
            field<s32>(v26, 0x0) = (s32)data_006F7B6C;
        }
        field<s32>(hook0, 0x0) = (s32)data_006E16C8;
        field<s32>(hook0, 0x3C) = 0;
        field<s32>(hook0, 0x20) = v26;
        field<s32>(hook0, 0x40) = 0;
    }
    mTextureHook0 = (TextureHook*)hook0;
    void* hook1 = operator new(0x44);
    if (hook1) {
        new (hook1) sead::IDisposer();
        field<s32>(hook1, 0x10) = 0;
        field<s32>(hook1, 0x14) = 0;
        field<s32>(hook1, 0x18) = (s32)hook1;
        field<s32>(hook1, 0x1C) = 0;
        field<s32>(hook1, 0x20) = 0;
        field<u8>(hook1, 0x38) = 0;
        field<s32>(hook1, 0x0) = (s32)data_006E83AC;
        s32 v30 = (s32&)data_0069F654;
        s32 v29 = (s32&)data_0069F658;
        s32 v31 = (s32)((u8*)hook1 + 0x24);
        if ((s32)((u8*)hook1 + 0x24) != 0) {
            field<s32>(v31, 0x0) = (s32)data_006F7B6C;
            field<s32>(v31, 0x4) = (s32)hook1;
            field<s32>(v31, 0x8) = v30;
            field<s32>(v31, 0xC) = v29;
        }
        field<s32>(hook1, 0x20) = v31;
        field<s32>(hook1, 0x0) = (s32)data_006E16C8;
        field<s32>(hook1, 0x3C) = 0;
        field<s32>(hook1, 0x40) = 0;
    }
    mTextureHook1 = (TextureHook*)hook1;
    ActorModel* model = mModel;
    H3dTexture** p6 = &mTextureHook0->mTexture;
    H3dResource* h3dResource = model->mModelData->mH3dResource;
    *p6 = h3dResource->mContents->mTextures[textureIndex];
    p6[1] = NULL;
    H3dTexture** p7 = &mTextureHook1->mTexture;
    *p7 = h3dResource->mContents->mTextures[textureIndex + 16];
    p7[1] = NULL;
    attachMaterialHook(model, 0, (MaterialHook*)mTextureHook0);
    attachMaterialHook(model, 1, (MaterialHook*)mTextureHook1);
    model->setPriority((u8)(textureIndex + 0xC4));
    unk9D8 = sPadMgr->mRandom.getU32((s32)(s32)0x80000000);
}

NpcGuardMan::~NpcGuardMan()
{

}

void NpcGuardMan::onTalkEnd()
{
    if (mKind >= 3) {
        TalkActor::onTalkEnd();
        return;
    }
    NpcGuardManStateBase::onTalkEnd();
}

void NpcGuardMan::onTalkLeave()
{
    TalkActor::onTalkLeave();
}

void NpcGuardMan::onSpeakEnd()
{
    if (mKind >= 3) {
        TalkActor::onSpeakEnd();
        return;
    }
    NpcGuardManStateBase::onSpeakEnd();
}

void NpcGuardMan::onTalkJoin()
{
    if (mKind >= 3) {
        TalkActor::onTalkJoin();
        return;
    }
    NpcGuardManStateBase::onTalkJoin();
}

bool StageMgr::requestReload(FaderKind fader)
{
    return requestChange(&mLocation, fader, false);
}
