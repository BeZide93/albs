#pragma once

#include "Layout/ButtonWidget.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x94 bytes, as far as is known
class MapArrowButton : public ButtonWidget
{
public:
    MapArrowButton() : ButtonWidget() {}
    SEAD_RTTI_OVERRIDE(MapArrowButton, ButtonWidget);
    virtual void startIn(); // 0046EB54 v14
    virtual void onHidden(); // 0046EB80 v34

    u8 mDirection; // 90
    u8 unk91[0x3];
};
