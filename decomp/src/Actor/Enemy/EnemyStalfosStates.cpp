#include "Actor/Enemy/EnemyStalfosStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

void EnemyStalfos::executeEvent()
{
    s32 newState;
    mKeepsCameraFocus = true;
    if (isAnimEnd()) {
        if ((s32)(getRandom()->getU32() & 1) != 0) {
            newState = 0;
        } else {
            newState = 2;
        }
        mStateMachine.change(newState);
    }
}

void EnemyStalfos::executeThrow()
{
    s32 actorParam[177];
    sead::Vector3f vector;
    sead::Vector3f position;
    sead::Vector3f forward;
    sead::Vector3f toPlayer;
    sead::Vector3f offset;
    sead::Matrix33f tiltMatrix;
    sead::Vector3f boneOffset;
    f32 x;
    f32 y;
    applyGravity(&mVelocity.y, true, getGravity());
    s32 step = mStep;
    if (step == 0) {
        vector.setSub(*Actor::getPlayerPosition(), mPosition);
        y = vector.y;
        f32 z = vector.z;
        toPlayer.x = vector.x;
        toPlayer.y = y;
        toPlayer.z = z;
        s32 playerAngle = angleOf(toPlayer);
        approachIn(&mAngle, playerAngle, 0x1B - mStateMachine.mTimer);
        f32* p = &mAnim->mTracks->mFrame;
        f32 p2 = *p;
        f32 p3 = p[1];
        f32 p4 = p[3];
        if (!(p3 <= p2)) {
            if (!(p4 <= p3)) {
                if ((!(27.0f > p3) || !(27.0f <= p4)) && !(27.0f <= p2)) return;
            } else if (!(27.0f <= p2)) {
                return;
            }
        } else if (!(p3 < 27.0f) || !(p2 >= 27.0f)) {
            return;
        }
        rotateVector(&offset, &mModel->mViewMatrix, &sEnemyStalfosThrowOffset);
        ((sead::Vector3f*)((ActorParam*)actorParam))->setAdd(mPosition, offset);
        f32 x21 = ((ActorParam*)actorParam)->mPosition.x;
        f32 y2 = ((ActorParam*)actorParam)->mPosition.y;
        position.x = flt((s32)((ActorParam*)actorParam)->mProfile);
        position.y = x21;
        position.z = y2;
        ActorProfile* paramProfile = mParamProfile;
        s32 angle = mAngle;
        ((ActorParam*)actorParam)->mAngleY = 0;
        ((ActorParam*)actorParam)->mAngleZ = 0;
        ((ActorParam*)actorParam)->mAngleX = 0;
        ((ActorParam*)actorParam)->mPlacementType = 0;
        ((ActorParam*)actorParam)->mParentId = 0;
        field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
        ((ActorParam*)actorParam)->reset();
        ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_EnemyStalfosBone);
        makeVector(&forward, angle, 1.0f);
        forward.y = 0.0f;
        sWorldRenderer->makeTiltMatrix(&tiltMatrix, &forward, paramProfile->mShapeTable.mTiltBackRate, paramProfile->mShapeTable.mTiltFrontRate);
        transformVector(&boneOffset, &tiltMatrix, &sEnemyStalfosBoneOffset);
        ((ActorParam*)actorParam)->mPosition.setAdd(boneOffset, position);
        ((ActorParam*)actorParam)->mAngleY = angle;
        sActorMgr->requestSpawn(((ActorParam*)actorParam));
        playSE(sead::SafeString("SE_Stalfos_THROW_BONE"), NULL);
        mStep++;
        return;
    }
    if (step == 1) {
        AnimTrack* tracks = mAnim->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) return;
            } else if (frame != tracks->mEndFrame) {
                return;
            }
            mStateMachine.change(cState_Walk);
        }
    }
}

// Touching one that lies in wait wakes it up.
bool EnemyStalfos::onAttackContact(ContactInfo* contact)
{
    s32 isHit = onGuardContact(contact);
    if ((u8)mStateMachine.mState == cState_EventWait) mStateMachine.change(cState_WakeUp);
    return isHit;
}

void EnemyStalfos::executeEscape()
{
    shrinkCollision();
    mEscapeWaitFrames = 0;
    u32 timer = mStateMachine.mTimer;
    f32 jumpSpeed = mJumpSpeed;
    f32 jumpRate = mJumpRate;
    f32 newScale = 1.0f;
    f32 height = -(jumpSpeed * jumpRate) * (f32)(s32)timer * (f32)(s32)timer + jumpSpeed * (f32)(s32)timer;
    if (height > newScale) height = newScale;
    if (!(height <= 0.0f)) newScale = height >= newScale ? 1.3f : 0.29999995f * (height - 0.0f) / newScale + newScale;
    mScale = newScale;
    f32 jumpStartHeight = mJumpStartHeight;
    f32 y = mPosition.y;
    if (!(jumpStartHeight < y)) jumpStartHeight = y;
    f32 progress = jumpRate * (f32)(s32)timer;
    f32 velocityY = jumpStartHeight + height - y;
    mVelocity.y = velocityY;
    f32 velocityX = (mTarget.x - mPosition.x) * progress;
    mVelocity.x = velocityX;
    f32 x6 = (mTarget.z - mPosition.z) * progress;
    mVelocity.z = x6;
    if (velocityX < -0.3f) {
        velocityX = -0.3f;
    } else if (velocityX > 0.3f) {
        velocityX = 0.3f;
    }
    mVelocity.x = velocityX;
    f32 velocityZ = x6;
    if (velocityZ < -0.3f) {
        velocityZ = -0.3f;
    } else if (velocityZ > 0.3f) {
        velocityZ = 0.3f;
    }
    mVelocity.z = velocityZ;
    if (velocityY < 0.0f) {
        mEnemyFlags |= 128;
        if ((s32)timer > 0xA && isOnGround()) mStateMachine.change(cState_EscapeLand);
    }
    bool touchesWall = isOnWall();
    if (touchesWall) {
        f32 x12 = mVelocity.z * 0.5f;
        mVelocity.x *= 0.5f;
        mVelocity.z = x12;
    }
    if (mPosition.y < mJumpGroundHeight && tryFall(1, NULL, false, 0)) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mStateMachine.change(cState_Reaction);
    }
}

void EnemyStalfos::executeWakeUp()
{
    s32 newState;
    if (getAnim() != 9) {
        playAnim(9, 0, 0);
        return;
    }
    if (isAnimEnd()) {
        mEnemyFlags &= ~0x4000;
        if ((s32)(getRandom()->getU32() & 1) != 0) {
            newState = 0;
        } else {
            newState = 2;
        }
        mStateMachine.change(newState);
    }
}

void EnemyStalfos::enterDie()
{
    die(-1);
}

void EnemyStalfos::enterRun()
{
    changeAnim(2, -1, 0);
}

void EnemyStalfos::enterFall()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
    setAnimSpeed(0.0f);
}

void EnemyStalfos::enterWait()
{
    f32 x;
    mStep = 0;
    mSpeed = 0.0f;
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mScale = 1.0f;
}

void EnemyStalfos::enterWalk()
{
    changeAnim(1, -1, 0);
    makeVector(&mTarget, getRandom()->getU32((s32)(s32)0xFF49F49F), 4.8f);
    mTarget.y = 0.0f;
    mTarget.setAdd(mTarget, mStartPosition);
    mStep = (s32)getRandom()->getU32(0xF0) + 0xB4;
}

void EnemyStalfos::executeReaction()
{
    f32 newScale;
    s32 isAnimDone;
    f32 scale = mScale;
    f32 excess = scale - 1.0f;
    if (excess > 0.01f) {
        newScale = scale - 0.01f;
    } else {
        if (excess >= -0.01f) {
            mScale = 1.0f;
            goto L12;
        }
        newScale = scale + 0.01f;
    }
    mScale = newScale;
L12:;
    EnemyReaction* reaction = mReaction;
    if (mLife > 0) {
        Animator* anim = mAnim;
        if (anim->mTracks->mAnim == 5) {
            AnimTrack* tracks = anim->mTracks;
            if (!tracks->mIsLoop) {
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (tracks->mFrame <= 0.0f) goto L44;
                } else if (tracks->mFrame == tracks->mEndFrame) {
                    goto L44;
                }
            }
            isAnimDone = 0;
            goto L47;
        }
    L44:;
        isAnimDone = 1;
    L47:;
        s32 isReactionDone = (u8)reaction->mStateMachine.mState == cState_Wait ? 1 : 0;
        if ((isAnimDone & isReactionDone) != 0) mStateMachine.change(cState_Wait);
    } else {
        if ((u8)reaction->mStateMachine.mState != cState_Wait) {
            Animator* anim2 = mAnim;
            if (anim2->mTracks->mAnim != 5 || anim2->mTracks->mFrame <= 9.0f) return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyStalfos::executeBornAfter()
{
    if (mEscapeWaitFrames >= 0x14) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2->isCutting() && !sPlayerMgr2->isPlayerScaled()) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 heightDiff = playerPosition->y - mPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff < 2.0f) {
                sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
                f32 deltaX = playerPosition2->x - mPosition.x;
                f32 deltaZ = playerPosition2->z - mPosition.z;
                if (deltaX * deltaX + deltaZ * deltaZ < 12.25f) {
                    mStateMachine.change(cState_Escape);
                    return;
                }
            }
        }
    }
    if ((s32)mStateMachine.mTimer == 0x5A) mStateMachine.change(cState_Walk);
}

void EnemyStalfos::executeEventWait()
{
    if (!mIsFocused) return;
    mStateMachine.change(cState_Event);
}

void EnemyStalfos::enterEvent()
{
    setAnimSpeed(1.0f);
    playSE(sead::SafeString("SE_Stalfos_WAKE_UP"), NULL);
}

void EnemyStalfos::enterThrow()
{
    f32 x;
    mStep = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(6, -1, 0);
}

void EnemyStalfos::executeEscapeLand()
{
    f32 x;
    applyGravity(&mVelocity.y, true, getGravity());
    if (mEscapeWaitFrames >= 0x14) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2->isCutting() && !sPlayerMgr2->isPlayerScaled()) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 x3 = playerPosition->y - mPosition.y;
            if (!(x3 > 0.0f)) x3 = -x3;
            if (x3 < 2.0f) {
                sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
                f32 deltaX = playerPosition2->x - mPosition.x;
                f32 deltaZ = playerPosition2->z - mPosition.z;
                if (deltaX * deltaX + deltaZ * deltaZ < 12.25f) {
                    mStateMachine.change(cState_Escape);
                    return;
                }
            }
        }
    }
    AnimTrack* tracks = mAnim->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        if ((u16)mArgs[1] == 1) {
            mStateMachine.change(cState_Throw);
            return;
        }
        mStateMachine.change(cState_Run);
    }
}

void EnemyStalfos::enterEscape()
{
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    f32 x;
    f32 y;
    mStep = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    changeAnim(3, -1, 0);
    mEnemyFlags &= ~128;
    vector.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = vector;
    s32 playerAngle = angleOf(toPlayer);
    mAngle = playerAngle;
    mJointCallback.mAngle = 0;
    makeVector(&mTarget, playerAngle, 2.7f);
    mTarget.y = 0.0f;
    f32 x16 = -mTarget.z;
    offset.x = -mTarget.x;
    offset.y = -0.0f;
    offset.z = x16;
    vector2.setAdd(offset, mPosition);
    mTarget = vector2;
    mJumpSpeed = 0.13333334f;
    mJumpRate = 0.033333335f;
    y = mPosition.y;
    mJumpStartHeight = y;
    mJumpGroundHeight = y;
    playSE(sead::SafeString("SE_Stalfos_JUMP"), NULL);
}

void EnemyStalfos::enterWakeUp()
{
    playAnim(9, 0, 0);
    setAnimSpeed(1.0f);
    mEnemyFlags |= 0x4000;
    playSE(sead::SafeString("SE_Stalfos_WAKE_UP"), NULL);
}

void EnemyStalfos::enterReaction()
{

}

// The start of a Stalfos that a burned Gibdo leaves behind.
void EnemyStalfos::enterBornAfter()
{
    f32 x;
    mSpeed = 0.0f;
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyStalfos::enterEventWait()
{
    playAnim(9, 0, 0);
    setAnimFrame(1.0f);
    setAnimSpeed(0.0f);
}

void EnemyStalfos::enterEscapeLand()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, 2, 0);
    playSE(sead::SafeString("SE_Stalfos_LAND"), NULL);
    mScale = 1.0f;
    if (tryFall(1, NULL, false, 0)) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mStateMachine.change(cState_Reaction);
    }
}
