#include "Actor/Player/PlayerStateShield.hpp"

#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Field/Course.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void PlayerStateShield::enter(PlayerStateChange* change)
{

}

void PlayerStateShield::execute(PlayerStateId state, bool isInEvent)
{
    s32 nextState;
    if (state == cPlayerState_ShieldUp) {
        if (!checkFall() && !checkDrop()) {
            if ((u32)mStateMgr->mStateTimer <= 5) mTargetAngle = (u32)(degToAngle(22.5f) + mInput->getStickAngle(*mAngle)) >> 0x1D << 0x1D;
            approach(mAngle, mTargetAngle, 0.2f);
            moveByStick(1.0f);
            if (mModel->mUpperAnim.isFinished()) {
                changeState(cPlayerState_ShieldWait);
                return;
            }
            if (!mInput->isShieldHeld()) {
                if (!(mInput->mStickPower > 0.0f)) goto L6B;
                goto L69;
            }
            if (mStateMgr->mStateTimer == 2) sSoundMgr->playSystemSE("SE_PL_Shield_UP", NULL);
        }
    } else if (state == cPlayerState_ShieldWait && !checkFall() && !checkDrop()) {
        approach(mAngle, mTargetAngle, 0.2f);
        moveByStick(1.0f);
        if (!mInput->isShieldHeld()) {
            if (!(mInput->mStickPower > 0.0f)) goto L6B;
            goto L69;
        }
    }
    return;
L6B:;
    nextState = 0;
    goto L6C;
L69:;
    nextState = 1;
L6C:;
    changeState((PlayerStateId)nextState);
}

PlayerStateShield::PlayerStateShield(PlayerStateArg* arg)
    : PlayerState(arg)
{

}

PlayerStateShield::~PlayerStateShield()
{

}

s32 PlayerStateShield::getCameraTarget(sead::Vector3f* outPosition)
{
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) return PlayerState::getCameraTarget(outPosition);
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 5;
}
