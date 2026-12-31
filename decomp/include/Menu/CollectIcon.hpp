#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AnimLayout;

// One of the things in the collection.
// 0x58 bytes
class CollectIcon : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(CollectIcon, LayoutWidget);
    CollectIcon(AnimLayout* parent, s32 item); // 00463FE8
    virtual void startWait(); // 00463E68 v24
    virtual void updateWait(); // 00463DB8 v28
    virtual void onHidden(); // 00463FD0 v34
    static bool isOwned(s32 item); // 004262AC
    static s32 getIconFrame(s32 item); // 004265BC
    void select(bool isTouched); // 00463E98

    LayoutAnim mTouchAnim; // 20
    LayoutAnim mDecideAnim; // 2C
    LayoutAnim mReleaseAnim; // 38
    LayoutAnim mIconAnim; // 44
    s32 mItem; // 50
    bool mIsTouched; // 54
    bool mIsSelected; // 55
    u8 unk56[0x2];
};
