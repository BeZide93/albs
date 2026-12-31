#include "Library/LayoutDrawTraversal.hpp"

#include "Library/LayoutPane.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::lyt::DrawTraversal::visitPanes(nw::lyt::Pane* root)
{
    s32 nextPane;
    s32 listEnd;
    s32 nextLink;
    if ((root->mFlags & 1) != 0 && root->accept(mVisitor) && (s32)root->mChildren.mCount != 0) {
        nw::ut::internal::LinkListNode* next = root->mChildren.mNode.mNext;
        s32 pane = (s32)((u8*)next + -0x4);
        if ((u32)(s32)next != (u32)4) {
            for (;;) {
                if ((field<u8>(pane, 0x44) & 1) != 0 && vcall<s32>(pane, 0x44, (s32)mVisitor) != 0 && field<s32>(pane, 0x10) != 0) {
                    nextPane = field<s32>(pane, 0x14) - 4;
                    if (nextPane != 0) goto L21;
                }
                listEnd = field<s32>(pane, 0xC) + 0x14;
                nextLink = field<s32>(pane == 0 ? listEnd : pane + 4, 0x0);
                if (nextLink != listEnd) {
                    nextPane = nextLink - 4;
                    if (nextPane != 0) goto L21;
                }
                for (;;) {
                    pane = field<s32>(pane, 0xC);
                    if ((u32)pane == (u32)(s32)root) return;
                    s32 parentListEnd = field<s32>(pane, 0xC) + 0x14;
                    s32 parentNextLink = field<s32>(pane == 0 ? parentListEnd : pane + 4, 0x0);
                    if (parentNextLink != parentListEnd) {
                        nextPane = parentNextLink - 4;
                        if (nextPane != 0) break;
                    }
                }
            L21:;
                pane = nextPane;
            }
        }
    }
}
