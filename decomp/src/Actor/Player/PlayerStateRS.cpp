#include "Actor/Player/PlayerStateRS.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/MiniGameRSCrowly.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSState.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

void MiniGameRSMgr::onSwing()
{
    MiniGameRSState state = mState;
    if (state != cMiniGameRSState_Finish && state != cMiniGameRSState_Talk) {
        mHasSwung = true;
        mHasSwungInGame = true;
    }
}

// The direction depends on how early or late the swing is, the height on the stick.
bool MiniGameRSObj::hit(sead::Vector3f* playerPosition, sead::Vector2f* stick)
{
    s32 work[26];
    s32 frameDifference;
    s32 hitWindow;
    bool isFast = mIsFast;
    s32 frames = mFrames;
    if (isFast) {
        frameDifference = frames - 0x1A;
        hitWindow = 3;
    } else {
        frameDifference = frames - 0x23;
        hitWindow = 5;
    }
    if ((f32)frameDifference > (f32)(u32)hitWindow || -((f32)(u32)hitWindow) > (f32)frameDifference) return false;
    f32 stickRate = (stick->y - -1.0f) / 2.0f;
    f32 tension = stickRate * stickRate - stickRate;
    f32 curve = stickRate * stickRate - tension * stickRate * 2.0f;
    makeVector((sead::Vector3f*)((s32)work + 0x50), field<s32>(isFast ? (void*)&sMiniGameRSObjFastAnglePerFrame : (void*)&sMiniGameRSObjAnglePerFrame, 0x0) * frameDifference - sMiniGameRSObjBaseAngle + (s32)(s32)0x80000000, 0.55f);
    field<f32>(work, 0x54) = 0.0f + (1.2f - curve * 1.2f + curve * 0.1f + (tension * stickRate - tension) * 0.0f + tension * stickRate * 0.0f) * 0.6f;
    mVelocity.x = field<f32>(work, 0x50);
    mVelocity.y = field<f32>(work, 0x54);
    mVelocity.z = field<f32>(work, 0x58);
    mPosition.z = playerPosition->z;
    if (!mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)work, mEventPlayer.mEffects, "Hit");
        copy<2>(&mEffect, work);
    }
    mIsHit = true;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** crowlySlot = sActorMgr2->findNextActor(cActorId_MiniGameRSCrowly, sActorMgr2->mTable.mActors);
    MiniGameRSCrowly* miniGameRSCrowly = sead::DynamicCast<MiniGameRSCrowly>(*crowlySlot);
    if (miniGameRSCrowly) {
        ((sead::Vector3f*)((s32)work + 0x5C))->setSub(miniGameRSCrowly->mPosition, mPosition);
        copy<3>((void*)((s32)work + 64), (void*)((s32)work + 0x5C));
        ((sead::Vector3f*)((s32)work + 0x5C))->setMul(miniGameRSCrowly->mVelocity, mVelocity.y);
        copy<3>((void*)((s32)work + 0x34), (void*)((s32)work + 0x5C));
        ((sead::Vector3f*)((s32)work + 0x5C))->setMul(*(sead::Vector3f*)((s32)work + 0x34), 2.0f);
        copy<3>((void*)((s32)work + 0x28), (void*)((s32)work + 0x5C));
        ((sead::Vector3f*)((s32)work + 0x5C))->setDiv(*(sead::Vector3f*)((s32)work + 0x28), 0.02f);
        copy<3>((void*)((s32)work + 0x1C), (void*)((s32)work + 0x5C));
        ((sead::Vector3f*)((s32)work + 0x5C))->setAdd(*(sead::Vector3f*)((s32)work + 64), *(sead::Vector3f*)((s32)work + 0x1C));
        s32 v9 = field<s32>(work, 0x64);
        field<s32>(work, 0x4) = field<s32>(work, 0x5C);
        field<s32>(work, 0xC) = v9;
        field<f32>(work, 0x8) = 0.0f;
        ((sead::Vector3f*)((s32)work + 4))->normalize();
        copy<3>((void*)((s32)work + 16), &mVelocity);
        field<f32>(work, 0x14) = 0.0f;
        ((sead::Vector3f*)((s32)work + 16))->normalize();
        if (field<f32>(work, 0x10) * field<f32>(work, 0x4) + field<f32>(work, 0x14) * field<f32>(work, 0x8) + field<f32>(work, 0x18) * field<f32>(work, 0xC) >= 0.95f) mTargetId = miniGameRSCrowly->mId;
    }
    return true;
}

void PlayerStateRS::enter(PlayerStateChange* change)
{
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    sead::Vector3f* position;
    s32 miniGameItem;
    mModel->setChestFlag10(true);
    s32* angle = (s32*)(change->mState - 0xAD);
    switch ((s32)angle) {
    case 0:
        position = mPosition;
        position->setAdd(*position, sPlayerRSStartOffset);
        angle = mAngle;
        *angle = (s32)(s32)0xC0000000;
        break;
    case 2:
        angle = (s32*)data_006F5988;
        miniGameItem = (s8)mStateMgr->mMiniGameItem;
        if (miniGameItem == 9) {
            field<s32>(((sead::SafeString*)string), 0x0) = (s32)angle;
            ((sead::SafeString*)string)->mStringTop = "SE_PL_RS_SWING_ICE";
            sSoundMgr->playSystemSE((*(sead::SafeString*)string), NULL);
            return;
        }
        if (miniGameItem > 9) {
            if (miniGameItem == 0xA) {
                field<s32>(((sead::SafeString*)string2), 0x0) = (s32)angle;
                ((sead::SafeString*)string2)->mStringTop = "SE_PL_RS_SWING_TORNADO";
                sSoundMgr->playSystemSE((*(sead::SafeString*)string2), NULL);
                return;
            }
            if (miniGameItem == 0x17) {
                field<s32>(((sead::SafeString*)string3), 0x0) = (s32)angle;
                ((sead::SafeString*)string3)->mStringTop = "SE_PL_RS_SWING_WOOD";
                sSoundMgr->playSystemSE((*(sead::SafeString*)string3), NULL);
                return;
            }
        } else {
            if (miniGameItem == 7) {
                field<s32>(((sead::SafeString*)string4), 0x0) = (s32)angle;
                ((sead::SafeString*)string4)->mStringTop = "SE_PL_RS_SWING_SAND";
                sSoundMgr->playSystemSE((*(sead::SafeString*)string4), NULL);
                return;
            }
            if (miniGameItem == 8) {
                field<s32>(((sead::SafeString*)string5), 0x0) = (s32)angle;
                ((sead::SafeString*)string5)->mStringTop = "SE_PL_RS_SWING_FIRE";
                sSoundMgr->playSystemSE((*(sead::SafeString*)string5), NULL);
                return;
            }
        }
        break;
    case 1: default:
        break;
    }
}

void PlayerStateRS::execute(PlayerStateId state, bool isInEvent)
{
    s32 targetAngle3;
    s32 targetAngle;
    s32 targetAngle2;
    ActorBase** mgrSlot;
    sead::ControllerBase* pad;
    bool isSwingOver;
    f32 x;
    s32* chestAngle;
    f32 stickX;
    f32 rawStickX;
    s32 sPlayerRSChestAngleMax2;
    f32 stickX3;
    s32* chestAngle4;
    f32 scaledStickX;
    ActorMgr* sActorMgr2;
    RoomChangeEvent* roomChangeEvent = (RoomChangeEvent*)(state - 0xAD);
    switch ((s32)roomChangeEvent) {
    case 0:
        roomChangeEvent = mStateMgr->mRoomChangeEvent;
        if (!roomChangeEvent) return;
        roomChangeEvent = (RoomChangeEvent*)roomChangeEvent->finish(true);
        if (!roomChangeEvent) return;
        goto L171;
    case 1:
        mModel->mTiltRate = 0.0f;
        *mAngle = mAngleOffset + (s32)(s32)0xC0000000;
        chestAngle = &mModel->mChestAngleY;
        *chestAngle = mChestAngle.mAngle;
        chestAngle[1] = 0;
        mModel->setLookAt(true, &sPlayerRSLookPosition, 0.1f, 0.5f);
        stickX = mInput->mPad->mLeftStick.y;
        rawStickX = stickX;
        sPlayerRSChestAngleMax2 = sPlayerRSChestAngleMax;
        if (rawStickX < 0.0f) stickX *= 0.5f;
        if (!(rawStickX < 0.0f)) stickX *= 0.75f;
        targetAngle = toInt((f32)sPlayerRSChestAngleMax2 * stickX);
        mChestAngle.update(&targetAngle, 0.1f, 0.7f);
        mStateMgr->mAction.mKind = cPlayerAction_Swing;
        roomChangeEvent = (RoomChangeEvent*)mInput->mPad->mPadTrig;
        if (((s32)roomChangeEvent & 1) == 0) return;
        sActorMgr2 = sActorMgr;
        mgrSlot = sActorMgr2->findNextActor(cActorId_MiniGameRSMgr, sActorMgr2->mTable.mActors);
        while (sActorMgr->mTable.mEnd != mgrSlot) {
            ActorBase* p22 = *mgrSlot;
            ActorBase* actorBase = p22;
            p22 = sead::DynamicCast<MiniGameRSMgr>(p22);
            ActorBase* mgr = p22;
            if (mgr) ((MiniGameRSMgr*)mgr)->onSwing();
            mgrSlot = sActorMgr->findNextActor(cActorId_MiniGameRSObj, &mgrSlot[1]);
        }
        break;
    case 2:
        *mAngle = mAngleOffset + (s32)(s32)0xC0000000;
        mStateMgr->mAction.mKind = cPlayerAction_Swing;
        isSwingOver = mModel->mUpperAnim.isFinished();
        pad = mInput->mPad;
        if (isSwingOver) {
            if ((s32)(pad->mPadHold & 1) == 0) {
                changeState(cPlayerState_RSSwingInv);
                return;
            }
            changeState(cPlayerState_RSFollow);
            return;
        }
        if ((s32)(pad->mPadTrig & 1) == 0 || (u32)mStateMgr->mStateTimer <= 5) {
            s32* chestAngle2 = &mModel->mChestAngleY;
            *chestAngle2 = mChestAngle.mAngle;
            chestAngle2[1] = 0;
            mModel->setLookAt(true, &sPlayerRSLookPosition, 0.1f, 0.5f);
            f32 stickX2 = mInput->mPad->mLeftStick.y;
            f32 rawStickX2 = stickX2;
            s32 sPlayerRSChestAngleMax3 = sPlayerRSChestAngleMax;
            if (rawStickX2 < 0.0f) stickX2 *= 0.5f;
            if (!(rawStickX2 < 0.0f)) stickX2 *= 0.75f;
            targetAngle3 = toInt((f32)sPlayerRSChestAngleMax3 * stickX2);
            mChestAngle.update(&targetAngle3, 0.1f, 0.7f);
            roomChangeEvent = (RoomChangeEvent*)mStateMgr->mStateTimer;
            if ((u32)(s32)roomChangeEvent != (u32)8) return;
            ActorMgr* sActorMgr3 = sActorMgr;
            ActorBase** ballSlot = sActorMgr3->findNextActor(cActorId_MiniGameRSObj, sActorMgr3->mTable.mActors);
            roomChangeEvent = (RoomChangeEvent*)sActorMgr->mTable.mEnd;
            if ((s32)roomChangeEvent == (s32)ballSlot) return;
            for (;;) {
                ActorBase* p42 = *ballSlot;
                ActorBase* actorBase3 = p42;
                p42 = sead::DynamicCast<MiniGameRSObj>(p42);
                ActorBase* ball = p42;
                if (ball) {
                    sead::Vector3f* position = mPosition;
                    f32 distanceX = field<f32>(ball, 0x3D0) - position->x;
                    f32 distanceY = field<f32>(ball, 0x3D4) - position->y;
                    f32 distanceZ = field<f32>(ball, 0x3D8) - position->z;
                    if (__builtin_sqrtf(distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ) < 3.0f && ((MiniGameRSObj*)ball)->hit(position, &mInput->mPad->mLeftStick)) {
                        s32 miniGameItem = (s8)mStateMgr->mMiniGameItem;
                        if (miniGameItem == 9) {
                            mPlayer->playSE(sead::SafeString("SE_PL_RS_HIT_ICE"), NULL);
                        } else if (miniGameItem > 9) {
                            if (miniGameItem == 0xA) {
                                mPlayer->playSE(sead::SafeString("SE_PL_RS_HIT_TORNADO"), NULL);
                            } else if (miniGameItem == 0x17) {
                                mPlayer->playSE(sead::SafeString("SE_PL_RS_HIT_WOOD"), NULL);
                            }
                        } else if (miniGameItem == 7) {
                            mPlayer->playSE(sead::SafeString("SE_PL_RS_HIT_SAND"), NULL);
                        } else if (miniGameItem == 8) {
                            mPlayer->playSE(sead::SafeString("SE_PL_RS_HIT_FIRE"), NULL);
                        }
                    }
                }
                ballSlot = sActorMgr->findNextActor(cActorId_MiniGameRSObj, &ballSlot[1]);
                roomChangeEvent = (RoomChangeEvent*)sActorMgr->mTable.mEnd;
                if ((s32)roomChangeEvent == (s32)ballSlot) return;
            }
        }
        break;
    case 3:
        *mAngle = mAngleOffset + (s32)(s32)0xC0000000;
        mStateMgr->mAction.mKind = cPlayerAction_Swing;
        if (mModel->mUpperAnim.isFinished()) goto L171;
        if ((s32)(mInput->mPad->mPadTrig & 1) == 0) {
            s32* chestAngle3 = &mModel->mChestAngleY;
            *chestAngle3 = mChestAngle.mAngle;
            chestAngle3[1] = 0;
            mModel->setLookAt(true, &sPlayerRSLookPosition, 0.1f, 0.5f);
            stickX3 = mInput->mPad->mLeftStick.y;
            if (stickX3 < 0.0f) goto L1BC;
            goto L1C3;
        }
        break;
    case 4:
        *mAngle = mAngleOffset + (s32)(s32)0xC0000000;
        if ((s32)(mInput->mPad->mPadHold & 1) == 0) {
            changeState(cPlayerState_RSSwingInv);
            return;
        }
        chestAngle4 = &mModel->mChestAngleY;
        *chestAngle4 = mChestAngle.mAngle;
        chestAngle4[1] = 0;
        mModel->setLookAt(true, &sPlayerRSLookPosition, 0.1f, 0.5f);
        stickX3 = mInput->mPad->mLeftStick.y;
        if (!(0.0f > stickX3)) goto L1C3;
        goto L1BC;
    default:
        return;
    }
    changeState(cPlayerState_RSSwing);
    return;
L171:;
    changeState(cPlayerState_RSWait);
    return;
L1C3:;
    scaledStickX = stickX3 * 0.75f;
    goto L194;
L1BC:;
    scaledStickX = stickX3 * 0.5f;
L194:;
    targetAngle2 = toInt((f32)sPlayerRSChestAngleMax * scaledStickX);
    mChestAngle.update(&targetAngle2, 0.1f, 0.7f);
    return;
}

PlayerStateRS::PlayerStateRS(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mAngleOffset = 0;
    unk74 = 0;
    mChestAngle.mAngle = 0;
    mChestAngle.mVelocity = 0;
}

PlayerStateRS::~PlayerStateRS()
{
    mModel->setChestFlag10(false);
}

void PlayerModel::setChestFlag10(bool isOn)
{
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[mChestJoint];
    u32 flags = h3dBoneTransform->mFlags;
    h3dBoneTransform->mFlags = !isOn ? (s32)(flags & ~16) : (s32)(flags | 16);
}

s32 PlayerStateRS::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 4;
}
