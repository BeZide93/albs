#include "Layout/AnimLayoutCreatePart.hpp"

#include "Layout/GameLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

nw::lyt::Pane* AnimLayout::createPart(AnimLayout* parent, const sead::SafeString& name)
{
    mParent = parent;
    const char* p = name.cstr();
    nw::lyt::Pane* partsPane = parent->mLayout->findPartsPane(p);
    mFlags &= ~4;
    s32 layout = field<s32>(partsPane, 0xAC);
    mLayout = (GameLayout*)layout;
    mName.copy((const char*)field<s32>(layout, 0x20));
    return partsPane;
}
