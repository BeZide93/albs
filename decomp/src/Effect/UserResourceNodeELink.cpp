#include "Effect/UserResourceNodeELink.hpp"

#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void xlink::UserResourceNodeELink::setUp(xlink::ResourceBuffer* resources)
{
    if ((u32)(s32)mResource->mHeader == (u32)(s32)data_007161D8) {
        xlink::ResUserHeaderELink* resUserHeaderELink = resources->searchUser(mUserName);
        if (resUserHeaderELink) {
            mResource->setHeader(resUserHeaderELink);
            mResource->setUp();
        }
    }
}

xlink::UserResourceNodeELink::UserResourceNodeELink(const char* name, sead::Heap* heap, xlink::SystemELink* system)
{
    mListNode.mPrev = NULL;
    mUserName = name;
    mListNode.mNext = NULL;
    mUsers.mStartEnd.mNext = &mUsers.mStartEnd;
    mUsers.mCount = 0;
    mUsersOffset = -1;
    mUsers.mStartEnd.mPrev = &mUsers.mStartEnd;
    mHeap = heap;
    mIgnoredErrors = 0;
    mResource = new (heap, 4) xlink::UserResourceELink(this, system);
    mConditionNames[0] = NULL;
    mConditionNames[1] = NULL;
    mConditionNames[2] = NULL;
    mUsersOffset = 0;
    mIgnoredErrors = 0;
}
