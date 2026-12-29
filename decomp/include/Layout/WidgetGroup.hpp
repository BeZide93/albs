#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class LayoutWidget;
struct S_C_006C7D1C_38;
struct S_C_006C7D1C_40;
class WidgetGroup;

// 0x4 bytes, as far as is known
struct S_C_006C7D1C_38
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006C7D1C_40
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A widget with widgets of its own: they are in the window only while the group is shown.
// 0xc8 bytes
class WidgetGroup : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(WidgetGroup, InOutWidget);
    WidgetGroup(); // 0014D0F4
    virtual void startIn(); // 0014CFA0 v14
    virtual void onHidden(); // 001B6D8C v34
    void addChild(LayoutWidget* widget); // 0014CFF0
    void removeChild(LayoutWidget* widget); // 0014D02C

    sead::PtrArray<LayoutWidget> mWidgets; // 38
    void* mWidgetBuffer[32]; // 44
    bool mIsAdded; // C4
    u8 unkC5[0x3];
};
