#include "Actor/EventPlayerFunctions.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void xlink::SystemSLink::destroyUser(xlink::UserInstanceSLink* user)
{
    xlink::UserResourceNodeSLink* resource = user->mResource;
    ((sead::ListNode*)((u8*)user + resource->mUsersOffset))->erase();
    s32 v2 = resource->mUsers.mCount - 1;
    resource->mUsers.mCount = v2;
    if (v2 != 0) return;
    ((sead::ListNode*)((u8*)resource + mUserResourcesOffset))->erase();
    mUserResources.mCount--;
    deleteObject(resource);
}
