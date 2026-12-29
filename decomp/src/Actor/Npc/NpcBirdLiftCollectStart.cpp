#include "Actor/Npc/NpcBirdLiftCollectStart.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjDropRentalItem.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void NpcBirdLift::enterCollectRental()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    s32 i = 0;
    if (mItemIds.mPtrNum > 0) {
        do {
            void* entry = mItemIds.mPtrs[i];
            i++;
            field<s32>(entry, 0x0) = (s32)mFreeItemId;
            mFreeItemId = (s32*)entry;
        } while (mItemIds.mPtrNum > i);
    }
    mItemIds.mPtrNum = 0;
    while (actors != end) {
        ActorBase** found = sActorMgr2->findNextActor(cActorId_ObjDropRentalItem, actors);
        if (found == end) break;
        ActorBase* item = *found;
        if (item) {
            f32 id = flt(item->mId);
            if (mItemIds.mPtrNumMax > mItemIds.mPtrNum) {
                s32* newEntry = mFreeItemId;
                if (newEntry) {
                    mFreeItemId = (s32*)*newEntry;
                    (f32&)*newEntry = id;
                }
                s32 ptrNum = mItemIds.mPtrNum;
                if (ptrNum < mItemIds.mPtrNumMax) {
                    mItemIds.mPtrs[ptrNum] = newEntry;
                    mItemIds.mPtrNum++;
                }
            }
        }
        actors = &found[1];
    }
    mHoverAngle = 0;
    mAnimSpeed = 3.0f;
    mPhase = 0;
    mTimer.mDuration = 0x5A;
    mTimer.mRate = 0.011111111f;
    mTimer.mTime = 0;
    mItemTimer.mDuration = 0x1E;
    mItemTimer.mRate = 0.033333335f;
    mItemTimer.mTime = 0;
}

void NpcBirdLift::executePreCollectSandRod()
{
    sead::Vector3f dropPosition;
    s32 animRequest2[24];
    sead::Vector3f lookPosition;
    sead::Vector3f toPlayer;
    s32 playerAngle;
    f32 x;
    s32 newTime;
    f32 y;
    lookPosition = mPosition;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** found = sActorMgr2->findNextActor(cActorId_ObjDropRentalItem, sActorMgr2->mTable.mActors);
    if (found != end) {
        ActorBase* item = *found;
        if (item) {
            f32 x5 = field<f32>(item, 0x3D0);
            f32 x6 = field<f32>(item, 0x3D4);
            lookPosition.z = field<f32>(item, 0x3D8);
            lookPosition.x = x5;
            lookPosition.y = x6;
        }
    }
    u8 phase = mPhase;
    if (phase == 0) {
        u32 time = mTimer.mTime;
        if (time >= mTimer.mDuration) {
            new (((AnimRequest*)animRequest2)) AnimRequest(4, 0xA, false);
            mAnimator->play(((AnimRequest*)animRequest2));
            mPhase++;
            goto L89;
        }
        newTime = (s32)time + 1;
    } else {
        if (phase == 1) {
            Animator* animator = mAnimator;
            AnimTrack* tracks = animator->mTracks;
            if (tracks->mIsLoop) goto L89;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L89;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L89;
            }
            if (animator->mTracks->mAnim != 4) goto L89;
            AnimRequest animRequest(0, 0xA, false);
            mAnimator->play(&animRequest);
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 x15 = playerPosition->x;
            y = playerPosition->y;
            dropPosition.z = playerPosition->z;
            dropPosition.x = x15;
            dropPosition.y = y;
            ObjDropRentalItem::spawn(&dropPosition, 0, 7);
            PlayerTalker* playerTalker = sPlayerMgr2->getPlayerTalker();
            if (playerTalker) {
                new (&((AnimRequest*)animRequest2)->mTrackBuffer[0].mStartFrame) sead::SafeString("Link_Encounter:Link_EncounterWait");
                playerTalker->playAnimByName(*(sead::SafeString*)&((AnimRequest*)animRequest2)->mTrackBuffer[0].mStartFrame);
            }
            mTimer.mDuration = 0x3C;
            mTimer.mRate = 0.016666668f;
            mTimer.mTime = 0;
            mPhase++;
            goto L89;
        }
        if (phase != 2) goto L89;
        u32 time2 = mTimer.mTime;
        if (time2 >= mTimer.mDuration) {
            mStateMachine.change(cState_CollectSandRod);
            goto L89;
        }
        newTime = (s32)time2 + 1;
    }
    mTimer.mTime = newTime;
L89:;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32* angle = NULL;
    playerAngle = angleOf(toPlayer);
    if ((s32)mStateMachine.mTimer > 0x1E) angle = &playerAngle;
    fly(angle, 0, false);
    sPlayerMgr2->requestLookAt(&lookPosition, 3, 0.07f);
}
