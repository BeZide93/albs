#include "Actor/Player/PlayerStateTalkParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Actor/Player/RailWalkAnim.hpp"
#include "Actor/RailWalker.hpp"
#include "Actor/S_00725B50.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Field/Course.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Field/RailWalkResult.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Returns 0 on the way, 1 near the point, 2 at the point, 3 near the last point, 4 at the end of the rail.
RailWalkResult RailWalker::walk(sead::Vector3f* position, s32* angle, u8* point, f32 speed, Rail* rail)
{
    s32 b80[21];
    u8* currentPoint = point;
    s32 result = 0;
    f32 step = speed;
    Rail* rail2 = rail;
    if (!rail2) rail2 = mRail;
    if (!currentPoint) currentPoint = &mPoint;
    b80[0] = (s32)rail2;
    skipUnseen(position, angle, (s8)*currentPoint, (Rail*)b80[0]);
    RailPoint** p2 = rail2->mPoints.ptrs();
    s32 pointIndex = (s8)*currentPoint;
    if (p2 && (u32)rail2->mPoints.mPtrNum > (u32)pointIndex) {
        RailPoint* targetPoint = p2[pointIndex];
        if (targetPoint) {
            copy<3>(&b80[4], &targetPoint->mPosition);
            (f32&)b80[13] = 0.0f;
            (f32&)b80[14] = 0.0f;
            (f32&)b80[15] = 0.0f;
            ((sead::Vector3f*)&b80[13])->setSub(*(sead::Vector3f*)&b80[4], *position);
            s32 targetAngle = angleOf(*(sead::Vector3f*)&b80[13]);
            chaseRate(&mAngle, targetAngle, mMinTurn, mMaxTurn, 0.5f);
            if (angle) chaseRate(angle, mAngle, 0x5B05B05 >> 2, 0x5B05B05, 0.5f);
            u8 slowsInTurns = mSlowsInTurns;
            if (step < 0.015f) step = 0.015f;
            if (slowsInTurns != 0) {
                b80[0] = *angle - mAngle;
                f32 turnFactor = 1.0f - (f32)(u32)absAngle((s32*)b80) * 4.656613e-10f;
                step = step * turnFactor * turnFactor;
            }
            f32 offsetX = position->x - flt(b80[4]);
            f32 offsetZ = position->z - flt(b80[6]);
            if (offsetX * offsetX + offsetZ * offsetZ >= 4.0f) {
                ((sead::Vector3f*)&b80[17])->setSub(*position, *(sead::Vector3f*)&b80[4]);
                copy<3>(&b80[7], &b80[17]);
                b80[3] = angleOf(*(sead::Vector3f*)&b80[7]);
                ((sead::Vector3f*)&b80[7])->setSub(mPrevPointPosition, *(sead::Vector3f*)&b80[4]);
                s32 prevAngle = angleOf(*(sead::Vector3f*)&b80[7]);
                b80[20] = b80[3] - prevAngle;
                s32 angleDiff = absAngle(&b80[20]);
                if ((u32)angleDiff <= 0x40000000) {
                    s32 angle2 = mAngle;
                    f32* sinCos = &sSinCosTable[((u32)angle2 >> 0x18) * 4];
                    position->x = position->x + (*sinCos + sinCos[1] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * step;
                    s32 angle3 = mAngle;
                    f32* sinCos2 = &sSinCosTable[((u32)angle3 >> 0x18) * 4];
                    position->z = position->z + (sinCos2[2] + sinCos2[3] * ((f32)(u32)(angle3 & 0xFFFFFF) * 5.9604645e-8f)) * step;
                    return (RailWalkResult)result;
                }
            }
            s32 goesBack = 0;
            if (mIsOneWay == 0) {
                if (mIsGoingBack == 0) goto LA5;
            } else if (mIsReversed == 0) {
                goto LA5;
            }
            goesBack = 1;
            if (targetPoint->mIsFirst && !rail2->mIsClosed) goto LA8;
            goto LAA;
        LA5:;
            if (targetPoint->mIsLast) goto LA8;
        LAA:;
            result = 1;
            goto LAB;
        LA8:;
            result = 3;
        LAB:;
            b80[5] = bits(position->y);
            ((sead::Vector3f*)&b80[7])->setSub(*(sead::Vector3f*)&b80[4], *position);
            f32 deltaX = flt(b80[7]);
            f32 deltaY = flt(b80[8]);
            f32 deltaZ = flt(b80[9]);
            f32 distance = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
            if (!(distance <= step)) {
                f32 inverseDistance = 1.0f / distance;
                (f32&)b80[7] = deltaX * inverseDistance;
                (f32&)b80[8] = deltaY * inverseDistance;
                (f32&)b80[9] = deltaZ * inverseDistance;
                position->setMulAdd(step, *(sead::Vector3f*)&b80[7], *position);
            } else {
                s32 pointStep = 1;
                f32 pointX = flt(b80[4]);
                f32 pointY = flt(b80[5]);
                f32 pointZ = flt(b80[6]);
                position->x = pointX;
                position->y = pointY;
                position->z = pointZ;
                mPrevPointPosition.x = pointX;
                mPrevPointPosition.y = position->y;
                mPrevPointPosition.z = position->z;
                mPrevPoint = *currentPoint;
                if (mSkipsRandomly != 0) pointStep = (s32)sPadMgr->mRandom.getU32(3) + 1;
                s32 oldPoint = (s8)*currentPoint;
                s32 ptrNum = rail2->mPoints.mPtrNum;
                s32 v16 = goesBack;
                if (v16 != 0) pointStep = -pointStep;
                s32 nextPoint = oldPoint + pointStep;
                s32 endPoint = ptrNum - 1;
                if (v16 == 0) {
                    if (nextPoint <= endPoint) goto L116;
                } else if (nextPoint >= 0) {
                    goto L116;
                }
                result = 4;
                if (!rail2->mIsClosed) {
                    if (mIsOneWay == 0) {
                        if (mIsGoingBack == 0) {
                            mIsGoingBack = 1;
                        } else {
                            mIsGoingBack = 0;
                        }
                        s32 returnPoint = (s8)(goesBack != 0 ? oldPoint + 1 : oldPoint - 1);
                        *currentPoint = returnPoint;
                        if (returnPoint < 0) {
                            *currentPoint = 0;
                            goto L118;
                        }
                        if (endPoint < returnPoint) goto L104;
                        endPoint = returnPoint;
                        goto L104;
                    }
                    if (goesBack == 0) goto L104;
                } else if (goesBack != 0) {
                    goto L104;
                }
                endPoint = 0;
            L104:;
                *currentPoint = endPoint;
                goto L118;
            L116:;
                result = 2;
                *currentPoint = nextPoint;
            L118:;
                s32 newPoint = (s8)*currentPoint;
                s32 skipsRandomly = (s8)mSkipsRandomly;
                f32 speed2 = mSpeed;
                if (rail2) {
                    RailPoint** p6 = rail2->mPoints.ptrs();
                    RailPoint* nextRailPoint = p6 && (u32)rail2->mPoints.mPtrNum > (u32)newPoint ? p6[newPoint] : NULL;
                    s32 lowestTurn = skipsRandomly != 0 ? 0x16C16C1 : 0x38E38E3;
                    f32 nextOffsetX = position->x - nextRailPoint->mPosition.x;
                    f32 nextOffsetZ = position->z - nextRailPoint->mPosition.z;
                    s32 walkFrames = toInt(__builtin_sqrtf(nextOffsetX * nextOffsetX + nextOffsetZ * nextOffsetZ) * 0.9f / speed2);
                    if (walkFrames <= 0) {
                        mMaxTurn = 0x238E38E3;
                    } else {
                        mMaxTurn = (u32)(s32)(s32)0x80000000 / (u32)walkFrames;
                        if ((s32)((u32)(s32)(s32)0x80000000 / (u32)walkFrames) < lowestTurn) mMaxTurn = lowestTurn;
                    }
                    mMinTurn = 0xB60B60;
                }
            }
        }
    }
    return (RailWalkResult)result;
}

void RailWalker::skipUnseen(sead::Vector3f* position, s32* angle, s32 point, Rail* rail)
{
    sead::Vector3f temp3;
    sead::Vector3f temp2;
    sead::Vector3f nextPosition;
    sead::Vector3f sum;
    sead::Vector3f direction;
    sead::Vector3f prevPosition;
    sead::Vector3f middle;
    sead::Vector3f temp;
    if (mIsOneWay != 0 && mSkipsUnseen) {
        s32 prevPoint = (s8)mPrevPoint;
        if (prevPoint != point) {
            WorldRenderer* sWorldRenderer2 = sWorldRenderer;
            if (sWorldRenderer2) {
                RailPoint** p = rail->mPoints.ptrs();
                RailPoint* railPoint = p && (u32)rail->mPoints.mPtrNum > (u32)point ? p[point] : NULL;
                RailPoint* prevRailPoint = p && (u32)rail->mPoints.mPtrNum > (u32)prevPoint ? p[prevPoint] : NULL;
                if (railPoint && prevRailPoint) {
                    nextPosition = railPoint->mPosition;
                    f32 x = prevRailPoint->mPosition.x;
                    f32 y = prevRailPoint->mPosition.y;
                    prevPosition.z = prevRailPoint->mPosition.z;
                    prevPosition.x = x;
                    prevPosition.y = y;
                    temp.setAdd(prevPosition, nextPosition);
                    sum = temp;
                    temp2.setMul(sum, 0.5f);
                    middle = temp2;
                    s32 isNextHidden = isSphereInView(sWorldRenderer2, &nextPosition, 1.5f) ^ 1;
                    s32 isPrevHidden = isSphereInView(sWorldRenderer2, &prevPosition, 1.5f) ^ 1;
                    s32 isMiddleHidden = isSphereInView(sWorldRenderer2, &middle, 1.5f) ^ 1;
                    s32 isWalkerHidden = isSphereInView(sWorldRenderer2, position, 1.5f) ^ 1;
                    if ((isNextHidden & isPrevHidden & isMiddleHidden & isWalkerHidden) != 0 || (isWalkerHidden & (isNextHidden & ~isPrevHidden)) != 0) {
                        *position = nextPosition;
                        temp3.setSub(nextPosition, *position);
                        direction = temp3;
                        *angle = angleOf(direction);
                    }
                }
            }
        }
    }
}

bool RailWalker::getStartPosition(sead::Vector3f* outPosition)
{
    Rail* rail = mRail;
    if (rail && (s8)mPoint >= 0) {
        RailPoint** p = rail->mPoints.ptrs();
        if (p && rail->mPoints.mPtrNum != 0) {
            RailPoint* firstPoint = *p;
            if (firstPoint) {
                f32 x = firstPoint->mPosition.x;
                f32 y = firstPoint->mPosition.y;
                outPosition->z = firstPoint->mPosition.z;
                outPosition->x = x;
                outPosition->y = y;
                return true;
            }
        }
    }
    return false;
}

// The last argument is mSkipsUnseen.
void RailWalker::start(Actor* actor, s32 rail, u8 isReversed, f32 speed, bool a4)
{
    void* ptrs;
    if (!actor) return;
    s32 angle = actor->mAngle;
    mIsOneWay = 1;
    mIsReversed = isReversed;
    mSkipsRandomly = 0;
    mSkipsUnseen = a4;
    mSpeed = speed;
    mAngle = angle;
    mMaxTurn = 0x40000000;
    mMinTurn = 0x38E38E3;
    mPrevPointPosition = actor->mPosition;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        sMapMgr2->getRails();
        if ((sMapMgr2->hasRails() ^ 1) == 0) {
            sead::PtrArrayImpl* rails2 = sMapMgr2->getRails();
            if ((u32)rails2->mPtrNum > (u32)rail) {
                ptrs = rails2->mPtrs[rail];
                goto L2B;
            }
        }
        ptrs = NULL;
    L2B:;
        u8 isOneWay = mIsOneWay;
        mRail = (Rail*)ptrs;
        mPoint = 0;
        if (isOneWay != 0) {
            s32 isReversed2 = mIsReversed;
            if (isReversed2 != 0) isReversed2 = mRail->mPoints.mPtrNum - 1;
            mPoint = isReversed2;
        }
        mPrevPoint = mPoint;
    }
}

// Some animations come with a face.
void PlayerStateTalk::playAnim(PlayerAnimId anim)
{
    s32 blendFrames = 6;
    PlayerModel* model = mModel;
    if (model->mUpperAnim.mAnim == cPlayerAnim_KnockDownGuri) blendFrames = 0;
    model->mUpperAnim.play(anim, true, true, blendFrames);
    model->mLowerAnim.play(anim, true, true, blendFrames);
    if (anim != cPlayerAnim_BedWakeWait) {
        if (anim <= cPlayerAnim_BedWakeWait) {
            if (anim == cPlayerAnim_BedStandUp) {
                mModel->setFace(0);
                return;
            }
            if (anim > cPlayerAnim_BedStandUp) {
                if (anim != cPlayerAnim_BedSurprise) {
                    if (anim != cPlayerAnim_BedWake) return;
                    goto L25;
                }
            } else if (anim != cPlayerAnim_LookAround) {
                if (anim != cPlayerAnim_BedSleep) return;
                mModel->setFace(7);
                return;
            }
            mModel->setFace(1);
            return;
        }
        if (anim == cPlayerAnim_Surprise || anim == cPlayerAnim_KnockDownGuri) {
            mModel->setFace(2);
            return;
        }
        if (anim == cPlayerAnim_Smile || anim == cPlayerAnim_SmileWait) {
            mModel->setFace(9);
            return;
        }
        return;
    }
L25:;
    mModel->setFace(8);
}

void PlayerStateTalk::enter(PlayerStateChange* change)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s16 anim;
    s16 prevState;
    s16 prevState2;
    f32 arg;
    s32 dropsCarried;
    f32 x;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->z = 0.0f;
    mLookFrames = 0;
    bool v = sMapMgr->isFlagOn(0x8A, 3);
    if (v && !sMapMgr->isFlagOn(0x8B, 3)) {
        dropsCarried = 0;
    } else {
        dropsCarried = 1;
    }
    s32 prevGroup = change->mState - 0x91;
    switch (prevGroup) {
    case 0: case 1: case 2: case 3: case 4:
        prevGroup = change->mPrevGroup;
        if (prevGroup != 0x15) {
            mIsAfterGetDemo = prevGroup == 0x13 ? 1 : 0;
            mTargetId = change->mArg[0];
            PlayerStateMgr* stateMgr = mStateMgr;
            bool isHeldItemLowered = stateMgr->mIsHeldItemLowered;
            stateMgr->mIsHeldItemLowered = false;
            mPutsItemAway = isHeldItemLowered ^ 1;
            Actor* actor = sActorMgr->mTable.findById(mTargetId);
            prevGroup = (s32)data_00726A60;
            if ((prevGroup & 1) == 0) {
                prevGroup = __cxa_guard_acquire((s32*)&data_00726A60);
                if (prevGroup != 0) {
                    data_00726A64 = (S_00725B50*)data_006F5D5C;
                    prevGroup = (s32)&data_00726A60;
                }
            }
            if (actor) {
                prevGroup = actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726A64);
                if (prevGroup != 0) goto L55;
            }
            actor = NULL;
        L55:;
            if (actor) {
                prevGroup = (u32)(degToAngle(22.5f) + getAngleTo(mPosition, &actor->mPosition, *mAngle)) >> 0x1D << 0x1D;
                mTargetAngle = prevGroup;
            }
        }
        if (dropsCarried == 0) return;
        break;
    case 5:
        anim = field<s16>(change, 0x10);
        mAnim = (PlayerAnimId)anim;
        mNextAnim = (PlayerAnimId)field<u16>(change, 0x12);
        mIsFirstAnim = true;
        playAnim((PlayerAnimId)anim);
        prevState = change->mPrevState;
        if (prevState != 0x96) {
            mReturnState = prevState;
        } else {
            mReturnState = -1;
        }
        prevGroup = (s32)mStateMgr;
        field<u8>(prevGroup, 0xCC) = 0;
        if (dropsCarried == 0) return;
        break;
    case 6:
        mSpeed = 0.0f;
        mModel->setLookAt(false, (sead::Vector3f*)&sead::Vector3f::zero, 0.1f, 0.5f);
        vector.x = 0.0f;
        mRailWalker->start(mPlayer, field<u8>(change, 0x14), field<s8>(change, 0x15), 0.1f, bits(vector.x));
        if (sStageMgr->mLocation.mCourse == cCourse_DungeonHagure) {
            mPlayer->mIsCollisionOff = true;
            mFollowsRailHeight = true;
            mRailWalker->getStartPosition(&vector);
            mRailHeight = vector.y;
        }
        prevState2 = change->mPrevState;
        if (prevState2 != 0x97) {
            if (change->mPrevGroup == 0x15) {
                mReturnState = prevState2;
            } else if (prevState2 != 0x58) {
                mReturnState = 0;
            } else {
                mReturnState = 0x91;
                mTargetId = change->mArg[0];
                mPutsItemAway = true;
            }
        }
        if ((u16)change->mPrevState == 0x96 && (mAnim == cPlayerAnim_Dash || mNextAnim == cPlayerAnim_Dash)) mRailWalkAnim = cRailWalkAnim_Dash;
        prevGroup = (s32)mStateMgr;
        if (field<u8>(prevGroup, 0xCC) != 0) {
            mRailWalkAnim = cRailWalkAnim_Dash;
            field<u8>(prevGroup, 0xCC) = 0;
        }
        arg = flt(change->mArg[4]);
        if (arg > 0.0f) {
            prevGroup = 2;
            mGivenSpeed = arg;
            mRailWalkAnim = (RailWalkAnim)prevGroup;
        }
        mAnim = (PlayerAnimId)-1;
        mNextAnim = (PlayerAnimId)-1;
        mRailAnimStep = -1;
        if (dropsCarried == 0) return;
        break;
    default:
        return;
    }
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    mPlayer->throwCarried(&vector2, 1);
}

void func_002DD8F4()
{

}

// Without a partner in the talk the head goes back, unless something else asked the player to look at it.
void PlayerStateTalk::updateLookAt()
{
    sead::Vector3f lookAt;
    sead::Vector3f direction;
    s32 targetAngle;
    s32 hasLookAt;
    f32 x;
    PlayerTalker* talker = mPlayer->mTalker;
    Talker* talkTarget = talker->mTalkTarget;
    if (!talkTarget || talkTarget == talker || !talkTarget->getActor()) {
        hasLookAt = mPlayer->mHasLookAt;
        if (hasLookAt == 0) {
            lookAt.x = 0.0f;
            lookAt.y = 0.0f;
            lookAt.z = 0.0f;
            mModel->setLookAt(false, &lookAt, 0.1f, 0.5f);
        }
    } else {
        Talker* talkTarget2 = talker->mTalkTarget;
        if (talkTarget2 && talkTarget2 != talker && talkTarget2->getActor()) talkTarget2->getPosition(&lookAt);
        direction.setSub(lookAt, *mPosition);
        f32 directionX = direction.x;
        f32 directionZ = direction.z;
        if (talker->mTurnsBody) {
            if (directionZ == 0.0f && directionX == 0.0f) {
                targetAngle = 0;
            } else if (!(directionZ >= 0.0f)) {
                if (!(directionX >= 0.0f)) {
                    if (!(directionZ <= directionX)) {
                        targetAngle = (s32)(s32)0xC0000000 - atanTable(directionZ / directionX);
                    } else {
                        targetAngle = atanTable(directionX / directionZ) + (s32)(s32)0x80000000;
                    }
                } else if (!(-directionZ >= directionX)) {
                    targetAngle = atanTable(-directionZ / directionX) + 0x40000000;
                } else {
                    targetAngle = (s32)(s32)0x80000000 - atanTable(directionX / -directionZ);
                }
            } else if (!(directionX >= 0.0f)) {
                if (!(directionZ >= -directionX)) {
                    targetAngle = atanTable(directionZ / -directionX) + (s32)(s32)0xC0000000;
                } else {
                    targetAngle = -atanTable(-directionX / directionZ);
                }
            } else if (!(directionZ >= directionX)) {
                targetAngle = 0x40000000 - atanTable(directionZ / directionX);
            } else {
                targetAngle = atanTable(directionX / directionZ);
            }
            mTargetAngle = targetAngle;
        }
        f32 lookAtX = lookAt.x;
        s32 isSameTarget = mLookPosition.x == lookAtX && mLookPosition.y == lookAt.y && mLookPosition.z == lookAt.z ? 1 : 0;
        if ((isSameTarget ^ 1) != 0) mLookFrames = 0;
        mLookPosition.x = lookAtX;
        mLookPosition.y = lookAt.y;
        mLookPosition.z = lookAt.z;
        mModel->setLookAt(true, &lookAt, 0.1f, 0.5f);
        hasLookAt = mLookFrames + 1;
        mLookFrames = hasLookAt;
    }
}

void PlayerStateTalk::endTalk()
{
    mIsTalkEnded = true;
}

void PlayerStateTalk::updateIdle()
{
    PlayerStateMgr* stateMgr;
    if (mPutsItemAway) {
        mStateMgr->mCanPlayIdleAnim = false;
        PlayerModel* model = mModel;
        if (model->mUpperAnim.mAnim == cPlayerAnim_Sheathe) {
            if (!model->mUpperAnim.isFinished()) {
                if (mModel->mUpperAnim.getFrame() >= 0.0f) mStateMgr->mHeldItem = -1;
                return;
            }
            mStateMgr->mCanPlayIdleAnim = true;
            stateMgr = mStateMgr;
            model = mModel;
        } else {
            stateMgr = mStateMgr;
            s8 heldItem = stateMgr->mHeldItem;
            if (heldItem == 0) {
                model->mUpperAnim.play(cPlayerAnim_Sheathe, true, true, 6);
                model->mLowerAnim.play(cPlayerAnim_Sheathe, true, true, 6);
                sSoundMgr->playSheatheSE();
                return;
            }
            if (heldItem != -1) {
                stateMgr->mHeldItem = -1;
                stateMgr = mStateMgr;
                model = mModel;
            }
        }
        PlayerAnimId idleAnim_ = stateMgr->getIdleAnim();
        model->mUpperAnim.play(idleAnim_, true, true, 6);
        model->mLowerAnim.play(idleAnim_, true, true, 6);
    }
}

void PlayerStateTalk::playRailAnim(f32 speed)
{
    if (speed != 0.0f) {
        RailWalkAnim railWalkAnim = mRailWalkAnim;
        if (railWalkAnim == cRailWalkAnim_Dash) {
            PlayerModel* model = mModel;
            model->mUpperAnim.play(cPlayerAnim_Dash, true, true, 6);
            model->mLowerAnim.play(cPlayerAnim_Dash, true, true, 6);
            f32 dashAnimSpeed = mSpeed * 16.0f * 2.1f;
            if (dashAnimSpeed < 1.0f) dashAnimSpeed = 1.0f;
            mModel->mUpperAnim.setSpeed(dashAnimSpeed);
            mModel->mLowerAnim.setSpeed(dashAnimSpeed);
            playFootstep(0xA, 1.0f);
        } else if (railWalkAnim == cRailWalkAnim_Walk) {
            PlayerModel* model2 = mModel;
            model2->mUpperAnim.play(cPlayerAnim_Walk, true, true, 6);
            model2->mLowerAnim.play(cPlayerAnim_Walk, true, true, 6);
            f32 walkAnimSpeed = mSpeed * 16.0f * 2.6999998f;
            if (walkAnimSpeed < 1.0f) walkAnimSpeed = 1.0f;
            mModel->mUpperAnim.setSpeed(walkAnimSpeed);
            mModel->mLowerAnim.setSpeed(walkAnimSpeed);
            playFootstep(7, 1.0f);
        } else {
            playMoveAnim(false, cPlayerAnim_Walk, mSpeed);
        }
    } else {
        PlayerModel* model3 = mModel;
        model3->mUpperAnim.play(cPlayerAnim_Wait, true, true, 6);
        model3->mLowerAnim.play(cPlayerAnim_Wait, true, true, 6);
    }
    if (*mCarriedId != 0) mModel->mUpperAnim.play(cPlayerAnim_GrabWait, true, true, 6);
}

void PlayerStateTalk::startRailAnims(PlayerAnimId anim, PlayerAnimId nextAnim)
{
    mAnim = anim;
    mRailAnimStep = 0;
    mNextAnim = nextAnim;
}

void PlayerStateTalk::execute(PlayerStateId state, bool isInEvent)
{
    ActionInfo info;
    Actor* actor2;
    InteractActor* interactActor2;
    f32 x;
    PlayerModel* model;
    Actor* actor3;
    InteractActor* interactActor3;
    Actor* actor4;
    InteractActor* interactActor4;
    Actor* actor5;
    InteractActor* interactActor5;
    s32 nextState;
    sead::Vector3f* velocity;
    PlayerAnim* playerAnim;
    PlayerAnimId nextAnim;
    s32 returnState;
    RailWalkResult walkResult;
    s32 railAnimStep;
    f32 givenSpeed;
    s32 targetId;
    RailWalkAnim railWalkAnim;
    RailWalkAnim railWalkAnim2;
    Actor* actor;
    InteractActor* interactActor;
    switch (state - 0x91) {
    case 0:
        updateIdle();
        model = mModel;
        if (model->mUpperAnim.mAnim == cPlayerAnim_SwimWait) model->mUpperAnim.setSpeed(0.6f);
        approach(mAngle, mTargetAngle, 0.1f);
        updateLookAt();
        if (mIsTalkEnded) {
            mModel->setLookAt(false, (sead::Vector3f*)&sead::Vector3f::zero, 0.1f, 0.5f);
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        targetId = mTargetId;
        if (targetId == 0 || mIsAfterGetDemo || mStateMgr->mStateTimer != 0xA) return;
        actor = sActorMgr->mTable.findById(targetId);
        interactActor = sead::DynamicCast<InteractActor>(actor);
        if (!interactActor) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        if (interactActor->startAction(&info) == 0) {
            if (mInput->mStickPower > 0.0f) goto L1A0;
            goto L1A2;
        }
        break;
    case 1:
        updateIdle();
        approach(mAngle, mTargetAngle, 0.1f);
        updateLookAt();
        if (mIsTalkEnded) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        if (mStateMgr->mStateTimer != 0xA) return;
        actor2 = sActorMgr->mTable.findById(mTargetId);
        interactActor2 = sead::DynamicCast<InteractActor>(actor2);
        if (!interactActor2) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        if (interactActor2->startAction(&info) == 0) {
            if (mInput->mStickPower > 0.0f) goto L1A0;
            goto L1A2;
        }
        break;
    case 2:
        updateIdle();
        approach(mAngle, mTargetAngle, 0.1f);
        updateLookAt();
        if (mIsTalkEnded) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        if (mStateMgr->mStateTimer != 0xA) return;
        actor3 = sActorMgr->mTable.findById(mTargetId);
        interactActor3 = sead::DynamicCast<InteractActor>(actor3);
        if (!interactActor3) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        if (interactActor3->startAction(&info) == 0) {
            if (mInput->mStickPower > 0.0f) goto L1A0;
            goto L1A2;
        }
        break;
    case 3:
        updateIdle();
        approach(mAngle, mTargetAngle, 0.1f);
        updateLookAt();
        if (mIsTalkEnded) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        if (mStateMgr->mStateTimer != 0xA) return;
        actor4 = sActorMgr->mTable.findById(mTargetId);
        interactActor4 = sead::DynamicCast<InteractActor>(actor4);
        if (!interactActor4) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        if (interactActor4->startAction(&info) == 0) {
            if (mInput->mStickPower > 0.0f) goto L1A0;
            goto L1A2;
        }
        break;
    case 4:
        approach(mAngle, mTargetAngle, 0.1f);
        if (mIsTalkEnded) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        if (mStateMgr->mStateTimer != 0xA) return;
        actor5 = sActorMgr->mTable.findById(mTargetId);
        interactActor5 = sead::DynamicCast<InteractActor>(actor5);
        if (!interactActor5) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        if (interactActor5->startAction(&info) == 0) {
            if (!(mInput->mStickPower > 0.0f)) goto L1A2;
            goto L1A0;
        }
        break;
    case 5:
        velocity = mVelocity;
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        if (mIsTalkEnded) {
            if (!(mInput->mStickPower > 0.0f)) goto L37;
            goto L35;
        }
        approach(mAngle, mTargetAngle, 0.15f);
        updateLookAt();
        playerAnim = &mModel->mUpperAnim;
        if (!mIsFirstAnim) {
            if (!playerAnim->isFinished()) return;
            PlayerAnimId anim = mAnim;
            if (anim != (PlayerAnimId)-1) {
                playAnim(anim);
                mIsFirstAnim = true;
                return;
            }
            returnState = mReturnState;
            if (returnState == -1) return;
            goto L1EC;
        }
        if (!playerAnim->isFinished()) return;
        nextAnim = mNextAnim;
        if (nextAnim != (PlayerAnimId)-1) {
            playAnim(nextAnim);
            mIsFirstAnim = false;
            return;
        }
        returnState = mReturnState;
        if (returnState != -1) goto L1EC;
        playAnim(mStateMgr->getIdleAnim());
        return;
    case 6:
        info.mItemId = 0;
        walkResult = mRailWalker->walk(mPosition, mAngle, NULL, mSpeed, (Rail*)info.mItemId);
        if (mFollowsRailHeight) {
            f32* height = &mPosition->y;
            f32 oldHeight = *height;
            *height = oldHeight + (mRailHeight - oldHeight) * 0.1f;
        }
        railAnimStep = mRailAnimStep;
        if (railAnimStep >= 0) {
            if (railAnimStep == 0) {
                playAnim(mAnim);
                mRailAnimStep = 1;
            } else if (railAnimStep == 1) {
                if (mModel->mUpperAnim.isFinished()) {
                    PlayerAnimId nextAnim2 = mNextAnim;
                    if (nextAnim2 != (PlayerAnimId)-1) {
                        playAnim(nextAnim2);
                        mRailAnimStep = 2;
                    }
                }
            } else if (railAnimStep == 2) {
                mModel->mUpperAnim.isFinished();
            }
            if (*mCarriedId != 0) {
                PlayerModel* model2 = mModel;
                info.mItemId = 6;
                model2->mUpperAnim.play(cPlayerAnim_GrabWait, true, true, info.mItemId);
            }
        } else {
            playRailAnim(mSpeed);
        }
        updateLookAt();
        givenSpeed = 0.02f;
        switch (walkResult) {
        case cRailWalkResult_OnWay: case cRailWalkResult_NearPoint: case cRailWalkResult_AtPoint:
            railWalkAnim = mRailWalkAnim;
            if (railWalkAnim == cRailWalkAnim_Walk) goto L24C;
            if (railWalkAnim != cRailWalkAnim_Dash) {
                if (railWalkAnim != cRailWalkAnim_BySpeed) return;
                goto L259;
            }
            break;
        case cRailWalkResult_NearEnd:
            railWalkAnim2 = mRailWalkAnim;
            if (railWalkAnim2 == cRailWalkAnim_Walk) {
                chaseRate(&mSpeed, 0.018f, givenSpeed, 0.0003f, 3.40282347e38f);
                return;
            }
            if (railWalkAnim2 != cRailWalkAnim_Dash) {
                if (railWalkAnim2 != cRailWalkAnim_BySpeed) return;
                goto L259;
            }
            break;
        case cRailWalkResult_AtEnd:
            mSpeed = 0.0f;
            mPlayer->mIsCollisionOff = false;
            changeState((PlayerStateId)mReturnState);
            return;
        default:
            return;
        }
        chaseRate(&mSpeed, 0.06f, 0.1f, 0.001f, 3.40282347e38f);
        return;
    L259:;
        givenSpeed = mGivenSpeed;
    L24C:;
        chaseRate(&mSpeed, givenSpeed, 0.1f, 0.001f, 3.40282347e38f);
        return;
    default:
        return;
    }
    *mCarriedId = 0;
    return;
L1A2:;
    nextState = 0;
    goto L74;
L1A0:;
    nextState = 1;
L74:;
    changeState((PlayerStateId)nextState);
    return;
L37:;
    returnState = 0;
    goto L1EC;
L35:;
    returnState = 1;
L1EC:;
    changeState((PlayerStateId)returnState);
    return;
}

PlayerStateTalk::PlayerStateTalk(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mRailWalker = &mPlayer->mRailWalker;
    mTargetId = 0;
    mLookFrames = 0;
    mLookPosition.x = 0.0f;
    mLookPosition.y = 0.0f;
    mLookPosition.z = 0.0f;
    mIsTalkEnded = false;
    mIsAfterGetDemo = false;
    mIsFirstAnim = false;
    mPutsItemAway = true;
    mAnim = (PlayerAnimId)-1;
    mNextAnim = (PlayerAnimId)-1;
    mReturnState = -1;
    mSpeed = 0.0f;
    mRailWalkAnim = cRailWalkAnim_Walk;
    mRailAnimStep = -1;
    mGivenSpeed = 0.0f;
    mRailHeight = 0.0f;
    mFollowsRailHeight = false;
}

PlayerStateTalk::~PlayerStateTalk()
{
    mModel->setLookAt(false, (sead::Vector3f*)&sead::Vector3f::zero, 0.1f, 0.5f);
    mStateMgr->mCanPlayIdleAnim = true;
    mPlayer->mIsCollisionOff = false;
}

void SoundMgr::playSheatheSE()
{
    if (!mPlayerActor || !mPlaysSwordPutInSound) return;
    ActorBase* playerActor = mPlayerActor;
    if (playerActor) ((Actor*)playerActor)->playSE(sead::SafeString("SE_PL_SWORD_PUT_IN"), NULL);
}
