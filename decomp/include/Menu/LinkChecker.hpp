#pragma once

#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MapMarker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// Link's face on the map of the lower screen; at the edge, turned toward the player, while the place is outside.
// 0xdc bytes
class LinkChecker : public MapMarker
{
public:
    SEAD_RTTI_OVERRIDE(LinkChecker, MapMarker);
    LinkChecker(); // 004552E0
    virtual void updateLayout(); // 00454B50 v08
    virtual void update(); // 00455170 v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 004550C4 v10
    virtual void startIn(); // 00454B94 v14
    virtual void updatePosition(); // 00454CB8 v4C
    void showMapState(); // 00454C80
    void setPlace(sead::Vector3f* position); // 00454C38
    void setPlaceToPlayer(); // 00455054
    bool isPlayerOnMap(); // 00575EB4
    void hideMapState(); // 00455138

    LayoutAnim mVisibleAnim; // 94
    LayoutAnim mMapStateAnim; // A0
    LayoutAnim mLinkColorAnim; // AC
    bool mIsInAnimPlayed; // B8
    u8 unkB9[0x3];
    sead::Vector3f mPlayerPosition; // BC
    s32 mAngle; // C8
    bool mIsOutside; // CC
    u8 unkCD[0x3];
    nw::lyt::Pane* mPane; // D0
    nw::lyt::Pane* mPaneS; // D4
    bool mIsMapStateShown; // D8
    bool mIsWarping; // D9
    u8 unkDA[0x2];
};
