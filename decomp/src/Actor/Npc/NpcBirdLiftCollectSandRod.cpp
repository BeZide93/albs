#include "Actor/Npc/NpcBirdLiftCollectSandRod.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Npc/NpcBirdLiftCollectStart.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void NpcBirdLift::enterCollectSandRod()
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
            s32 id = item->mId;
            if (mItemIds.mPtrNumMax > mItemIds.mPtrNum) {
                s32* newEntry = mFreeItemId;
                if (newEntry) {
                    mFreeItemId = (s32*)*newEntry;
                    *newEntry = id;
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
}

void NpcBirdLift::enterPreCollectRental()
{
    sead::Vector3f vector;
    vector = mStartPosition;
    vector.setAdd(vector, sNpcBirdLiftRentalStartOffset);
    mPrevPosition = vector;
    mPosition = vector;
}

void NpcBirdLift::enterPreCollectSandRod()
{
    sead::Vector3f vector;
    vector = mStartPosition;
    vector.setAdd(vector, sNpcBirdLiftSandRodStartOffset);
    mPrevPosition = vector;
    mPosition = vector;
    mTargetPosition = mStartPosition;
    mTargetPosition.setAdd(mTargetPosition, sNpcBirdLiftSandRodWaitOffset);
    mTimer.mDuration = 0x78;
    mTimer.mRate = 0.008333334f;
    mTimer.mTime = 0;
    mPhase = 0;
}

bool NpcBirdLift::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}
