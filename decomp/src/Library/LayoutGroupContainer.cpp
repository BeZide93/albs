#include "Library/LayoutGroupContainer.hpp"

#include "Layout/AnimLayoutAddTrack.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::lyt::Group* nw::lyt::GroupContainer::findGroupByName(const char* name)
{
    nw::ut::internal::LinkListNode* next = mGroups.mNode.mNext;
    if (next != &mGroups.mNode) {
    L5:;
        for (;;) {
            s32 groupName = (s32)((u8*)next + 0x14);
            for (s32 i = 0; i < 0x18; i++) {
                s8 character = field<s8>(groupName, i);
                if (character != (s8)name[i]) {
                    next = next->mNext;
                    if (next != &mGroups.mNode) goto L5;
                    return NULL;
                }
                if (character == 0) break;
            }
            return (nw::lyt::Group*)((u8*)next + -0x4);
        }
        return (nw::lyt::Group*)((u8*)next + -0x4);
    }
    return NULL;
}
