#include "Actor/Boss/EnemyJewelRockStates1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockMask.hpp"
#include "Actor/Boss/EnemyJewelRockState.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void func_004A3948();

void EnemyJewelRock::executeBreak()
{
    sead::Vector3f position2;
    sead::Vector3f partPosition;
    f32 effects[4];
    s32 effect[2];
    sead::Matrix34f matrix;
    sead::Vector3f position;
    s32 angles[3];
    f32 x;
    s32 v3;
    applyGravity(&mVelocity.y, true, getGravity());
    s32 i = 0;
    AnimTrack* tracks = mMasks[1]->mMaterialAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        u32 time = mBreakTimer.mTime;
        if (mBreakTimer.mDuration > time) {
            mBreakTimer.mTime = (s32)time + 1;
        } else {
            for (s32 j = 0; j < 2; j++) {
                mMasks[safeIndex(j, 2)]->mModel->setVisible(j == 2 ? 1 : 0);
            }
            EnemySubModel* breakMask = mBreakMask;
            f32 progress = 1.0f;
            AnimTrack* tracks2 = breakMask->mAnimator->mTracks;
            if (!tracks2->mIsLoop) {
                f32 frame2 = tracks2->mFrame;
                if (!(tracks2->mSpeed >= 0.0f)) {
                    if (!(frame2 <= 0.0f)) goto L40;
                } else if (frame2 != tracks2->mEndFrame) {
                    goto L40;
                }
                v3 = 1;
                breakMask->mModel->setVisible(false);
                u32 duration = mBreakEndTimer.mDuration;
                if ((s32)duration != 0) {
                    u32 time2 = mBreakEndTimer.mTime;
                    if ((s32)time2 != 0) {
                        if (duration <= time2) goto L6B;
                        progress = (f32)(u32)time2 * mBreakEndTimer.mRate;
                        goto L6B;
                    }
                }
                progress = 0.0f;
            L6B:;
                if (progress != 0.0f) goto LBA;
                __aeabi_vec_ctor_nocookie_nodtor(effects, (void*)&func_004A3948, 8, 2);
                s32 v7 = i;
                position = *&sead::Vector3f::zero;
                for (;;) {
                    f32* p2 = &effects[i * 2];
                    for (;;) {
                        if (!mEventPlayer.mEffects) {
                            *p2 = flt(v7);
                            p2[1] = flt(v7);
                        } else {
                            xlink::EventELink* p22 = (xlink::EventELink*)bits(*p2);
                            if (p22 && p22->mId == bits(p2[1])) p22->fade();
                            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "MaskPartsBreak");
                            copy<2>(p2, ((xlink::HandleELink*)effect));
                        }
                        ActorModel* model = mBreakMask->mModel;
                        s32 joint = model->findJoint(sEnemyJewelRockMaskJointNames[i]);
                        sead::Matrix34f* matrix34f = &model->mSkeletonState->mMatrices[joint];
                        position2.x = matrix34f->m[0][3];
                        position2.y = matrix34f->m[1][3];
                        position2.z = matrix34f->m[2][3];
                        s32 angle = mAngle;
                        angles[0] = 0;
                        angles[1] = angle;
                        angles[2] = 0;
                        makeMatrixXYZ(&matrix, (s32*)angles, &position2);
                        s32 v15 = (s32)&effects[safeIndex(i, 2) * 2];
                        xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(v15, 0x0);
                        if (eventELink && eventELink->mId == field<s32>(v15, 0x4)) eventELink->setMatrix(&matrix);
                        i++;
                        s32 v18 = i;
                        if (v18 >= 2) goto LBA;
                        if ((u32)v18 < 2) break;
                        p2 = effects;
                    }
                }
            }
        L40:;
            v3 = 0;
            breakMask->mModel->setVisible(true);
            mBreakMask->mAnimator->mTracks->mSpeed = progress;
        LBA:;
            if (!mIsMaskBroken) {
                mIsMaskBroken = true;
                getPartPosition(&partPosition, 0);
                dropRupees(&partPosition, 0, false);
            }
            for (s32 k = 0; k < 4; k++) {
                EnemyJewelRockPart* enemyJewelRockPart = &mJewelParts[safeIndex(k + 1, 5)];
                if (enemyJewelRockPart->mLife > 0) {
                    (s32&)partPosition.x = 1;
                    damagePart(k + 1, 0x18, 0xF, bits(partPosition.x));
                }
            }
            mEvent.setActorsActive(cActorId_ObjRupee);
            if (v3 != 0) {
                u32 time3 = mBreakEndTimer.mTime;
                if (mBreakEndTimer.mDuration > time3) {
                    mBreakEndTimer.mTime = (s32)time3 + 1;
                } else {
                    mEvent.end();
                    bool v28 = mEvent.update();
                    if (v28) mStateMachine.change(0);
                }
            }
        }
    }
}

void EnemyJewelRock::executeShift()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (!sCameraMgr->isShaking()) sCameraMgr->shake(2);
    if (mLitCandleNum < 1) {
        u32 time = mShiftTimer.mTime;
        if (time >= mShiftTimer.mDuration) {
            mStateMachine.change(0xD);
            return;
        }
        mShiftTimer.mTime = (s32)time + 1;
    } else {
        u32 time2 = mCandleTimer.mTime;
        if (time2 < mCandleTimer.mDuration) {
            mCandleTimer.mTime = (s32)time2 + 1;
        } else {
            putOutCandles(false);
            mCandleTimer.mDuration = 0x3C;
            mCandleTimer.mRate = 0.016666668f;
            mCandleTimer.mTime = 0;
        }
    }
}

void EnemyJewelRock::executeSight()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (!isAnimEnd()) return;
    startMove(Actor::getPlayerPosition(), cEnemyJewelRockState_TailSt);
}

void EnemyJewelRock::executeSuffer()
{
    applyGravity(&mVelocity.y, true, getGravity());
    s32 isCameraThere = chaseRate(&mCameraTarget, mTargetPosition, 0.5f, 0.08f, 0.3f);
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.update();
    if (isCameraThere != 0) {
        if (!mIsSufferLooping) changeAnim(0x15, -1, 0);
        if (isAnimEnd() || mIsSufferLooping) {
            mIsSufferLooping = true;
            changeAnim(0x16, -1, 0);
            u32 time = mBreakTimer.mTime;
            if (mBreakTimer.mDuration > time) {
                mBreakTimer.mTime = (s32)time + 1;
            } else {
                mStateMachine.change(0xA);
            }
        }
    }
}

void EnemyJewelRock::executeTailSt()
{
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    applyGravity(&mVelocity.y, true, getGravity());
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    approach(&mAngle, angleOf(toPlayer), 0.05f);
    if ((s32)mStateMachine.mTimer > 0x78) {
        f32 x12 = getAnimFrame();
        if (x12 == getAnimFrameMax()) mStateMachine.change(5);
    }
}

void EnemyJewelRock::executeWeaken()
{
    bool v3;
    applyGravity(&mVelocity.y, true, getGravity());
    if (!mHasShownWeaken) {
        s32 isCameraThere = chaseRate(&mCameraTarget, mTargetPosition, 0.5f, 0.08f, 0.3f);
        mEvent.mCameraTarget = &mCameraTarget;
        mEvent.mCameraMode = cBossCameraMode_Target;
        v3 = mEvent.update();
        if (!v3) {
            if (isCameraThere == 0) return;
            changeAnim(16, -1, 0);
            v3 = isAnimEnd();
            if (!v3) return;
            mEvent.end();
            return;
        }
    } else {
        v3 = isAnimEnd();
        if (!v3) return;
    }
    mStateMachine.change(0);
}
