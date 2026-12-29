#include "Actor/Player/PlayerStateFireRod.hpp"

#include "Actor/Item/ItemId.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayerStateFireRod::enter(PlayerStateChange* change)
{
    s16 state = change->mState;
    if (state == 0x33) {
        *mAngle = mInput->getStickAngle(*mAngle);
        sSoundMgr->playSystemSE("SE_PL_FireRod_SET", NULL);
        return;
    }
    if (state == 0x34) {
        mPlayer->mMagic->useFireRod();
        mStateMgr->mCanPlayIdleAnim = false;
    }
}

void PlayerStateFireRod::execute(PlayerStateId state, bool isInEvent)
{
    s32 nextState;
    bool hasFireRod = mPlayer->hasItemOnButton(cItem_FireRod);
    if (hasFireRod) {
        if (state == cPlayerState_FireShotWait) {
            bool isFalling = checkFall();
            if (!isFalling && !checkDrop()) {
                s32* angle = mAngle;
                approach(angle, (u32)(degToAngle(22.5f) + *angle) >> 0x1D << 0x1D, 0.5f);
                moveByStick(1.0f);
                if (!mIsReleased) {
                    bool isReleased = mInput->isFireRodReleased();
                    if (!isReleased) {
                        if (!mIsReleased) return;
                    } else {
                        mIsReleased = true;
                    }
                }
                if ((u32)mStateMgr->mStateTimer >= 5) {
                    changeState(cPlayerState_FireShot);
                    return;
                }
            }
        } else if (state == cPlayerState_FireShot && !checkFall()) {
            if (mInput->mStickPower > 0.0f) {
                f32 endFrame_ = mModel->mLowerAnim.getEndFrame();
                f32 frame_ = mModel->mLowerAnim.getFrame();
                if (endFrame_ - frame_ <= 25.0f) {
                    changeState(cPlayerState_Move);
                    return;
                }
            }
            bool isAnimEnd = mModel->mLowerAnim.isFinished();
            if (isAnimEnd) {
                if (!(mInput->mStickPower > 0.0f)) goto L31;
                goto L2F;
            }
            bool isShotFrame = mModel->mLowerAnim.hasPassedFrame(10.0f);
            if (isShotFrame) {
                PlayerObject* player = mPlayer;
                ObjFireBall::create(mPosition, &player->mVelocity, *mAngle, (u32)player->mItems.mLevels[8] >= 3 ? 1 : 0, player->mId);
                return;
            }
        }
        return;
    }
    if (mInput->mStickPower > 0.0f) goto L2F;
L31:;
    nextState = 0;
    goto L32;
L2F:;
    nextState = 1;
L32:;
    changeState((PlayerStateId)nextState);
}

PlayerStateFireRod::PlayerStateFireRod(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70 = 0;
    mIsReleased = false;
}

PlayerStateFireRod::~PlayerStateFireRod()
{
    mStateMgr->mCanPlayIdleAnim = true;
}

bool PlayerInput::isFireRodReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_FireRod);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return itemButtonMask;
}

s32 PlayerStateFireRod::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 5;
}
