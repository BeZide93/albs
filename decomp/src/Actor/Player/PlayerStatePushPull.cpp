#include "Actor/Player/PlayerStatePushPullParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStatePushPull.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Gfx/BillboardUpright.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/AngleTables.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void PlayerStatePushPull::enter(PlayerStateChange* change)
{
    s32 wasPushPull;
    PushPullActor* actor2;
    switch (change->mState - 0x73) {
    case 0:
        if (change->mPrevGroup != 0x11) {
            s32 targetId = change->mArg[0];
            mActorId = targetId;
            Actor* actor = sActorMgr->mTable.findById(targetId);
            mActor = sead::DynamicCast<PushPullActor>(actor);
            sSoundMgr->playRandomVoice("SE_PV_HOLD", NULL);
        }
        actor2 = mActor;
        if (actor2) {
            s32 actorId = actor2->getActorId();
            if (cActorId_MojTombStairs == actorId || cActorId_MojTombNormal == actorId || cActorId_MojTombBoneA == actorId) {
                PlayerModel* model = mModel;
                mIsGrave = true;
                model->mUpperAnim.play(cPlayerAnim_WaitPushGrave, true, true, 6);
                model->mLowerAnim.play(cPlayerAnim_WaitPushGrave, true, true, 6);
            }
        }
        mPushFrames = 0;
        mPullFrames = 0;
        return;
    case 1: case 2:
        mModel->setFace(2);
        break;
    case 3:
        wasPushPull = change->mPrevGroup == 0x11 ? 1 : 0;
        mModel->setFace(2);
        if (wasPushPull == 0) {
            s32 switchId = change->mArg[0];
            mActorId = switchId;
            Actor* actor3 = sActorMgr->mTable.findById(switchId);
            mPullSwitch = sead::DynamicCast<PullSwitchBase>(actor3);
        }
        sSoundMgr->playRandomVoice("SE_PV_HOLD", NULL);
        return;
    case 4:
        break;
    default:
        return;
    }
    sSoundMgr->playRandomVoice("SE_PV_PUSH_PULL", NULL);
    return;
}

void PlayerStatePushPull::execute(PlayerStateId state, bool isInEvent)
{
    s32 work[19];
    bool isFalling;
    f32 x;
    PlayerModel* model2;
    s32 blend;
    s32 lowerAnim;
    PushPullActor* actor5;
    bool canPull;
    PlayerMover* mover;
    u8 flags;
    s32 blendFrames;
    PlayerModel* model;
    s32 waitAnim;
    s32 anim;
    s32 frames;
    bool isFalling2;
    PlayerMover* mover2;
    u8 flags2;
    PushPullActor* actor8;
    bool isReleased2;
    PushPullActor* actor;
    PushPullActor* actor9;
    bool isAtTarget2;
    PlayerInput* input2;
    bool isFalling3;
    PlayerMover* mover3;
    u8 flags3;
    PushPullActor* actor11;
    bool isReleased3;
    PushPullActor* actor12;
    bool isAtTarget3;
    PlayerInput* input3;
    sead::Vector3f* velocity;
    f32 moveZ;
    bool isFalling4;
    PlayerMover* mover4;
    u8 flags4;
    PullSwitchBase* pullSwitch;
    s32 nextState;
    PlayerInput* input4;
    bool isFalling5;
    PlayerMover* mover5;
    u8 flags5;
    PullSwitchBase* pullSwitch4;
    PlayerInput* input5;
    PlayerInput* input;
    switch (state - 0x73) {
    case 0:
        isFalling = checkFall();
        if (isFalling) goto L260;
        mover = mMover;
        flags = mover->mGround.mFlags;
        if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) goto L24C;
        actor = mActor;
        if (actor) {
            bool isReleased = actor->releasesPlayer();
            if (isReleased) {
                if (!(mInput->mStickPower > 0.0f)) goto L2C;
                goto L2A;
            }
            field<s32>(work, 0x2C) = 0;
            mActor->getHoldPosition((sead::Vector3f*)((s32)work + 0x3C), (s32*)((s32)work + 0x2C));
            approach(mAngle, field<s32>(work, 0x2C), 0.15f);
            sead::Vector3f* position = mPosition;
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x3C));
            ((sead::Vector3f*)((s32)work + 0x30))->setSub(*(sead::Vector3f*)((s32)work + 4), *position);
            copy<3>((void*)((s32)work + 0x1C), (void*)((s32)work + 0x30));
            ((sead::Vector3f*)((s32)work + 0x30))->setMul(*(sead::Vector3f*)((s32)work + 0x1C), 0.15f);
            copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x30));
            position->setAdd(*position, *(sead::Vector3f*)((s32)work + 16));
        }
        input = mInput;
        if (!(input->mStickPower > 0.0f)) {
            if ((s32)(input->mPad->mPadHold & 1) == 0) goto L24C;
        } else {
            PushPullActor* actor2 = mActor;
            if (actor2) {
                s32 pushes = 0;
                s32 pulls = pushes;
                sead::Vector2f* stick = &input->mPad->mLeftStick;
                s32 angle = pushes;
                sead::Vector3f* movePosition = actor2->getMovePosition();
                field<f32>(work, 0x4) = movePosition->x - mPosition->x;
                PushPullActor* actor3 = mActor;
                sead::Vector3f* movePosition7 = actor3->getMovePosition();
                field<f32>(work, 0x8) = mPosition->z - movePosition7->z;
                normalizeVector((sead::Vector2f*)((s32)work + 4));
                f32 along = stick->x * field<f32>(work, 0x4) + stick->y * field<f32>(work, 0x8);
                if (along > 0.7f) {
                    pushes = 1;
                    angle = calcAngle((sead::Vector2f*)((s32)work + 4)) + 0x40000000;
                }
                if (along < -0.7f) {
                    pulls = 1;
                    angle = calcAngle((sead::Vector2f*)((s32)work + 4)) + (s32)(s32)0xC0000000;
                }
                if (pushes != 0) {
                    PushPullActor* actor4 = mActor;
                    if (actor4->mCanPush) {
                        bool canPush = actor4->canMove((u32)(angle + 0x20000000) >> 0x1E);
                        if (!canPush) {
                            model2 = mModel;
                            model2->mUpperAnim.play(cPlayerAnim_WalkPush, true, true, 6);
                            blend = 6;
                            lowerAnim = 0x60;
                            goto LFA;
                        }
                        PlayerModel* model4 = mModel;
                        mPushFrames++;
                        model4->mUpperAnim.play(cPlayerAnim_WalkPush, true, true, 6);
                        model4->mLowerAnim.play(cPlayerAnim_WalkPush, true, true, 6);
                        PushPullActor* actor7 = mActor;
                        s32 holdFrames7 = actor7->getHoldFrames();
                        if (holdFrames7 >= mPushFrames) goto L260;
                        changeState(cPlayerState_Push);
                        goto L260;
                    }
                }
                if (pulls == 0) goto L100;
                actor5 = mActor;
                if (!actor5->mCanPull) goto L100;
                canPull = actor5->canMove((u32)(angle + 0x20000000) >> 0x1E);
                if (canPull) {
                    PlayerModel* model3 = mModel;
                    mPullFrames++;
                    model3->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                    model3->mLowerAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                    PushPullActor* actor6 = mActor;
                    s32 holdFrames = actor6->getHoldFrames();
                    if (holdFrames >= mPullFrames) goto L260;
                    changeState(cPlayerState_Pull);
                    goto L260;
                }
                model2 = mModel;
                model2->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                blend = 6;
                lowerAnim = 0x61;
            LFA:;
                blendFrames = blend;
                goto L1EA;
            }
        }
    L100:;
        model = mModel;
        waitAnim = mIsGrave ? 0x5F : 0x5E;
        model->mUpperAnim.play((PlayerAnimId)waitAnim, true, true, 6);
        anim = waitAnim;
        frames = 6;
        goto L21E;
    case 1:
        isFalling2 = checkFall();
        if (isFalling2) goto L260;
        mover2 = mMover;
        flags2 = mover2->mGround.mFlags;
        if ((flags2 & 1) == 0 && (flags2 & 8) == 0 && !mover2->mCountsAsOnGround) goto L24C;
        actor8 = mActor;
        if (!actor8) goto L260;
        isReleased2 = actor8->releasesPlayer();
        if (isReleased2) {
            if (!(mInput->mStickPower > 0.0f)) goto L2C;
            goto L2A;
        }
        actor9 = mActor;
        isAtTarget2 = actor9->isAtTarget();
        if (!isAtTarget2) {
            PushPullActor* actor10 = mActor;
            actor10->getMoveDelta((sead::Vector3f*)work);
            mVelocity->x = field<f32>(work, 0x0);
            mVelocity->z = field<f32>(work, 0x8);
            goto L260;
        }
        input2 = mInput;
        if ((s32)(input2->mPad->mPadHold & 1) == 0) {
            if (!(input2->mStickPower > 0.0f)) goto L2C;
            goto L2A;
        }
        break;
    case 2:
        isFalling3 = checkFall();
        if (isFalling3) goto L260;
        mover3 = mMover;
        flags3 = mover3->mGround.mFlags;
        if ((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mover3->mCountsAsOnGround) goto L24C;
        actor11 = mActor;
        if (!actor11) goto L260;
        isReleased3 = actor11->releasesPlayer();
        if (isReleased3) {
            if (!(mInput->mStickPower > 0.0f)) goto L2C;
            goto L2A;
        }
        actor12 = mActor;
        isAtTarget3 = actor12->isAtTarget();
        if (!isAtTarget3) {
            PushPullActor* actor13 = mActor;
            actor13->getMoveDelta((sead::Vector3f*)work);
            mVelocity->x = field<f32>(work, 0x0);
            velocity = mVelocity;
            moveZ = field<f32>(work, 0x8);
            goto L25F;
        }
        input3 = mInput;
        if ((s32)(input3->mPad->mPadHold & 1) == 0) {
            if (!(input3->mStickPower > 0.0f)) goto L2C;
            goto L2A;
        }
        break;
    case 3:
        isFalling4 = checkFall();
        if (isFalling4) goto L260;
        mover4 = mMover;
        flags4 = mover4->mGround.mFlags;
        if ((flags4 & 1) == 0 && (flags4 & 8) == 0 && !mover4->mCountsAsOnGround) goto L24C;
        pullSwitch = mPullSwitch;
        if (pullSwitch) {
            field<s32>(work, 0x44) = 0;
            pullSwitch->getPullPosition((sead::Vector3f*)((s32)work + 0x2C), (s32*)((s32)work + 0x44));
            approach(mAngle, field<s32>(work, 0x44), 0.1f);
            sead::Vector3f* position2 = mPosition;
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x2C));
            ((sead::Vector3f*)((s32)work + 0x38))->setSub(*(sead::Vector3f*)((s32)work + 4), *position2);
            copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x38));
            ((sead::Vector3f*)((s32)work + 0x38))->setMul(*(sead::Vector3f*)((s32)work + 16), 0.1f);
            copy<3>((void*)((s32)work + 32), (void*)((s32)work + 0x38));
            position2->setAdd(*position2, *(sead::Vector3f*)((s32)work + 32));
        }
        input4 = mInput;
        if (!(input4->mStickPower > 0.0f)) {
            if ((s32)(input4->mPad->mPadHold & 1) == 0) goto L24C;
        } else {
            PullSwitchBase* pullSwitch2 = mPullSwitch;
            if (pullSwitch2) {
                sead::Vector3f* position3 = mPosition;
                field<f32>(work, 0x4) = pullSwitch2->mPosition.x - position3->x;
                field<f32>(work, 0x8) = position3->z - pullSwitch2->mPosition.z;
                normalizeVector((sead::Vector2f*)((s32)work + 4));
                sead::Vector2f* stick2 = &mInput->mPad->mLeftStick;
                if (stick2->x * field<f32>(work, 0x4) + stick2->y * field<f32>(work, 0x8) < -0.7f) {
                    s32* p4 = &mPullSwitch->mSoundSources.mCount;
                    if (flt(p4[30]) == flt(p4[39]) && flt(p4[32]) == flt(p4[41])) {
                        model2 = mModel;
                        model2->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                        lowerAnim = 0x61;
                        blendFrames = 6;
                        goto L1EA;
                    }
                    PlayerModel* model5 = mModel;
                    mPullFrames++;
                    model5->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                    model5->mLowerAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                    PullSwitchBase* pullSwitch3 = mPullSwitch;
                    s32 holdFrames13 = pullSwitch3->getHoldFrames();
                    if (holdFrames13 >= mPullFrames) goto L260;
                    changeState(cPlayerState_WaitPull);
                    goto L260;
                }
            }
        }
        model = mModel;
        model->mUpperAnim.play(cPlayerAnim_WaitPushPull, true, true, 6);
        frames = 6;
        anim = 0x5E;
        goto L21E;
    case 4:
        isFalling5 = checkFall();
        if (isFalling5) goto L260;
        mover5 = mMover;
        flags5 = mover5->mGround.mFlags;
        if ((flags5 & 1) == 0 && (flags5 & 8) == 0 && !mover5->mCountsAsOnGround) goto L24C;
        pullSwitch4 = mPullSwitch;
        if (!pullSwitch4) goto L260;
        if (pullSwitch4->mHandlePosition.x != pullSwitch4->mEndPosition.x || pullSwitch4->mHandlePosition.z != pullSwitch4->mEndPosition.z) {
            pullSwitch4->getMove((sead::Vector3f*)((s32)work + 4));
            mVelocity->x = field<f32>(work, 0x4);
            velocity = mVelocity;
            moveZ = field<f32>(work, 0xC);
            goto L25F;
        }
        input5 = mInput;
        if ((s32)(input5->mPad->mPadHold & 1) != 0) {
            changeState(cPlayerState_GraspPull);
            goto L260;
        }
        if (!(input5->mStickPower > 0.0f)) goto L2C;
        goto L2A;
    default:
        goto L260;
    }
    changeState(cPlayerState_Grasp);
    goto L260;
L21E:;
    model->mLowerAnim.play((PlayerAnimId)anim, true, true, frames);
    mPushFrames = 0;
    mPullFrames = 0;
    goto L260;
L1EA:;
    model2->mLowerAnim.play((PlayerAnimId)lowerAnim, true, true, blendFrames);
    goto L260;
L24C:;
    changeState(cPlayerState_Wait);
    goto L260;
L25F:;
    velocity->z = moveZ;
    goto L260;
L2C:;
    nextState = 0;
    goto L2D;
L2A:;
    nextState = 1;
L2D:;
    changeState((PlayerStateId)nextState);
L260:;
    mMover->mIsBodyCheckEnabled = false;
}

void PlayerStatePushPull::onDamage()
{
    PullSwitchBase* pullSwitch = mPullSwitch;
    if (!pullSwitch) return;
    pullSwitch->onPullEnd();
}

PlayerStatePushPull::PlayerStatePushPull(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mActorId = 0;
    mActor = NULL;
    mPullSwitch = NULL;
    mPushFrames = 0;
    mPullFrames = 0;
    mIsGrave = false;
}

PlayerStatePushPull::~PlayerStatePushPull()
{

}

// 0 is along x, a quarter turn along y.
s32 calcAngle(sead::Vector2f* direction)
{
    s32 angle;
    f32 x = direction->x;
    f32 y = direction->y;
    if (x == 0.0f && y == 0.0f) {
        angle = 0;
    } else {
        if (!(x >= 0.0f)) {
            if (!(y >= 0.0f)) {
                if (!(x <= y)) return (s32)(s32)0xC0000000 - atanTable(x / y);
                return atanTable(y / x) + (s32)(s32)0x80000000;
            }
            if (!(-x >= y)) return atanTable(-x / y) + 0x40000000;
            return (s32)(s32)0x80000000 - atanTable(y / -x);
        }
        if (!(y >= 0.0f)) {
            if (!(x >= -y)) return atanTable(x / -y) + (s32)(s32)0xC0000000;
            return -atanTable(-y / x);
        }
        if (x >= y) return atanTable(y / x);
        angle = 0x40000000 - atanTable(x / y);
    }
    return angle;
}
