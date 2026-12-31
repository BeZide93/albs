#include "Actor/TagHolocaustChecker.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Types.hpp"

bool ActorEvent::addActiveActor(s32 id)
{
    s32 isAdded;
    if (mActiveActors.mCount < mNodeNumMax) {
        ActiveActorNode* freeNode = mFreeNode;
        if (freeNode) {
            mFreeNode = (ActiveActorNode*)freeNode->mActorId;
            freeNode->mActorId = id;
            freeNode->unk4.mPrev = NULL;
            freeNode->unk4.mNext = NULL;
        }
        mActiveActors.mStartEnd.insertFront(&freeNode->unk4);
        mActiveActors.mCount++;
        if (freeNode) {
            isAdded = 1;
            return isAdded;
        }
    }
    isAdded = 0;
    return isAdded;
}
