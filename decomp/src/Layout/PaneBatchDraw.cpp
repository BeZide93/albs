#include "Layout/PaneBatchDraw.hpp"

#include "Layout/GameDrawer.hpp"
#include "Layout/PaneBatch.hpp"
#include "Layout/PartsPane.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern void* sPaneBatchVisitorFunctions[6];

nngx::Command* drawPaneBatch(nw::lyt::Drawer* drawer, nngx::Command* command, PaneBatch* batch, nw::lyt::DrawInfo* drawInfo)
{
    s32 visitor[7];
    s32 isAccepted;
    s32 isAccepted2;
    s32 nextPane;
    s32 listEnd;
    s32 nextNode;
    batch->updateOffsets();
    field<s32>(visitor, 0x0) = (s32)sPaneBatchVisitorFunctions;
    field<s32>(visitor, 0x4) = (s32)command;
    field<s32>(visitor, 0x8) = (s32)drawInfo;
    field<s32>(visitor, 0xC) = (s32)drawer;
    field<s32>(visitor, 0x10) = 0;
    field<s32>(visitor, 0x14) = (s32)batch;
    PartsPane* leader = batch->mLeader;
    if ((leader->mFlags & 1) != 0 && leader->accept((nw::lyt::PaneVisitor*)visitor)) {
        isAccepted = 1;
    } else {
        isAccepted = 0;
    }
    field<s32>(visitor, 0x10)++;
    if (isAccepted != 0 && (s32)leader->mChildren.mCount != 0) {
        nw::ut::internal::LinkListNode* next = leader->mChildren.mNode.mNext;
        s32 pane = (s32)((u8*)next + -0x4);
        if ((u32)(s32)next != (u32)4) {
            for (;;) {
                if ((field<u8>(pane, 0x44) & 1) != 0 && vcall<s32>(pane, 0x44, (s32)visitor) != 0) {
                    isAccepted2 = 1;
                } else {
                    isAccepted2 = 0;
                }
                field<s32>(visitor, 0x10)++;
                if (isAccepted2 != 0 && field<s32>(pane, 0x10) != 0) {
                    nextPane = field<s32>(pane, 0x14) - 4;
                    if (nextPane != 0) goto L3B;
                }
                listEnd = field<s32>(pane, 0xC) + 0x14;
                nextNode = field<s32>(pane == 0 ? listEnd : pane + 4, 0x0);
                if (nextNode != listEnd) {
                    nextPane = nextNode - 4;
                    if (nextPane != 0) goto L3B;
                }
                for (;;) {
                    pane = field<s32>(pane, 0xC);
                    if ((u32)pane == (u32)(s32)leader) return (nngx::Command*)field<s32>(visitor, 0x4);
                    s32 listEnd2 = field<s32>(pane, 0xC) + 0x14;
                    s32 nextNode2 = field<s32>(pane == 0 ? listEnd2 : pane + 4, 0x0);
                    if (nextNode2 != listEnd2) {
                        nextPane = nextNode2 - 4;
                        if (nextPane != 0) break;
                    }
                }
            L3B:;
                pane = nextPane;
            }
        }
    }
    return (nngx::Command*)field<s32>(visitor, 0x4);
}
