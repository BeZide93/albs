#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Effect/Emitter.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

static s32 randomAngle()
{
    return getRandom()->getU32();
}

void EnemySalamander::enterWalk00()
{
    const s32 degree = 0xB60B60;
    mMoveAngle = !mHasWalked && mArgs[1] >= 0 ? mArgs[1] * degree : randomAngle();
    mHasWalked = true;
    playAnim(1, -1, false);
    setAnimSpeed(1.0f);
    playMaterialAnim(0, false);
    setMaterialAnimSpeed(0.0f);
    setMaterialAnimFrame(0.0f);
    if (mFlameAnim != NULL) mFlameAnim->mTracks->mSpeed = 1.0f;
    mStateTimer.start(180 + getRandom()->getU32(120));
    mFireTimer.start(1);
    changeHitAttr(mDefaultHitAttr);
    mIsTurning = false;
}

void EnemySalamander::enterWalk01()
{
    sead::Vector3f awayFromPlayer;
    sead::Vector3f vector;
    playAnim(4, -1, 0);
    setAnimSpeed(1.0f);
    changeMaterialAnim(0, false);
    setMaterialAnimFrame(getMaterialAnimFrameMax() - 1.0f);
    setMaterialAnimSpeed(1.0f);
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) flameAnim->mTracks->mSpeed = 0.0f;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        vector.setSub(mPosition, *sPlayerMgr->mPlayerPosition);
        awayFromPlayer = vector;
        s32 awayAngle = angleOf(awayFromPlayer);
        mMoveAngle = getRandom()->getU32(0x2AAAAAAA) - (0x2AAAAAAA >> 1) + awayAngle;
        mStateTimer.mDuration = 0x12C;
        mStateTimer.mRate = 0.0033333334f;
        mStateTimer.mTime = 0;
    }
    changeHitAttr(getHitAttr(1));
    mIsBurning = false;
    mIsTurning = false;
}

void EnemySalamander::executePostAppeal()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mIsAppealing = false;
    }
    if (mIsFocused) return;
    mStateMachine.change(cState_Walk00);
}

void EnemySalamander::enterPreBurn()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(5, -1, 0);
}

void EnemySalamander::enterIgnition()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, -1, 0);
    playMaterialAnim(1, 0);
    setMaterialAnimSpeed(1.0f);
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) flameAnim->mTracks->mSpeed = 0.0f;
    changeHitAttr(getHitAttr(0));
    mIsBurning = true;
}

void EnemySalamander::enterReaction()
{
    if (mIsBurning) return;
    changeHitAttr(getHitAttr(1));
}

void EnemySalamander::enterPreAppeal()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(3, -1, 0);
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
    mIsAppealing = true;
}

void EnemySalamander::enterPostAppeal()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 0.0f;
    mStateTimer.mTime = 0;
}
