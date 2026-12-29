#include "Actor/Enemy/EnemyHockBock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_004FD414();
extern u8 data_00696DD8[];
extern s32 data_00696DE0;
extern s32 data_00696DE4;
extern s32 data_00696DE8;
extern s32 data_00696DEC;
extern s32 data_00696DF0;
extern s32 data_00696DF4;
extern s32 data_0070A58C;
extern u8 data_0070A590;
extern u8 data_0070A591;
extern u8 data_0070A592;
extern u8 data_0070A593;

bool EnemyHockBock::preCalc()
{
    return Actor::preCalc();
}

bool EnemyHockBock::onGroundContact(ContactInfo* contact)
{
    s32 b28[6];
    ((sead::Vector3f*)((s32)b28 + 0xC))->setSub(contact->mPosition, mGroundCheckStart);
    ((sead::Vector3f*)b28)->setSub(mGroundCheckEnd, mGroundCheckStart);
    f32 x9 = field<f32>(b28, 0x0);
    f32 x10 = field<f32>(b28, 0x4);
    f32 x11 = field<f32>(b28, 0x8);
    f32 x12 = field<f32>(b28, 0xC);
    f32 x13 = field<f32>(b28, 0x10);
    f32 x14 = field<f32>(b28, 0x14);
    if (x9 * x9 + x10 * x10 + x11 * x11 >= x12 * x12 + x13 * x13 + x14 * x14) mGroundCheckEnd = contact->mPosition;
    return true;
}

void EnemyHockBock::postCalc(s32 result)
{
    sead::Vector3f hopOffset;
    sead::Vector3f offset;
    if (mIsInRange) {
        updateStack();
        hopOffset = mModelPosition;
        hopOffset.setSub(hopOffset, mPosition);
        offset.setAdd(mHeadOffset, hopOffset);
        mModelOffset = offset;
        updateBodyModels();
        updateModel(NULL, 0);
    }
    EnemyBase::postCalc(result);
}

void EnemyHockBock::exitFly(s32 next)
{
    mEnemyFlags |= 0x300;
    mHasPausedHopAnim = false;
}

void EnemyHockBock::enterDie()
{
    f32 x;
    die(-1);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~0xAF;
}

void EnemyHockBock::enterFly()
{
    s8 prevState = mStateMachine.mPrevState;
    if (prevState != 7 && prevState != 0xB) {
        mHopFrame = toInt(getAnimFrame());
        f32 rate = 1.0f / (getAnimFrameMax() * 0.5f);
        mHopAcceleration = -(rate * rate * 2.0f);
        mHopSpeed = 2.0f * rate * 2.0f;
        mGroundCheckTimer.mDuration = 2;
        mGroundCheckTimer.mRate = 0.5f;
        mGroundCheckTimer.mTime = 0;
    }
}

void EnemyHockBock::executeStandby()
{
    if (isFlagOn(0)) mStateMachine.change(cState_InGround);
}

void EnemyHockBock::exitFall(s32 next)
{
    mEnemyFlags |= 0x38C;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHockBock::executeInGround()
{
    sead::Vector3f toPlayer;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer);
    chaseRate(&mAngle, playerAngle, 0, sEnemyHockBockTurnMax, 0.1f);
    u32 time = mInGroundTimer.mTime;
    if (time < mInGroundTimer.mDuration) {
        mInGroundTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_EscapeAttack);
    }
}

void EnemyHockBock::enterFall()
{
    mGroundCheckTimer.mDuration = 2;
    mGroundCheckTimer.mRate = 0.5f;
    mGroundCheckTimer.mTime = 0;
}

void EnemyHockBock::enterJump()
{
    sead::Vector3f vector;
    sead::Vector3f step;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) updateHopStartHeight();
    if ((u8)mStateMachine.mPrevState != cState_RefrectWall) {
        playJumpAnim(0.0f);
        updateDirections();
        mHopTarget = mPosition;
        step.setMul(mForward, 2.0f);
        vector = step;
        mHopTarget.setAdd(mHopTarget, vector);
        f32 rate = 1.0f / (getAnimFrameMax() * 0.5f);
        mHopAcceleration = -(rate * rate * 2.0f);
        mHopSpeed = 2.0f * rate * 2.0f;
    }
}

void EnemyHockBock::executeReaction()
{
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_Standby) {
        if (mLife > 0) {
            if (mStaysInSand) {
                mStateMachine.change(cState_EscapeAttack);
                return;
            }
            if ((u8)reaction->mStateMachine.mPrevState == 0xF) {
                playJumpAnim(0.0f);
                mStateMachine.change(cState_Separate);
                return;
            }
            u32 angle = getRandom()->getU32();
            mTargetAngle = angle;
            makeVector(&mMoveDirection, angle, 1.0f);
            mMoveDirection.y = 0.0f;
            mMoveDirection.normalize();
            mMoveDirection.y = 0.0f;
            playJumpAnim(0.0f);
            mStateMachine.change(cState_TouchDown);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyHockBock::executeSeparate()
{
    mStateMachine.change(cState_TouchDown);
}

// Puts the bodies on top of each other along the tilted axis, and the head on the last one.
void EnemyHockBock::updateStack()
{
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f headOffset6;
    sead::Vector3f vector14;
    sead::Vector3f headOffset5;
    sead::Vector3f vector13;
    sead::Vector3f offset4;
    sead::Vector3f headOffset4;
    sead::Vector3f vector12;
    sead::Vector3f offset3;
    sead::Vector3f headOffset3;
    sead::Vector3f vector11;
    sead::Vector3f scale;
    sead::Vector3f vector10;
    sead::Vector3f offset2;
    sead::Vector3f headOffset2;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    s32 be8[3];
    sead::Vector3f scale2;
    sead::Vector3f tiltStep;
    sead::Vector3f vector6;
    sead::Vector3f offset;
    sead::Vector3f up;
    sead::Vector3f headOffset;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x3;
    sead::Vector3f* vector3f6;
    sead::Vector3f* vector3f;
    f32 scale3;
    f32 vector3f5;
    EnemyHockBockBody** p;
    EnemyHockBockBody** p2;
    f32 x;
    f32 y;
    f32 z;
    f32 x21;
    sead::Vector3f* vector3f12;
    sead::Vector3f* vector3f7;
    f32 scale4;
    f32 vector3f11;
    s32 i = 0;
    s32 v = i;
    s32 bodyNum = mBodyNum;
    if (bodyNum != 0) {
        do {
            s32 bodyNumMax = mBodyNumMax;
            x = mModelPosition.x;
            y = mModelPosition.y;
            z = mModelPosition.z;
            s32 index = mFirstBody + i;
            if (bodyNumMax <= index) index -= bodyNumMax;
            EnemyHockBockBody* body = &mBodies[index];
            body->mPosition.x = x;
            body->mPosition.y = y;
            body->mPosition.z = z;
            body->mAngle = mAngle;
            s8 state = mStateMachine.mState;
            if (state != 2) {
                if (state > 2) {
                    if (state == 3 || state == 0xA) goto L3E;
                } else if (state == 0 || state == 1) {
                    goto L3E;
                }
                if (!mIsStraightening) {
                    if (!isSquashed()) {
                        x3 = 1.3f;
                        vector3f = (sead::Vector3f*)be8;
                        f32 vector3f2 = flt((s32)data_007A9258);
                        f32 vector3f3 = flt((s32)data_007A925C);
                        be8[0] = bits(sead::Vector3f::ones.x);
                        scale3 = vector3f2;
                        vector3f5 = vector3f3;
                        vector3f6 = vector3f;
                    } else {
                        x3 = 1.3f;
                        (f32&)be8[0] = 1.0f;
                        scale3 = 0.85f;
                        vector3f6 = (sead::Vector3f*)be8;
                        vector3f5 = 1.0f;
                        vector3f = vector3f6;
                    }
                    (f32&)be8[1] = scale3;
                    (f32&)be8[2] = vector3f5;
                    vector3f6->setMul(*vector3f, x3);
                    scale3 = flt(be8[1]);
                    vector3f5 = flt(be8[2]);
                    ActorModel* model = body->mModel;
                    up.x = field<f32>(model, 0xE4);
                    up.y = field<f32>(model, 0xF0);
                    up.z = field<f32>(model, 0xFC);
                    vector.setMul(up, 0.6f);
                    vector2 = vector;
                    vector7.setMul(vector2, (f32)v);
                    vector3 = vector7;
                    vector11.setMul(vector3, scale3);
                    offset = vector11;
                    body->mPosition.setAdd(body->mPosition, offset);
                    ActorModel* model2 = body->mModel;
                    model2->mFlags |= 0x40000000;
                    model2->mScale.x = flt(be8[0]);
                    model2->mScale.y = scale3;
                    model2->mScale.z = vector3f5;
                    goto LE5;
                }
                if (!isSquashed()) {
                    x21 = 1.3f;
                    vector3f7 = (sead::Vector3f*)be8;
                    f32 vector3f8 = flt((s32)data_007A9258);
                    f32 vector3f9 = flt((s32)data_007A925C);
                    be8[0] = bits(sead::Vector3f::ones.x);
                    scale4 = vector3f8;
                    vector3f11 = vector3f9;
                    vector3f12 = vector3f7;
                } else {
                    x21 = 1.3f;
                    (f32&)be8[0] = 1.0f;
                    scale4 = 0.85f;
                    vector3f12 = (sead::Vector3f*)be8;
                    vector3f11 = 1.0f;
                    vector3f7 = vector3f12;
                }
                (f32&)be8[1] = scale4;
                (f32&)be8[2] = vector3f11;
                vector3f12->setMul(*vector3f7, x21);
                scale4 = flt(be8[1]);
                vector3f11 = flt(be8[2]);
                ActorModel* model3 = body->mModel;
                up.x = field<f32>(model3, 0xE4);
                up.y = field<f32>(model3, 0xF0);
                up.z = field<f32>(model3, 0xFC);
                s32 framesLeft = mStraightenTimer.mDuration - mStraightenTimer.mTime;
                if (framesLeft <= 1) framesLeft = 1;
                f32 y2 = up.y;
                f32 z2 = up.z;
                vector5.x = up.x;
                vector5.y = y2;
                vector5.z = z2;
                vector12.setSub(vector5, mStackDirection);
                vector4 = vector12;
                vector13.setMul(vector4, 1.0f / (f32)framesLeft);
                tiltStep = vector13;
                mStackDirection.setAdd(mStackDirection, tiltStep);
                vector14.setMul(mStackDirection, 0.6f);
                vector8 = vector14;
                vector15.setMul(vector8, (f32)v);
                vector9 = vector15;
                vector16.setMul(vector9, 1.3f);
                offset2 = vector16;
                body->mPosition.setAdd(body->mPosition, offset2);
                ActorModel* model4 = body->mModel;
                model4->mFlags |= 0x40000000;
                model4->mScale.x = flt(be8[0]);
                model4->mScale.y = scale4;
                model4->mScale.z = vector3f11;
                u32 time = mStraightenTimer.mTime;
                if (time < mStraightenTimer.mDuration) {
                    mStraightenTimer.mTime = (s32)time + 1;
                    goto LE5;
                }
                mIsStraightening = false;
                goto LE5;
            }
        L3E:;
            body->mPosition.y = y + (f32)v * 0.6f * 1.3f;
        LE5:;
            p = &mBodies;
            p2 = &mBodies;
            i++;
            if (p == p2) {
                p = (EnemyHockBockBody**)i;
                p2 = (EnemyHockBockBody**)bodyNum;
            }
            v++;
        } while (p != p2);
    }
    s8 state2 = mStateMachine.mState;
    if (state2 != 2) {
        if (state2 > 2) {
            if (state2 == 3 || state2 == 0xA) goto L112;
        } else if (state2 == 0 || state2 == 1) {
            goto L112;
        }
        if (!mIsStraightening) {
            if (!isSquashed()) {
                scale2 = *&sead::Vector3f::ones;
                scale2.setMul(scale2, 1.3f);
            } else {
                scale2.x = 1.0f;
                scale2.y = 0.85f;
                scale2.z = 1.0f;
                scale2.setMul(scale2, 1.3f);
            }
            headOffset.setMul(up, 0.6f);
            vector6 = headOffset;
            headOffset2.setMul(vector6, (f32)mBodiesLeft);
            offset3 = headOffset2;
            headOffset3.setMul(offset3, scale2.y);
            mHeadOffset = headOffset3;
            mModelScale = scale2;
            setExtraSphere(&mHeadOffset, 0, 0.5f);
            return;
        }
        if (!isSquashed()) {
            scale = *&sead::Vector3f::ones;
            scale.setMul(scale, 1.3f);
        } else {
            scale.x = 1.0f;
            scale.y = 0.85f;
            scale.z = 1.0f;
            scale.setMul(scale, 1.3f);
        }
        headOffset4.setMul(mStackDirection, 0.6f);
        vector10 = headOffset4;
        headOffset5.setMul(vector10, (f32)mBodiesLeft);
        offset4 = headOffset5;
        headOffset6.setMul(offset4, 1.3f);
        mHeadOffset = headOffset6;
        f32 y3 = scale.y;
        f32 z3 = scale.z;
        mModelScale.x = scale.x;
        mModelScale.y = y3;
        mModelScale.z = z3;
        return;
    }
L112:;
    mHeadOffset.x = 0.0f;
    mHeadOffset.z = 0.0f;
    mHeadOffset.y = (f32)mBodiesLeft * 0.6f * 1.3f;
}

void EnemyHockBock::executeTouchDown()
{
    chase(&mAngle, mTargetAngle, 0xE38E38E);
    if (isAnimFrame(getAnimFrameMax())) mStateMachine.change(cState_Jump);
}

void EnemyHockBock::createBodies()
{
    sead::Vector3f scale;
    AnimRequest animRequest;
    s32 r10;
    f32 x;
    Shadow* p2;
    s32 modelIndex = findModelIndex(0, "HockBock_Body");
    for (s32 i = 0; i < 3; i++) {
        f32 x5 = sead::Vector3f::zero.x;
        f32 y = sead::Vector3f::zero.y;
        f32 z = sead::Vector3f::zero.z;
        ActorModel* actorModel = createActorModel(mProfile, 0, 0, modelIndex, 0, 0);
        p2 = new Shadow(this, 0);
        void* shadow_ = p2;
        field<f32>(p2, 0x10) = 1.0f;
        field<f32>(p2, 0x14) = 10.0f;
        field<f32>(p2, 0x18) = 1.0f;
        (p2)->updateScale2();
        mParts.addShadow((Shadow*)shadow_);
        addModel(actorModel, 0xB, -1.0f);
        scale.setMul(mModel->mScale, 1.3f);
        f32 x22 = scale.x;
        f32 y2 = scale.y;
        f32 z2 = scale.z;
        actorModel->mFlags |= 0x40000000;
        actorModel->mScale.x = x22;
        actorModel->mScale.y = y2;
        actorModel->mScale.z = z2;
        Animator* animator = createAnimator(7, true);
        for (s32 j = 0; j < 7; j++) {
            animator->loadResource_00169688(j, sEnemyHockBockBodyAnimNames[j], mProfile->mModelResources[0]);
        }
        animator->createBuffers(-1, -1, NULL);
        animRequest.mTrackNum = 0;
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackNum = 1;
        animRequest.mBlendFrames = 0xA;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        r10 |= 0xFF;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        field<s32>(&animRequest, 0x20) = r10;
        animator->play(&animRequest);
        s32 bodyNum = mBodyNum;
        s32 bodyNumMax = mBodyNumMax;
        if (bodyNum < bodyNumMax) {
            mBodyNum = bodyNum + 1;
            s32 index = bodyNum + mFirstBody;
            if (index >= bodyNumMax) index -= bodyNumMax;
            EnemyHockBockBody* body = &mBodies[index];
            body->mPosition.x = x5;
            body->mPosition.y = y;
            body->mPosition.z = z;
            body->mOffset.x = x5;
            body->mOffset.y = y;
            body->mOffset.z = z;
            body->mAnim = animator;
            body->mModel = actorModel;
            body->mShadow = (Shadow*)shadow_;
            body->mAngle = 0;
        }
    }
}

f32 EnemyHockBock::getDamageRate(HitInfo* hit)
{
    return mBodiesLeft != 0 ? 0.0f : 1.0f;
}

void EnemyHockBock::executeDiveGround()
{
    sead::Vector3f toPlayer;
    u32 nextPoint;
    if ((s32)mStateMachine.mTimer == 0xA && mRail) {
        s32 i = 0;
        s32 v = i;
        do {
            sead::Random* random = getRandom();
            nextPoint = random->getU32(mRailPointNum);
            if (mRailPoint != (s32)nextPoint) break;
            v++;
            i++;
        } while (v < 0x1E);
        if (i == 0x1E) {
            s32 railPoint = mRailPoint;
            nextPoint = railPoint == mRailPointNum - 1 ? railPoint - 1 : railPoint + 1;
        }
        mNextRailPoint = nextPoint;
        Rail* rail = mRail;
        RailPoint** p = rail->mPoints.ptrs();
        RailPoint* point = p && (u32)rail->mPoints.mPtrNum > nextPoint ? p[nextPoint] : NULL;
        f32 x = point->mPosition.x;
        f32 z = point->mPosition.z;
        f32 height = point->mPosition.y - 4.0f;
        mPrevPosition.x = x;
        mPrevPosition.y = height;
        mPrevPosition.z = z;
        mPosition.x = x;
        mPosition.y = height;
        mPosition.z = z;
        mModelPosition.x = x;
        mModelPosition.y = height;
        mModelPosition.z = z;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer);
    chaseRate(&mAngle, playerAngle, 0, sEnemyHockBockTurnMax, 0.1f);
    if ((s32)mStateMachine.mTimer > 0x78) mStateMachine.change(cState_InGround);
}

void EnemyHockBock::executeRefrectWall()
{
    mStateMachine.change(mStateMachine.mPrevState);
}

void EnemyHockBock::executeEscapeAttack()
{
    sead::Vector3f toPlayer;
    u32 nextPoint;
    if ((s32)mStateMachine.mTimer == 0xA && mRail) {
        s32 i = 0;
        s32 v = i;
        do {
            sead::Random* random = getRandom();
            nextPoint = random->getU32(mRailPointNum);
            if (mRailPoint != (s32)nextPoint) break;
            v++;
            i++;
        } while (v < 0x1E);
        if (i == 0x1E) {
            s32 railPoint = mRailPoint;
            nextPoint = railPoint == mRailPointNum - 1 ? railPoint - 1 : railPoint + 1;
        }
        mNextRailPoint = nextPoint;
        Rail* rail = mRail;
        RailPoint** p = rail->mPoints.ptrs();
        RailPoint* point = p && (u32)rail->mPoints.mPtrNum > nextPoint ? p[nextPoint] : NULL;
        f32 x = point->mPosition.x;
        f32 z = point->mPosition.z;
        f32 height = point->mPosition.y - 4.0f;
        mPrevPosition.x = x;
        mPrevPosition.y = height;
        mPrevPosition.z = z;
        mPosition.x = x;
        mPosition.y = height;
        mPosition.z = z;
        mModelPosition.x = x;
        mModelPosition.y = height;
        mModelPosition.z = z;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer);
    chaseRate(&mAngle, playerAngle, 0, sEnemyHockBockTurnMax, 0.1f);
    if ((s32)mStateMachine.mTimer > 0x78) mStateMachine.change(cState_InGround);
}

void EnemyHockBock::exitInGround(s32 next)
{

}

void EnemyHockBock::exitSeparate(s32 next)
{
    mEnemyFlags |= 0x38C;
}

void EnemyHockBock::executeInSandPillar()
{
    if (!sActorMgr->mTable.findById(mSandDiver.mSandPillarId)) {
        mStateMachine.change(cState_Fall);
        mIsStraightening = true;
    }
}

void EnemyHockBock::enterInGround()
{
    mRailPoint = mNextRailPoint;
    mSandDiver.dive(0x28, 2.8f);
    mInGroundTimer.mDuration = 0x3C;
    mInGroundTimer.mRate = 0.016666668f;
    mInGroundTimer.mTime = 0;
    mEnemyFlags |= 0x8E;
}

void EnemyHockBock::enterReaction()
{

}

void EnemyHockBock::enterSeparate()
{
    sead::Vector3f offset2;
    sead::Vector3f position;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f offset;
    sead::Vector3f up;
    f32 x;
    f32 y;
    f32 z;
    s32 firstBody = mFirstBody;
    s32 bodyNumMax = mBodyNumMax;
    EnemyHockBockBody* bodies = mBodies;
    if (bodyNumMax <= firstBody) firstBody -= bodyNumMax;
    ActorModel* model = bodies[firstBody].mModel;
    up.x = field<f32>(model, 0xE4);
    up.y = field<f32>(model, 0xF0);
    up.z = field<f32>(model, 0xFC);
    bool squashed = isSquashed();
    y = mPosition.y;
    z = mPosition.z;
    position.x = mPosition.x;
    position.y = y;
    position.z = z;
    offset.setMul(up, 0.6f);
    vector = offset;
    offset2.setMul(vector, squashed ? 0.85f : 1.0f);
    vector2 = offset2;
    position.setAdd(position, vector2);
    mPrevPosition = position;
    mPosition = position;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~0x38C;
}

void EnemyHockBock::updateHopStartHeight()
{
    s32 query[11];
    f32 y;
    f32 x;
    mGroundCheckStart = mPosition;
    mGroundCheckStart.y += 1.0f;
    y = mPosition.y;
    f32 z = mPosition.z;
    mGroundCheckEnd.x = mPosition.x;
    mGroundCheckEnd.y = y;
    mGroundCheckEnd.z = z;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x7F;
    field<s32>(query, 0x1C) = (s32)&mGroundCheckEnd;
    field<s32>(query, 0x20) = (s32)&mGroundCheckStart;
    sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    mHopStartHeight = mGroundCheckEnd.y;
}

void EnemyHockBock::exitTouchDown(s32 next)
{
    mEnemyFlags |= 0x300;
}

void EnemyHockBock::enterTouchDown()
{
    s32 handle[2];
    f32 x;
    mEnemyFlags |= 0x38C;
    updateHopStartHeight();
    if (!mEventPlayer.mEffects) {
        mLandEffect.mEvent = NULL;
        mLandEffect.mId = 0;
    } else {
        xlink::EventELink* event = mLandEffect.mEvent;
        if (event && event->mId == mLandEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Land");
        mLandEffect = (*(xlink::HandleELink*)handle);
    }
    xlink::EventELink* newEvent = mLandEffect.mEvent;
    if (newEvent && newEvent->mId == mLandEffect.mId) newEvent->setPosition(&mPosition);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHockBock::playJumpAnim(f32 frame)
{
    AnimRequest animRequest;
    s32 r8;
    s32 i = 0;
    s32 v = i;
    s32 bodyNum = mBodyNum;
    if (getAnim() == 1) return;
    while (&mBodies != &mBodies || i != bodyNum) {
        s32 bodyNumMax = mBodyNumMax;
        s32 index = mFirstBody + i;
        if (bodyNumMax <= index) index -= bodyNumMax;
        EnemyHockBockBody* body = &mBodies[index];
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mAnim = 1;
        r8 |= 0xFF;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest, 0x20) = r8;
        body->mAnim->play(&animRequest);
        s32 bodyIndex = v;
        i++;
        v++;
        AnimTrack* tracks = body->mAnim->mTracks;
        f32 bodyFrame = (f32)mBodiesLeft + frame - (f32)bodyIndex;
        if (tracks->mFrame != bodyFrame) {
            tracks->mFrame = bodyFrame;
            tracks->mIsFrameSet = true;
        }
    }
    playAnim(1, -1, 0);
    setAnimFrame(frame);
}

void EnemyHockBock::playLiftAnim()
{
    AnimRequest animRequest;
    s32 r7;
    s32 i = 0;
    s32 bodyNum = mBodyNum;
    if (getAnim() == 5) return;
    while (&mBodies != &mBodies || i != bodyNum) {
        s32 bodyNumMax = mBodyNumMax;
        EnemyHockBockBody* bodies = mBodies;
        s32 index = mFirstBody + i;
        if (bodyNumMax <= index) index -= bodyNumMax;
        EnemyHockBockBody* body = &bodies[index];
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mAnim = 5;
        r7 |= 0xFF;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&animRequest, 0x20) = r7;
        body->mAnim->play(&animRequest);
        i++;
        AnimTrack* tracks = body->mAnim->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
    }
    playAnim(5, -1, 0);
    setAnimFrame(0.0f);
}

void EnemyHockBock::exitDiveGround(s32 next)
{
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyHockBock::enterDiveGround()
{
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
    mSandDiver.dive(0xA, 4.0f);
}

void EnemyHockBock::exitRefrectWall(s32 next)
{

}

void EnemyHockBock::enterRefrectWall()
{

}

bool EnemyHockBock::isInRange()
{
    bool v = EnemyBase::isInRange();
    mIsInRange = v;
    return v;
}

void EnemyHockBock::exitInSandPillar(s32 next)
{

}

void EnemyHockBock::enterEscapeAttack()
{
    mEnemyFlags &= ~0x8E;
    mSandDiver.dive(0xA, 4.0f);
}

void EnemyHockBock::enterInSandPillar()
{
    playLiftAnim();
    mEnemyFlags &= ~0x8C;
}

void EnemyHockBock::updateBodyModels()
{
    EnemyHockBockBody** p4;
    EnemyHockBockBody** p5;
    s32 bodyNum = mBodyNum;
    s32 i = 0;
    updateBodyAnims();
    EnemyHockBockBody** p = &mBodies;
    EnemyHockBockBody** p2 = &mBodies;
    if (p == p2) {
        p = (EnemyHockBockBody**)i;
        p2 = (EnemyHockBockBody**)bodyNum;
    }
    EnemyHockBockBody** p3 = &mBodies;
    if (p != p2) {
        do {
            EnemyHockBockBody* p32 = p3[1];
            s32 index = mFirstBody + i;
            if ((s32)p32 <= index) index -= (s32)p32;
            EnemyHockBockBody* body = &mBodies[index];
            body->mPosition.setAdd(body->mPosition, body->mOffset);
            ActorModel* model = body->mModel;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, body->mAngle, &body->mPosition);
            body->mModel->updateMatrix();
            body->mShadow->setPosition(&body->mPosition);
            p4 = &mBodies;
            p5 = &mBodies;
            i++;
            if (p4 == p5) {
                p4 = (EnemyHockBockBody**)i;
                p5 = (EnemyHockBockBody**)bodyNum;
            }
            p3 = &mBodies;
        } while (p4 != p5);
    }
}

// During the first and last frames of the jump animation it is pressed together.
bool EnemyHockBock::isSquashed()
{
    f32 frame;
    if (getAnim() == 1) {
        if (mBodyNum <= 0) {
            frame = getAnimFrame();
        } else {
            s32 bodyNumMax = mBodyNumMax;
            s32 firstBody = mFirstBody;
            EnemyHockBockBody* bodies = mBodies;
            if (bodyNumMax <= firstBody) firstBody -= bodyNumMax;
            frame = bodies[firstBody].mAnim->mTracks->mFrame;
        }
        if ((frame >= 0.0f && frame <= 1.0f) || (u32)(bits(frame) + (s32)(s32)0xBE180000) <= 0x80000) return true;
    }
    return false;
}

void EnemyHockBock::updateBodyAnims()
{
    u8 bodyAnimFlags = mBodyAnimFlags;
    mBodyAnimFlags = (mEnemyFlags & 0x300) != 0 ? bodyAnimFlags | 1 : bodyAnimFlags & ~1;
    if ((mReaction->mFlags & 1) != 0) mBodyAnimFlags &= ~1;
    s32 anim = getAnim();
    if (anim == 3) mBodyAnimFlags &= ~1;
    if ((mBodyAnimFlags & 1) != 0) {
        s32 i = 0;
        s32 bodyNum = mBodyNum;
        if (bodyNum != 0) {
            do {
                s32 bodyNumMax = mBodyNumMax;
                s32 index = mFirstBody + i;
                if (bodyNumMax <= index) index -= bodyNumMax;
                EnemyHockBockBody* body = &mBodies[index];
                body->mAnim->update();
                body->mAnim->apply(body->mModel, 0);
                i++;
            } while (&mBodies != &mBodies || i != bodyNum);
        }
    }
}

bool EnemyHockBock::isNearGround()
{
    s32 query[11];
    mGroundCheckStart = mModelPosition;
    mGroundCheckEnd = mModelPosition;
    mGroundCheckStart.y += 0.1f;
    mGroundCheckEnd.y -= 2.5f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x7F;
    field<s32>(query, 0x1C) = (s32)&mGroundCheckEnd;
    field<s32>(query, 0x20) = (s32)&mGroundCheckStart;
    s32 isNear = sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    if (isNear != 0) {
        f32 height = mModelPosition.y - mGroundCheckEnd.y;
        if (!(height > 0.0f)) height = -height;
        isNear = height < 2.0f ? 1 : 0;
    }
    return isNear;
}

void EnemyHockBock::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_SandPillarLiftUp) return;
    playLiftAnim();
}

EnemyReactionKind EnemyHockBock::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 param[177];
    sead::Matrix33f tiltMatrix;
    sead::Vector3f direction;
    sead::Vector3f offset;
    EnemyReactionKind result = reaction;
    if ((u8)mStateMachine.mState == cState_InGround && result == cRT_AttackBack) {
        result = cRT_None;
    } else {
        s8 kind = damage->mKind;
        if (mStaysInSand) {
            EnemyReactionKind v2 = (EnemyReactionKind)kind;
            s32 v3 = 16;
            if (v2 != v3) {
                v2 = result;
                v3 = 0xA;
            }
            if (v2 == v3) {
                mStateMachine.change(cState_DiveGround);
                return cRT_None;
            }
        }
        if (mBodiesLeft > 0) {
            s32 reactionKind = (u8)result;
            if ((reactionKind == 0x1E || (u32)(reactionKind - 0xE) <= 3) && mLife > 0) {
                s32 firstBody = mFirstBody;
                s32 bodyNumMax = mBodyNumMax;
                if (bodyNumMax <= firstBody) firstBody -= bodyNumMax;
                EnemyHockBockBody* body = &mBodies[firstBody];
                mParts.removeModel(body->mModel);
                mParts.removeShadow(body->mShadow);
                body->mModel->setVisible(false);
                body->mShadow->setVisible(false);
                playSE(sead::SafeString("SE_EN_DAMAGE"), NULL);
                s32 bodyNum = mBodyNum;
                if (bodyNum > 0) {
                    bodyNum--;
                    s32 nextBody = mFirstBody + 1;
                    s32 v17 = mBodyNumMax;
                    mFirstBody = nextBody;
                    if (nextBody >= v17) mFirstBody = 0;
                    mBodyNum = bodyNum;
                }
                mBodiesLeft = bodyNum;
                mHitDirection = damage->mDirection;
                ActorProfile* paramProfile = mParamProfile;
                s32 args = (u16)mArgs[1];
                f32 id = flt(mId);
                ((ActorParam*)param)->mAngleY = 0;
                ((ActorParam*)param)->mAngleZ = 0;
                ((ActorParam*)param)->mAngleX = 0;
                ((ActorParam*)param)->mPlacementType = 0;
                ((ActorParam*)param)->mParentId = 0;
                field<s32>(((ActorParam*)param), 0x2C0) = 0;
                ((ActorParam*)param)->reset();
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyHockBockBullet);
                (f32&)((ActorParam*)param)->mParentId = id;
                makeVector(&direction, body->mAngle, 1.0f);
                direction.y = 0.0f;
                sWorldRenderer->makeTiltMatrix(&tiltMatrix, &direction, paramProfile->mShapeTable.mTiltBackRate, paramProfile->mShapeTable.mTiltFrontRate);
                transformVector(&offset, &tiltMatrix, &sEnemyHockBockBulletOffset);
                ((ActorParam*)param)->mPosition.setAdd(offset, body->mPosition);
                s32 angle = body->mAngle;
                ((ActorParam*)param)->mArgs[1] = args;
                ((ActorParam*)param)->mAngleY = angle;
                sActorMgr->requestSpawn(((ActorParam*)param));
                mPushWaitTimer.mDuration = 0x14;
                mPushWaitTimer.mRate = 0.05f;
                mPushWaitTimer.mTime = 0;
                mHitWaitTimer.mDuration = 0x3C;
                mHitWaitTimer.mRate = 0.016666668f;
                result = cRT_SmallKnockBack;
                mHitWaitTimer.mTime = 0;
            }
        }
    }
    return result;
}

EnemyHockBockBody::EnemyHockBockBody()
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPosition.x = sead::Vector3f::zero.x;
    mPosition.y = y;
    mPosition.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = y2;
    mOffset.z = z2;
    mModel = NULL;
    mAnim = NULL;
    mShadow = NULL;
    mAngle = 0;
}

void EnemyHockBock::calc()
{
    bool isActive = updateDamage();
    if (isActive) {
        s8 state = mStateMachine.mState;
        if (state != 0xB && state != 0xC && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mModelPosition = mPosition;
        mStateMachine.execute();
        mVelocity.y = getMaxFallSpeed() * -1.5f;
        u32 pushWaitTime = mPushWaitTimer.mTime;
        if (pushWaitTime < mPushWaitTimer.mDuration) mPushWaitTimer.mTime = (s32)pushWaitTime + 1;
        u32 hitWaitTime = mHitWaitTimer.mTime;
        if (hitWaitTime < mHitWaitTimer.mDuration) mHitWaitTimer.mTime = (s32)hitWaitTime + 1;
        f32 height = mPosition.y - mModelPosition.y;
        if (!(height > 0.0f)) height = -height;
        s32 enemyFlags = mEnemyFlags;
        mEnemyFlags = height > 2.5f ? enemyFlags & ~4 : enemyFlags | 4;
        mSandDiver.update();
        s32 isAboveSand = mSandDiver.mState >= cSandDiverState_Above ? 1 : 0;
        s32 enemyFlags2 = mEnemyFlags;
        mEnemyFlags = isAboveSand != 0 ? enemyFlags2 | 16 : enemyFlags2 & ~16;
        stopFall(&mVelocity.y);
        move();
        updateCollision();
        mSandDiver.collide(&mVelocity);
        if (mHasBounced) {
            u32 bounceTime = mBounceTimer.mTime;
            if (bounceTime < mBounceTimer.mDuration) {
                mBounceTimer.mTime = (s32)bounceTime + 1;
            } else {
                mHasBounced = false;
            }
        }
    }
}

void EnemyHockBock::executeDie()
{
    if (mBulletNum <= 0) mIsDead = true;
}

// The hop is a parabola over the frames of the jump animation, which pauses in the middle until the ground is near.
void EnemyHockBock::executeFly()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 query[15];
    s32 b84[11];
    sead::Vector3f vector;
    s32 start[3];
    s32 end[3];
    sead::Vector3f step;
    f32 x = getAnimFrame();
    f32 progress = x / getAnimFrameMax();
    step.setMul(mMoveDirection, 0.15f);
    vector = step;
    vector2.setMul(vector, 1.0f - progress);
    f32 y = vector2.y;
    f32 z = vector2.z;
    mVelocity.x = vector2.x;
    mVelocity.y = y;
    mVelocity.z = z;
    s32 frame = mHopFrame;
    mModelPosition = mPosition;
    mModelPosition.y = mHopAcceleration * ((f32)frame * (f32)frame) + mHopSpeed * (f32)frame + mHopStartHeight;
    mHopFrame++;
    chase(&mAngle, mTargetAngle, 0xE38E38E);
    field<s16>(b84, 0x10) = -1;
    field<s32>(b84, 0x0) = 0;
    field<s32>(b84, 0x4) = 0;
    field<s32>(b84, 0x8) = 0;
    field<s32>(b84, 0xC) = 0;
    field<s32>(b84, 0x14) = 0xFF;
    field<s32>(b84, 0x18) = 0;
    field<s32>(b84, 0x1C) = 0;
    field<s32>(b84, 0x20) = 0;
    field<f32>(b84, 0x24) = 0.0f;
    field<u8>(b84, 0x28) = 0;
    field<u8>(b84, 0x29) = 1;
    memcpy(query, b84, 0x2A);
    field<f32>(query, 0x2C) = 0.0f;
    vector3 = *&sead::Vector3f::zero;
    s32 x9 = bits(mPosition.x);
    s32 y2 = bits(mPosition.y);
    s32 z2 = bits(mPosition.z);
    field<s32>(start, 0x0) = x9;
    field<s32>(start, 0x8) = z2;
    field<s32>(end, 0x0) = x9;
    field<s32>(end, 0x4) = y2;
    field<s32>(end, 0x8) = z2;
    field<f32>(start, 0x4) = flt(y2) + 0.1f;
    field<f32>(end, 0x4) = flt(y2) - 0.1f;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x0) = 0;
    field<f32>(query, 0x2C) = 0.1f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.0f;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0x14) = 0x7F;
    field<s32>(query, 0xC) = 0;
    field<u16>(query, 0x10) = (u16)mRoom;
    if (sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f)) {
        mIsGroundBelow = true;
    } else {
        mIsGroundBelow = false;
    }
    if (!mHasPausedHopAnim && getAnimFrame() > 15.0f) {
        mEnemyFlags &= ~0x300;
        mHasPausedHopAnim = true;
    }
    if ((mEnemyFlags & 0x300) == 0) {
        u32 time = mGroundCheckTimer.mTime;
        if (mGroundCheckTimer.mDuration > time) {
            mGroundCheckTimer.mTime = (s32)time + 1;
        } else {
            if (isNearGround()) mEnemyFlags |= 0x300;
            mGroundCheckTimer.mDuration = 2;
            mGroundCheckTimer.mRate = 0.5f;
            mGroundCheckTimer.mTime = 0;
        }
    }
    EnemyHockBock* y3 = this;
    if (mModelPosition.y <= mPosition.y) {
        y3 = (EnemyHockBock*)y3->isOnGround();
        if (y3) {
            mStateMachine.change(cState_TouchDown);
            y3 = (EnemyHockBock*)bits(mPosition.y);
            mHopStartHeight = flt((s32)y3);
        }
    }
}

bool EnemyHockBock::onCollide(ContactInfo* contact)
{
    sead::Vector3f normal;
    sead::Vector3f vector;
    sead::Vector3f reflection;
    if (!mHasBounced && (u8)mStateMachine.mState == cState_Fly) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f && mIsGroundBelow) {
            f32 x = contact->mNormal.x;
            f32 y2 = contact->mNormal.y;
            f32 z = contact->mNormal.z;
            normal.x = x;
            normal.y = y2;
            normal.z = z;
            normal.y = 0.0f;
            reflection.setMul(normal, (mMoveDirection.x * x + mMoveDirection.y * 0.0f + mMoveDirection.z * normal.z) * 2.0f);
            vector = reflection;
            mMoveDirection.setSub(mMoveDirection, vector);
            mMoveDirection.normalize();
            mTargetAngle = angleOf(mMoveDirection);
            mHasBounced = true;
            mBounceTimer.mDuration = 5;
            mBounceTimer.mRate = 0.2f;
            mBounceTimer.mTime = 0;
            f32 offsetX = mHopTarget.x - contact->mPosition.x;
            mHopTarget.x = offsetX;
            f32 offsetZ = mHopTarget.z - contact->mPosition.z;
            mHopTarget.z = offsetZ;
            if ((offsetX < 0.0f && contact->mNormal.x > 0.0f) || (contact->mNormal.x < 0.0f && offsetX > 0.0f)) mHopTarget.x = -offsetX;
            if ((offsetZ < 0.0f && contact->mNormal.z > 0.0f) || (contact->mNormal.z < 0.0f && offsetZ > 0.0f)) mHopTarget.z = -offsetZ;
            mHopTarget.x += contact->mPosition.x;
            mHopTarget.z += contact->mPosition.z;
        }
    }
    return EnemyBase::onCollide(contact);
}

bool EnemyHockBock::filterPush(ContactInfo* contact)
{
    if (mPushWaitTimer.mTime < mPushWaitTimer.mDuration) return false;
    return EnemyBase::filterPush(contact);
}

void EnemyHockBock::executeFall()
{
    if (isOnGround()) {
        mStateMachine.change(cState_TouchDown);
        mHopStartHeight = mPosition.y;
    }
    u32 time = mGroundCheckTimer.mTime;
    if (mGroundCheckTimer.mDuration > time) {
        mGroundCheckTimer.mTime = (s32)time + 1;
    } else {
        if (isNearGround()) playJumpAnim(20.0f);
        mGroundCheckTimer.mDuration = 2;
        mGroundCheckTimer.mRate = 0.5f;
        mGroundCheckTimer.mTime = 0;
    }
}

void EnemyHockBock::executeJump()
{
    f32 frame = getAnimFrame();
    f32 height = mHopAcceleration * (frame * frame) + mHopSpeed * frame + mHopStartHeight;
    mModelPosition.y = height;
    if (!(height <= mPosition.y) || !isOnGround()) {
        mStateMachine.change(cState_Fly);
        return;
    }
    chase(&mAngle, mTargetAngle, 0xE38E38E);
}

EnemyHockBock::EnemyHockBock(ActorParam* param)
    : EnemyBase(param, &sEnemyHockBockParam), mSandDiver(this, &mPosition, false, 4.0f, 0.5f)
{
    sead::Vector3f vector;
    f32 x;
    f32 y;
    f32 z;
    void* rail;
    mStateMachine.mOwner = NULL;
    mBodies = NULL;
    mBodyNumMax = 0;
    mFirstBody = 0;
    mBodyNum = 0;
    if (mBodyBuffer) {
        mBodyNum = 0;
        mBodies = &mBodyBuffer[0];
        mBodyNumMax = 3;
        mFirstBody = 0;
    }
    mHeadOffset = *&sead::Vector3f::zero;
    unk9F0 = *&sead::Vector3f::zero;
    mMoveDirection = *&sead::Vector3f::zero;
    mHitDirection = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::ey.x;
    f32 vector3f = flt((s32)data_007A9240);
    mStackDirection.z = flt((s32)data_007A9244);
    mStackDirection.x = x5;
    mStackDirection.y = vector3f;
    mGroundCheckEnd = *&sead::Vector3f::zero;
    mGroundCheckStart = *&sead::Vector3f::zero;
    f32 x6 = mPosition.x;
    y = mPosition.y;
    mModelPosition.z = mPosition.z;
    mModelPosition.x = x6;
    mModelPosition.y = y;
    mHopAcceleration = 0.0f;
    mHopSpeed = 0.0f;
    mHopStartHeight = 0.0f;
    mRail = NULL;
    mRailPointNum = 0;
    mRailPoint = 0;
    mNextRailPoint = 0;
    unkA60 = 0.0f;
    mTargetAngle = 0;
    mLandEffect.mEvent = NULL;
    unkA70 = 0;
    f32 y2 = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mNormalBodyOffset.x = sead::Vector3f::zero.x;
    mNormalBodyOffset.y = y2;
    mNormalBodyOffset.z = z;
    f32 x7 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mBodiesLeft = 3;
    mBulletNum = 0;
    unkA94.mTime = 0;
    unkA94.mDuration = 0;
    mNormalBodySize.x = x7;
    mNormalBodySize.y = y3;
    mNormalBodySize.z = z2;
    unkA94.mRate = 1.0f;
    mBounceTimer.mTime = 0;
    mBounceTimer.mDuration = 0;
    mBounceTimer.mRate = 1.0f;
    mStraightenTimer.mDuration = 0x1C2;
    mStraightenTimer.mTime = 0;
    mStraightenTimer.mRate = 1.0f;
    mInGroundTimer.mTime = 0;
    mInGroundTimer.mDuration = 0;
    mInGroundTimer.mRate = 1.0f;
    unkAC4.mTime = 0;
    unkAC4.mDuration = 0;
    unkAC4.mRate = 1.0f;
    mGroundCheckTimer.mTime = 0;
    mGroundCheckTimer.mDuration = 0;
    mGroundCheckTimer.mRate = 1.0f;
    mPushWaitTimer.mTime = 0;
    mPushWaitTimer.mDuration = 0;
    mPushWaitTimer.mRate = 1.0f;
    mHitWaitTimer.mTime = 0;
    mHitWaitTimer.mDuration = 0;
    mHitWaitTimer.mRate = 1.0f;
    mHopFrame = 0;
    copy<2>((void*)mOwnHitDelegate.mFunction, (void*)data_00696DD8);
    mOwnHitDelegate.mOwner = this;
    s32 v2 = data_00696DE0;
    s32 v3 = data_00696DE4;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v2;
    mCollideDelegate.mFunction[1] = v3;
    s32 v4 = data_00696DE8;
    mOwnPushFilter.mFunction[1] = data_00696DEC;
    mOwnPushFilter.mOwner = this;
    mOwnPushFilter.mFunction[0] = v4;
    s32 v6 = data_00696DF0;
    s32 v5 = data_00696DF4;
    mGroundDelegate.mOwner = this;
    mGroundDelegate.mFunction[0] = v6;
    mGroundDelegate.mFunction[1] = v5;
    mHasBounced = false;
    mHasPausedHopAnim = false;
    mIsInRange = false;
    mIsStraightening = false;
    mIsGroundBelow = false;
    mStaysInSand = false;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y4 = sead::Vector3f::zero.y;
    mHopTarget.z = sead::Vector3f::zero.z;
    mHopTarget.x = x8;
    mHopTarget.y = y4;
    mBodyAnimFlags = 0;
    mModelScale.x = 1.3f;
    mModelScale.y = 1.3f;
    mModelScale.z = 1.3f;
    createBodies();
    updateStack();
    updateBodyModels();
    createAnim(6);
    for (s32 i = 0; i < 6; i++) {
        addAnim(i, sEnemyHockBockAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Standby, "cState_Standby", &EnemyHockBock::enterStandby, &EnemyHockBock::executeStandby, &EnemyHockBock::exitStandby);
    mStateMachine.registerState(cState_InGround, "cState_InGround", &EnemyHockBock::enterInGround, &EnemyHockBock::executeInGround, &EnemyHockBock::exitInGround);
    mStateMachine.registerState(cState_EscapeAttack, "cState_EscapeAttack", &EnemyHockBock::enterEscapeAttack, &EnemyHockBock::executeEscapeAttack, NULL);
    mStateMachine.registerState(cState_InSandPillar, "cState_InSandPillar", &EnemyHockBock::enterInSandPillar, &EnemyHockBock::executeInSandPillar, &EnemyHockBock::exitInSandPillar);
    mStateMachine.registerState(cState_Separate, "cState_Separate", &EnemyHockBock::enterSeparate, &EnemyHockBock::executeSeparate, &EnemyHockBock::exitSeparate);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyHockBock::enterFall, &EnemyHockBock::executeFall, &EnemyHockBock::exitFall);
    mStateMachine.registerState(cState_TouchDown, "cState_TouchDown", &EnemyHockBock::enterTouchDown, &EnemyHockBock::executeTouchDown, &EnemyHockBock::exitTouchDown);
    mStateMachine.registerState(cState_RefrectWall, "cState_RefrectWall", &EnemyHockBock::enterRefrectWall, &EnemyHockBock::executeRefrectWall, &EnemyHockBock::exitRefrectWall);
    mStateMachine.registerState(cState_Jump, "cState_Jump", &EnemyHockBock::enterJump, &EnemyHockBock::executeJump, NULL);
    mStateMachine.registerState(cState_Fly, "cState_Fly", &EnemyHockBock::enterFly, &EnemyHockBock::executeFly, &EnemyHockBock::exitFly);
    mStateMachine.registerState(cState_DiveGround, "cState_DiveGround", &EnemyHockBock::enterDiveGround, &EnemyHockBock::executeDiveGround, &EnemyHockBock::exitDiveGround);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHockBock::enterReaction, &EnemyHockBock::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHockBock::enterDie, &EnemyHockBock::executeDie, NULL);
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_InGround);
    } else {
        bool v25 = isFlagOn(0);
        if (v25) {
            mIsDead = true;
        } else {
            mSandDiver.hide();
            mStateMachine.change(cState_Standby);
        }
    }
    s32 railNumber = param->mRails[0];
    if (railNumber >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        bool v31 = sMapMgr2->hasRails();
        if ((v31 ^ 1) == 0) {
            sead::PtrArrayImpl* railArray = sMapMgr2->getRails();
            if ((u32)railArray->mPtrNum > (u32)railNumber) {
                rail = railArray->mPtrs[railNumber];
                goto L29A;
            }
        }
        rail = NULL;
    L29A:;
        mRail = (Rail*)rail;
        if (rail) {
            mRailPointNum = field<s32>(rail, 0x20);
            s32 points = field<s32>(rail, 0x28);
            s32 point = points != 0 && field<s32>(rail, 0x20) != 0 ? field<s32>(points, 0x0) : 0;
            f32 x53 = field<f32>(point, 0x18);
            f32 x54 = field<f32>(point, 0x1C);
            mPosition.z = field<f32>(point, 0x20);
            mPosition.x = x53;
            mPosition.y = x54;
            mPosition.y -= 4.0f;
            mModelPosition = mPosition;
        }
    }
    mEnemyFlags |= 0x8000;
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilter;
    u32 angle = getRandom()->getU32();
    mTargetAngle = angle;
    makeVector(&mMoveDirection, angle, 1.0f);
    mMoveDirection.y = 0.0f;
    mMoveDirection.normalize();
    mMoveDirection.y = 0.0f;
    mNormalBodyOffset = mBodyOffset;
    mNormalBodySize = mBodySize;
    setShapeAttribute(mBodyShape, 0x12, 7, 1);
    setShapeAttribute(mBody2Shape, 0x12, 7, 1);
    mBodyOffset.x = 0.0f;
    mBodyOffset.y = 2.8f;
    mBodyOffset.z = 0.0f;
    mAttackOffset.x = 0.0f;
    mAttackOffset.y = 2.8f;
    mAttackOffset.z = 0.0f;
    vector = *&sead::Vector3f::ones;
    vector.setMul(vector, 1.5f);
    mBodySize = vector;
    disablePush();
    setDieKnockBack(2, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    mStunAnim = 3;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setLaunchAnim(4, -1);
    mSandDiver.mIsLiftedOnSandPillar = true;
    mSandDiver.mLiftDuration = 0x3C;
}

EnemyHockBock::~EnemyHockBock()
{

}

void EnemyHockBockBullet::enterMove()
{

}

bool EnemyHockBockBullet::onCollide(ContactInfo* contact)
{
    sead::Vector3f normal;
    sead::Vector3f vector;
    sead::Vector3f reflection;
    if (!mHasBounced) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            f32 x = contact->mNormal.x;
            f32 y2 = contact->mNormal.y;
            f32 z = contact->mNormal.z;
            normal.x = x;
            normal.y = y2;
            normal.z = z;
            normal.y = 0.0f;
            reflection.setMul(normal, (mMoveDirection.x * x + mMoveDirection.y * 0.0f + mMoveDirection.z * normal.z) * 2.0f);
            vector = reflection;
            mMoveDirection.setSub(mMoveDirection, vector);
            mMoveDirection.normalize();
            mMoveDirection.y = 0.0f;
            mHasBounced = true;
            mBounceTimer.mDuration = 5;
            mBounceTimer.mRate = 0.2f;
            mBounceTimer.mTime = 0;
            playAnim(6, -1, 0);
        }
    }
    return EnemyBase::onCollide(contact);
}

bool EnemyHockBockBullet::filterPush(ContactInfo* contact)
{
    if (mLifeTimer.mTime < 0x14) return false;
    return EnemyBase::filterPush(contact);
}

void EnemyHockBockBullet::executeMove()
{
    sead::Vector3f velocity;
    if (mHasBounced) {
        u32 time = mBounceTimer.mTime;
        if (time < mBounceTimer.mDuration) {
            mBounceTimer.mTime = (s32)time + 1;
        } else {
            mHasBounced = false;
        }
    }
    if ((s32)mStateMachine.mTimer == 0x14) mEnemyFlags |= 128;
    if ((u16)mArgs[1] != 0) {
        u32 time2 = mLifeTimer.mTime;
        if (mLifeTimer.mDuration > time2) {
            mLifeTimer.mTime = (s32)time2 + 1;
        } else {
            mStateMachine.change(cState_Die);
        }
    }
    velocity.setMul(mMoveDirection, 0.2f);
    mVelocity = velocity;
}

bool EnemyParts::addShadow(Shadow* shadow)
{
    if (shadow) {
        u8 shadowNum = mShadowNum;
        if (shadowNum < 7) {
            if (shadowNum != 0) {
                s32 v = shadowNum & 1;
                for (s32 i = 0; (u32)v > (u32)i; i++) {
                    if (mShadows[i] == shadow) return true;
                }
                if (shadowNum <= (u32)v) goto L21;
                for (;;) {
                    s32 v2 = (s32)((u8*)this + v * 4);
                    if ((u32)field<s32>(v2, 0x54) == (u32)(s32)shadow || (u32)field<s32>(v2, 0x58) == (u32)(s32)shadow) break;
                    v += 2;
                    if (shadowNum <= (u32)v) goto L21;
                }
                return true;
            }
        L21:;
            mShadows[shadowNum] = shadow;
            mShadowNum++;
            return true;
        }
    }
    return false;
}

void EnemyParts::clear(Collider** collider)
{
    *collider = NULL;
}

bool EnemyParts::removeModel(ActorModel* model)
{
    s32 b78[21];
    s32 v17;
    if (!model || mModelNum == 0) {
        v17 = 0;
    } else {
        __aeabi_vec_ctor_nocookie_nodtor(b78, (void*)&func_004FD414, 0xC, 7);
        u8 modelNum = mModelNum;
        s32 v2 = 0;
        if (modelNum != 0) {
            do {
                s32 v3 = v2 * 3;
                s32 v4 = (s32)((u8*)this + v3 * 4);
                v2++;
                copy<3>((void*)((s32)b78 + (v3 << 2)), (void*)v4);
                field<s32>(v4, 0x0) = 0;
                field<u8>(v4, 0x4) = 0xB;
                field<f32>(v4, 0x8) = 1.0f;
            } while (modelNum > (u32)v2);
        }
        s32 v5 = 0;
        mModelNum = 0;
        s32 v6 = v5;
        if (modelNum != 0) {
            do {
                s32 v7 = (s32)b78 + v6 * 0xC;
                s32 v8 = field<s32>(v7, 0x0);
                if (v8 == 0 || (u32)v8 == (u32)(s32)model) {
                    v5 = 1;
                } else {
                    u8 modelNum2 = mModelNum;
                    f32 x5 = field<f32>(v7, 0x8);
                    if (modelNum2 < 7) {
                        if (modelNum2 != 0) {
                            s32 v9 = modelNum2 & 1;
                            for (s32 i = 0; (u32)v9 > (u32)i; i++) {
                                if ((u32)(s32)mModels[i].mModel == (u32)v8) goto L70;
                            }
                            while (modelNum2 > (u32)v9) {
                                s32 v10 = v9 * 3;
                                if (field<s32>(this, v10 * 4) == v8 || field<s32>(this, v10 * 4 + 0xC) == v8) goto L70;
                                v9 += 2;
                            }
                        }
                        if (x5 >= 0.0f) field<f32>(v8, 0x134) = x5;
                        for (s32 j = 0; field<s32>(field<s32>(v8, 0x20), 0x4) > j; j++) {
                            s32 v11 = j * 0x11;
                            s32 v12 = v11 * 5;
                            s32 v13 = field<s32>(field<s32>(v8, 0x20), 0x0);
                            s32 v14 = v13 + (v12 << 2);
                            if (v13 + (v12 << 2) != 0) field<u16>(v14, 0x0) |= 0x400;
                        }
                        u8 modelNum3 = mModelNum;
                        mModels[modelNum3].mModel = (ActorModel*)v8;
                        u8 modelNum4 = mModelNum;
                        mModels[modelNum4].mFlags = field<u8>(v7, 0x4);
                        u8 modelNum5 = mModelNum;
                        mModels[modelNum5].mAlpha = x5;
                        mModelNum++;
                    }
                }
            L70:;
                v6++;
            } while (modelNum > (u32)v6);
            if (v5 != 0) {
                if ((data_0070A58C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A58C) != 0) {
                    data_0070A590 = 0xFF;
                    data_0070A591 = 0xFF;
                    data_0070A592 = 0xFF;
                    data_0070A593 = 0xFF;
                }
                model->mFlags = ((model->mFlags | 0x4000) & ~0x80000 | 0x4000) & ~0x10000;
                for (s32 k = 0; model->mMaterialStates->mNum > k; k++) {
                    model->setConstantColor(k, 2, (u32*)&data_0070A590);
                }
            }
        }
        v17 = v5;
    }
    return v17;
}

bool EnemyParts::removeShadow(Shadow* shadow)
{
    Shadow* b34[7];
    s32 v8;
    if (shadow) {
        u8 shadowNum = mShadowNum;
        if (shadowNum != 0) {
            s32 v = shadowNum & 1;
            s32 v2 = 0;
            if (v == 1) {
                v2 = 1;
                b34[0] = mShadows[0];
            }
            while ((u32)v < shadowNum) {
                v += 2;
                b34[v2] = mShadows[v2];
                b34[v2 + 1] = mShadows[v2 + 1];
                v2 += 2;
            }
            s32 v3 = 0;
            mShadowNum = 0;
            for (s32 v4 = 0; (u32)v4 < shadowNum; v4++) {
                s32 v5 = (s32)b34[v4];
                if (v5 == 0 || (u32)v5 == (u32)(s32)shadow) {
                    v3 = 1;
                } else {
                    u8 shadowNum2 = mShadowNum;
                    if (shadowNum2 < 7) {
                        if (shadowNum2 != 0) {
                            s32 v6 = shadowNum2 & 1;
                            for (s32 i = 0; (u32)v6 > (u32)i; i++) {
                                if ((u32)(s32)mShadows[i] == (u32)v5) goto L47;
                            }
                            while (shadowNum2 > (u32)v6) {
                                s32 v7 = (s32)((u8*)this + v6 * 4);
                                if (field<s32>(v7, 0x54) == v5 || field<s32>(v7, 0x58) == v5) goto L47;
                                v6 += 2;
                            }
                        }
                        mShadows[shadowNum2] = (Shadow*)v5;
                        mShadowNum++;
                    }
                }
            L47:;
            }
            v8 = v3;
            return v8;
        }
    }
    v8 = 0;
    return v8;
}
