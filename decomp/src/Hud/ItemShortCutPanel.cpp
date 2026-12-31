#include "Hud/ItemShortCutPanel.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ItemShortCutPanel::ItemShortCutPanel(AnimLayout* parent, const sead::SafeString& partName)
{
    AnimLayout* layout;
    mScrollAnim.mMode = 0;
    mScrollAnim.mIndex = -1;
    mScrollAnim.mFrame = 0.0f;
    mScrollAnim.mLayout = NULL;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mItem = -1;
    layout = new AnimLayout();
    (layout)->createPart(parent, partName);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(4);
    (layout)->addTrack(0, "Scroll", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Scroll_00"))->cstr()));
    (layout)->addTrack(1, "Roll", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Scroll_00"))->cstr()));
    (layout)->addTrack(2, "EnablePanel", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Panel_00"))->cstr()));
    (layout)->addTrack(3, "DisablePanel", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Panel_00"))->cstr()));
    mIcon.create(layout, "L_Item_00");
}
