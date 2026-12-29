#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Menu/DungeonMapIconKind.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
namespace nw { namespace lyt { class Pane; } }

// Something on the picture of the floor; Link's picture comes in three colors after the clothes (kinds 0 to 2).
// 0xb4 bytes
class DungeonMapIcon : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(DungeonMapIcon, InOutWidget);
    DungeonMapIcon(AnimLayout* parent, const sead::SafeString& mapPane); // 00469C44
    virtual void update(); // 00469BA0 v0C
    virtual void startWait(); // 00469738 v24
    virtual void updateWait(); // 004696DC v28
    virtual void onHidden(); // 00469AFC v34
    void updatePosition(); // 00469774
    void clear(); // 00469B14
    void show(DungeonMapIconKind kind, sead::Vector2f* position, s32 index, bool isOn); // 00469878
    void playLinkAttention(); // 0046982C

    LayoutAnim mLoopAnim; // 38
    LayoutAnim mPictureAnim; // 44
    LayoutAnim mRotateAnim; // 50
    LayoutAnim mLinkAttentionAnim; // 5C
    nw::lyt::Pane* mPanes[8]; // 68
    u8 mKind; // 88
    u8 unk89[0x3];
    sead::Vector2f mPosition; // 8C
    sead::Vector2f mMapCenter; // 94
    f32 mScale; // 9C
    s32 mIndex; // A0
    bool mIsOn; // A4
    u8 unkA5[0x3];
    sead::Vector2f mPrevPosition; // A8
    bool mIsUpdated; // B0
    u8 unkB1[0x3];
};
