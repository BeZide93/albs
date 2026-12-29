#include "Layout/PaneTraverse.hpp"

#include "Library/LayoutPane.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

nw::lyt::Pane* getNextPane(nw::lyt::Pane* pane)
{
    nw::ut::internal::LinkListNode* next;
    if ((s32)pane->mChildren.mCount == 0) {
        for (;;) {
            nw::lyt::Pane* parent = pane->mParent;
            if (!parent) break;
            nw::ut::internal::LinkListNode* next2 = pane->mLink.mNext;
            if (next2 != &parent->mChildren.mNode) {
                next = next2;
                return (nw::lyt::Pane*)((u8*)next + -0x4);
            }
            pane = parent;
        }
        return NULL;
    }
    next = pane->mChildren.mNode.mNext;
    return (nw::lyt::Pane*)((u8*)next + -0x4);
}
