#include "Actor/Object/ObjBombLStates.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/Shadow.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjBombL::executeExplose()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mIsDead = true;
    }
}

void ObjBombL::enterHide()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mExplosionCollider.mIsEnabled = false;
    mExplosionCollider2.mIsEnabled = false;
    mBlockCollider.mIsEnabled = false;
}

void ObjBombL::enterWait()
{
    mModel->setVisible(true);
    mShadow->setVisible(true);
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjBombL::enterBirth()
{
    mModel->setVisible(true);
    mShadow->setVisible(true);
    AnimRequest request(2, 0, false);
    mAnimator->play(&request);
    mExplosionCollider.mIsEnabled = false;
    mExplosionCollider2.mIsEnabled = false;
    mBlockCollider.mIsEnabled = true;
    mTimer.mDuration = 0x28;
    mTimer.mRate = 0.025f;
    mTimer.mTime = 0;
    CollisionShape* shape = mBlockCollider.mShape;
    if (shape) {
        field<f32>(shape, 0x60) = 0.0f;
        field<f32>(shape, 0x64) = 0.0f;
        field<f32>(shape, 0x58) = 0.0f;
    }
    playSE(sead::SafeString("SE_BombL_BORN"), NULL);
}

void ObjBombL::enterFixed()
{
    CollisionShape* shape = mBlockCollider.mShape;
    if (shape) {
        f32 blockRadius = mBlockRadius;
        field<f32>(shape, 0x64) = blockRadius;
        f32 diameter = blockRadius * 2.0f;
        field<f32>(shape, 0x60) = diameter;
        field<f32>(shape, 0x58) = diameter;
    }
    mModel->setVisible(true);
    mShadow->setVisible(true);
    mBlockCollider.mIsEnabled = true;
    mExplosionCollider.mIsEnabled = false;
    mExplosionCollider2.mIsEnabled = false;
}

void ObjBombL::executeWaterDrop()
{
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.updateWaterDrop()) mIsDead = true;
}

bool ObjBombL::onBlockContact(ContactInfo* contact)
{
    if (!contact->mHasCorrection) {
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 7 && state != 5) return false;
    }
    bool isPlayer = isPlayerId(&contact->mOtherId);
    if (isPlayer) isPlayer = true;
    return isPlayer;
}

void ObjBombL::exitFollow(s32 next)
{
    if (mFlagNums[0] == 0) return;
    setFlag(0, false);
}

void ObjBombL::enterFollow()
{
    mModel->setVisible(true);
    mShadow->setVisible(true);
    AnimRequest request(3, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    AnimRequest request2(1, 0xA, false);
    mMaterialAnimator->play(&request2);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mTurnTimer.mDuration = 0x28;
    mTurnTimer.mRate = 0.025f;
    mTurnTimer.mTime = 0;
    if (mFlagNums[0] != 0) setFlag(0, true);
    playSE(sead::SafeString("SE_BombL_MOVE_START"), NULL);
}

void ObjBombL::executePreExplose()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L1C;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L1C;
        }
        mStateMachine.change(cState_Explose);
        return;
    }
L1C:;
    playSE2(sead::SafeString("SE_BombL_FUSE"), NULL);
}

void ObjBombL::enterExplose()
{
    mExplosionCollider.mIsEnabled = true;
    mExplosionCollider2.mIsEnabled = true;
    mBlockCollider.mIsEnabled = false;
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mTimer.mDuration = 0x14;
    mTimer.mRate = 0.05f;
    mTimer.mTime = 0;
    setHitAttr(&mExplosionCollider, mDefaultHitAttr);
    if (mIsCrossBattle) mExplosionCollider.mAttr.mDamage = 16;
    mFlags |= 2;
    playSE(sead::SafeString("SE_BombL_EXPLOSION"), NULL);
}
