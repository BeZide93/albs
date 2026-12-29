#include "Actor/AreaChangeScene.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AreaChangeBase.hpp"
#include "Actor/AreaChangeGroundBody.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/Course.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006D3C30[];

void AreaChangeScene::calc()
{
    if ((u8)(u16)mArgs[1] != 5 && mFlagNums[0] != 0) {
        CollisionBody* body = mBody;
        body->mIsEnabled = isFlagOn(0);
    }
    AreaChangeBase::calc();
}

void PlayerStateMgr::setAreaChange(AreaChangeScene* area)
{
    mAreaChange = area;
}

void AreaChangeScene::onPlayerTouch()
{
    sead::Vector3f wallNormal;
    f32 x;
    f32 z;
    if (!isBlocked()) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (0 == 0) {
            if (sPlayerMgr2->isPlayerScaled()) {
                if ((u8)(u16)mArgs[1] == 5) {
                    PlayerWallInfo* wallInfo = sPlayerMgr2->mWallInfo;
                    f32 x5 = wallInfo->mNormal.x;
                    f32 y = wallInfo->mNormal.y;
                    wallNormal.z = wallInfo->mNormal.z;
                    wallNormal.x = x5;
                    wallNormal.y = y;
                    wallNormal.y = 0.0f;
                    wallNormal.normalize();
                    f32 facing = mDirection.x * wallNormal.x + mDirection.y * wallNormal.y + mDirection.z * wallNormal.z;
                    if (!(facing > 0.0f)) facing = -facing;
                    if (facing > 0.85f) return;
                    if ((u8)(u16)mArgs[1] == 5) {
                        s32 v2 = (u8)(u16)mArgs[2];
                        if (v2 == 5 || v2 == 6 || v2 == 7 || v2 == 8) {
                            sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                            f32 x11 = playerPosition->x;
                            f32 y2 = playerPosition->y;
                            z = playerPosition->z;
                            CollisionShape* shape = mShape;
                            if (!(shape->mMin.x <= x11) || !(x11 <= shape->mMax.x) || !(shape->mMin.y <= y2) || !(y2 <= shape->mMax.y) || !(shape->mMin.z <= z) || !(z <= shape->mMax.z)) return;
                        }
                    }
                } else {
                    s32 playerDirection = (u32)(degToAngle(22.5f) + *sPlayerMgr2->mPlayerAngle) >> 0x1D;
                    if (playerDirection == 1 || playerDirection == 3 || playerDirection == 5 || playerDirection == 7) return;
                }
            }
            sPlayerMgr2->startAreaChange(this);
        }
    }
}

void AreaChangeScene::postCalc(s32 result)
{
    Actor::postCalc(result);
    updateFissureEffect();
}

void AreaChangeScene::updateFissureEffect()
{
    s32 effect[3];
    if ((u8)(u16)mArgs[1] == 5) {
        s32 isVisible = 1;
        if (mHasLinkedActor && mLinkedActorId == 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], mRoomParity, 0);
            if (actorBase) {
                mLinkedActorId = actorBase->mId;
            } else {
                isVisible = 0;
                s32 v2 = mFindTimer - 1 << 16;
                mFindTimer = (u32)v2 >> 16;
                if ((s32)((u32)v2 >> 16) == 0) mHasLinkedActor = false;
            }
        }
        if (sPlayerMgr->isWarpingByMenu()) isVisible = sPlayerMgr->showsFissure();
        if (isVisible != 0) {
            if (mHasLinkedActor) {
                s32 linkedActorId = mLinkedActorId;
                if (linkedActorId != 0) {
                    Actor* actor = sActorMgr->mTable.findById(linkedActorId);
                    if (actor && !actor->mIsDead && !actor->isFlagOn(0)) goto L71;
                    mHasLinkedActor = false;
                }
            }
            if (mShowsEffect) {
                xlink::EventELink* event2 = mEffect.mEvent;
                if (event2 && event2->mId == mEffect.mId) {
                    s32 flags2 = event2->mFlags;
                    if ((flags2 & 4) != 0 || (flags2 & 64) != 0) return;
                    nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
                    if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) return;
                }
                if (!mEventPlayer.mEffects) {
                    mEffect.mEvent = NULL;
                    mEffect.mId = 0;
                    return;
                }
                if (event2 && event2->mId == mEffect.mId) event2->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Effect");
                mEffect = (*(xlink::HandleELink*)effect);
                return;
            }
        }
    L71:;
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) == 0 && (flags & 64) == 0) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
            }
            event->mFlags = flags & ~0x44 | 8;
            event->killEmitterSet();
        }
    }
}

AreaChangeScene::AreaChangeScene(ActorParam* param)
    : AreaChangeBase(param)
{
    s32 b12e4[3];
    s32 buffer[3];
    s32 actorParam[177];
    s32 groundColorKind;
    s32 angle;
    s32 effectVariation;
    s32 linkCount;
    mGroundBody = NULL;
    mGroundShape = NULL;
    mEffect.mEvent = NULL;
    mLinkedActorId = 0;
    mHasLinkedActor = false;
    s32 kind = (u8)(u16)mArgs[1];
    if (kind == 0) {
        s16 args = mArgs[3];
        if (args != 0 && args == 1) {
            s32 v2 = (s8)mRailWaitFrames;
            if (v2 != 1 && v2 != 0) {
                CollisionShape* collisionShape = createShape(3);
                CollisionShape* shape = mShape;
                collisionShape->mPosition = shape->mPosition;
                collisionShape->update();
                field<u16>(((ActorParam*)actorParam), 0x4) = 0xA4;
                collisionShape->mAttribute = 0xA4;
                mGroundShape = collisionShape;
                AreaChangeGroundBody* p = new AreaChangeGroundBody();
                mGroundBody = (CollisionBody*)p;
                field<s32>(p, 0x18) = (s32)mGroundShape;
                ((ActorParam*)actorParam)->mProfile = (ActorProfile*)mId;
                mGroundBody->setOwner((s32*)((ActorParam*)actorParam));
                mGroundBody->mRoom = -0x64;
                sCollisionMgr->addStaticBody(mGroundBody, 5);
            }
        }
    } else if (kind == 1) {
        field<u16>(((ActorParam*)actorParam), 0x0) = 0x246;
        mAttribute = 0x246;
    }
    ((StageLocation*)buffer)->mEntrance = 0;
    ((StageLocation*)buffer)->mCourse = cCourse_FieldLight;
    ((StageLocation*)buffer)->mStage = 0;
    ((StageLocation*)buffer)->mHasEntrance = false;
    bool destination = getDestination(((StageLocation*)buffer));
    if (destination) {
        Course course = ((StageLocation*)buffer)->mCourse;
        s32 isField = 0;
        s32 isDestinationField = isField;
        Course v13 = course;
        s32 v14 = 0;
        if (v13 != v14) {
            v13 = course;
            v14 = 1;
        }
        if (v13 == v14) isDestinationField = 1;
        Course course2 = sStageMgr->mLocation.mCourse;
        Course v15 = course2;
        s32 v16 = 0;
        if (v15 != v16) {
            v15 = course2;
            v16 = 1;
        }
        s32 args2 = (u16)mArgs[1];
        if (v15 == v16) isField = 1;
        if ((u8)args2 != 1 && (u8)args2 != 4) {
            if ((u8)args2 == 5) goto LA6;
            s32 v17 = ((u8)args2 >= 5);
            s32 isLeavingToField = isDestinationField & ~isField;
            if (isLeavingToField != 0) {
                groundColorKind = 1;
            } else {
                if ((isField & ~isDestinationField) == 0) goto LE4;
                groundColorKind = 2;
            }
            ((ActorParam*)actorParam)->mAngleY = 0;
            ((ActorParam*)actorParam)->mAngleZ = 0;
            ((ActorParam*)actorParam)->mAngleX = 0;
            ((ActorParam*)actorParam)->mPlacementType = 0;
            ((ActorParam*)actorParam)->mParentId = 0;
            field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
            ((ActorParam*)actorParam)->reset();
            ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_AreaGroundColor);
            makeVector(&((ActorParam*)actorParam)->mPosition, mAngle, groundColorKind == 1 ? -1.0f : 0.0f);
            ((ActorParam*)actorParam)->mPosition.y = 0.0f;
            ((ActorParam*)actorParam)->mPosition.setAdd(((ActorParam*)actorParam)->mPosition, mPosition);
            ((ActorParam*)actorParam)->mScale.setMul(sead::Vector3f::ones, groundColorKind == 1 ? 3.5f : 2.0f);
            ((ActorParam*)actorParam)->mArgs[1] = groundColorKind == 1 ? 4 : 1;
            ((ActorParam*)actorParam)->mArgs[2] = 1;
            ((ActorParam*)actorParam)->mParentId = mId;
            sActorMgr->requestSpawn(((ActorParam*)actorParam));
        }
    }
    if ((u8)(u16)mArgs[1] != 5) goto LE4;
LA6:;
    angle = mAngle;
    b12e4[0] = 0;
    b12e4[1] = angle;
    b12e4[2] = 0;
    makeMatrixXYZ(&mMatrix, (s32*)b12e4, &mPosition);
    ((EventPlayerHost&)*this).createEventPlayer(this);
    effectVariation = 0;
    switch (mArgs[2]) {
    case 1:
        effectVariation = 1;
        break;
    case 2:
        effectVariation = 2;
        break;
    case 3:
        effectVariation = 3;
        break;
    case 4:
        effectVariation = 4;
        break;
    case 5: case 7:
        effectVariation = 5;
        break;
    case 6: case 8:
        effectVariation = 6;
        break;
    case 9: case 11:
        effectVariation = 7;
        break;
    case 10: case 12:
        effectVariation = 8;
        break;
    case 0: default:
        break;
    }
    mEventPlayer.setVariation(effectVariation);
    linkCount = param->mLinkCount;
    if (linkCount != 0) linkCount = 1;
    mHasLinkedActor = linkCount;
    mLinkedActorId = 0;
    mShowsEffect = sSceneMgr->mSceneKind != cSceneKind_Staffroll ? 1 : 0;
    mFindTimer = 0x14;
LE4:;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2 && (u8)(u16)mArgs[1] == 5) sCameraMgr2->addFissure(mId);
    mViewDistanceSq = -1.0f;
    makeVector(&mDirection, mAngle, 1.0f);
    mDirection.y = 0.0f;
}

AreaChangeScene::~AreaChangeScene()
{
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2 && (u8)(u16)mArgs[1] == 5) sCameraMgr2->removeFissure(mId);
}

void PlayerMgr::startAreaChange(AreaChangeScene* area)
{
    if (!mStateMgr->canLeave(false) && (u8)(u16)area->mArgs[1] != 1) return;
    mStateMgr->setAreaChange(area);
}

void CameraMgr::addFissure(s32 actorId)
{
    for (s32 i = 0; i < 8; i++) {
        s32* p = &mFissureIds[safeIndex(i, 8)];
        if (*p == 0) {
            mFissureIds[safeIndex(i, 8)] = actorId;
            return;
        }
        s32* p2 = &mFissureIds[safeIndex(i, 8)];
        if (*p2 == actorId) break;
    }
}

bool CameraMgr::removeFissure(s32 actorId)
{
    s32 i = 0;
    for (;;) {
        s32* p = &mFissureIds[safeIndex(i, 8)];
        if (*p != 0) {
            s32* p2 = &mFissureIds[safeIndex(i, 8)];
            if (*p2 == actorId) break;
            i++;
            if (i < 8) continue;
        }
        return false;
    }
    while (i < 7) {
        s32* p3 = &mFissureIds[safeIndex(i, 8)];
        s32* p4 = &mFissureIds[safeIndex(i + 1, 8)];
        i++;
        *p3 = *p4;
    }
    mFissureIds[7] = 0;
    return true;
}

bool AreaChangeScene::getDestination(StageLocation* outLocation)
{
    s32 v2;
    s32 railTurnFrames = (s16)mRailTurnFrames;
    s16 args = mArgs[0];
    s32 v = (s8)mRailWaitFrames;
    if (railTurnFrames != -1) {
        outLocation->mCourse = (Course)v;
        outLocation->mStage = railTurnFrames;
        outLocation->mEntrance = args;
        outLocation->mHasEntrance = (args >> 0x1F) + 1;
        if ((s8)v != -1) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

// True when nothing keeps the player from going to another stage or room.
bool PlayerStateMgr::canLeave(bool isRoomChange)
{
    s32 v3;
    s32 isAllowed;
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_GetDemo && (u16)mCurrentState->mNextState != 0x7B) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle && !DemoMgr::isDemoStage()) {
            Event* current = sEventMgr->mCurrent;
            if (!sead::IsDerivedFrom<FlowEvent>(current)) {
                Event* current2 = sEventMgr->mCurrent;
                if (sead::IsDerivedFrom<GetDemoEvent>(current2)) {
                    isAllowed = 0;
                    goto L4D;
                }
                isAllowed = sPlayerStateInfos[mState].mFlags & 1;
                if (isAllowed == 0) goto L4D;
            }
        }
        isAllowed = 1;
    L4D:;
        if (isRoomChange) {
            s32 isRoomChangeAllowed = sPlayerStateInfos[mState].mFlags & 0x40000;
            if (isRoomChangeAllowed != 0) isRoomChangeAllowed = 1;
            isAllowed |= isRoomChangeAllowed;
        }
        AreaChangeScene* areaChange = mAreaChange;
        if (((areaChange && (u8)(u16)areaChange->mArgs[1] == 1) || isAllowed != 0) && sEventMgr->isUnused(mRoomChangeEvent)) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool PlayerMgr::showsFissure()
{
    return mStateMgr->showsFissure();
}
