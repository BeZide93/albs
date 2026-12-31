#include "Actor/Player/PlayerStateIceRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Object/ObjIceRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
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
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayerStateIceRod::enter(PlayerStateChange* change)
{
    s16 state = change->mState;
    if (state == 0x56) {
        s32 angle = (u32)(degToAngle(22.5f) + mInput->getStickAngle(*mAngle)) >> 0x1D << 0x1D;
        mTargetAngle = angle;
        PlayerObject* player = mPlayer;
        mPlayer->mIceRodId = ObjIceRod::create(&player->mPosition, angle, (u32)player->mItems.mLevels[9] >= 3 ? 1 : 0);
        sSoundMgr->playSystemSE("SE_PL_IceRod_SET", NULL);
    } else if (state == 0x57) {
        Actor* actor = sActorMgr->mTable.findById(mPlayer->mIceRodId);
        ObjIceRod* objIceRod = sead::DynamicCast<ObjIceRod>(actor);
        if (objIceRod) objIceRod->dropIcicles();
        mPlayer->mMagic->useIceRod();
    }
}

void PlayerStateIceRod::execute(PlayerStateId state, bool isInEvent)
{
    s32 isNearEnd;
    bool hasIceRod = mPlayer->hasItemOnButton(cItem_IceRod);
    if (!hasIceRod) {
        changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
        return;
    }
    if (state == cPlayerState_IceRodWait) {
        bool isFalling = checkFall();
        if (!isFalling && !checkDrop()) {
            moveByStick(1.0f);
            approach(mAngle, mTargetAngle, 0.15f);
            bool isReleased = mInput->isIceRodReleased();
            if (isReleased && (u32)mStateMgr->mStateTimer >= 0xA) {
                changeState(cPlayerState_IceRodShot);
                sSoundMgr->playSystemSE("SE_PL_IceRod_SWING", NULL);
            }
        }
    } else if (state == cPlayerState_IceRodShot) {
        bool hasFallen = checkFall();
        if (!hasFallen) {
            approach(mAngle, mTargetAngle, 0.15f);
            if (mInput->mStickPower > 0.0f) {
                f32 endFrame_ = mModel->mLowerAnim.getEndFrame();
                f32 frame_ = mModel->mLowerAnim.getFrame();
                if (endFrame_ - frame_ <= 10.0f) {
                    isNearEnd = 1;
                    goto L62;
                }
            }
            isNearEnd = 0;
        L62:;
            bool isUpperAnimDone = mModel->mUpperAnim.isFinished();
            if ((isUpperAnimDone | isNearEnd) != 0) changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
        }
        mStateMgr->mCanPlayIdleAnim = false;
    }
}

PlayerStateIceRod::PlayerStateIceRod(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70 = 0;
}

PlayerStateIceRod::~PlayerStateIceRod()
{
    Actor* actor = sActorMgr->mTable.findById(mPlayer->mIceRodId);
    ObjIceRod* objIceRod = sead::DynamicCast<ObjIceRod>(actor);
    if (objIceRod) objIceRod->cancel();
    mStateMgr->mCanPlayIdleAnim = true;
}

// Returns the id of the new actor.
s32 ObjIceRod::create(sead::Vector3f* position, s32 angle, bool isLevel3)
{
    s32 param[177];
    sead::Vector3f direction;
    sead::Matrix33f tilt;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjIceRod);
    ((ActorParam*)param)->mPosition = *position;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mRoom = -1;
    ((ActorParam*)param)->mFloatArg = isLevel3 ? 1.0f : 0.0f;
    s32 paramFlags = field<s32>(((ActorParam*)param), 0x2C0);
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = paramFlags | 1;
    makeVector(&direction, angle, 1.0f);
    direction.y = 0.0f;
    sWorldRenderer->makeTiltMatrix(&tilt, &direction, 1.0f, 0.5f);
    ActorBase* iceRod = sActorMgr->spawn(((ActorParam*)param), 0);
    return iceRod->mId;
}

bool PlayerInput::isIceRodReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_IceRod);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused ? 1 : 0;
    return itemButtonMask;
}

s32 PlayerStateIceRod::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 0;
}
