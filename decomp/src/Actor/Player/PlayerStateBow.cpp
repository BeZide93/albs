#include "Actor/Player/PlayerStateBow.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Player/PlayerArrow.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayerStateBow::enter(PlayerStateChange* change)
{
    s32 snappedAngle;
    mIsReleased = false;
    s16 state = change->mState;
    if (state == 0x35) {
        snappedAngle = mInput->getStickAngle(*mAngle);
        snapAngle(&snappedAngle, 8);
        mTargetAngle = snappedAngle;
        sSoundMgr->playSystemSE("SE_PL_Arrow_SET", NULL);
    } else if (state == 0x36) {
        s32 targetAngle = mTargetAngle;
        *mAngle = targetAngle;
        ObjArrow::shoot(&mArrow->mPosition, targetAngle, 0, 0, 0.0f, -1);
        if (mPlayer->mItems.mLevels[4] == 3) {
            ObjArrow::shoot(&mArrow->mPosition, sBowSideArrowAngle + *mAngle, 0, 0, 0.0f, -1);
            ObjArrow::shoot(&mArrow->mPosition, *mAngle - sBowSideArrowAngle, 0, 0, 0.0f, -1);
        }
        sSoundMgr->playSystemSE("SE_PL_Arrow_SHOT", NULL);
        mPlayer->mMagic->useBow();
    }
}

void PlayerStateBow::execute(PlayerStateId state, bool isInEvent)
{
    s32 nextState;
    if (mPlayer->hasItemOnButton(cItem_Bow)) {
        if (state == cPlayerState_BowWait) {
            if (!checkFall() && !checkDrop()) {
                approach(mAngle, mTargetAngle, 0.2f);
                moveByStick(1.0f);
                if (!mIsReleased) {
                    if (!mInput->isBowReleased()) {
                        if (!mIsReleased) return;
                    } else {
                        mIsReleased = true;
                    }
                }
                if ((u32)mStateMgr->mStateTimer >= 0xA) {
                    changeState(cPlayerState_BowShot);
                    return;
                }
            }
        } else if (state == cPlayerState_BowShot) {
            approach(mAngle, mTargetAngle, 0.15f);
            if (mInput->mStickPower > 0.0f) {
                f32 lastFrame = mModel->mLowerAnim.getEndFrame();
                if (lastFrame - mModel->mLowerAnim.getFrame() <= 4.0f) {
                    changeState(cPlayerState_Move);
                    return;
                }
            }
            if ((u32)mStateMgr->mStateTimer >= 0xC && mModel->mLowerAnim.isFinished()) {
                if (!(mInput->mStickPower > 0.0f)) goto L2F;
                goto L2D;
            }
        }
        return;
    }
    if (mInput->mStickPower > 0.0f) goto L2D;
L2F:;
    nextState = 0;
    goto L30;
L2D:;
    nextState = 1;
L30:;
    changeState((PlayerStateId)nextState);
}

PlayerStateBow::PlayerStateBow(PlayerStateArg* arg)
    : PlayerState(arg)
{
    PlayerPart* part = mPlayer->mParts[5];
    PlayerArrow* arrow = sead::DynamicCast<PlayerArrow>(part);
    mArrow = arrow;
    mIsReleased = false;
    unk78 = 0.0f;
    unk7C = 0.0f;
    unk80 = 0.0f;
}

PlayerStateBow::~PlayerStateBow()
{

}

bool PlayerAnim::isFinished()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return false;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return false;
        }
        return true;
    }
    return false;
}

f32 PlayerAnim::getSpeed()
{
    return mAnimator->mTracks->mSpeed;
}

f32 PlayerAnim::getFrame()
{
    return mAnimator->mTracks->mFrame;
}

bool PlayerAnim::hasPassedFrame(f32 frame)
{
    f32* frameNow = &mAnimator->mTracks->mFrame;
    f32 nowFrame = *frameNow;
    f32 prevFrame = frameNow[1];
    f32 endFrame = frameNow[3];
    if (!(prevFrame <= nowFrame)) {
        if (!(endFrame <= prevFrame)) {
            if ((frame > prevFrame && frame <= endFrame) || (frame >= 0.0f && frame <= nowFrame)) return true;
        } else if (frame >= 0.0f && frame <= nowFrame) {
            return true;
        }
    } else if (prevFrame < frame && nowFrame >= frame) {
        return true;
    }
    return false;
}

s32 PlayerStateBow::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 4;
}

bool PlayerInput::isBowReleased()
{
    s32 buttons = getItemButtonMask(cItem_Bow);
    if (buttons != 0) buttons = (s32)(buttons & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return buttons;
}
