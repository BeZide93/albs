#include "Actor/Npc/NpcMapleEvent.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcMaple.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sNpcMapleBgmName;

void NpcMaple::enterFlyThrough()
{
    mNpcFlags |= 0x4000;
    mBobAngle = 0;
    mHasFlownThrough = false;
    mIsStartPlaced = false;
    mFlyFrames = 0;
}

void NpcMaple::executeEvAppearFlyWait()
{
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    s32 bobAngle = mBobAngle + 0xB60B60;
    mBobAngle = bobAngle;
    f32* sine = &sSinCosTable[((u32)bobAngle >> 0x18) * 4];
    f32 bob = (*sine + sine[1] * ((f32)(u32)(bobAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.01f;
    mBob = bob;
    mPosition.y += bob;
}

void NpcMaple::enterEvAppearInit()
{
    f32 x;
    mViewDistanceSq = -1.0f;
    f32 y = sNpcMapleHidePosition.y;
    f32 z = sNpcMapleHidePosition.z;
    mPrevPosition.x = sNpcMapleHidePosition.x;
    mPrevPosition.y = y;
    mPrevPosition.z = z;
    f32 y2 = sNpcMapleHidePosition.y;
    f32 z2 = sNpcMapleHidePosition.z;
    mPosition.x = sNpcMapleHidePosition.x;
    mPosition.y = y2;
    mPosition.z = z2;
    mSpeed = 0.0f;
    hide();
}

void NpcMaple::executeEvAppearFlyReturn()
{
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    chaseRate(&mPosition.y, mFlyHeight, 0.05f, 0.001f, 3.40282347e38f);
    s32 bobAngle = mBobAngle + 0xB60B60;
    mBobAngle = bobAngle;
    f32* sine = &sSinCosTable[((u32)bobAngle >> 0x18) * 4];
    f32 bob = (*sine + sine[1] * ((f32)(u32)(bobAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.01f;
    mBob = bob;
    f32 height = mPosition.y + bob;
    mPosition.y = height;
    mFlyTarget.y = height;
    if (!chasePosition(&mPosition, &mFlyTarget, mSpeed)) return;
    mDoneAction = 1;
    changeState(8, 0);
}

void NpcMaple::executeEvAppearFlyThrough()
{
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    if (chasePosition(&mPosition, &mFlyTarget, mSpeed)) mDoneAction = 0;
}

void NpcMaple::executeEvAppearFlyLeaveEnd()
{
    s32 angleDiff;
    sead::Vector3f direction;
    sead::Vector3f toTarget;
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    toTarget.setSub(mFlyTarget, mPosition);
    direction = toTarget;
    s32 targetAngle = angleOf(direction);
    chaseRate(&mAngle, targetAngle, 0x16C16C1, 0x7FFFFFFF, 0.05f);
    chaseRate(&mPosition.y, mFlyHeight, 0.05f, 0.001f, 3.40282347e38f);
    angleDiff = mAngle - targetAngle;
    f32 turnLeft = (f32)(u32)absAngle(&angleDiff) * 4.656613e-10f;
    f32 speed = mSpeed;
    mFlyTarget.y = mPosition.y;
    f32 speedRate = 1.0f - turnLeft;
    if (chasePosition(&mPosition, &mFlyTarget, speed * (speedRate * speedRate))) {
        mDoneAction = 4;
        mFirstState = 0;
        startSpeaking();
        hide();
    }
}

void NpcMaple::exitEvAppearFlyWait(s32 next)
{
    mMaxHeadYaw = mSavedMaxHeadYaw;
}

void NpcMaple::enterEvAppearFlyWait()
{
    mSpeed = 0.0f;
    mBobAngle = 0;
    playAnim(6, -1);
}

void NpcMaple::executeEvAppearFlyLeaveWait()
{
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    mDoneAction = 3;
}

void NpcMaple::executeEvAppearFlyLeaveStart()
{
    s32 angleDiff;
    sead::Vector3f direction;
    sead::Vector3f toTarget;
    updateMove(true);
    playNextAnim();
    updateTalkTarget();
    toTarget.setSub(mFlyTarget, mPosition);
    direction = toTarget;
    s32 targetAngle = angleOf(direction);
    chaseRate(&mAngle, targetAngle, 0x16C16C1, 0x7FFFFFFF, 0.05f);
    chaseRate(&mPosition.y, mFlyHeight, 0.05f, 0.001f, 3.40282347e38f);
    angleDiff = mAngle - targetAngle;
    f32 turnLeft = (f32)(u32)absAngle(&angleDiff) * 4.656613e-10f;
    f32 speed = mSpeed;
    mFlyTarget.y = mPosition.y;
    f32 speedRate = 1.0f - turnLeft;
    chasePosition(&mPosition, &mFlyTarget, speed * (speedRate * speedRate));
    mDoneAction = 2;
}

// Comes to the NpcAttention2 that is nearest to the player.
void NpcMaple::enterEvAppearFlyReturn()
{
    sead::Vector3f toTarget;
    sead::Vector3f direction;
    s32 isFound = 0;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    f32 z = playerPosition->z;
    for (s32 i = 1; mLinkCount > i; i++) {
        s16 links = mLinks[i * 3];
        if (links > 0) {
            ActorBase* place = sActorMgr->mTable.findByPlacementId(links, 0);
            if (place) {
                s32 actorId = ((Actor*)place)->getActorId();
                if (actorId == cActorId_NpcAttention2) {
                    if (isFound == 0) {
                        isFound = 1;
                        x = field<f32>(place, 0x3D0);
                        y = field<f32>(place, 0x3D4);
                        z = field<f32>(place, 0x3D8);
                    } else {
                        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                        f32 x2 = playerPosition2->x;
                        f32 playerZ = playerPosition2->z;
                        f32 diffX = x2 - field<f32>(place, 0x3D0);
                        f32 diffZ = playerZ - field<f32>(place, 0x3D8);
                        if ((x2 - x) * (x2 - x) + (playerZ - z) * (playerZ - z) > diffX * diffX + diffZ * diffZ) {
                            x = field<f32>(place, 0x3D0);
                            y = field<f32>(place, 0x3D4);
                            z = field<f32>(place, 0x3D8);
                        }
                    }
                }
            }
        }
    }
    f32 x5 = z + -3.0f;
    f32 x6 = y + 18.0f;
    f32 x7 = x - 1.5f;
    mPrevPosition.z = x5;
    mPrevPosition.x = x7;
    mPrevPosition.y = x6;
    mPosition.z = x5;
    mPosition.x = x7;
    mPosition.y = x6;
    mSpeed = 0.015f;
    mFlyHeight = y + 3.0f;
    mFlyTarget.x = x;
    mFlyTarget.y = y;
    mFlyTarget.z = z;
    toTarget.setSub(mFlyTarget, mPosition);
    direction = toTarget;
    mAngle = angleOf(direction);
    unk9B8 = 0x3C;
    playAnim(4, -1);
    mNpcFlags &= ~2;
    mModel->mTiltBackRate = 1.5f;
    s32 maxHeadYaw = mMaxHeadYaw;
    mMaxHeadYaw = 0x31C71C71;
    mSavedMaxHeadYaw = maxHeadYaw;
    sSoundMgr->playBgm(sNpcMapleBgmName, 0x78);
}

// Flies past the first linked place, or past a NpcAttention1 if the player is closer to it.
void NpcMaple::enterEvAppearFlyThrough()
{
    sead::Vector3f toTarget;
    sead::Vector3f direction;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s16 links = mLinks[0];
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    f32 z = playerPosition->z;
    if (links > 0) {
        ActorBase* place = sActorMgr->mTable.findByPlacementId(links, 0);
        if (place) {
            x = field<f32>(place, 0x3D0);
            y = field<f32>(place, 0x3D4);
            z = field<f32>(place, 0x3D8);
        }
    }
    s16 links2 = mLinks[3];
    if (links2 > 0) {
        ActorBase* attention = sActorMgr->mTable.findByPlacementId(links2, 0);
        if (attention) {
            s32 actorId = ((Actor*)attention)->getActorId();
            if (actorId == cActorId_NpcAttention1) {
                f32 x2 = field<f32>(attention, 0x3D0);
                f32 attentionY = field<f32>(attention, 0x3D4);
                f32 x4 = field<f32>(attention, 0x3D8);
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                f32 x5 = playerPosition2->x;
                f32 playerZ = playerPosition2->z;
                if ((x5 - x2) * (x5 - x2) + (playerZ - x4) * (playerZ - x4) < (x5 - x) * (x5 - x) + (playerZ - z) * (playerZ - z)) {
                    x = x2;
                    y = attentionY;
                    z = x4;
                }
            }
        }
    }
    f32 x6 = x + 3.0f;
    f32 x7 = y + 8.0f;
    f32 x8 = z + 8.0f;
    mPrevPosition.x = x6;
    mPrevPosition.y = x7;
    mPrevPosition.z = x8;
    mPosition.x = x6;
    mPosition.y = x7;
    mPosition.z = x8;
    mFlyTarget.x = x + -3.0f;
    mFlyTarget.y = y + 10.5f;
    mFlyTarget.z = z + -10.0f - 6.0f;
    mSpeed = 0.15f;
    playAnim(4, -1);
    toTarget.setSub(mFlyTarget, mPosition);
    direction = toTarget;
    mAngle = angleOf(direction);
    mNpcFlags |= 2;
    sSoundMgr->stopBgm(0x78);
}

void NpcMaple::enterEvAppearFlyLeaveEnd()
{
    f32 x;
    playAnim(4, -1);
    mBobAngle = 0;
    mSpeed = 0.16f;
    mFlyHeight = mPosition.y + 2.0f;
    mFlyTarget = mPosition;
    mFlyTarget.x += -15.0f;
    mFlyTarget.z += 2.0f;
    mNpcFlags |= 2;
    mLookTimer = 0x28;
    if (sSoundMgr->isBgmPlaying(sead::SafeString(sNpcMapleBgmName))) {
        sSoundMgr->stopBgm(0x78);
        sSoundMgr->playLocationBgm_004EB908(0xB4, true);
    }
}

void NpcMaple::enterEvAppearFlyLeaveWait()
{
    mNpcFlags &= ~2;
}

void NpcMaple::enterEvAppearFlyLeaveStart()
{
    f32 x;
    playAnim(4, -1);
    mNpcFlags |= 2;
    mLookTimer = 0xF;
    mSpeed = 0.02f;
    mBobAngle = 0;
    mFlyHeight = mPosition.y + 5.0f;
    mFlyTarget = mPosition;
    mFlyTarget.x += 1.5f;
    mFlyTarget.z += 8.0f;
}
