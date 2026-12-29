#include "Actor/Npc/NpcBirdLiftCollect.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void NpcBirdLift::executeCollectRental()
{
    s32 animRequest[23];
    f32 x;
    f32 x36;
    Timer* timer;
    s32 v27;
    u32 time4;
    void** itemId;
    void** itemIdsEnd;
    s32 carrierId;
    Actor* item;
    u8 phase = mPhase;
    if (phase == 0) {
        mTargetPosition.setAdd(mStartPosition, sNpcBirdLiftRentalWaitOffset);
        u32 time = mTimer.mTime;
        if (time >= mTimer.mDuration) {
            mItemTimer.mDuration = 0xDC;
            mItemTimer.mRate = 0.0045454544f;
            mItemTimer.mTime = 0;
            mPhase++;
        } else {
            mTimer.mTime = (s32)time + 1;
            u32 time2 = mItemTimer.mTime;
            if (mItemTimer.mDuration > time2) {
                mItemTimer.mTime = (s32)time2 + 1;
            } else if (mAnimator->mTracks->mAnim != 4) {
                new (((AnimRequest*)animRequest)) AnimRequest(4, 0xA, false);
                mAnimator->play(((AnimRequest*)animRequest));
            }
        }
    } else {
        if (phase != 1) {
            if (phase == 2) {
                ((sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackBuffer[1])->setAdd(mStartPosition, sNpcBirdLiftRentalLeaveOffset);
                s32 restFrames = mTimer.mDuration - mTimer.mTime;
                if (restFrames <= 1) restFrames = 1;
                copy<3>(&((AnimRequest*)animRequest)->mTrackBuffer[1].mEndFrame, &((AnimRequest*)animRequest)->mTrackBuffer[1]);
                ((sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackBuffer[2])->setSub(*(sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackBuffer[1].mEndFrame, mTargetPosition);
                copy<3>(&((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame, &((AnimRequest*)animRequest)->mTrackBuffer[2]);
                ((sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackBuffer[2])->setMul(*(sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackBuffer[0].mStartFrame, 1.0f / (f32)restFrames);
                copy<3>(&((AnimRequest*)animRequest)->mTrackNumMax, &((AnimRequest*)animRequest)->mTrackBuffer[2]);
                mTargetPosition.setAdd(mTargetPosition, *(sead::Vector3f*)&((AnimRequest*)animRequest)->mTrackNumMax);
                time4 = mTimer.mTime;
                if (time4 >= mTimer.mDuration) {
                    v27 = 0;
                    mPhase++;
                    timer = &mTimer;
                    x36 = 0.016666668f;
                    mTimer.mDuration = 0x3C;
                    goto L106;
                }
            } else {
                if (phase != 3) goto L140;
                time4 = mTimer.mTime;
                if (time4 >= mTimer.mDuration) {
                    mIsFinished = true;
                    goto L140;
                }
            }
            mTimer.mTime = (s32)time4 + 1;
            goto L140;
        }
        itemId = mItemIds.mPtrs;
        itemIdsEnd = &itemId[mItemIds.mPtrNum];
        (s32&)((AnimRequest*)animRequest)->mTrackBuffer[1].mStartFrame = 1;
        carrierId = mId;
        if (itemId != itemIdsEnd) {
            for (;;) {
                item = sActorMgr->mTable.findById(field<s32>(*itemId, 0x0));
                if (item) {
                    if (field<s32>(item, 0x478) == 0) break;
                    carrierId = item->mId;
                }
                itemId = &itemId[1];
                if (itemId == itemIdsEnd) goto L5C;
            }
            f32 x9 = item->mPosition.x;
            ((AnimRequest*)animRequest)->mTrackBuffer[1].mStartFrame = 0.0f;
            mTargetPosition.x = x9;
            mTargetPosition.y = item->mPosition.y;
            f32 z = item->mPosition.z;
            mTargetPosition.z = z;
            mTargetPosition.y = mStartPosition.y + 1.0f;
            f32 x10 = mPosition.x - x9;
            f32 x11 = mPosition.z - z;
            if (__builtin_sqrtf(x10 * x10 + x11 * x11) < 1.0f) {
                field<s32>(item, 0x478) = carrierId;
                s8 v3 = field<s8>(item, 0x418);
                if (v3 != -1) {
                    s32 v4 = field<s32>(item, 0x434);
                    if (field<s32>(v4, v3 * 8) == 0) {
                        s32 v5 = field<s32>(v4, v3 * 8 + 0x4);
                        if ((v5 & 1) == 0 || v5 == 0) goto L92;
                    }
                    pcall<void>(field<s32>(item, 0x428), (void*)(v4 + (v3 << 3)), 2);
                }
            L92:;
                s32 v8 = field<s32>(item, 0x424);
                u8 v9 = field<u8>(item, 0x418);
                field<u8>(item, 0x418) = 2;
                field<s32>(item, 0x414) = 0;
                field<u8>(item, 0x419) = v9;
                if (v8 != 0) {
                    const char* p2 = ((u32)field<s32>(item, 0x41C) > 2 ? (sead::SafeString*)(field<s32>(item, 0x420) + 0x48) : (sead::SafeString*)field<s32>(item, 0x420))->cstr();
                    ((EventPlayer*)field<s32>(item, 0x424))->start(p2);
                }
                s8 v12 = field<s8>(item, 0x418);
                s32 v13 = field<s32>(item, 0x42C);
                if (field<s32>(v13, v12 * 8) == 0) {
                    s32 v14 = field<s32>(v13, v12 * 8 + 0x4);
                    if ((v14 & 1) == 0 || v14 == 0) goto LC0;
                }
                pcall<void>(field<s32>(item, 0x428), (void*)(v13 + (v12 << 3)));
            LC0:;
                mHoverAngle = 0;
                mAnimSpeed = 3.0f;
                playSE(sead::SafeString("SE_BirdLift_GET_ITEM"), NULL);
            }
        }
    L5C:;
        if (!mHasPlayerDied) {
            u32 time3 = mItemTimer.mTime;
            if (time3 < mItemTimer.mDuration) {
                mItemTimer.mTime = (s32)time3 + 1;
            } else {
                mHasPlayerDied = true;
                sPlayerMgr->startDieRental();
            }
        }
        if (bits(((AnimRequest*)animRequest)->mTrackBuffer[1].mStartFrame) == 0) goto L140;
        if (!mHasPlayerDied) {
            mHasPlayerDied = true;
            sPlayerMgr->startDieRental();
        }
        playSE(sead::SafeString("SE_BirdLift_AWAY"), NULL);
        playSE(sead::SafeString("SE_BirdLift_V_AWAY"), NULL);
        x36 = 0.033333335f;
        mPhase++;
        timer = &mTimer;
        v27 = 0;
        mTimer.mDuration = 0x1E;
    L106:;
        timer->mRate = x36;
        timer->mTime = v27;
    }
L140:;
    Animator* animator = mAnimator;
    AnimTrack* tracks = animator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L162;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L162;
        }
        if (animator->mTracks->mAnim == 4) {
            new (((AnimRequest*)animRequest)) AnimRequest(0, 0xA, false);
            mAnimator->play(((AnimRequest*)animRequest));
        }
    }
L162:;
    fly(NULL, 0, false);
}

void NpcBirdLift::exitEventTalk(s32 next)
{
    mHasTalkTarget = false;
    mTalkAngle = 0;
}

void NpcBirdLift::enterEventTalk()
{
    sead::Vector3f vector;
    mTalkAnim = -1;
    mNextTalkAnim = -1;
    mTargetPosition = mHomePosition;
    mTargetPosition.y += 1.5f;
    mHoverAngle = 0;
    mAnimSpeed = 3.0f;
    vector.setSub(mTargetPosition, mPosition);
    mFlyAngle.unk4 = angleOf(vector);
}

void NpcBirdLift::executeCollectSandRod()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f leavePosition;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    u32 time;
    Actor* item;
    u8 phase = mPhase;
    if (phase == 0) {
        void** itemId = mItemIds.mPtrs;
        s32 carrierId = mId;
        void** itemIdsEnd = &itemId[mItemIds.mPtrNum];
        if (itemId != itemIdsEnd) {
            for (;;) {
                item = sActorMgr->mTable.findById(field<s32>(*itemId, 0x0));
                if (item) {
                    if (field<s32>(item, 0x478) == 0) break;
                    carrierId = item->mId;
                }
                itemId = &itemId[1];
                if (itemId == itemIdsEnd) goto L27;
            }
            f32 x = item->mPosition.x;
            mTargetPosition.x = x;
            mTargetPosition.y = item->mPosition.y;
            f32 z = item->mPosition.z;
            mTargetPosition.z = z;
            mTargetPosition.y = mStartPosition.y + 1.0f;
            f32 x2 = mPosition.x - x;
            f32 x3 = mPosition.z - z;
            if (__builtin_sqrtf(x2 * x2 + x3 * x3) >= 1.0f) goto LD5;
            field<s32>(item, 0x478) = carrierId;
            s8 v = field<s8>(item, 0x418);
            if (v != -1) {
                s32 v2 = field<s32>(item, 0x434);
                if (field<s32>(v2, v * 8) == 0) {
                    s32 v3 = field<s32>(v2, v * 8 + 0x4);
                    if ((v3 & 1) == 0 || v3 == 0) goto L62;
                }
                pcall<void>(field<s32>(item, 0x428), (void*)(v2 + (v << 3)), 2);
            }
        L62:;
            s32 v6 = field<s32>(item, 0x424);
            u8 v7 = field<u8>(item, 0x418);
            field<u8>(item, 0x418) = 2;
            field<s32>(item, 0x414) = 0;
            field<u8>(item, 0x419) = v7;
            if (v6 != 0) {
                const char* p2 = ((u32)field<s32>(item, 0x41C) > 2 ? (sead::SafeString*)(field<s32>(item, 0x420) + 0x48) : (sead::SafeString*)field<s32>(item, 0x420))->cstr();
                ((EventPlayer*)field<s32>(item, 0x424))->start(p2);
            }
            s8 v10 = field<s8>(item, 0x418);
            s32 v11 = field<s32>(item, 0x42C);
            if (field<s32>(v11, v10 * 8) == 0) {
                s32 v12 = field<s32>(v11, v10 * 8 + 0x4);
                if ((v12 & 1) == 0 || v12 == 0) goto L91;
            }
            pcall<void>(field<s32>(item, 0x428), (void*)(v11 + (v10 << 3)));
        L91:;
            mHoverAngle = 0;
            mAnimSpeed = 3.0f;
            goto LD5;
        }
    L27:;
        mPhase++;
        mTimer.mDuration = 0x1E;
        mTimer.mRate = 0.033333335f;
        mTimer.mTime = 0;
    } else {
        if (phase == 1) {
            leavePosition.setAdd(mStartPosition, sNpcBirdLiftSandRodLeaveOffset);
            s32 restFrames = mTimer.mDuration - mTimer.mTime;
            if (restFrames <= 1) restFrames = 1;
            vector2 = leavePosition;
            vector.setSub(vector2, mTargetPosition);
            vector5 = vector;
            vector4.setMul(vector5, 1.0f / (f32)restFrames);
            vector3 = vector4;
            mTargetPosition.setAdd(mTargetPosition, vector3);
            time = mTimer.mTime;
            if (time >= mTimer.mDuration) {
                mPhase++;
                mTimer.mDuration = 0x3C;
                mTimer.mRate = 0.016666668f;
                mTimer.mTime = 0;
                goto LD5;
            }
        } else {
            if (phase != 2) goto LD5;
            time = mTimer.mTime;
            if (time >= mTimer.mDuration) {
                mIsFinished = true;
                goto LD5;
            }
        }
        mTimer.mTime = (s32)time + 1;
    }
LD5:;
    fly(NULL, 0, false);
    sPlayerMgr->requestLookAt(&mPosition, 3, 0.07f);
}
