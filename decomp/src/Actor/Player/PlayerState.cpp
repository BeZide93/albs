#include "Actor/Player/PlayerState.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/Material.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool isRunSpeed(f32 speed)
{
    return speed > 0.065f ? 1 : 0;
}

bool isWalkSpeed(f32 speed)
{
    return speed > 0.035f ? 1 : 0;
}

void PlayerState::enter(PlayerStateChange* change)
{

}

void PlayerState::clearNextState()
{
    mNextState = -2;
    mNextArg[0] = 0;
    mNextArg[1] = 0;
    mNextArg[2] = 0;
    mNextArg[3] = 0;
    mNextArg[4] = 0;
    mNextArg[5] = 0;
    mNextArg[6] = 0;
    mNextArg[7] = 0;
}

void PlayerState::playMoveAnim(bool isUpperBodyBusy, PlayerAnimId anim, f32 speed)
{
    f32 x2;
    PlayerAnimId v = anim;
    f32 x = 1.0f;
    if (speed != 0.0f) {
        if (!isRunSpeed(speed)) {
            if (!isWalkSpeed(speed)) {
                x2 = speed * 35.2f;
                v = cPlayerAnim_WalkSlow;
                if (!isUpperBodyBusy) mModel->mUpperAnim.play(cPlayerAnim_WalkSlow, true, true, 0xC);
                mModel->mLowerAnim.play(cPlayerAnim_WalkSlow, true, true, 0xC);
            } else {
                PlayerModel* model = mModel;
                s32 v8 = 6;
                x2 = speed * 32.0f;
                PlayerAnimId anim2 = model->mUpperAnim.mAnim;
                if (anim2 == cPlayerAnim_WalkSlow || anim2 == cPlayerAnim_WalkSlowS) v8 = 0xC;
                if (!isUpperBodyBusy) model->mUpperAnim.play(v, true, true, v8);
                mModel->mLowerAnim.play(v, true, true, v8);
            }
        } else {
            v = cPlayerAnim_Dash;
            x2 = speed * 22.4f;
            if (!isUpperBodyBusy) mModel->mUpperAnim.play(cPlayerAnim_Dash, true, true, 6);
            mModel->mLowerAnim.play(cPlayerAnim_Dash, true, true, 6);
        }
    } else {
        x2 = x;
        v = cPlayerAnim_Wait;
        if (!isUpperBodyBusy) mModel->mUpperAnim.play(cPlayerAnim_Wait, true, true, 6);
        mModel->mLowerAnim.play(cPlayerAnim_Wait, true, true, 6);
    }
    s32* carriedId = mCarriedId;
    if (bits(mWallInfo->mScale) != 0x3F800000) x2 *= 0.9f;
    if (*carriedId != 0) mModel->mUpperAnim.play(cPlayerAnim_GrabWait, true, true, 6);
    if (!isUpperBodyBusy) {
        PlayerModel* model2 = mModel;
        if (*mCarriedId == 0) x = x2;
        model2->mUpperAnim.setSpeed(x);
    }
    mModel->mLowerAnim.setSpeed(x2);
    playFootstep(v, x2);
}

void PlayerStateMgr::startBroomLand()
{
    mCurrentState->changeState(cPlayerState_BroomLandA);
}

// Asks for another state and returns where its data goes, or NULL if the number is no state.
s32* PlayerState::changeState(PlayerStateId state)
{
    s32* p;
    if (state != (PlayerStateId)-2 && state != (PlayerStateId)-1) {
        mNextState = state;
        p = &mNextArg[0];
    } else {
        p = NULL;
    }
    return p;
}

// Starts the fall into a waterfall, lava or a valley if the player is over one.
bool PlayerState::checkFall()
{
    s32 v;
    PlayerMover* mover = mMover;
    s32 codes = mover->mGround.mCodes;
    if ((codes & 128) == 0) {
        if ((codes & 128) == 0) {
            if ((codes & 128) == 0) return false;
            goto L12;
        }
    } else {
        if (mover->mGround.mMaterial == cMaterial_Water) {
            if (!mPlayer->hasFlippers()) {
                v = 0x12;
                goto L27;
            }
            mPlayer->mEventPlayer.playNamed("ac_WaterFall");
            v = 0x3F;
            goto L27;
        }
        if ((codes & 128) == 0) {
            if ((codes & 128) == 0) return false;
            goto L12;
        }
    }
    if (mover->mGround.mMaterial == cMaterial_Lava) {
        v = 0x14;
        goto L27;
    }
    if ((codes & 128) == 0) return false;
L12:;
    if (mover->mGround.mMaterial != cMaterial_Sand) return false;
    v = 0x13;
L27:;
    mNextState = v;
    return true;
}

void PlayerState::moveByStick(f32 rate)
{
    s32 b30[8];
    PlayerInput* input = mInput;
    f32 stickPower = input->mStickPower;
    if (!(stickPower > 0.0f)) {
        PlayerModel* model = mModel;
        PlayerAnimId anim = model->mUpperAnim.mAnim;
        field<s32>(b30, 0x0) = 6;
        model->mLowerAnim.play(anim, true, true, field<s32>(b30, 0x0));
        return;
    }
    f32 x = rate * 0.05f * stickPower;
    sinCos((f32*)b30, (f32*)((s32)b30 + 4), input->getStickAngle(*mAngle));
    mMoveInput->x = x * field<f32>(b30, 0x0);
    mMoveInput->z = x * field<f32>(b30, 0x4);
    makeVector((sead::Vector3f*)b30, *mAngle, 1.0f);
    field<f32>(b30, 0x4) = 0.0f;
    sead::Vector3f* moveInput = mMoveInput;
    field<s32>(b30, 0x14) = bits(moveInput->x);
    field<s32>(b30, 0x18) = bits(moveInput->y);
    field<s32>(b30, 0x1C) = bits(moveInput->z);
    ((sead::Vector3f*)((s32)b30 + 0x14))->normalize();
    f32 x14 = field<f32>(b30, 0x0) * field<f32>(b30, 0x14) + field<f32>(b30, 0x4) * field<f32>(b30, 0x18) + field<f32>(b30, 0x8) * field<f32>(b30, 0x1C);
    playMoveAnim(true, (PlayerAnimId)(x14 <= 0.70711356f && x14 >= -0.70711356f ? 0xE : 0xD), x);
}

void PlayerState::onModelUpdate()
{

}

void PlayerState::playFootstep(s32 anim, f32 volume)
{
    if (anim == 0xA) {
        if (bits(mWallInfo->mScale) != 0x3F800000) return;
        PlayerMover* mover = mMover;
        u8 flags = mover->mGround.mFlags;
        if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) return;
        if (!mModel->mLowerAnim.hasPassedFrame(38.0f) && !mModel->mLowerAnim.hasPassedFrame(8.0f)) return;
    } else if (anim >= 0xA) {
        if (anim == 0xD) {
            if (bits(mWallInfo->mScale) != 0x3F800000) return;
            PlayerMover* mover2 = mMover;
            u8 flags2 = mover2->mGround.mFlags;
            if ((flags2 & 1) == 0 && (flags2 & 8) == 0 && !mover2->mCountsAsOnGround) return;
            if (!mModel->mLowerAnim.hasPassedFrame(15.0f) && !mModel->mLowerAnim.hasPassedFrame(33.0f)) return;
        } else {
            if (anim != 0xE || bits(mWallInfo->mScale) != 0x3F800000) return;
            PlayerMover* mover3 = mMover;
            u8 flags3 = mover3->mGround.mFlags;
            if (((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mover3->mCountsAsOnGround) || (!mModel->mLowerAnim.hasPassedFrame(23.0f) && !mModel->mLowerAnim.hasPassedFrame(0.0f))) return;
        }
    } else {
        if (anim == 0 || (anim != 5 && anim != 7) || bits(mWallInfo->mScale) != 0x3F800000) return;
        PlayerMover* mover4 = mMover;
        u8 flags4 = mover4->mGround.mFlags;
        if (((flags4 & 1) == 0 && (flags4 & 8) == 0 && !mover4->mCountsAsOnGround) || (!mModel->mLowerAnim.hasPassedFrame(16.0f) && !mModel->mLowerAnim.hasPassedFrame(46.0f))) return;
    }
    sSoundMgr->playFootstep(volume);
    return;
}

void PlayerState::onEventCalc(Event* event)
{

}

// For falls from a height: with ground close below, nothing happens.
bool PlayerState::checkDrop()
{
    s32 v2;
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround && mVelocity->y < -0.16f) {
        PlayerObject* player = mPlayer;
        if (player->hasNoGround(&player->mPosition, true, 0.9f)) {
            mNextState = 7;
            if (mNextArg) {
                v2 = 1;
                return v2;
            }
        }
    }
    v2 = 0;
    return v2;
}

void PlayerState::restoreModelScale()
{
    PlayerModel* model = mModel;
    f32 scaleRate = model->mScaleRate;
    model->mScaleRate = scaleRate + (1.0f - scaleRate) * 0.05f;
}

// Called just before damage takes the player out of this state.
void PlayerState::onDamage()
{

}

PlayerState::PlayerState(PlayerStateArg* arg)
{
    mNextState = -2;
    PlayerObject* player = arg->mPlayer;
    mPlayer = player;
    (f32&)mStateMgr = flt((s32)arg->mStateMgr);
    mAngle = &player->mAngle;
    mVelocity = &player->mVelocity;
    mMoveInput = &player->mMoveInput;
    mPosition = &player->mPosition;
    mWallInfo = &player->mWallInfo;
    mCarriedId = &player->mCarriedId;
    mInput = player->mInput;
    mModel = player->mModel;
    mMover = player->mMover;
    mColliders = player->mColliders;
    mTargetAngle = player->mAngle;
    mStickAngle = player->mAngle;
    mExtraSpeed = 0.0f;
    mNextArg[0] = 0;
    mNextArg[1] = 0;
    mNextArg[2] = 0;
    mNextArg[3] = 0;
    mNextArg[4] = 0;
    mNextArg[5] = 0;
    mNextArg[6] = 0;
    mNextArg[7] = 0;
}

PlayerState::~PlayerState()
{

}

// Picks one of the sounds at random, but never the same one twice in a row.
void SoundMgr::playFootstep(f32 volume)
{
    if (mPlayerActor) {
        sead::FixedSafeString<64> string(data_00711F70);
        addMaterialToName(string);
        const char* p2 = string.cstr();
        s32 v4 = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p2);
        u32 v5 = sPadMgr->mRandom.getU32(3);
        while ((s32)(v4 + v5) == mLastWallStepSound) {
            v5 = sPadMgr->mRandom.getU32(3);
        }
        mLastWallStepSound = v4 + v5;
        string.format(mPlayer->mDataMgr->getArchive()->getItemLabel(v4 + v5));
        playStepSound(string, NULL, 0, volume);
    }
}

s32 PlayerState::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 0;
}

s32 PlayerState::getCarriedCameraTarget(s32 carriedId)
{
    s32 v;
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
        Actor* actor = sActorMgr->mTable.findById(carriedId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_ObjBombS) {
                v = 6;
                return v;
            }
        }
    }
    v = 0;
    return v;
}
