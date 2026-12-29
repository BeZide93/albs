#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MojEyeStand.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjEyeBall::exitThrown(s32 next)
{
    mCollider.mIsEnabled = false;
    mCanLift = true;
}

void ObjEyeBall::enterLifted()
{
    mBallModel->setVisible(true);
    mShadow->setVisible(true);
    sSoundMgr->playLiftSound(true);
}

void ObjEyeBall::enterThrown()
{
    mBallModel->setVisible(true);
    mShadow->setVisible(true);
    mCollider.mIsEnabled = true;
    mMoveTimer.mDuration = 0x11;
    mMoveTimer.mRate = 0.05882353f;
    mMoveTimer.mTime = 0;
    mStuckTimer.mDuration = 0x1E;
    mStuckTimer.mRate = 0.033333335f;
    mStuckTimer.mTime = 0;
    f32 y = mVelocity.y;
    mVelocity.y = 0.0f;
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    f32 speed = __builtin_sqrtf(velocityX * velocityX + 0.0f * 0.0f + velocityZ * velocityZ);
    if (speed > 0.0f) {
        f32 scale = 0.25f / speed;
        mVelocity.x = velocityX * scale;
        mVelocity.y = 0.0f * scale;
        mVelocity.z = velocityZ * scale;
    }
    mVelocity.y = y;
    mGroundY = sPlayerMgr->mPlayerPosition->y;
    unk62C = 0;
    sSoundMgr->playThrowSound(this, true);
    mStuckCheckPosition = mPosition;
    mCanLift = false;
}

void ObjEyeBall::executeToEyeStand()
{
    u32 time = mMoveTimer.mTime;
    u32 duration = mMoveTimer.mDuration;
    if (time < duration) mMoveTimer.mTime = (s32)time + 1;
    u32 time2 = mMoveTimer.mTime;
    s32 isMoveOver = time < duration ? 0 : 1;
    u32 v2 = duration;
    s32 v3 = 0;
    if ((s32)v2 != v3) {
        v2 = time2;
        v3 = 0;
    }
    f32 rate = (s32)v2 == v3 ? 0.0f : (duration <= time2 ? 1.0f : (f32)(u32)time2 * mMoveTimer.mRate);
    f32 arc = rate * 2.0f - 1.0f;
    f32 x3 = mStuckCheckPosition.x;
    mPosition.x = x3 + (mGoalPosition.x - x3) * rate;
    f32 y = mStuckCheckPosition.y;
    f32 height = y + (mGoalPosition.y - y) * rate;
    mPosition.y = height;
    f32 z = mStuckCheckPosition.z;
    mPosition.z = z + (mGoalPosition.z - z) * rate;
    mPosition.y = height + (1.0f - arc * arc) * 5.0f;
    updateScale();
    mBallModel->mTiltBackRate = (1.0f - rate) * mProfile->mShapeTable.mTiltBackRate;
    if (isMoveOver != 0) {
        Actor* actor = sActorMgr->mTable.findById(mEyeStandId);
        bool isUnlocked = ((MojEyeStand*)actor)->unlock();
        if (isUnlocked) {
            mStateMachine.change(cState_Idle);
            for (s32 i = 0; i < 2; i++) {
                s16 links = mLinks[i * 3];
                if (links > 0 && actor == sActorMgr->mTable.findByPlacementId(links, 0)) setFlag(i, true);
            }
        }
    }
}

void ObjEyeBall::exitRevival(s32 next)
{
    mCanLift = true;
}

void ObjEyeBall::enterRevival()
{
    mBallModel->setVisible(true);
    mShadow->setVisible(true);
    mMoveTimer.mDuration = 0x28;
    mMoveTimer.mRate = 0.025f;
    mMoveTimer.mTime = 0;
    mStuckCheckPosition = mPosition;
    unk590 = 0.0f;
    mCanLift = false;
    mGroundY = mGoalPosition.y;
}
