#include "Actor/Enemy/EnemyIronBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

void EnemyIronBall::updateSound()
{
    sead::Vector3f move;
    f32 x;
    MapRoom* room = sMapMgr->getCurrentMapRoom();
    MapRoom* mapRoom = room;
    if (mapRoom) {
        room = (MapRoom*)mRoom;
        if ((u32)(s32)room != (u32)mapRoom->mIndex) {
            mHasPlayedAppearSound = true;
        } else {
            move.setSub(mPosition, mPrevPosition);
            f32 moveX = move.x;
            f32 y = move.y;
            f32 moveZ = move.z;
            room = (MapRoom*)isModelVisible();
            if (!room || !(__builtin_sqrtf(moveX * moveX + y * y + moveZ * moveZ) > 0.0f)) {
                mHasPlayedAppearSound = true;
            } else {
                if (y > 0.01f) mHasPlayedAppearSound = false;
                Course course = sStageMgr->mLocation.mCourse;
                if (course == cCourse_DungeonEast || course == cCourse_DungeonDark) {
                    s16 args = mapRoom->mParam.mArgs[3];
                    room = (MapRoom*)&mLastMove.z;
                    if (args == 0xA) {
                        if (!(moveZ > 0.0f)) goto L7B;
                        if (field<u8>(room, 0x4) != 0) goto L69;
                        if (mAttackSize.x < 2.0f) goto L53;
                    } else {
                        if (args != 0xB) goto L69;
                        if (y >= 0.001f || y <= -0.001f) goto L7B;
                        if (mLastMove.y <= 0.01f) goto L69;
                        if (field<u8>(room, 0x4) != 0) goto L40;
                        if (mAttackSize.x < 2.0f) goto L53;
                    }
                    playSE(sead::SafeString("SE_IronBall_APPEAR_L"), NULL);
                    goto L40;
                L53:;
                    playSE(sead::SafeString("SE_IronBall_APPEAR"), NULL);
                L40:;
                    mHasPlayedAppearSound = true;
                }
            L69:;
                if (mAttackSize.x >= 2.0f) {
                    playSE2(sead::SafeString("SE_IronBall_ROLL_L"), NULL);
                } else {
                    playSE2(sead::SafeString("SE_IronBall_ROLL"), NULL);
                }
            }
        L7B:;
            mLastMove.x = moveX;
            mLastMove.y = y;
            mLastMove.z = moveZ;
        }
    }
}

void EnemyIronBall::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
}

void EnemyIronBall::enterWait()
{
    mEnemyFlags |= 0x30;
}

void EnemyIronBall::enterErase()
{
    mEraseTimer.mDuration = 0x19;
    mEraseTimer.mRate = 0.04f;
    mEraseTimer.mTime = 0;
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
}

void EnemyIronBall::executeRailTrail()
{
    sead::Vector3f move;
    f32 x;
    mRailMover->update();
    mRailMover->calcTransform(NULL, NULL, &mPosition);
    move.setSub(mPosition, mPrevPosition);
    f32 moveX = move.x;
    f32 moveY = move.y;
    f32 moveZ = move.z;
    mPitch = toInt(__builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ) * 180.0f / (mStartScale.x * mModelScale.x * 0.5f * 3.14f) * 11930464.0f) + mPitch;
    if (!isFlagOn(0)) {
        updateSound();
        return;
    }
    mStateMachine.change(cState_Erase);
}

bool EnemyIronBall::calcOutOfRange()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    move();
    updateModel(NULL, 1);
    return true;
}

void EnemyIronBall::enterRailTrail()
{

}

void EnemyIronBall::calc()
{
    f32 x;
    bool isActive = updateDamage();
    if (!isActive) return;
    s32 recoilWaitFrames = mRecoilWaitFrames;
    if (recoilWaitFrames != 0) {
        mRecoilWaitFrames = recoilWaitFrames - 1;
    } else {
        HitInfo* hit = mHit;
        if (hit->mKindMask != 0) {
            HitKind kind = hit->mKind;
            if (kind == cHitKind_Sword) {
                sPlayerMgr->startSwordRecoil(&mPosition, false, 0.2f);
                mRecoilWaitFrames = 0x16;
                playReflectSound(mHit->mKind, 0);
                startInvalidEffect(mHit);
            } else if (kind == cHitKind_Hammer) {
                sPlayerMgr->startHammerRecoil(&mPosition, 0.2f);
                mRecoilWaitFrames = 0x32;
                playReflectSound(mHit->mKind, 0);
                startInvalidEffect(mHit);
            } else if (kind == cHitKind_Net) {
                sPlayerMgr->startNetRecoil(&mPosition, 0.2f);
                mRecoilWaitFrames = 0x32;
                playReflectSound(mHit->mKind, 0);
                startInvalidEffect(mHit);
            }
        }
    }
    mStateMachine.execute();
    move();
    updateCollision();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 offsetX = playerPosition->x - mPosition.x;
    f32 offsetZ = playerPosition->z - mPosition.z;
    updateVisibility(offsetX * offsetX + offsetZ * offsetZ < 400.0f ? 1 : 0);
    updateModel(NULL, 0);
}

void EnemyIronBall::executeWait()
{

}

EnemyIronBall::EnemyIronBall(ActorParam* param)
    : EnemyBase(param, &sEnemyIronBallParam)
{
    f32 x;
    mRailMover = NULL;
    mStateMachine.mOwner = NULL;
    mEraseTimer.mDuration = 0xFFFF;
    mEraseTimer.mRate = 0.000015259022f;
    mEraseTimer.mTime = 0;
    mNormalScale = 1.0f;
    mRecoilWaitFrames = 0;
    mHasPlayedAppearSound = true;
    mViewDistanceSq = 400.0f;
    mCalcsOutOfRange = true;
    mModelScale.x = 1.0f;
    mModelScale.y = 1.0f;
    mModelScale.z = 1.0f;
    ActorModel* model = mModel;
    if (model) model->setPriority(0x74);
    mEnemyFlags |= 0x800;
    Shadow* p = new Shadow(this, 0);
    mShadow = p;
    if (p) {
        field<f32>(p, 0x4) = 0.0f;
        field<f32>(p, 0x8) = 0.1f;
        field<f32>(p, 0xC) = 0.0f;
        Shadow* shadow7 = mShadow;
        shadow7->mScale.x = 1.1f;
        shadow7->mScale.y = 10.0f;
        shadow7->mScale.z = 1.1f;
        shadow7->updateScale2();
        mParts.addShadow(mShadow);
    }
    mRailMover = new RailMover(param);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyIronBall::enterWait, &EnemyIronBall::executeWait, NULL);
    mStateMachine.registerState(cState_RailTrail, "cState_RailTrail", &EnemyIronBall::enterRailTrail, &EnemyIronBall::executeRailTrail, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &EnemyIronBall::enterErase, &EnemyIronBall::executeErase, NULL);
    mEnemyFlags &= ~0x30;
    mAttackOffset.y = mAttackOffset.y - mAttackSize.x * 0.5f;
    mBodyOffset.y = mBodyOffset.y - mBodySize.x * 0.5f;
    if (!mRailMover->mFirstPoint) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_RailTrail);
    }
    if (mAttackSize.x < 2.0f) changeHitAttr(getHitAttr(1));
    mIsBeeTarget = false;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x100000;
}

EnemyIronBall::~EnemyIronBall()
{

}

f32 EnemyIronBall::getAttackRate(bool isFirst)
{
    return (u16)mArgs[1] != 0 ? 2.0f : 1.0f;
}
