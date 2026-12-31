#include "Actor/Enemy/EnemyPoeStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyPoe.hpp"
#include "Actor/Enemy/EnemyPoeType.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void EnemyPoe::executeAppear()
{
    u32 time = mAppearTimer.mTime;
    u32 duration = mAppearTimer.mDuration;
    u32 oldTime = time;
    if (oldTime < duration) time = (s32)time + 1;
    u32 newTime = time;
    if (oldTime < duration) mAppearTimer.mTime = time;
    ActorModel* model = mModel;
    if (newTime < duration) {
        f32 alpha = (s32)duration == 0 || (s32)newTime == 0 ? 0.0f : (f32)(u32)newTime * mAppearTimer.mRate;
        if (model) model->mAlpha = alpha;
        mAlpha = alpha;
        return;
    }
    if (model) model->mAlpha = 1.0f;
    mAlpha = 1.0f;
    mStateMachine.change(cState_MoveWait);
}

// Only Ghinis; they fade out in light.
bool EnemyPoe::isInLight()
{
    s32 lightShape[23];
    f32 x;
    bool isLit;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGhini) {
        isLit = false;
    } else {
        LightMgr* sLightMgr2 = sLightMgr;
        LightTransition* transition = sLightMgr2->mTransition;
        if (transition) {
            DarkLightFollower* darkLights = transition->mDarkLights;
            if (darkLights && darkLights->mEntryNum != 0 && darkLights->mLevel < 2) {
                ((CollisionShapeSphere*)lightShape)->mPosition.x = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mPosition.y = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mPosition.z = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mPrevPosition.x = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mPrevPosition.y = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mPrevPosition.z = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mLastPosition.x = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mLastPosition.y = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mLastPosition.z = 0.0f;
                ((CollisionShapeSphere*)lightShape)->mFlags = 0;
                ((CollisionShapeSphere*)lightShape)->mIsPlaced = false;
                ((CollisionShapeSphere*)lightShape)->mAttribute = 0;
                ((CollisionShapeSphere*)lightShape)->mMin.x = 3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mMin.y = 3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mMin.z = 3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mMax.x = -3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mMax.y = -3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mMax.z = -3.40282347e38f;
                ((CollisionShapeSphere*)lightShape)->mType = cCollisionShapeType_Sphere;
                ((CollisionShapeSphere*)lightShape)->unk50 = 0;
                ((CollisionShapeSphere*)lightShape)->unk4C = 0;
                field<s32>(((CollisionShapeSphere*)lightShape), 0x0) = (s32)data_006F0EAC;
                ((CollisionShapeSphere*)lightShape)->mRadius = 0.0f;
                if (!sLightMgr2->getKandelaarLight(((CollisionShapeSphere*)lightShape)) || !checkShapes(((CollisionShapeSphere*)lightShape), mBodyShape, NULL)) {
                    isLit = checkHitInRoom(mBodyShape, NULL, 2, NULL, NULL);
                    if (!isLit) return isLit;
                }
            }
        }
        isLit = true;
    }
    return isLit;
}

// Passes the event on to the other seven; true once all of them are done.
bool EnemyPoe::onEvent(s32 event)
{
    s32 isDone = 1;
    if (event < 0xA) {
        s16 member = mArgs[3];
        if (event == 0) {
            if (member <= mArgs[2]) changeAnim(0, -1, 0);
        } else if (event == 1) {
            if (member <= mArgs[2]) changeAnim(1, -1, 0);
        } else if (event == 2) {
            if (member <= mArgs[2]) changeAnim(0, -1, 0);
            if ((u8)mStateMachine.mState == cState_EventWait) mStateMachine.change(cState_RoundMove);
            isDone = (u8)mStateMachine.mState == cState_TargetWait ? 1 : 0;
        }
    }
    if ((u16)mArgs[3] == 0) {
        for (s32 i = 1; i < 8; i++) {
            Actor* actor = sActorMgr->mTable.findById(mMemberIds[i]);
            if (actor) {
                actor = sead::DynamicCast<EnemyPoeType>(actor);
                isDone &= ((EnemyPoe*)actor)->onEvent(event);
            }
        }
    }
    return isDone;
}

void EnemyPoe::enterDie()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGhini) {
        isInLight();
        mAlpha = 1.0f;
        ActorModel* model = mModel;
        if (model) model->mAlpha = 1.0f;
    }
    die(-1);
}

void EnemyPoe::enterHide()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    ActorModel* model = mModel;
    if (model) model->mAlpha = 0.0f;
    mAlpha = 0.0f;
}

void EnemyPoe::executeMoveWait()
{
    if (getPlayerDistanceSq() <= 100.0f) mStateMachine.change(cState_RandomMove);
}

void EnemyPoe::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 0xC : 3);
}

void EnemyPoe::executeEventWait()
{

}

void EnemyPoe::executeRoundMove()
{
    sead::Vector3f position;
    f32 cos;
    s32 sin[2];
    f32 x;
    u32 time = mMoveTimer.mTime;
    if (time >= 5) {
        if ((s32)(mMoveTimer.mDuration - time) >= 5) {
            mRoundSpeed = 0x5B05B0;
        } else {
            chase(&mRoundSpeed, 0, 0x123456);
        }
    } else {
        chase(&mRoundSpeed, 0x5B05B0, 0x123456);
    }
    s32 newRoundAngle = mRoundSpeed + mRoundAngle;
    mRoundAngle = newRoundAngle;
    s32 slot = mSlots[mArgs[3]];
    cos = 0.0f;
    field<f32>(sin, 0x0) = 0.0f;
    sinCos((f32*)sin, &cos, newRoundAngle + (slot << 0x1D));
    f32 x5 = cos * 3.2f;
    position.x = field<f32>(sin, 0x0) * 3.2f;
    position.y = 0.0f;
    position.z = x5;
    position.setAdd(position, mStartPosition);
    f32 x10 = position.z - mPosition.z;
    mVelocity.x = position.x - mPosition.x;
    mVelocity.y = 0.0f;
    mVelocity.z = x10;
    u32 time2 = mMoveTimer.mTime;
    if (time2 < mMoveTimer.mDuration) {
        mMoveTimer.mTime = (s32)time2 + 1;
    } else {
        mStateMachine.change(cState_ShuffleTurn0);
    }
}

void EnemyPoe::enterAppear()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAppearTimer.mDuration = 0x1E;
    mAppearTimer.mRate = 0.033333335f;
    mAppearTimer.mTime = 0;
    mEnemyFlags |= 1;
    mParts.showModels(true);
    ActorModel* model = mModel;
    if (model) model->mAlpha = 0.0f;
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    mAlpha = 0.0f;
}

void EnemyPoe::executeRandomMove()
{
    s32 isQuiet;
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    f32 rate = mCurveRate + 0.016666668f;
    f32 x3 = 1.0f;
    f32 x4 = 0.0f;
    mCurveRate = rate;
    f32 endX = mCurveEnd.x;
    f32 endZ = mCurveEnd.z;
    if (rate < 1.0f) {
        f32 startWeight = (x3 - rate) * (x3 - rate);
        f32 x7 = (x3 - rate) * 2.0f;
        f32 x8 = mCurveStart.z * startWeight + mCurveControl.z * rate * x7 + endZ * (rate * rate) - mPosition.z;
        mVelocity.x = mCurveStart.x * startWeight + mCurveControl.x * rate * x7 + endX * (rate * rate) - mPosition.x;
        mVelocity.y = x4;
        mVelocity.z = x8;
    } else {
        mCurveRate = x3;
        mVelocity.x = endX - x;
        mVelocity.y = x4;
        mVelocity.z = endZ - z;
        mStateMachine.change(cState_RandomMove);
    }
    bool isLit = isInLight();
    f32 alpha = mAlpha;
    if (!isLit) {
        f32 x17 = alpha + 0.033333335f;
        mAlpha = x17;
        if (x17 <= 1.0f) x3 = x17;
        mAlpha = x3;
    } else {
        f32 x18 = alpha - 0.033333335f;
        mAlpha = x18;
        if (x18 > x4) x4 = x18;
        mAlpha = x4;
    }
    ActorModel* model = mModel;
    if (model) model->mAlpha = mAlpha;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGraveyardPoe) {
        if (!sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_Poe_LAUGH_FLY")) && !sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_Poe_LAUGH_ATTACK"))) {
            isQuiet = 1;
        } else {
            isQuiet = 0;
        }
        if (isQuiet != 0 && (s32)getRandom()->getU32(0x64) == 0) playSE(sead::SafeString("SE_Poe_LAUGH_FLY"), NULL);
    }
}

void EnemyPoe::executeTargetMove()
{
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    u32 time2 = mMoveTimer.mTime;
    f32* p = &sSinCosTable[(time2 * 0x888888 >> 0x18) * 4];
    f32 rate = 0.5f - (p[2] + p[3] * ((f32)(u32)(time2 * 0x888888 & 0xFFFFFF) * 5.9604645e-8f)) * 0.5f;
    mCurveRate = rate;
    f32 endX = mCurveEnd.x;
    f32 endZ = mCurveEnd.z;
    if (time2 >= duration) {
        mCurveRate = 1.0f;
        mVelocity.x = endX - x;
        mVelocity.y = 0.0f;
        mVelocity.z = endZ - z;
        mStateMachine.change(cState_TargetWait);
        return;
    }
    f32 x4 = 1.0f - rate;
    f32 x5 = x4 * 2.0f;
    f32 x6 = mCurveStart.z * (x4 * x4) + mCurveControl.z * rate * x5 + endZ * (rate * rate) - mPosition.z;
    mVelocity.x = mCurveStart.x * (x4 * x4) + mCurveControl.x * rate * x5 + endX * (rate * rate) - mPosition.x;
    mVelocity.y = 0.0f;
    mVelocity.z = x6;
}

void EnemyPoe::executeTargetWait()
{

}

void EnemyPoe::executeShuffleMove()
{
    f32 y;
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    u32 time2 = mMoveTimer.mTime;
    s32 v = 0x40000000 / mShuffleFrames * time2 << 1;
    f32* p = &sSinCosTable[((u32)v >> 0x18) * 4];
    f32 rate = 0.5f - (p[2] + p[3] * ((f32)(u32)(v & 0xFFFFFF) * 5.9604645e-8f)) * 0.5f;
    mCurveRate = rate;
    f32 endX = mCurveEnd.x;
    f32 endZ = mCurveEnd.z;
    if (time2 < duration) {
        f32 restRate = 1.0f - rate;
        f32 x5 = restRate * 2.0f;
        f32 height = mCurveStart.y * (restRate * restRate) + mCurveControl.y * rate * x5 + mCurveEnd.y * (rate * rate);
        y = mPosition.y;
        f32 x7 = mCurveStart.z * (restRate * restRate) + mCurveControl.z * rate * x5 + endZ * (rate * rate) - mPosition.z;
        mVelocity.x = mCurveStart.x * (restRate * restRate) + mCurveControl.x * rate * x5 + endX * (rate * rate) - mPosition.x;
        mVelocity.y = height - y;
        mVelocity.z = x7;
        mModelOffset.y = mModelOffset.y + height - y;
        return;
    }
    mCurveRate = 1.0f;
    mVelocity.x = endX - x;
    mVelocity.y = 0.0f;
    mVelocity.z = endZ - z;
    u32 time3 = mShuffleCounter.mTime;
    u32 duration2 = mShuffleCounter.mDuration;
    if (time3 < duration2) {
        time3 = (s32)time3 + 1;
        mShuffleCounter.mTime = time3;
    }
    mStateMachine.change(time3 >= duration2 ? 9 : 7);
}

void EnemyPoe::enterMoveWait()
{
    f32 x;
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    mEnemyFlags |= 0x84;
    mParts.enableAttacks(1);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
}

void EnemyPoe::enterReaction()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGhini) {
        isInLight();
        mAlpha = 1.0f;
        ActorModel* model = mModel;
        if (model) model->mAlpha = 1.0f;
    }
}

void EnemyPoe::executeShuffleTurn0()
{
    chase(&mAngle, mTargetAngle, 0x2222222);
    u32 time = mTurnTimer.mTime;
    u32 duration = mTurnTimer.mDuration;
    if (time < duration) {
        time = (s32)time + 1;
        mTurnTimer.mTime = time;
    }
    if (time >= duration) mStateMachine.change(cState_ShuffleMove);
}

void EnemyPoe::executeShuffleTurn1()
{
    chase(&mAngle, mTargetAngle, 0x2222222);
    u32 time = mTurnTimer.mTime;
    u32 duration = mTurnTimer.mDuration;
    if (time < duration) {
        time = (s32)time + 1;
        mTurnTimer.mTime = time;
    }
    if (time >= duration) mStateMachine.change(cState_RoundMove);
}

void EnemyPoe::enterEventWait()
{
    sead::Vector3f position;
    sead::Vector3f offset;
    f32 cos;
    f32 sin;
    f32 y;
    f32 z;
    f32 x;
    s16 arrangement = mArgs[2];
    if (arrangement == 0) {
        mSlots[0] = 4;
        mSlots[4] = 0;
    } else if (arrangement == 1) {
        mSlots[0] = 3;
        mSlots[1] = 5;
        mSlots[3] = 0;
        mSlots[5] = 1;
    } else if (arrangement == 2) {
        mSlots[0] = 3;
        mSlots[1] = 4;
        mSlots[2] = 5;
        mSlots[3] = 0;
        mSlots[4] = 1;
        mSlots[5] = 2;
    }
    s32 shuffleLevel = mShuffleLevel;
    if (shuffleLevel == 1) {
        if (mSlots[mArgs[3]] != 0) goto L4B;
    } else {
        if (shuffleLevel < 2) goto L4B;
        s32 slot = mSlots[mArgs[3]];
        if (slot != 0 && slot != 1 && slot != 7) goto L4B;
    }
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
L4B:;
    s32 roundAngle = mRoundAngle;
    s32 ownSlot = mSlots[mArgs[3]];
    cos = 0.0f;
    sin = 0.0f;
    sinCos(&sin, &cos, roundAngle + (ownSlot << 0x1D));
    f32 x5 = cos * 3.2f;
    offset.x = sin * 3.2f;
    offset.y = 0.0f;
    offset.z = x5;
    position.setAdd(mStartPosition, offset);
    f32 x10 = position.x;
    y = position.y;
    z = position.z;
    mCurveStart.x = x10;
    mCurveStart.y = y;
    mCurveStart.z = z;
    mPosition.x = x10;
    mPosition.y = y;
    mPosition.z = z;
    changeAnim(0, -1, 0);
    mVelocity = sead::Vector3f::zero;
}

void EnemyPoe::enterRoundMove()
{
    sead::Vector3f position;
    sead::Vector3f offset;
    f32 cos;
    f32 sin;
    f32 x;
    f32 y;
    f32 z;
    s32 roundAngle = mRoundAngle;
    s32 slot = mSlots[mArgs[3]];
    cos = 0.0f;
    sin = 0.0f;
    sinCos(&sin, &cos, roundAngle + (slot << 0x1D));
    f32 x5 = cos * 3.2f;
    offset.x = sin * 3.2f;
    offset.y = 0.0f;
    offset.z = x5;
    position.setAdd(mStartPosition, offset);
    f32 x10 = position.x;
    y = position.y;
    z = position.z;
    mCurveStart.x = x10;
    mCurveStart.y = y;
    mCurveStart.z = z;
    mPosition.x = x10;
    mPosition.y = y;
    mPosition.z = z;
    mCurveRate = 0.0f;
    changeAnim(0, -1, 0);
    mRoundSpeed = 0;
    mMoveTimer.mDuration = 0x46;
    mMoveTimer.mRate = 0.014285714f;
    mMoveTimer.mTime = 0;
}

void EnemyPoe::enterRandomMove()
{
    s32 b58[13];
    f32 x;
    s32 oldAngle = mTargetAngle;
    u32 randomBits = getRandom()->getU32();
    s32 targetAngle2 = mTargetAngle;
    mTargetAngle = (s32)(randomBits & 0x1000) == 0 ? targetAngle2 + 0x40000000 : targetAngle2 + (s32)(s32)0xC0000000;
    ((sead::Vector3f*)b58)->setSub(mPosition, mStartPosition);
    f32 x5 = field<f32>(b58, 0x0);
    f32 x6 = field<f32>(b58, 0x4);
    f32 x7 = field<f32>(b58, 0x8);
    field<f32>(b58, 0xC) = 0.0f;
    field<f32>(b58, 0x10) = 0.0f;
    sinCos((f32*)((s32)b58 + 16), (f32*)((s32)b58 + 0xC), mTargetAngle);
    s16 range = mArgs[1];
    if (range > 0 && (f32)range <= __builtin_sqrtf(x5 * x5 + x6 * x6 + x7 * x7) && x5 * field<f32>(b58, 0x10) + x6 * 0.0f + x7 * field<f32>(b58, 0xC) > 0.0f) mTargetAngle += (s32)(s32)0x80000000;
    mCurveStart = mPosition;
    sinCos((f32*)((s32)b58 + 8), (f32*)((s32)b58 + 4), oldAngle);
    f32 x16 = field<f32>(b58, 0x4);
    mCurveControl.x = field<f32>(b58, 0x8) * 2.0f;
    mCurveControl.y = 0.0f;
    mCurveControl.z = x16;
    mCurveControl.setAdd(mCurveControl, mPosition);
    sinCos((f32*)((s32)b58 + 8), (f32*)((s32)b58 + 4), mTargetAngle);
    f32 x25 = field<f32>(b58, 0x4);
    mCurveEnd.x = field<f32>(b58, 0x8) * 2.0f;
    mCurveEnd.y = 0.0f;
    mCurveEnd.z = x25;
    mCurveEnd.setAdd(mCurveEnd, mCurveControl);
    mCurveRate = 0.0f;
    changeAnim(0, -1, 0);
}

void EnemyPoe::enterTargetMove()
{
    f32 x;
    s32 i = 0;
    s32 j = 8;
    do {
        j--;
        mSlots[i] = i;
        i++;
    } while (j != 0);
    s16 arrangement = mArgs[2];
    if (arrangement == 0) {
        bool v = isFlagOn(0);
        if (v) goto L39;
        bool v3 = isFlagOn(1);
        if (v3) {
            mSlots[0] = 1;
            mSlots[1] = 0;
            goto L39;
        }
    } else {
        if (arrangement != 1) {
            if (arrangement != 2) goto L39;
            mSlots[0] = 3;
            mSlots[3] = 0;
            goto L39;
        }
        bool v5 = isFlagOn(0);
        if (v5) {
            mSlots[1] = 2;
            mSlots[2] = 1;
            goto L39;
        }
        bool v7 = isFlagOn(1);
        if (v7) goto L39;
    }
    mSlots[0] = 2;
    mSlots[2] = 0;
L39:;
    mCurveStart = mPosition;
    s32 slot = mSlots[mArgs[3]];
    f32* targetOffsets = mTargetOffsets;
    f32 targetOffsets2 = targetOffsets[slot * 2 + 1];
    mCurveEnd.x = targetOffsets[slot * 2];
    mCurveEnd.y = 0.0f;
    mCurveEnd.z = targetOffsets2;
    mCurveEnd.setAdd(mCurveEnd, mStartPosition);
    mTargetAngle = (s32)(mCurveEnd.x >= mCurveStart.x ? (void*)0x40000000 : (void*)(s32)0xC0000000);
    mCurveControl.x = mTargetOffsets[mSlots[mArgs[3]] * 2];
    mCurveControl.y = 0.0f;
    mCurveControl.z = 0.0f;
    mCurveControl.setAdd(mCurveControl, mStartPosition);
    mCurveRate = 0.0f;
    changeAnim(0, -1, 0);
    mMoveTimer.mDuration = 0xF0;
    mMoveTimer.mRate = 0.004166667f;
    mMoveTimer.mTime = 0;
}

void EnemyPoe::enterTargetWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
}

void EnemyPoe::enterShuffleMove()
{
    sead::Vector3f offset2;
    f32 cos;
    f32 sin;
    sead::Random random;
    sead::Vector3f offset;
    sead::Vector3f position;
    s32 frames;
    f32 x;
    random.init(mShuffleSeed + mShuffleCounter.mTime);
    for (s32 i = 1; i < 8; i++) {
        u32 v3 = random.getU32(3);
        s32 newSlot = (s32)(v3 + mSlots[0]) + 3 & 7;
        for (s32 j = 1; j < 8; j++) {
            if (mSlots[j] == newSlot) {
                s32* otherSlot = &mSlots[j];
                s32* ownSlot = &mSlots[i];
                s32 oldSlot = *ownSlot;
                *ownSlot = *otherSlot;
                *otherSlot = oldSlot;
                break;
            }
        }
    }
    s32 slots = mSlots[0];
    s32 firstSlot = (s32)(random.getU32(3) + slots) + 3 & 7;
    for (s32 k = 1; k < 8; k++) {
        if (mSlots[k] == firstSlot) {
            s32* p3 = &mSlots[k];
            s32 p32 = *p3;
            *p3 = mSlots[0];
            mSlots[0] = p32;
            break;
        }
    }
    mCurveStart = mPosition;
    s32 roundAngle = mRoundAngle;
    s32 slot = mSlots[mArgs[3]];
    cos = 0.0f;
    sin = 0.0f;
    sinCos(&sin, &cos, roundAngle + (slot << 0x1D));
    f32 x5 = cos * 3.2f;
    offset.x = sin * 3.2f;
    offset.y = 0.0f;
    offset.z = x5;
    position.setAdd(mStartPosition, offset);
    mCurveEnd = position;
    mCurveControl.x = 0.0f;
    mCurveControl.y = 10.0f;
    mCurveControl.z = 0.0f;
    f32 x10 = getRandom()->getF32() * 4.0f + -2.0f;
    f32 x11 = getRandom()->getF32() * 1.0f + -0.5f;
    f32 x12 = getRandom()->getF32();
    offset2.x = x10;
    offset2.y = x11;
    offset2.z = x12 * 4.0f + -2.0f;
    mCurveControl.setAdd(mCurveControl, offset2);
    mCurveControl.setAdd(mCurveControl, mStartPosition);
    mCurveRate = 0.0f;
    changeAnim(0, -1, 0);
    s32 shuffleLevel = mShuffleLevel;
    if (shuffleLevel == 0) {
        frames = (u16)mArgs[2] != 0 ? 0x50 : 0x2D;
    } else {
        s32 args = (u16)mArgs[2];
        frames = shuffleLevel == 1 ? (args != 0 ? 0x6E : 0x30) : (args == 0 ? 0x34 : 0x78);
    }
    mShuffleFrames = frames;
    s32 shuffleFrames = mShuffleFrames;
    s32 extraFrames = (s32)((mShuffleCounter.mDuration - mShuffleCounter.mTime) * 0xF << 1) - 0x1E;
    mShuffleFrames = extraFrames + shuffleFrames;
    mMoveTimer.mDuration = extraFrames + shuffleFrames;
    if (extraFrames + shuffleFrames == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)(extraFrames + shuffleFrames);
    }
    mMoveTimer.mTime = 0;
}

void EnemyPoe::enterShuffleTurn0()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetAngle = (mSlots[mArgs[3]] << 0x1D) + mRoundAngle + (s32)(s32)0x80000000;
    mTurnTimer.mDuration = 0x1E;
    mTurnTimer.mRate = 0.033333335f;
    mTurnTimer.mTime = 0;
}

void EnemyPoe::enterShuffleTurn1()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetAngle = (mSlots[mArgs[3]] << 0x1D) + mRoundAngle + 0x40000000;
    mTurnTimer.mDuration = 0x1E;
    mTurnTimer.mRate = 0.033333335f;
    mTurnTimer.mTime = 0;
}
