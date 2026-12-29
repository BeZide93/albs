#include "Actor/Player/PlayerStateSandRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjSandNeedle.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMagicUpdate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Only a rod that hasn't raised its pillars yet can be taken back.
bool ObjSandRod::cancel()
{
    s32 v;
    if ((u8)mStateMachine.mState == cState_Wait) {
        mIsDead = true;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool ObjSandRod::createPillars()
{
    sead::Vector3f offset3;
    sead::Vector3f offset2;
    sead::Vector3f vector2;
    sead::Vector3f needlePosition;
    sead::Vector3f needleOffset;
    sead::Vector3f offset;
    f32 sinAngle;
    f32 cosAngle;
    sead::Vector3f pillarOffset;
    sead::Vector3f vector;
    sead::Vector3f position;
    sead::Vector3f step;
    sead::Vector3f quarterStep;
    s32 result;
    f32 z;
    f32 y;
    ActorBase** nextEntry;
    f32 x;
    if (mIsDead) {
        result = 0;
    } else {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_ObjSandPillar, sActorMgr2->mTable.mActors);
        ActorBase** end = sActorMgr->mTable.mEnd;
        if (entry != end) {
            do {
                ActorBase* pillarBase = *entry;
                ActorBase* pillarBase2 = pillarBase;
                pillarBase = sead::DynamicCast<ObjSandPillar>(pillarBase);
                ActorBase* oldPillar = pillarBase;
                if (oldPillar) ((ObjSandPillar*)oldPillar)->releaseBodies(mOwnerId == 0 ? 1 : 0);
                nextEntry = sActorMgr->findNextActor(cActorId_ObjSandPillar, &entry[1]);
                entry = nextEntry;
            } while (nextEntry != end);
        }
        if ((u8)mStateMachine.mState != cState_Wait) {
            for (s32 i = 0; i < 16; i++) {
                Actor* raisedBase = sActorMgr->mTable.findById(mPillarIds[safeIndex(i, 16)]);
                Actor* raisedBase2 = raisedBase;
                raisedBase = sead::DynamicCast<ObjSandPillar>(raisedBase);
                Actor* raised = raisedBase;
                if (!raised) break;
                ((ObjSandPillar*)raised)->destroy();
            }
        }
        sinCos(&sinAngle, &cosAngle, mAngle);
        s16 pillarNum = mPillarNum;
        if (pillarNum == 0) {
            for (s32 k = 0; mNeedleNum > k; k++) {
                f32 x48 = cosAngle * 2.0f;
                vector2.x = sinAngle * 2.0f;
                vector2.y = 0.0f;
                vector2.z = x48;
                needleOffset.setMul(vector2, (f32)k);
                y = needleOffset.y;
                z = needleOffset.z;
                offset3.x = needleOffset.x;
                offset3.y = y;
                offset3.z = z;
                needlePosition.setAdd(mTargetPosition, offset3);
                s32 v12 = ObjSandNeedle::create(mOwnerId, &needlePosition, k * 0xA, mIsLong, 2.0f, 0.5f);
                if (mOwnerId != 0) {
                    Actor* needleBase = sActorMgr->mTable.findById(v12);
                    Actor* needleBase2 = needleBase;
                    needleBase = sead::DynamicCast<ObjSandNeedle>(needleBase);
                    Actor* needle = needleBase;
                    if (needle) ((ObjSandNeedle*)needle)->becomeEnemyAttack();
                }
                xlink::HandleELink* handleELink2 = &mEdgeEffects[safeIndex(k, 16)];
                xlink::EventELink* event2 = handleELink2->mEvent;
                if (event2 && event2->mId == handleELink2->mId) {
                    nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
                    if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                    event2->mFlags = event2->mFlags & ~4 | 8;
                }
            }
            mIsDead = true;
            return false;
        }
        s32 j = 0;
        if (pillarNum >= 0) {
            do {
                f32 sizeZ = 2.0f;
                f32 x22 = cosAngle * sizeZ;
                vector.x = sinAngle * sizeZ;
                vector.y = 0.0f;
                vector.z = x22;
                offset.setMul(vector, (f32)j);
                pillarOffset = offset;
                position.setAdd(mTargetPosition, pillarOffset);
                f32 x30 = sizeZ;
                if (mPillarNum - 1 == j && mIsLastHalf) {
                    f32 x31 = cosAngle * sizeZ;
                    step.x = sinAngle * sizeZ;
                    step.y = 0.0f;
                    step.z = x31;
                    quarterStep.setDiv(step, 4.0f);
                    offset2 = quarterStep;
                    position.setSub(position, offset2);
                    f32 sinAngle2 = sinAngle;
                    f32 x39 = sinAngle2;
                    if (!(sinAngle2 > 0.0f)) x39 = -x39;
                    if (x39 > 0.5f) {
                        x30 = 1.0f;
                    } else {
                        sizeZ = 1.0f;
                    }
                }
                xlink::HandleELink* handleELink = &mSightEffects[safeIndex(j, 16)];
                mPillarIds[safeIndex(j, 16)] = ObjSandPillar::create(mId, &position, j * 0xA, mIsLong, x30, sizeZ, 5.0f);
                xlink::EventELink* event = handleELink->mEvent;
                if (event && event->mId == handleELink->mId) {
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                    event->mFlags = event->mFlags & ~4 | 8;
                }
                j++;
            } while (mPillarNum > j);
        }
        mStateMachine.change(cState_Pillar);
        result = 1;
    }
    return result;
}

void ObjSandRod::enterDestroy()
{
    mDestroyIndex = 0;
}

void ObjSandRod::destroy()
{
    destroy(0);
}

// The next rod gets the list of the pillars that are still falling.
bool ObjSandRod::destroy(s32 nextRodId)
{
    f32 x;
    mIsDead = true;
    s32 result = (u8)mStateMachine.mState;
    if (result != 0) {
        Actor* nextRod = NULL;
        s32 groundActorId = sPlayerMgr->getGroundActorId();
        if (groundActorId != 0) {
            Actor* groundActor = sActorMgr->mTable.findById(groundActorId);
            ObjSandPillar* objSandPillar = sead::DynamicCast<ObjSandPillar>(groundActor);
            if (!objSandPillar) goto L4D;
        }
        nextRod = sActorMgr->mTable.findById(nextRodId);
        nextRod = sead::DynamicCast<ObjSandRod>(nextRod);
    L4D:;
        s32 isAnyLeft = 0;
        s32 j = isAnyLeft;
        if (mPillarNum > 0) {
            s32 oldIds = (s32)((u8*)nextRod + 0x6AC);
            s32 oldPositions = (s32)((u8*)nextRod + 0x5EC);
            s32 oldFrames = (s32)((u8*)nextRod + 0x6EC);
            s32 v6 = (s32)((u8*)nextRod + 0x700);
            do {
                Actor* pillarBase = sActorMgr->mTable.findById(mPillarIds[safeIndex(j, 16)]);
                Actor* pillarBase2 = pillarBase;
                pillarBase = sead::DynamicCast<ObjSandPillar>(pillarBase);
                Actor* pillar = pillarBase;
                if (pillar) {
                    if (nextRod) {
                        s16 v7 = field<s16>(v6, 0x2C);
                        field<s32>(oldIds, safeIndex(v7, 16) * 4) = pillar->mId;
                        s16 v8 = field<s16>(v6, 0x2C);
                        s32 v9 = oldPositions + safeIndex(v8, 16) * 0xC;
                        field<s32>(v9, 0x0) = bits(pillar->mPosition.x);
                        field<s32>(v9, 0x4) = bits(pillar->mPosition.y);
                        field<s32>(v9, 0x8) = bits(pillar->mPosition.z);
                        s16 v10 = field<s16>(v6, 0x2C);
                        field<s32>(oldFrames, safeIndex(v10, 16) * 4) = 0;
                        field<u16>(v6, 0x2C)++;
                    }
                    ((ObjSandPillar*)pillar)->destroy();
                    isAnyLeft = 1;
                }
                j++;
            } while (mPillarNum > j);
        }
        result = isAnyLeft;
    }
    return result;
}

bool ObjSandRod::isPathClear(sead::Vector3f* start, sead::Vector3f* end, s32 side)
{
    s32 query[11];
    s32 lineStart[3];
    s32 lineEnd[4];
    f32 x;
    f32 y = start->y;
    f32 z = start->z;
    field<f32>(lineStart, 0x0) = start->x;
    field<f32>(lineStart, 0x4) = y;
    field<f32>(lineStart, 0x8) = z;
    if (side != 0) {
        if (side != 1) {
            if (side == 2) goto LF;
            if (side != 3) goto L14;
        }
        field<s32>(lineStart, 0x8) = bits(end->z);
        goto L14;
    }
LF:;
    field<s32>(lineStart, 0x0) = bits(end->x);
L14:;
    field<f32>(lineStart, 0x4) = end->y + 0.3f;
    f32 y2 = end->y;
    f32 z2 = end->z;
    field<f32>(lineEnd, 0x0) = end->x;
    field<f32>(lineEnd, 0x4) = y2;
    field<f32>(lineEnd, 0x8) = z2;
    field<f32>(lineEnd, 0x4) = y2 + 0.3f;
    mHasContact = false;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x4) = (s32)&mPathDelegate;
    field<s32>(query, 0x20) = (s32)lineStart;
    field<s32>(query, 0x1C) = (s32)lineEnd;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x7F;
    sCollisionMgr->checkLine((SweepQuery*)query, 3);
    return mHasContact ? 0 : 1;
}

// Hands the pillars of the old rod over to the new one and returns the new rod's id.
s32 ObjSandRod::create(s32 ownerId, sead::Vector3f* position, s32 angle, s32 oldRodId, bool isLong)
{
    s32 param[177];
    sead::Vector3f direction;
    sead::Matrix33f tilt;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSandRod);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mFloatArg = isLong ? 1.0f : 0.0f;
    ((ActorParam*)param)->mParentId = ownerId;
    makeVector(&direction, angle, 1.0f);
    direction.y = 0.0f;
    sWorldRenderer->makeTiltMatrix(&tilt, &direction, 1.0f, 0.5f);
    ActorBase* rod = sActorMgr->spawn(((ActorParam*)param), 0);
    if (oldRodId != 0) {
        Actor* oldActor = sActorMgr->mTable.findById(oldRodId);
        ObjSandRod* oldRod = sead::DynamicCast<ObjSandRod>(oldActor);
        if (oldRod) oldRod->destroy(rod->mId);
    }
    return rod->mId;
}

// The player's rod.
s32 ObjSandRod::create(sead::Vector3f* position, s32 angle, s32 oldRodId, bool isLong)
{
    return ObjSandRod::create(0, position, angle, oldRodId, isLong);
}

// For Shadow Link: moves the collider to the layer of the enemies' attacks.
void ObjSandNeedle::becomeEnemyAttack()
{
    mLayer = 3;
    if (mIsColliderAdded) {
        sCollisionMgr->removeCollider(&mCollider);
        sCollisionMgr->addCollider(&mCollider, mLayer);
    }
    mCollider.mAttr.unk12 = 0x1F00;
    CollisionShape* shape = mCollider.mShape;
    s32 shapeFlags = shape->mFlags | 0x40000;
    shape->mFlags = shapeFlags;
    mCollider.mShape->mFlags = shapeFlags | 0x20000;
}

void ObjSandPillar::releaseBodies(bool isPlayers)
{
    if (mIsPlayers != isPlayers) return;
    if (!mIsBreakRequested) {
        removeBodies();
        return;
    }
    unk49D = 1;
    removeBodiesUnderOwner();
}

void PlayerStateSandRod::enter(PlayerStateChange* change)
{
    s16 state = change->mState;
    if (state == 0x53) {
        s32 angle = (u32)(mInput->getStickAngle(*mAngle) + 0x20000000) >> 0x1E << 0x1E;
        mTargetAngle = angle;
        PlayerObject* player = mPlayer;
        mPlayer->mSandRodId = ObjSandRod::create(&player->mPosition, angle, player->mSandRodId, (u32)player->mItems.mLevels[7] >= 3 ? 1 : 0);
        sSoundMgr->playSystemSE("SE_PL_SandRod_SET", NULL);
    } else if (state == 0x54) {
        Actor* actor = sActorMgr->mTable.findById(mPlayer->mSandRodId);
        ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
        if (objSandRod) objSandRod->createPillars();
        mPlayer->mMagic->useSandRod();
        mStateMgr->mCanPlayIdleAnim = false;
    }
}

void PlayerStateSandRod::execute(PlayerStateId state, bool isInEvent)
{
    s32 isMovingOn;
    s32 nextState;
    if (mPlayer->hasItemOnButton(cItem_SandRod)) {
        if (state == cPlayerState_SandRodWait) {
            if (!checkFall() && !checkDrop()) {
                moveByStick(1.0f);
                approach(mAngle, mTargetAngle, 0.15f);
                if (mInput->isSandRodReleased() && (u32)mStateMgr->mStateTimer >= 0xA) {
                    changeState(cPlayerState_SandRodShot);
                    sSoundMgr->playSystemSE("SE_PL_SandRod_SWING", NULL);
                }
            }
        } else if (state == cPlayerState_SandRodShot) {
            if (!checkFall()) {
                approach(mAngle, mTargetAngle, 0.15f);
                if (mInput->mStickPower > 0.0f) {
                    f32 endFrame_ = mModel->mLowerAnim.getEndFrame();
                    if (endFrame_ - mModel->mLowerAnim.getFrame() <= 10.0f) {
                        isMovingOn = 1;
                        goto L72;
                    }
                }
                isMovingOn = 0;
            L72:;
                if ((mModel->mUpperAnim.isFinished() | isMovingOn) != 0) {
                    if (!(mInput->mStickPower > 0.0f)) goto L26;
                    goto L24;
                }
            }
        } else if (state == cPlayerState_SandRodDestroy && !checkFall()) {
            approach(mAngle, mTargetAngle, 0.15f);
            if (mStateMgr->mStateTimer == 0xF) {
                Actor* actor = sActorMgr->mTable.findById(mPlayer->mSandRodId);
                ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
                if (objSandRod) objSandRod->destroy();
            }
            if (mModel->mUpperAnim.isFinished()) {
                if (!(mInput->mStickPower > 0.0f)) goto L26;
                goto L24;
            }
        }
        return;
    }
    if (mInput->mStickPower > 0.0f) goto L24;
L26:;
    nextState = 0;
    goto L27;
L24:;
    nextState = 1;
L27:;
    changeState((PlayerStateId)nextState);
}

PlayerStateSandRod::PlayerStateSandRod(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70 = 0;
}

PlayerStateSandRod::~PlayerStateSandRod()
{
    Actor* actor = sActorMgr->mTable.findById(mPlayer->mSandRodId);
    ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
    if (objSandRod) objSandRod->cancel();
    mStateMgr->mCanPlayIdleAnim = true;
}

bool PlayerInput::isSandRodReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_SandRod);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return itemButtonMask;
}

s32 PlayerStateSandRod::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 4;
}
