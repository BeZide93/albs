#pragma once

#include "Heap/DisposerBase.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemIcon;
struct S_C_006E0690_20;
namespace nw { namespace lyt { class Pane; } }

// 0x6c bytes, as far as is known
struct S_C_006E0690_20
{
    u8 unk0[0x68];
    s32 unk68; // 68
};

// The picture of an item in a menu.
// 0x50 bytes
class ItemIcon : public DisposerBase, public LayoutWidget
{
public:
    ItemIcon(AnimLayout* a1, const sead::SafeString& a2); // 0031BF10
    ItemIcon(); // 0031BFA0
    ~ItemIcon(); // 0031C00C
    SEAD_RTTI_OVERRIDE(ItemIcon, LayoutWidget);
    void create(AnimLayout* parent, const sead::SafeString& name); // 0031B220
    void setItem(s32 item, s32 keepsVisibility); // 0031B6A0
    s32 setSelected(s32 isSelected); // 0031BEC0
    void setItemVisible(s32 isVisible); // 0031B348
    void setIcon(ItemIconKind iconKind, s32 level, s32 keepsVisibility); // 0031B438
    void setAnyItem(s32 item, s32 keepsVisibility); // 0031B570
    bool isItemVisible(); // 0054C850

    LayoutAnim mItemAnim; // 30
    LayoutAnim mOnOffAnim; // 3C
    nw::lyt::Pane* mItemPane; // 48
    s32 mItemFrame; // 4C
};
