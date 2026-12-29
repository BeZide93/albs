#include "Actor/Npc/NpcFollower.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorParamFlags.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeBase.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollowerCaughtStep.hpp"
#include "Actor/Npc/NpcFollowerStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchStepBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/S_00725B50.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraFocusEvent.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/GroundCheck.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern s32 data_0069F058;
extern s32 data_0069F05C;
extern u8 data_0069F060[];
extern u8 data_0069F068[];
extern u8 data_0069F070[];
extern u8 data_006F4530[];
extern u8 data_006F4D70[];
extern u8 data_00708D50[];
extern s32 data_00725B4C;
extern S_00725B50* data_00725B50;
extern s32 data_00727000;
extern S_00725B50* data_00727004;

bool GroundProbe::hasGroundAt(sead::Vector3f* offset, bool* isFixed)
{
    s32 check[8];
    s32 query[11];
    sead::Vector3f start;
    s32 end[3];
    f32 x;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    start = mPosition;
    start.setAdd(start, *offset);
    s32 y = bits(start.y);
    s32 z = bits(start.z);
    field<s32>(end, 0x0) = bits(start.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    field<f32>(end, 0x4) = flt(y) - 5.5f;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x14) = 0xDDF;
    s32 v = data_0069F058;
    s32 v2 = data_0069F05C;
    field<s32>(check, 0x4) = (s32)check;
    field<s32>(check, 0x8) = v;
    field<s32>(check, 0xC) = v2;
    field<s32>(check, 0x0) = (s32)data_006F4D70;
    field<f32>(check, 0x10) = -3.40282347e38f;
    field<f32>(check, 0x14) = -3.40282347e38f;
    field<u8>(check, 0x1C) = 0;
    field<s32>(query, 0x4) = (s32)check;
    field<u16>(check, 0x18) = 0x1F;
    field<u8>(check, 0x1A) = 0;
    field<u8>(check, 0x1B) = 0;
    bool v3 = sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    u16 v5 = field<u16>(check, 0x18);
    s8 v6 = field<s8>(check, 0x1B);
    if (isFixed) {
        if (field<u8>(check, 0x1A) == 0) {
            *isFixed = true;
        } else {
            *isFixed = false;
        }
    }
    return v3 & ~(v6 | ((v5 & 0x7E0) != 0x180 || (v5 & 0x1F) != 7 ? 0 : 1));
}

// Half a unit above both points; tells whether a wall is between them.
bool isLineBlocked(sead::Vector3f* from, sead::Vector3f* to)
{
    s32 b58[11];
    s32 start[3];
    s32 end[4];
    field<s32>(b58, 0x0) = 0;
    field<s32>(b58, 0x4) = 0;
    field<s32>(b58, 0x8) = 0;
    field<s32>(b58, 0x14) = 0xFF;
    field<s32>(b58, 0xC) = 0;
    field<s16>(b58, 0x10) = -1;
    field<s32>(b58, 0x18) = 0;
    field<s32>(b58, 0x1C) = 0;
    field<s32>(b58, 0x20) = 0;
    field<f32>(b58, 0x24) = 0.0f;
    field<u8>(b58, 0x28) = 0;
    field<u8>(b58, 0x29) = 1;
    s32 x = bits(from->x);
    s32 y = bits(from->y);
    field<s32>(start, 0x8) = bits(from->z);
    field<s32>(start, 0x0) = x;
    field<s32>(start, 0x4) = y;
    s32 x2 = bits(to->x);
    s32 y2 = bits(to->y);
    field<s32>(end, 0x8) = bits(to->z);
    field<s32>(end, 0x0) = x2;
    field<s32>(end, 0x4) = y2;
    field<f32>(start, 0x4) = flt(y) + 0.5f;
    field<f32>(end, 0x4) = flt(y2) + 0.5f;
    field<s32>(b58, 0x20) = (s32)start;
    field<s32>(b58, 0x1C) = (s32)end;
    field<s32>(b58, 0x14) = 0xD9F;
    return sCollisionMgr->checkLine((SweepQuery*)b58, 0xF);
}

bool NpcFollower::checkHit(sead::Vector3f* correction, CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr)
{
    HitQuery hitQuery;
    HitAttr* hitAttr2 = hitAttr;
    ContactQuery contactQuery;
    f32 filterDelegate = flt((s32)contactQuery.mFilterDelegate);
    f32 ownerId = flt(contactQuery.mOwnerId);
    f32 x = field<f32>(&contactQuery, 0x10);
    f32 codeMask = flt(contactQuery.mCodeMask);
    f32 hitAttr3 = flt((s32)contactQuery.mHitAttr);
    (f32&)hitQuery.mContactDelegate = flt((s32)contactQuery.mContactDelegate);
    (f32&)hitQuery.mFilterDelegate = filterDelegate;
    (f32&)hitQuery.mOwnerId = ownerId;
    field<f32>(&hitQuery, 0x10) = x;
    (f32&)hitQuery.mCodeMask = codeMask;
    (f32&)hitQuery.mHitAttr = hitAttr3;
    hitQuery.mShape = NULL;
    hitQuery.unk20 = 0;
    s32 id = mId;
    hitQuery.mContactDelegate = onContact;
    hitQuery.mOwnerId = id;
    hitQuery.mFilterDelegate = filter;
    hitQuery.mCorrection = correction;
    hitQuery.mShape = shape;
    hitQuery.mRoom = (u16)mRoom;
    if (!hitAttr2) hitAttr2 = mHitAttr;
    hitQuery.mHitAttr = hitAttr2;
    return sCollisionMgr->checkHit(&hitQuery, layerMask);
}

bool NpcFollower::onHit(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_EnemyZazakkuRed || actorId == cActorId_EnemyZazakku) {
            ColliderAttr* otherAttr = contact->mOtherAttr;
            if (otherAttr && otherAttr->mDamage != 0 && mCaughtStep == cCaughtStep_None) {
                s32 id = actor->mId;
                mCaughtStep = cCaughtStep_Hit;
                mCatcherId = id;
            }
        }
        if (actorId == cActorId_MojWindL || actorId == cActorId_MojWindS || actorId == cActorId_MojSwitchCandle) return true;
    }
    if (mHit->add(mHitAttr, contact)) {
        ColliderAttr* otherAttr2 = contact->mOtherAttr;
        if (otherAttr2) mHit->mDamage = otherAttr2->mDamage;
    }
    return true;
}

s32 NpcFollower::startAction(ActionInfo* info)
{
    if (mFlagNums[0] != 0 && !isFlagOn(0)) return TalkActor::startAction(info);
    info->mPosition = mPosition;
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 0xB || state == 7) {
        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(5);
        return 0x16;
    }
    if (state != 5 || checkNearWarp()) return 0;
    ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0xB);
    return 0x17;
}

bool NpcFollower::updateTalkAction(s32 action)
{
    if (action == 0) mFollowsAfterTalk = action;
    return true;
}

void NpcFollower::executeWatch()
{
    sead::Vector3f direction2;
    sead::Vector3f direction;
    s32 b24;
    f32 x;
    f32 y;
    s32 watchStep = mWatchStep;
    if (watchStep == 0) {
        chaseRate(&mAngle, 0, 0, 0x38E38E3, 0.25f);
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2) {
            MainCamera* camera = sCameraMgr2->mCamera;
            if (camera) {
                f32 x3 = camera->mPosition.x;
                y = camera->mPosition.y;
                direction.z = camera->mPosition.z;
                direction.x = x3;
                direction.y = y;
                lookAt(&direction);
            }
        }
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            playAnim(3, -1);
            mUsesLookDirection = false;
            mNpcFlags |= 4;
            mWatchStep++;
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    } else if (watchStep == 1) {
        direction2.setSub(*Actor::getPlayerPosition(), mPosition);
        s32 angleToPlayer = angleOf(direction2);
        b24 = mAngle - angleToPlayer;
        s32 v8 = toInt((f32)(u32)absAngle(&b24) * 0.5f);
        direction2.y = 0.0f;
        f32* p = &sSinCosTable[((u32)v8 >> 0x18) * 4];
        setLength(&direction2, (p[2] + p[3] * ((f32)(u32)(v8 & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f);
        mVelocity = direction2;
        mPosition.setAdd(mPosition, mVelocity);
        chaseRate(&mAngle, angleToPlayer, 0, 0x38E38E3, 0.25f);
    }
}

void NpcFollower::updateHit()
{
    sead::Vector3f vector;
    f32 x;
    CollisionShape* shape = mPushCollider.mShape;
    if (shape) {
        f32 z = mPosition.z;
        f32 y = mPosition.y;
        vector.x = mPosition.x;
        vector.y = y;
        vector.z = z;
        vector.y = y + mColliderHeight;
        vector.setAdd(vector, mPushOffset);
        shape->mPosition = vector;
        shape->update();
    }
    mHit->clear();
    u32 time = mHitWaitTimer.mTime;
    if (mHitWaitTimer.mDuration > time) {
        mHitWaitTimer.mTime = (s32)time + 1;
    } else if (!sPlayerMgr->isChangingRoomNext()) {
        Actor::checkHit(mPushCollider.mShape, &mHitDelegate, 0xE, NULL, NULL);
        HitInfo* hit = mHit;
        if (hit->mKindMask != 0 && hit->mDamage != 0 && mCaughtStep == cCaughtStep_None) {
            s8 state = mStateMachine.mState;
            if (state != 6 && state != 7 && state != 8) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(7);
        }
    }
}

bool NpcFollower::preCalc()
{
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (!sPlayerMgr2->isChangingRoomFloor()) {
            if (sPlayerMgr2->isPlayerState(0xA6) && mFlagNums[1] != 0) setFlag(1, false);
        } else if (mFlagNums[1] != 0) {
            setFlag(1, false);
            mReturnsToStart = true;
            s8 state = mStateMachine.mState;
            if (state == 5 || state == 7 || state == 8 || state == 9 || state == 0xB) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
        }
        if (!sPlayerMgr2->isChangingRoomNext()) {
            if (!sPlayerMgr2->isPlayerState(0x63) && !sPlayerMgr2->isPlayerState(0x64)) {
                if (!sPlayerMgr2->isPlayerState(0x65) && !sPlayerMgr2->isPlayerState(0x66)) {
                    u32 flags = mFlags;
                    if ((s32)(flags & 2) != 0) {
                        mFlags = flags & ~2;
                        mNeedsRegistration = true;
                    }
                } else {
                    u32 flags2 = mFlags;
                    if ((s32)(flags2 & 2) == 0) mFlags = flags2 | 2;
                }
            } else if ((s32)(mFlags & 2) == 0) {
                mCatchUpTimer.mDuration = 0xC;
                mCatchUpTimer.mRate = 0.083333336f;
                mCatchUpTimer.mTime = 0;
                sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                mPlayerEventPosition.x = playerPosition->x;
                mPlayerEventPosition.y = playerPosition->y;
                mPlayerEventPosition.z = playerPosition->z;
                mFlags |= 2;
            }
        } else {
            if ((s32)(mFlags & 2) == 0) {
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                f32 x13 = mPosition.x - playerPosition2->x;
                f32 x14 = mPosition.y - playerPosition2->y;
                f32 x15 = mPosition.z - playerPosition2->z;
                if (x13 * x13 + x14 * x14 + x15 * x15 >= 6.25f && isLineBlocked(&mPosition, playerPosition2)) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
                mCatchUpTimer.mDuration = 0x1A;
                mCatchUpTimer.mRate = 0.03846154f;
                mCatchUpTimer.mTime = 0;
                sead::Vector3f* playerPosition3 = sPlayerMgr2->mPlayerPosition;
                mPlayerEventPosition.x = playerPosition3->x;
                mPlayerEventPosition.y = playerPosition3->y;
                mPlayerEventPosition.z = playerPosition3->z;
                mFlags |= 2;
            }
            s8 state2 = mStateMachine.mState;
            if (state2 == 5) {
                mVelocity.y = 0.0f;
                mPosition.y = mPlayerEventPosition.y;
                mEventPosition = mPosition;
            } else if (state2 == 0) {
                mIsFollowing = false;
                mWaitAnim = 0;
                mPrevPosition = mStartPosition;
                mPosition = mStartPosition;
            }
        }
    }
    u32 time = mTalkWaitTimer.mTime;
    if (time < mTalkWaitTimer.mDuration) mTalkWaitTimer.mTime = (s32)time + 1;
    return NpcFollowerStateBase::preCalc();
}

void NpcFollower::executeFollow()
{
    sead::Vector3f side3;
    sead::Vector3f step2;
    sead::Vector3f side2;
    sead::Vector3f vector;
    sead::Vector3f target;
    sead::Vector3f toTarget;
    sead::Vector3f step;
    GroundProbe probe;
    sead::Vector3f side;
    s32 canWalk;
    s32 canWalkX;
    s32 canWalkZ;
    f32 x56;
    f32 x57;
    f32 change;
    f32 x77;
    f32 speedGoal;
    f32 z;
    s32 checksGround = 1;
    MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
    if (currentMapRoom && currentMapRoom->mParam.mRailWaitFrames == 3) checksGround = 0;
    f32 x = mEventPosition.x - mPosition.x;
    f32 y = mEventPosition.y;
    f32 x2 = y - mPosition.y;
    f32 x3 = mEventPosition.z - mPosition.z;
    s32 ignoresHoles = 0;
    f32 x4 = x * x + x2 * x2 + x3 * x3;
    if (x4 < 11.56f) {
        mPosition.y = y;
        mVelocity.y = 0.0f;
        if (x4 < 8.122499f) ignoresHoles = 1;
    }
    mIgnoresHoles = ignoresHoles;
    probe.mPlayerMgr = sPlayerMgr;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x5 = playerPosition->x;
    f32 y2 = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x5;
    target.y = y2;
    if (mIsNearWarp) {
        target.setSub(mPosition, mWarpPosition);
        f32 x10 = target.x;
        z = target.z;
        if (x10 * x10 + z * z < 1.21f) setLength(&target, 1.1f);
        target.setAdd(target, mWarpPosition);
    }
    toTarget.setSub(target, mPosition);
    toTarget.y = 0.0f;
    f32 x23 = toTarget.x;
    f32 z2 = toTarget.z;
    f32 distance = __builtin_sqrtf(x23 * x23 + z2 * z2);
    if (distance <= 10.0f) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if ((sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled() && !sPlayerMgr2->isDashing() && !sPlayerMgr2->isFallingIntoHole() && !sPlayerMgr2->isSwimming_00556AC4()) || checkNearWarp()) {
            field<u8>(&vector, 0x8) = 0;
            f32 y4 = mPosition.y;
            f32 z4 = mPosition.z;
            probe.mPosition.x = mPosition.x;
            probe.mPosition.y = y4;
            probe.mPosition.z = z4;
            probe.mPosition.z = z4 + -0.2f;
            if (checksGround == 0) {
                canWalkX = 1;
                canWalk = canWalkX;
                canWalkZ = canWalkX;
                field<u8>(&vector, 0x8) = canWalkX;
            } else {
                s32 angle = mAngle;
                if (toTarget.x != 0.0f || toTarget.y != 0.0f || toTarget.z != 0.0f) angle = angleOf(toTarget);
                vector.y = flt((s32)&probe);
                f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
                f32 p2 = p[2];
                f32 p3 = p[3];
                step.x = (*p + p[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.75f;
                step.y = 0.5f;
                step.z = (p2 + p3 * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.75f;
                f32 x41 = -0.5f;
                canWalk = ((GroundProbe*)bits(vector.y))->hasGroundAt(&step, (bool*)&vector.z);
                if (step.x > 0.0f) {
                    side.x = 0.5f;
                } else {
                    side.x = x41;
                }
                side.y = 0.5f;
                side.z = 0.0f;
                bool v14 = ((GroundProbe*)bits(vector.y))->hasGroundAt(&side, NULL);
                f32 z5 = step.z;
                side2.x = 0.0f;
                canWalkX = v14;
                side2.y = 0.5f;
                if (z5 > 0.0f) {
                    side2.z = 0.5f;
                } else {
                    side2.z = x41;
                }
                canWalkZ = ((GroundProbe*)bits(vector.y))->hasGroundAt(&side2, NULL);
                if ((s8)canWalkX != 0 && canWalkZ != 0) {
                    f32 z6 = step.z;
                    side3.x = step.x > 0.0f ? 0.5f : x41;
                    side3.y = 0.5f;
                    if (z6 > 0.0f) x41 = 0.5f;
                    side3.z = x41;
                    bool canWalkDiagonal = ((GroundProbe*)bits(vector.y))->hasGroundAt(&side3, NULL);
                    if (!canWalkDiagonal) {
                        f32 x54 = step.x;
                        f32 z7 = step.z;
                        if (!(x54 > 0.0f)) x54 = -x54;
                        if (!(z7 > 0.0f)) z7 = -z7;
                        if (x54 > z7) {
                            canWalkZ = 0;
                        } else {
                            canWalkX = 0;
                        }
                    }
                }
            }
            mCanWalkAhead = canWalk;
            f32 stopDistance = mIsNearWarp ? 0.0f : 1.5f;
            if (canWalk == 0) {
                x56 = distance;
                x57 = stopDistance;
                if ((field<s8>(&vector, 0x8) & canWalk) != 0) goto L140;
            } else {
                step2.setSub(mPosition, mPrevPosition);
                step2.y = 0.0f;
                f32 x62 = step2.x;
                if (-0.001f <= x62 && x62 <= 0.001f) {
                    f32 z8 = step2.z;
                    if (z8 >= -0.001f && z8 <= 0.001f) {
                        x56 = distance;
                        x57 = stopDistance;
                        if ((field<s8>(&vector, 0x8) & canWalk) == 0) goto L13E_1;
                        goto L140;
                    }
                }
                setLength(&step2, 0.75f);
                canWalk = probe.hasGroundAt(&step2, (bool*)&vector);
                if (field<u8>(&vector, 0x0) == 0) {
                    field<u8>(&vector, 0x8) = 0;
                    x56 = distance;
                    x57 = stopDistance;
                    if ((field<s8>(&vector, 0x8) & canWalk) != 0) goto L140;
                } else {
                    x56 = distance;
                    x57 = stopDistance;
                    if ((field<s8>(&vector, 0x8) & canWalk) != 0) goto L140;
                }
            }
        L13E_1:;
            mKeepsSafePosition = true;
        L140:;
            if (!(x56 > x57) || (canWalk | ignoresHoles) == 0) {
                f32 followSpeedMax = mFollowSpeedMax;
                mFollowSpeedMax = followSpeedMax + (0.04f - followSpeedMax) * 0.125f;
                f32 followSpeed = mFollowSpeed;
                f32 x71 = followSpeed + -followSpeed * 0.5f;
                mFollowSpeed = x71;
                setLength(&toTarget, x71);
                mVelocity.x = toTarget.x;
                mVelocity.z = toTarget.z;
            } else {
                f32 followSpeedMax2 = mFollowSpeedMax;
                change = (0.2f - followSpeedMax2) * 0.05f;
                if (!(change > 0.0f)) change = -change;
                if (change < 0.0f) {
                    change = 0.0f;
                } else if (change > 0.02f) {
                    change = 0.02f;
                }
                if (!(followSpeedMax2 < 0.2f)) {
                    if (!(followSpeedMax2 > 0.2f)) goto L17E;
                    x77 = followSpeedMax2 - change;
                    if (!(x77 <= 0.2f) && !(x77 > followSpeedMax2)) goto L17D;
                } else {
                    x77 = followSpeedMax2 + change;
                    if (!(0.2f <= x77) && !(followSpeedMax2 > x77)) goto L17D;
                }
                mFollowSpeedMax = 0.2f;
                goto L17E;
            L17D:;
                mFollowSpeedMax = x77;
            L17E:;
                if (distance > 2.0f) {
                    speedGoal = mFollowSpeedMax;
                } else {
                    f32 followSpeedMax4 = mFollowSpeedMax;
                    speedGoal = followSpeedMax4 * 0.19999999f;
                    if (!(distance <= stopDistance)) {
                        if (distance >= 2.0f) {
                            speedGoal = followSpeedMax4;
                        } else {
                            f32 x78 = 2.0f - stopDistance;
                            if (x78 != 0.0f) speedGoal = (followSpeedMax4 - speedGoal) * (distance - stopDistance) / x78 + speedGoal;
                        }
                    }
                }
                f32 followSpeed2 = mFollowSpeed;
                f32 newSpeed = followSpeed2 + (speedGoal - followSpeed2) * 0.08f;
                mFollowSpeed = newSpeed;
                toTarget.setMul(toTarget, newSpeed * (1.0f / distance));
                mVelocity.x = toTarget.x;
                mVelocity.z = toTarget.z;
            }
            if (ignoresHoles == 0) {
                if ((s8)canWalkX == 0) mVelocity.x = 0.0f;
                if ((s8)canWalkZ == 0) mVelocity.z = 0.0f;
            }
            updateFollowTurn();
            bool v26 = probe.mPlayerMgr->isPlayerState(0x63);
            if (v26 || probe.mPlayerMgr->isPlayerState(0x64)) {
                f32 x87 = mVelocity.x;
                if (-0.01f <= x87 && 0.01f >= x87) {
                    f32 y5 = mVelocity.y;
                    if (-0.01f <= y5 && 0.01f >= y5) {
                        f32 z9 = mVelocity.z;
                        if (-0.01f <= z9 && 0.01f >= z9) {
                            ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0xA);
                            return;
                        }
                    }
                }
            }
            bool v27 = probe.mPlayerMgr->isPlayerState(0x84);
            if (!v27 && !probe.mPlayerMgr->isPlayerState(0x86)) return;
            disableBody();
            return;
        }
    }
    f32 x25 = mPosition.x;
    f32 y3 = mPosition.y;
    f32 z3 = mPosition.z;
    mCanWalkAhead = false;
    vector.x = x25;
    vector.y = y3;
    vector.z = z3;
    vector.z = z3 + -0.2f;
    FloorKind floorKind = getFloorKind(&vector, true, NULL, false);
    if (floorKind == cFloorKind_Valley || floorKind == cFloorKind_Water || floorKind == cFloorKind_None) {
        if (mFlagNums[1] == 0) return;
        setFlag(1, false);
        mReturnsToStart = true;
    }
    ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
}

void NpcFollower::updateNpc()
{
    sead::Vector3f vector;
    sead::Matrix34f modelMatrix2;
    s32 bbc;
    sead::Matrix34f modelMatrix;
    sead::Matrix34f bodyMatrix;
    sead::Quatf modelRotation;
    sead::Quatf rotation;
    f32 y;
    f32 rate;
    f32 x;
    u32 time = mRideWindWaitTimer.mTime;
    if (time < mRideWindWaitTimer.mDuration) mRideWindWaitTimer.mTime = (s32)time + 1;
    u32 time2 = mAnimTimer.mTime;
    if (time2 < mAnimTimer.mDuration) mAnimTimer.mTime = (s32)time2 + 1;
    mKeepsSafePosition = false;
    if ((u8)mStateMachine.mState == cState_Wait && mReturnsToStart) {
        mReturnsToStart = false;
        mIsFollowing = false;
        mWaitAnim = 0;
        mPrevPosition = mStartPosition;
        mPosition = mStartPosition;
        s32 mainSlotIndex = sLightMgr->getMainSlotIndex();
        mModel->setLightSet((u16)mainSlotIndex, false, false);
    }
    mIgnoresHoles = false;
    mStateMachine.execute();
    if (mNeedsRegistration) {
        mNeedsRegistration = false;
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** actors = sActorMgr2->mTable.mActors;
            ActorBase** end = sActorMgr2->mTable.mEnd;
            while (actors != end) {
                ActorBase* actors2 = *actors;
                if (actors2) {
                    if ((data_00727000 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00727000) != 0) data_00727004 = (S_00725B50*)data_006F5D5C;
                    s32 v7 = actors2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00727004);
                    if (v7 == 0) actors2 = NULL;
                    ActorBase* actorBase = actors2;
                    if (actorBase) {
                        bbc = mId;
                        ((SwitchStepBase*)actorBase)->setExtraPresserId(&bbc);
                    }
                }
                actors = &actors[1];
            }
        }
        ActorMgr* sActorMgr3 = sActorMgr;
        ActorBase** actors3 = sActorMgr3->mTable.mActors;
        ActorBase** end2 = sActorMgr3->mTable.mEnd;
        while (actors3 != end2) {
            ActorBase* actors32 = *actors3;
            if (actors32) {
                s32 v9 = ((Actor*)actors32)->getActorId();
                if ((data_00725B4C & 1) == 0 && __cxa_guard_acquire((s32*)&data_00725B4C) != 0) data_00725B50 = (S_00725B50*)data_006F5D5C;
                ActorBase* actorBase2 = (ActorBase*)actors32->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B50);
                if (actorBase2) actorBase2 = actors32;
                if (actorBase2) {
                    field<s32>(actorBase2, 0x41C) = (s32)&mAreaChangeDelegate;
                } else if (v9 == cActorId_AreaWarpTile || v9 == cActorId_AreaWarpHole) {
                    field<s32>(actors32, 0x40C) = (s32)&mAreaChangeDelegate;
                }
            }
            actors3 = &actors3[1];
        }
    }
    if (mIsFollowing) {
        u32 time3 = mEnemyTargetTimer.mTime;
        if (mEnemyTargetTimer.mDuration > time3) {
            mEnemyTargetTimer.mTime = (s32)time3 + 1;
        } else {
            ActorMgr* sActorMgr4 = sActorMgr;
            ActorBase** actors4 = sActorMgr4->mTable.mActors;
            ActorBase** end3 = sActorMgr4->mTable.mEnd;
            while (actors4 != end3) {
                ActorBase* actors42 = *actors4;
                if (actors42) {
                    s32 actorId = ((Actor*)actors42)->getActorId();
                    if (actorId != cActorId_EnemyZazakku) {
                        s32 actorId2 = ((Actor*)actors42)->getActorId();
                        if (actorId2 != cActorId_EnemyZazakkuRed) goto LEF;
                    }
                    f32 x14 = mPosition.x - field<f32>(actors42, 0x3D0);
                    f32 x15 = mPosition.y - field<f32>(actors42, 0x3D4);
                    f32 x16 = mPosition.z - field<f32>(actors42, 0x3D8);
                    f32 x17 = x14 * x14 + x15 * x15 + x16 * x16;
                    s32 targetId = x17 < 100.0f ? mId : 0;
                    field<s32>(actors42, 0x988) = targetId;
                    if (x17 >= 100.0f) field<s32>(actors42, 0x908) = targetId;
                }
            LEF:;
                actors4 = &actors4[1];
            }
            mEnemyTargetTimer.mDuration = 0x3C;
            mEnemyTargetTimer.mRate = 0.016666668f;
            mEnemyTargetTimer.mTime = 0;
        }
    }
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 7 || state == 0xB || state == 8 || state == 5) {
        bool v12 = isOnGround();
        if (!v12) {
            f32 x18 = mVelocity.y - 0.05f;
            if (x18 < -0.25f) x18 = -0.25f;
            mVelocity.y = x18;
        } else {
            s8 state2 = mStateMachine.mState;
            if (state2 == 0 || state2 == 0xB) {
                mVelocity.z = 0.0f;
                mVelocity.x = 0.0f;
            }
            y = mPosition.y;
            mVelocity.y = -1e-6f;
            mPosition.y = y - 1.1920929e-7f;
        }
        mPosition.setAdd(mPosition, mVelocity);
        mPosition.setAdd(mPosition, mConveyorVelocity);
    }
    updateHit();
    updateCollision();
    updateModel();
    s8 state3 = mStateMachine.mState;
    if (state3 == 9) {
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        model->mScale = mModelScale;
        mModel->updateMatrix();
    } else if (state3 == 6) {
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mScale.x = sead::Vector3f::ones.x;
        model2->mScale.y = flt((s32)data_007A9258);
        model2->mScale.z = flt((s32)data_007A925C);
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        makeIdentity(&model3->mMatrix);
        mModel->updateMatrix();
        u32 duration = mStateTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time4 = mStateTimer.mTime;
            if ((s32)time4 != 0) {
                rate = duration > time4 ? (f32)(u32)time4 * mStateTimer.mRate : 1.0f;
                goto L17B;
            }
        }
        rate = 0.0f;
    L17B:;
        invertMatrix(&modelMatrix, mModel->mSkeletonState->mMatrices);
        makeQuat(&modelRotation, &modelMatrix);
        vector.x = modelMatrix.m[0][3];
        vector.y = modelMatrix.m[1][3];
        vector.z = modelMatrix.m[2][3];
        vector.setMul(vector, rate);
        slerp(&rotation, &sIdentityQuat, &modelRotation, rate);
        makeRotation(&modelMatrix2, &rotation);
        modelMatrix2.m[0][3] = vector.x;
        modelMatrix2.m[1][3] = vector.y;
        modelMatrix2.m[2][3] = vector.z;
        makeRotation(&bodyMatrix, &mDownRotation);
        bodyMatrix.m[0][3] = mPosition.x;
        bodyMatrix.m[1][3] = mPosition.y;
        bodyMatrix.m[2][3] = mPosition.z;
        ActorModel* model4 = mModel;
        model4->mFlags |= 0x40000000;
        model4->mScale.x = sead::Vector3f::ones.x;
        model4->mScale.y = flt((s32)data_007A9258);
        model4->mScale.z = flt((s32)data_007A925C);
        ActorModel* model5 = mModel;
        model5->mFlags |= 0x40000000;
        multiplyMatrix(&model5->mMatrix, &bodyMatrix, &modelMatrix2);
        mModel->updateMatrix();
    }
    if (!mIsTalking) {
        u16 flagNums = mFlagNums[1];
        if (flagNums != 0) {
            s8 state4 = mStateMachine.mState;
            u8 flagKinds = mFlagKinds[1];
            s32 v31 = state4;
            s32 v32 = 5;
            if (v31 != v32) {
                v31 = state4;
                v32 = 0xA;
            }
            sMapMgr->setFlag(flagNums, flagKinds, v31 == v32 ? 1 : 0);
        }
    }
}

void NpcFollower::updateFollowTurn()
{
    sead::Vector3f toEvent;
    sead::Vector3f toTarget;
    sead::Vector3f fromEvent;
    sead::Vector3f playerFromEvent;
    sead::Vector3f target;
    bool isBlocked;
    s32 targetAngle;
    s32* flagNums;
    f32 z;
    s32 v15;
    u32 time = mCatchUpTimer.mTime;
    if (time < mCatchUpTimer.mDuration) mCatchUpTimer.mTime = (s32)time + 1;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    if (mIsNearWarp) {
        target.setSub(mPosition, mWarpPosition);
        f32 x6 = target.x;
        z = target.z;
        if (x6 * x6 + z * z < 1.21f) setLength(&target, 1.1f);
        target.setAdd(target, mWarpPosition);
    }
    toTarget.setSub(target, mPosition);
    u32 time2 = mCatchUpTimer.mTime;
    u32 duration = mCatchUpTimer.mDuration;
    if (time2 < duration) {
        if ((s32)(duration - time2) == 1) {
            s32 mainSlotIndex = sLightMgr->getMainSlotIndex();
            mModel->setLightSet((u16)mainSlotIndex, false, false);
            bool v3 = sPlayerMgr->isChangingRoomNext();
            if (v3) {
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                fromEvent.setSub(mPosition, mPlayerEventPosition);
                playerFromEvent.setSub(*playerPosition2, mPlayerEventPosition);
                if (playerFromEvent.x * fromEvent.x + playerFromEvent.y * fromEvent.y + playerFromEvent.z * fromEvent.z < 0.0f) {
                    f32 x27 = mPlayerEventPosition.x - mPosition.x;
                    f32 x28 = mPlayerEventPosition.y - mPosition.y;
                    f32 x29 = mPlayerEventPosition.z - mPosition.z;
                    if (x27 * x27 + x28 * x28 + x29 * x29 > 2.25f) goto L75;
                }
                isBlocked = isLineBlocked(&mPosition, playerPosition2);
                if (!isBlocked) goto L7F;
            L75:;
                mPrevPosition = mPlayerEventPosition;
                mPosition = mPlayerEventPosition;
            }
        }
    L7F:;
        toEvent = mPlayerEventPosition;
        toEvent.setSub(toEvent, mPosition);
        f32 x38 = toEvent.x;
        f32 z2 = toEvent.z;
        if (!(0.0f > toTarget.x * x38 + toTarget.y * toEvent.y + toTarget.z * z2) && (x38 != 0.0f || z2 != 0.0f)) {
            targetAngle = angleOf(toEvent);
            goto LA1;
        }
    }
    targetAngle = angleOf(toTarget);
LA1:;
    u32 time3 = mTurnTimer.mTime;
    u32 duration2 = mTurnTimer.mDuration;
    if (duration2 > time3) {
        mTurnTimer.mTime = (s32)time3 + 1;
        flagNums = &mAngle;
        approachIn(flagNums, targetAngle, duration2 - ((s32)time3 + 1));
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        u8 anim = mAnim;
        s32 v11 = anim;
        s32 v12 = 4;
        if (v11 != v12) {
            v11 = anim;
            v12 = 3;
        }
        f32 followSpeed = mFollowSpeed;
        if (v11 == v12) {
            if (followSpeed < 1.1920929e-7f && mAnimTimer.mTime >= mAnimTimer.mDuration) {
                mAnimTimer.mDuration = 8;
                mAnimTimer.mRate = 0.125f;
                mAnimTimer.mTime = 0;
                playAnim(0, 8);
                mIsNearWarp = false;
                return;
            }
            if (mAnimTimer.mTime >= mAnimTimer.mDuration) {
                if (followSpeed >= 0.08f) {
                    playAnim(4, 6);
                    v15 = 0;
                    mAnimTimer.mDuration = 6;
                } else {
                    playAnim(3, 6);
                    v15 = 0;
                    mAnimTimer.mDuration = 6;
                }
                mAnimTimer.mRate = 0.16666667f;
                mAnimTimer.mTime = v15;
            }
            f32 followSpeed2 = mFollowSpeed;
            f32 animSpeed = 0.5f;
            if (!(0.04f >= followSpeed2)) animSpeed = followSpeed2 >= 0.2f ? 1.9f : 1.4f * (followSpeed2 - 0.04f) / 0.16f + animSpeed;
            if (animSpeed > 0.0f) chaseRate(&mAngle, targetAngle, 0, toInt((f32)sNpcFollowerTurnMax * animSpeed), 0.25f);
            mAnimator->mTracks->mSpeed = animSpeed;
        } else if (followSpeed <= 1.1920929e-7f || mAnimTimer.mTime < mAnimTimer.mDuration) {
            chaseRate(&mAngle, targetAngle, 0, 0xB60B60, 0.25f);
            mIsNearWarp = false;
        } else {
            playAnim(3, 8);
            mAnimTimer.mDuration = 8;
            mAnimTimer.mRate = 0.125f;
            mAnimTimer.mTime = 0;
        }
        flagNums = (s32*)isFallenOut();
        if (flagNums) {
            flagNums = (s32*)mFlagNums[1];
            if (flagNums) {
                setFlag(1, false);
                flagNums = (s32*)(u8)mStateMachine.mState;
                if ((u32)(s32)flagNums == (u32)5) {
                    mReturnsToStart = true;
                    ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
                }
            }
        }
    }
}

void NpcFollower::onTalkEnd()
{
    s32 v2;
    s32 switchStepId = mSwitchStepId;
    if (switchStepId != 0) {
        Actor* actor = sActorMgr->mTable.findById(switchStepId);
        if (actor) {
            SwitchStepBase* switchStepBase = sead::DynamicCast<SwitchStepBase>(actor);
            switchStepBase->mFlags &= ~2;
        }
        mSwitchStepId = 0;
    }
    if (mFlagNums[1] != 0) {
        if (!isFlagOn(1) || !mFollowsAfterTalk) {
            v2 = 0;
        } else {
            v2 = 5;
        }
        mFirstState = v2;
    }
    mTalkWaitTimer.mDuration = 0x1E;
    mTalkWaitTimer.mRate = 0.033333335f;
    mTalkWaitTimer.mTime = 0;
    NpcFollowerStateBase::onTalkEnd();
}

void NpcFollower::executeRelease()
{
    if (isAnimEnd()) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
}

void NpcFollower::executeStairIn()
{
    sead::Vector3f vector3;
    sead::Vector3f step;
    sead::Vector3f vector2;
    sead::Vector3f target;
    sead::Vector3f vector;
    f32 y;
    f32 x;
    mVelocity.y = 0.0f;
    u32 duration = mStateTimer.mDuration;
    u32 time = mStateTimer.mTime;
    if (time >= duration) {
        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(5);
        return;
    }
    s32 framesLeft = duration - ((s32)time + 1);
    if (framesLeft <= 1) framesLeft = 1;
    mStateTimer.mTime = (s32)time + 1;
    f32 x5 = mStairPosition.x;
    y = mStairPosition.y;
    target.z = mStairPosition.z;
    target.x = x5;
    target.y = y;
    vector.setSub(target, mPosition);
    vector2 = vector;
    vector3.setMul(vector2, 1.0f / (f32)framesLeft);
    step = vector3;
    mPosition.setAdd(mPosition, step);
}

void NpcFollower::exitFall(s32 next)
{
    f32 x = flt((s32)data_007A9258);
    f32 x2 = flt((s32)data_007A925C);
    mFallScale.x = sead::Vector3f::ones.x;
    mFallScale.y = x;
    mFallScale.z = x2;
    f32 x3 = flt((s32)data_007A9258);
    f32 x4 = flt((s32)data_007A925C);
    mModelScale.x = sead::Vector3f::ones.x;
    mModelScale.y = x3;
    mModelScale.z = x4;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mFallScale;
    mNpcFlags &= ~64;
}

void NpcFollower::enterDown()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsFollowing = false;
    mWaitAnim = 0;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    while (actors != end) {
        ActorBase* actors2 = *actors;
        if (actors2) {
            s32 actorId = ((Actor*)actors2)->getActorId();
            if (actorId != cActorId_EnemyZazakku) {
                s32 actorId2 = ((Actor*)actors2)->getActorId();
                if (actorId2 != cActorId_EnemyZazakkuRed) goto L24;
            }
            field<s32>(actors2, 0x988) = 0;
            field<s32>(actors2, 0x908) = 0;
        }
    L24:;
        actors = &actors[1];
    }
    mPushCollider.mIsEnabled = false;
    mStateTimer.mDuration = 0xE;
    mStateTimer.mRate = 0.071428575f;
    mStateTimer.mTime = 0;
    playAnim(5, -1);
    mNpcFlags |= 4;
    makeQuat(&mDownRotation, 0, mAngle, 0);
    sSoundMgr->stopBgm(0xF);
}

void NpcFollower::enterFall()
{
    mFallScale = *&sead::Vector3f::ones;
    f32 x = sead::Vector3f::ones.x;
    f32 vector3f = flt((s32)data_007A9258);
    mModelScale.z = flt((s32)data_007A925C);
    mModelScale.x = x;
    mModelScale.y = vector3f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mFallMotion.start(0x46);
    mKeepsSafePosition = true;
    mStateTimer.mDuration = 0x2D;
    mStateTimer.mRate = 0.022222223f;
    mStateTimer.mTime = 0;
    playAnim(6, -1);
    mNpcFlags |= 64;
}

void NpcFollower::enterFear()
{
    f32 x;
    playAnim(9, -1);
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void NpcFollower::executeRideWind()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    mVelocity = mWindVelocity;
    mVelocity.setMul(mVelocity, 6.0f);
    vector4 = *&sead::Vector3f::zero;
    vector.setSub(vector4, mWindVelocity);
    vector2 = vector;
    vector5.setMul(vector2, 0.1f);
    vector3 = vector5;
    mWindVelocity.setAdd(mWindVelocity, vector3);
    s32* p = &mAngle;
    approach(p, angleOf(mWindVelocity), 0.05f);
    f32 x20 = mWindVelocity.x;
    if (-0.001f <= x20 && x20 <= 0.001f) {
        f32 y = mWindVelocity.y;
        if (-0.001f <= y && y <= 0.001f) {
            f32 z = mWindVelocity.z;
            if (-0.001f <= z && z <= 0.001f) {
                makeVector(&mVelocity, mAngle, 0.02f);
                mVelocity.y = 0.0f;
                u32 time = mStateTimer.mTime;
                if (mStateTimer.mDuration > time) {
                    p = (s32*)((s32)time + 1);
                    mStateTimer.mTime = (s32)p;
                } else {
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled() && !sPlayerMgr2->isDashing() && !sPlayerMgr2->isFallingIntoHole() && !sPlayerMgr2->isSwimming_00556AC4()) {
                        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(5);
                        return;
                    }
                    ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
                }
            }
        }
    }
}

void NpcFollower::updateCollision()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f offset2;
    sead::Vector3f vector;
    sead::Vector3f offset;
    s32 isEnabled;
    f32 y;
    f32 x;
    f32 z;
    f32 x5;
    Timer* timer;
    s32 v4;
    s32 isPushed = 0;
    s8 state = mStateMachine.mState;
    if (state != 6 && state != 7) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        u32 time = mPushWaitTimer.mTime;
        CollisionShape* shape = mPushCollider.mShape;
        if (time < mPushWaitTimer.mDuration) {
            isEnabled = 0;
            mPushWaitTimer.mTime = (s32)time + 1;
        } else {
            isEnabled = 1;
        }
        mPushCollider.mIsEnabled = isEnabled;
        if (isEnabled == 0 || !checkHit(&offset, shape, NULL, 0x120, NULL, NULL)) {
            timer = &mPushTimer;
            v4 = 0;
            x5 = 0.006666667f;
            mPushTimer.mDuration = 0x96;
        } else {
            mPushOffset.setMulAdd(0.5f, offset, mPushOffset);
            mPushOffset.y = 0.0f;
            f32 x9 = mPushOffset.x;
            z = mPushOffset.z;
            if (x9 * x9 + 0.0f * 0.0f + z * z > 0.09f) setLength(&mPushOffset, 0.3f);
            isPushed = 1;
            u32 time2 = mPushTimer.mTime;
            if (time2 < mPushTimer.mDuration) {
                mPushTimer.mTime = (s32)time2 + 1;
                goto L4B;
            }
            x5 = 0.1f;
            timer = &mPushWaitTimer;
            v4 = 0;
            mPushWaitTimer.mDuration = 0xA;
        }
        timer->mRate = x5;
        timer->mTime = v4;
    L4B:;
        mPushOffset.setMul(mPushOffset, 0.8f);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2->isChangingRoomNext() || sPlayerMgr2->isPlayerState(0x3D)) mPosition.setMulAdd(0.05f, mPushOffset, mPosition);
    }
    u32 time3 = mSafePositionTimer.mTime;
    if (time3 < mSafePositionTimer.mDuration) mSafePositionTimer.mTime = (s32)time3 + 1;
    offset2.x = 0.0f;
    offset2.y = 0.5f;
    offset2.z = -0.2f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mConveyorVelocity.x = 0.0f;
    mConveyorVelocity.y = 0.0f;
    mConveyorVelocity.z = 0.0f;
    mIsOnSafeGround = true;
    if (moveWithCollision(&offset2, 0xD9F, 0.5f) == 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 9 && state2 != 0xC && state2 != 8 && state2 != 6 && !mIgnoresHoles) {
            y = mPosition.y;
            f32 z2 = mPosition.z;
            vector.x = mPosition.x;
            vector.y = y;
            vector.z = z2;
            vector.z = z2 + offset2.z;
            FloorKind floorKind = getFloorKind(&vector, true, NULL, false);
            if (floorKind == cFloorKind_Valley || floorKind == cFloorKind_Water) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(9);
        }
    } else if (!isInWater() && isOnGround()) {
        s8 state3 = mStateMachine.mState;
        if (state3 == 0 || state3 == 0xB) {
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        } else {
            vector2 = mContactNormal;
            vector2.normalize();
            mVelocity.setMulAdd((mVelocity.x * vector2.x + mVelocity.y * vector2.y + mVelocity.z * vector2.z) * -0.99f, vector2, mVelocity);
        }
        if (!mKeepsSafePosition && mIsOnSafeGround && isPushed == 0 && mSafePositionTimer.mDuration <= mSafePositionTimer.mTime) {
            f32 y2 = mPosition.y;
            f32 z3 = mPosition.z;
            s32 frames = 8;
            vector3.x = mPosition.x;
            vector3.y = y2;
            vector3.z = z3;
            vector3.z = z3 + offset2.z;
            FloorKind floorKind7 = getFloorKind(&vector3, true, NULL, false);
            if (floorKind7 != cFloorKind_Valley && floorKind7 != cFloorKind_Water) {
                frames = 0xC;
                mSafePosition = mPosition;
            }
            mSafePositionTimer.mDuration = frames;
            if (frames == 0) {
                mSafePositionTimer.mRate = 0.0f;
            } else {
                mSafePositionTimer.mRate = 1.0f / (f32)(u32)frames;
            }
            mSafePositionTimer.mTime = 0;
        }
    }
    if (isFallenOut() && mFlagNums[1] != 0) {
        setFlag(1, false);
        mReturnsToStart = true;
        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
    }
}

bool NpcFollower::checkNearWarp()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    while (actors != end) {
        ActorBase* actors2 = *actors;
        if (actors2) {
            s32 actorId = ((Actor*)actors2)->getActorId();
            if (actorId == cActorId_AreaWarpTile || actorId == cActorId_AreaWarpHole) {
                actors2 = sead::DynamicCast<Actor>(actors2);
                if (actors2) {
                    f32 x = field<f32>(actors2, 0x3D0);
                    f32 x2 = mPosition.x - x;
                    f32 x3 = mPosition.y - field<f32>(actors2, 0x3D4);
                    f32 x4 = mPosition.z - field<f32>(actors2, 0x3D8);
                    if (x2 * x2 + x3 * x3 + x4 * x4 < 1.44f) {
                        mWarpPosition.x = x;
                        mWarpPosition.y = field<f32>(actors2, 0x3D4);
                        mWarpPosition.z = field<f32>(actors2, 0x3D8);
                        mIsNearWarp = true;
                    }
                }
            }
        }
        actors = &actors[1];
    }
    return mIsNearWarp;
}

void NpcFollower::exitWatch(s32 next)
{

}

void NpcFollower::enterWatch()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStateTimer.mDuration = 0x32;
    mStateTimer.mRate = 0.02f;
    mStateTimer.mTime = 0;
    mWatchStep = 0;
    playAnim(8, -1);
}

void NpcFollower::exitFollow(s32 next)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void NpcFollower::enterFollow()
{
    f32 x;
    if (!mIsFollowing) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        while (actors != end) {
            ActorBase* actors2 = *actors;
            if (actors2) {
                ActorBase* actorBase = (ActorBase*)actors2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)AreaChangeBase::getRuntimeTypeInfoStatic());
                if (actorBase) actorBase = actors2;
                if (actorBase) {
                    field<s32>(actorBase, 0x41C) = (s32)&mAreaChangeDelegate;
                } else {
                    s32 actorId = ((Actor*)actors2)->getActorId();
                    if (actorId == cActorId_AreaWarpTile || actorId == cActorId_AreaWarpHole) field<s32>(actors2, 0x40C) = (s32)&mAreaChangeDelegate;
                }
            }
            actors = &actors[1];
        }
    }
    mIsFollowing = true;
    mWaitAnim = 8;
    mIsNearWarp = false;
    mTurnTimer.mDuration = 0x14;
    mTurnTimer.mRate = 0.05f;
    mTurnTimer.mTime = 0;
    mAnimTimer.mDuration = 0;
    mAnimTimer.mRate = 0.0f;
    mAnimTimer.mTime = 0;
    mFollowSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mNeedsRegistration = true;
    playAnim(0, -1);
}

// True keeps the player from leaving through this area; the follower then asks to be spoken to.
bool NpcFollower::onAreaChange(Actor* area, s32 a2, s32 a3)
{
    s32 isBlocked;
    f32 x;
    if (mIsFollowing && area) {
        s8 state = mStateMachine.mState;
        if (state == 9 || state == 8) {
            isBlocked = 1;
        } else {
            s32 actorId = area->getActorId();
            s32 isWarp = actorId != cActorId_AreaWarpTile && actorId != cActorId_AreaWarpHole ? 0 : 1;
            if ((u8)mStateMachine.mState == cState_Follow) {
                if (isWarp != 0) goto L52;
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                x = mPosition.x - playerPosition->x;
                f32 x2 = mPosition.y - playerPosition->y;
                f32 x3 = mPosition.z - playerPosition->z;
                if (x * x + x2 * x2 + x3 * x3 < 6.25f || !isLineBlocked(&mPosition, playerPosition)) goto L52;
            }
            if (mTalkWaitTimer.mTime < mTalkWaitTimer.mDuration) {
                if (isWarp != 0) goto L4A;
                sead::Vector3f* playerVelocity = sPlayerMgr->mPlayerVelocity;
                f32 velocityX = playerVelocity->x;
                f32 velocityZ = playerVelocity->z;
                if (__builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) <= 0.02f) goto L4A;
            }
            mIsAreaTalkRequested = true;
        L4A:;
            mTalkWaitTimer.mDuration = 0xF;
            mTalkWaitTimer.mRate = 0.06666667f;
            mTalkWaitTimer.mTime = 0;
            isBlocked = 1;
        }
        return isBlocked;
    }
L52:;
    mHitWaitTimer.mDuration = 0xA;
    mHitWaitTimer.mRate = 0.1f;
    mHitWaitTimer.mTime = 0;
    return false;
}

void NpcFollower::enterRelease()
{
    f32 x;
    playAnim(0xA, -1);
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void NpcFollower::enterStairIn()
{
    f32 x;
    mFlags |= 2;
    playAnim(4, -1);
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

bool NpcFollower::startCaughtScene()
{
    s32 b20;
    sead::Vector3f cameraTarget;
    s32 v;
    s32 catcherId = mCatcherId;
    if (catcherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(catcherId);
        EnemyZazakku* enemyZazakku = sead::DynamicCast<EnemyZazakku>(actor);
        v = (s32)enemyZazakku;
        if (v == 0) return v;
        b20 = mId;
        v = ((EnemyZazakku*)v)->catchNpc(&b20);
        if (v == 0) return v;
        mCaughtEvent->addActiveActor(mCatcherId);
    }
    f32 x5 = func_00115C54(&cameraTarget, &mPosition, (void*)data_00708D50);
    CameraEvent* caughtEvent = mCaughtEvent;
    v = caughtEvent->requestWithCamera(&cameraTarget, &sCameraParams[15], false);
    if (v != 0) v = 1;
    return v;
}

void NpcFollower::exitRideWind(s32 next)
{
    mRideWindWaitTimer.mDuration = 0xA;
    mRideWindWaitTimer.mRate = 0.1f;
    mRideWindWaitTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void NpcFollower::enterRideWind()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.1f;
    playAnim(7, -1);
    mStateTimer.mDuration = 5;
    mStateTimer.mRate = 0.2f;
    mStateTimer.mTime = 0;
}

void NpcFollower::onEventCalc(Event* event)
{
    s32 stageLocation[3];
    TalkActor::onEventCalc(event);
    if (mCaughtStep == cCaughtStep_Hit) {
        if (!startCaughtScene()) {
            mCaughtStep = cCaughtStep_None;
            goto L2C;
        }
        mCaughtStep = cCaughtStep_Scene;
        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(6);
    }
    if (mCaughtStep != cCaughtStep_SceneEnd) goto L2D;
    ((StageLocation*)stageLocation)->mCourse = cCourse_DungeonHagure;
    ((StageLocation*)stageLocation)->mEntrance = 0xF;
    ((StageLocation*)stageLocation)->mHasEntrance = true;
    ((StageLocation*)stageLocation)->mStage = 0;
    if (!sStageMgr->requestChange(((StageLocation*)stageLocation), cFaderKind_Wipe, false)) goto L2D;
    mCaughtEvent->requestEnd(sCameraParams[15].mEndFrames);
    mFollowsAfterTalk = false;
    mCaughtStep = cCaughtStep_LeaveStage;
L2C:;
    mCatcherId = 0;
L2D:;
    if (!mIsAreaTalkRequested) return;
    mIsAreaTalkRequested = false;
    requestTalk();
}

void NpcFollower::onRailEnd()
{
    s32 b28;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        while (actors != end) {
            ActorBase* actors2 = *actors;
            if (actors2) {
                actors2 = sead::DynamicCast<SwitchStepBase>(actors2);
                if (actors2) {
                    f32 x = mPosition.x - field<f32>(actors2, 0x3D0);
                    f32 x2 = mPosition.y - field<f32>(actors2, 0x3D4);
                    f32 x3 = mPosition.z - field<f32>(actors2, 0x3D8);
                    if (x * x + x2 * x2 + x3 * x3 < 2.25f) {
                        b28 = mId;
                        ((SwitchStepBase*)actors2)->setExtraPresserId(&b28);
                        actors2->mFlags |= 2;
                        mSwitchStepId = actors2->mId;
                        break;
                    }
                }
            }
            actors = &actors[1];
        }
    }
}

bool NpcFollower::onMoveContact(ContactInfo* contact)
{
    s32 v;
    f32 x;
    F3 q1;
    if ((u8)mStateMachine.mState != cState_Fall) {
        v = 0;
    } else {
        v = 1;
        if (contact->mNormal.y > 0.9f) return false;
    }
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 v2 = actor->getActorId();
        if (v2 == cActorId_MojBeltConveyor) {
            q1 = ((MojBeltConveyor*)actor)->getMove();
            f32 move3 = q1.v[0];
            f32 move4 = q1.v[1];
            f32 move5 = q1.v[2];
            mConveyorVelocity.x = move3;
            mConveyorVelocity.y = move4;
            mConveyorVelocity.z = move5;
            mIsOnSafeGround = false;
            if (v != 0) return false;
        }
        if (v2 != cActorId_MapFixed && v2 != cActorId_MapPartsFixed && v2 != cActorId_MapDungeon) mIsOnSafeGround = false;
        AreaChangeBase* areaChangeBase = sead::DynamicCast<AreaChangeBase>(actor);
        if (areaChangeBase || v2 == cActorId_AreaWarpHole || v2 == cActorId_AreaWarpTile) return false;
    }
    s32 v4 = onContact(contact);
    if (v4 != 0) {
        mContactNormal.setAdd(mContactNormal, contact->mNormal);
        if (touchesValley() || isInWater()) mIsOnSafeGround = false;
    }
    return v4;
}

void NpcFollower::onTalkJoin()
{
    NpcFollowerStateBase::onTalkJoin();
    mFollowsAfterTalk = true;
}

void NpcFollower::onSpeakStart()
{
    NpcFollowerStateBase::onSpeakStart();
    mFollowsAfterTalk = true;
}

void NpcFollower::executeDown()
{
    sead::Vector3f vector3;
    sead::Vector3f step;
    sead::Vector3f vector2;
    sead::Vector3f handPosition;
    sead::Quatf ownRotation;
    sead::Vector3f vector;
    sead::Quatf handRotation;
    f32 rate;
    f32 x;
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    s32 catcherId = mCatcherId;
    if (catcherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(catcherId);
        EnemyZazakku* enemyZazakku = sead::DynamicCast<EnemyZazakku>(actor);
        if (enemyZazakku) {
            s32 catchJoint = enemyZazakku->mCatchJoint;
            sead::Matrix34f* handMatrix = &enemyZazakku->mModel->mSkeletonState->mMatrices[catchJoint];
            f32 m = handMatrix->m[0][3];
            f32 m2 = handMatrix->m[1][3];
            s32 framesLeft = mStateTimer.mDuration - mStateTimer.mTime;
            if (framesLeft <= 1) framesLeft = 1;
            f32 m3 = handMatrix->m[2][3];
            handPosition.x = m;
            handPosition.y = m2;
            handPosition.z = m3;
            vector.setSub(handPosition, mPosition);
            vector2 = vector;
            vector3.setMul(vector2, 1.0f / (f32)framesLeft);
            step = vector3;
            mPosition.setAdd(mPosition, step);
            makeQuat(&ownRotation, 0, mAngle, 0);
            makeQuat(&handRotation, handMatrix);
            u32 duration = mStateTimer.mDuration;
            if ((s32)duration != 0) {
                u32 time2 = mStateTimer.mTime;
                if ((s32)time2 != 0) {
                    rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                    goto L6B;
                }
            }
            rate = 0.0f;
        L6B:;
            slerp(&mDownRotation, &ownRotation, &handRotation, rate);
            mModel->mTiltBackRate = 1.0f - rate;
        }
    }
    if (mCaughtStep == cCaughtStep_Scene && (s32)mStateMachine.mTimer > 0x78) mCaughtStep = cCaughtStep_SceneEnd;
}

void NpcFollower::executeFall()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    mKeepsSafePosition = true;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
        mModelScale = mFallScale;
    } else {
        u32 duration = mStateTimer.mDuration;
        u32 time = mStateTimer.mTime;
        u32 v = time;
        if (v < duration) time = (s32)time + 1;
        s32 framesLeft = duration - time;
        if (v < duration) mStateTimer.mTime = time;
        if (framesLeft <= 1) framesLeft = 1;
        vector2 = mFallScale;
        vector.setSub(vector2, mModelScale);
        vector3 = vector;
        vector5.setMul(vector3, 1.0f / (f32)framesLeft);
        vector4 = vector5;
        mModelScale.setAdd(mModelScale, vector4);
    }
    approach(&mAngle, 0, 0.05f);
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.update(0.015f, 0.125f)) {
        mPrevPosition = mSafePosition;
        mPosition = mSafePosition;
        playAnim(mWaitAnim, 0);
        ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(0);
    }
}

void NpcFollower::executeFear()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

NpcFollower::NpcFollower(ActorParam* param)
    : NpcFollowerStateBase(param, 0, 4, &sNpcFollowerModelInfo)
{
    sead::Vector3f vector;
    f32 b50;
    f32 b4c;
    s32 b44;
    mTurnTimer.mTime = 0;
    mTurnTimer.mDuration = 0;
    mTurnTimer.mRate = 1.0f;
    mAnimTimer.mTime = 0;
    mAnimTimer.mDuration = 0;
    mAnimTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mCatchUpTimer.mTime = 0;
    mCatchUpTimer.mDuration = 0;
    mCatchUpTimer.mRate = 1.0f;
    mEnemyTargetTimer.mTime = 0;
    mEnemyTargetTimer.mDuration = 0;
    mEnemyTargetTimer.mRate = 1.0f;
    mTalkWaitTimer.mTime = 0;
    mTalkWaitTimer.mDuration = 0;
    mTalkWaitTimer.mRate = 1.0f;
    mRideWindWaitTimer.mTime = 0;
    mRideWindWaitTimer.mDuration = 0;
    mRideWindWaitTimer.mRate = 1.0f;
    mSafePositionTimer.mTime = 0;
    mSafePositionTimer.mDuration = 0;
    mSafePositionTimer.mRate = 1.0f;
    mHitWaitTimer.mTime = 0;
    mHitWaitTimer.mDuration = 0;
    mHitWaitTimer.mRate = 1.0f;
    mPushTimer.mTime = 0;
    mPushTimer.mDuration = 0x96;
    mPushTimer.mRate = 1.0f;
    mPushWaitTimer.mTime = 0;
    mPushWaitTimer.mDuration = 0;
    mPushWaitTimer.mRate = 1.0f;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mFallScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    unkA24 = 0;
    mContactNormal = *&sead::Vector3f::zero;
    mConveyorVelocity = *&sead::Vector3f::zero;
    mStairPosition = *&sead::Vector3f::zero;
    mPlayerEventPosition = *&sead::Vector3f::zero;
    mFallScale = *&sead::Vector3f::ones;
    mModelScale = *&sead::Vector3f::ones;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mSafePosition.x = x;
    mSafePosition.y = y;
    mSafePosition.z = z;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mWarpPosition.x = x;
    mWarpPosition.y = y;
    mWarpPosition.z = z;
    mWatchStep = 0;
    mEventPosition.x = x;
    mEventPosition.y = y;
    mEventPosition.z = z;
    mWindVelocity.x = x2;
    mWindVelocity.y = y2;
    mWindVelocity.z = z2;
    unkAA4 = 0.0f;
    unkAA8 = 0.0f;
    mColliderHeight = 0.0f;
    f32 x3 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    mPushOffset.z = sead::Vector3f::zero.z;
    mPushOffset.x = x3;
    mPushOffset.y = y3;
    mFollowSpeed = 0.0f;
    mFollowSpeedMax = 0.04f;
    unkAC4 = 0.0f;
    mHit = new HitInfo();
    mSwitchStepId = 0;
    mCatcherId = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069F060);
    field<s32>(this, 0xBA4) = (s32)data_006F4530;
    mHitDelegate.mOwner = this;
    copy<2>((void*)mMoveDelegate.mFunction, (void*)data_0069F068);
    field<s32>(this, 0xBB4) = (s32)data_006F4530;
    mMoveDelegate.mOwner = this;
    copy<2>((void*)mAreaChangeDelegate.mFunction, (void*)data_0069F070);
    mAreaChangeDelegate.mOwner = this;
    void* p2 = operator new(0x11C);
    void* p3 = p2;
    if (p3) {
        new (p3) CameraFocusEvent("NPC\210\370\202\253\230\101\202\352\202\255\202\361\202\263\202\347\202\355\202\352" /* NPC引き連れくんさらわれ */, mId, 0, true);
        p2 = p3;
    }
    mCaughtEvent = (CameraEvent*)p2;
    mCaughtStep = cCaughtStep_None;
    mIsFollowing = false;
    mReturnsToStart = false;
    mFollowsAfterTalk = false;
    mIsOnSafeGround = true;
    mIsNearWarp = false;
    mNeedsRegistration = false;
    mIsAreaTalkRequested = false;
    mCanWalkAhead = false;
    mContactDelegate = &mMoveDelegate;
    initAnim(0xB, 0, "NPC\210\370\202\253\230\101\202\352\202\255\202\361" /* NPC引き連れくん */, &sNpcFollowerAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFollower::enterWait, &NpcFollower::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFollower::enterWalk, &NpcFollower::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFollower::enterEvent, &NpcFollower::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFollower::enterEventEnd, &NpcFollower::executeEventEnd, &NpcFollower::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFollower::enterHide, &NpcFollower::executeHide, &NpcFollower::exitHide);
    mStateMachine.registerState(cState_Follow, "cState_Follow", &NpcFollower::enterFollow, &NpcFollower::executeFollow, &NpcFollower::exitFollow);
    mStateMachine.registerState(cState_Down, "cState_Down", &NpcFollower::enterDown, &NpcFollower::executeDown, NULL);
    mStateMachine.registerState(cState_Fear, "cState_Fear", &NpcFollower::enterFear, &NpcFollower::executeFear, NULL);
    mStateMachine.registerState(cState_RideWind, "cState_RideWind", &NpcFollower::enterRideWind, &NpcFollower::executeRideWind, &NpcFollower::exitRideWind);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &NpcFollower::enterFall, &NpcFollower::executeFall, &NpcFollower::exitFall);
    mStateMachine.registerState(cState_Watch, "cState_Watch", &NpcFollower::enterWatch, &NpcFollower::executeWatch, &NpcFollower::exitWatch);
    mStateMachine.registerState(cState_Release, "cState_Release", &NpcFollower::enterRelease, &NpcFollower::executeRelease, NULL);
    mStateMachine.registerState(cState_StairIn, "cState_StairIn", &NpcFollower::enterStairIn, &NpcFollower::executeStairIn, NULL);
    if (mFlagNums[1] == 0 || !isFlagOn(1)) {
        changeState(0, 0);
    } else {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        f32 x20 = playerPosition->x;
        f32 y4 = playerPosition->y;
        f32 z3 = playerPosition->z;
        sinCos(&b50, &b4c, *sPlayerMgr2->mPlayerAngle);
        if (!sPlayerMgr2->isPlayerState(0x65) && !sPlayerMgr2->isPlayerState(0x66)) {
            f32 x25 = x20 - b50;
            f32 x26 = z3 - b4c;
            mPrevPosition.x = x25;
            mPrevPosition.y = y4;
            mPrevPosition.z = x26;
            mPosition.x = x25;
            mPosition.y = y4;
            mPosition.z = x26;
            mStairPosition.x = x25;
            mStairPosition.y = y4;
            mStairPosition.z = x26;
            changeState(5, 0);
        } else {
            f32 x31 = b50;
            f32 x32 = b4c;
            f32 x33 = x20 - x31 * 4.0f;
            f32 x34 = z3 - x32 * 4.0f;
            mPrevPosition.x = x33;
            mPrevPosition.y = y4;
            mPrevPosition.z = x34;
            mPosition.x = x33;
            mPosition.y = y4;
            mPosition.z = x34;
            sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
            f32 x35 = playerPosition2->x;
            f32 y5 = playerPosition2->y;
            mStairPosition.z = playerPosition2->z;
            mStairPosition.x = x35;
            mStairPosition.y = y5;
            mStairPosition.x -= x31;
            mStairPosition.z -= x32;
            changeState(0xC, 0);
        }
        s32 mainSlotIndex = sLightMgr->getMainSlotIndex();
        mModel->setLightSet((u16)mainSlotIndex, false, false);
    }
    setParam(&sNpcFollowerParam);
    mRunSpeed = 0.06f;
    updateModel();
    HitAttr* hitAttr = mHitAttr;
    CollisionShape* collisionShape = createShape(0);
    mColliderHeight = getShapeHalfSize(0, 1);
    b44 = mId;
    initCollider(&mPushCollider, collisionShape, hitAttr, &b44, -1, NULL, (u32)-1 >> 16);
    mPushCollider.mRoom = -1;
    mPushCollider.mIsEnabled = true;
    mInteractCollider.mRoom = -1;
    removeInteractCollider();
    registerInteractCollider();
    disableBody();
    registerEventReceiver();
    CollisionShape* shape = mPushCollider.mShape;
    if (shape) {
        f32 x51 = mPosition.x;
        f32 y6 = mPosition.y;
        vector.z = mPosition.z;
        vector.x = x51;
        vector.y = y6;
        vector.y = y6 + mColliderHeight;
        vector.setAdd(vector, mPushOffset);
        shape->mPosition = vector;
        shape->update();
    }
}

NpcFollower::~NpcFollower()
{
    if (mIsFollowing) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        while (actors != end) {
            ActorBase* actors2 = *actors;
            if (actors2) {
                ActorBase* actorBase = (ActorBase*)actors2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)AreaChangeBase::getRuntimeTypeInfoStatic());
                if (actorBase) actorBase = actors2;
                if (actorBase) {
                    field<s32>(actorBase, 0x41C) = 0;
                } else {
                    s32 actorId = ((Actor*)actors2)->getActorId();
                    if (actorId == cActorId_AreaWarpTile || actorId == cActorId_AreaWarpHole) field<s32>(actors2, 0x40C) = 0;
                }
            }
            actors = &actors[1];
        }
    }
    if (sPlayerMgr->isGameOverRunning() && mFlagNums[1] != 0) setFlag(1, false);
}

bool EnemyZazakku::catchNpc(s32* npcId)
{
    s8 state = mStateMachine.mState;
    if (state == 7 || state == 8 || state == 9 || state == 0xA) return false;
    mTargetNpcId = *npcId;
    mStateMachine.change(cState_CatchNpc);
    return true;
}

void FallMotion::start(u8 frames)
{
    f32 x;
    if (mActor && mHasSound && mHasFallSound) mActor->playSE(sead::SafeString("SE_OBJ_FALL"), NULL);
    mFramesLeft = frames;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    mVelocity->y = 0.0f;
}

bool FallMotion::update(f32 gravity, f32 maxSpeed)
{
    s32 framesLeft = mFramesLeft;
    if (framesLeft == 0) return true;
    if (framesLeft <= 1) framesLeft = 1;
    sead::Vector3f* scale = mScale;
    f32 x = scale->x;
    f32 x2 = x + (0.1f - x) * (1.0f / (f32)framesLeft);
    scale->x = x2;
    mScale->z = x2;
    mScale->y = x2;
    sead::Vector3f* velocity = mVelocity;
    f32 x3 = velocity->y - gravity;
    if (x3 < -maxSpeed) x3 = -maxSpeed;
    velocity->y = x3;
    sead::Vector3f* velocity2 = mVelocity;
    velocity2->x *= 0.5f;
    sead::Vector3f* velocity3 = mVelocity;
    velocity3->z *= 0.5f;
    s32 v = (u8)(mFramesLeft - 1);
    mFramesLeft = v;
    if (v == 0 && mPlaysValley) {
        Actor* actor = mActor;
        ((EventPlayerHost&)*actor).playValley();
    }
    return false;
}

void SwitchStepBase::setExtraPresserId(s32* id)
{
    mExtraPresserId = *id;
}

bool GroundCheck::onContact(ContactInfo* contact)
{
    f32 y = contact->mPosition.y;
    if (mGroundHeight < y) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 v = actor->getActorId();
            s32 v3 = isGroundContact(&contact->mAttribute, &contact->mNormal, false);
            mAttribute = contact->mAttribute;
            mHeight = y;
            if (v3 != 0) {
                mGroundHeight = y;
                u16 attribute = contact->mAttribute;
                mIsValley = (lsl(1, attribute & 0x1F) & 0xC00) == 0 && (s32)((u32)(attribute & 0x7E0) >> 5) != 16 ? 0 : 1;
                if (v == cActorId_MojBeltConveyor) mIsObject = true;
                if (v != cActorId_MapFixed && v != cActorId_MapPartsFixed && v != cActorId_MapDungeon) mIsObject = true;
            }
        }
    }
    u16 attribute2 = contact->mAttribute;
    if ((lsl(1, attribute2 & 0x1F) & 0xC00) != 0 || (s32)((u32)(attribute2 & 0x7E0) >> 5) == 16) mTouchesValley = true;
    return true;
}

void NpcBase::lookAt(sead::Vector3f* position)
{
    sead::Vector3f vector;
    f32 x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    vector.x = mPosition.x;
    vector.y = y;
    vector.z = z;
    vector.y = y + mHeadHeight;
    mLookDirection.setSub(*position, vector);
    mUsesLookDirection = true;
}

void NpcBase::disableBody()
{
    CollisionBody* body = mBody;
    if (body) body->mIsEnabled = false;
}

s32 NpcFollower::getAction(ActionInfo* info)
{
    s32 v3;
    if (mFlagNums[0] != 0 && !isFlagOn(0)) return NpcBase::getAction(info);
    if (!isLineBlocked(&mPosition, Actor::getPlayerPosition())) {
        s8 state = mStateMachine.mState;
        if (state == 0 || state == 0xB || state == 7) {
            v3 = 0x16;
            return v3;
        }
        if (state == 5) {
            v3 = 0x17;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool NpcFollower::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcFollower::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcFollower::executeWait()
{
    updateWait(true);
}
