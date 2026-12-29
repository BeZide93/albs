#include "Layout/GameLayoutFindPartsPane.hpp"

#include "Layout/GameLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::lyt::Pane* GameLayout::findPartsPane(const char* name)
{
    nw::ut::internal::LinkListNode* next = mPartsLayouts.mNode.mNext;
    if (next != &mPartsLayouts.mNode) {
    L5:;
        for (;;) {
            s32 partsName = (s32)((u8*)next + -0x24);
            for (s32 i = 0; i < 0x18; i++) {
                s32 character = (s8)name[i];
                if (character != field<s8>(partsName, i)) {
                    next = next->mNext;
                    if (next != &mPartsLayouts.mNode) goto L5;
                    return NULL;
                }
                if (character == 0) break;
            }
            return (nw::lyt::Pane*)((u8*)next + -0xA4);
        }
        return (nw::lyt::Pane*)((u8*)next + -0xA4);
    }
    return NULL;
}
