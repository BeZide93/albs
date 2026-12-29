#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// Only the type that sead::DynamicCast knows CounterWidget by.
// 0x38 bytes, as far as is known
class CounterWidgetType : public InOutWidget
{
public:
    CounterWidgetType() : InOutWidget() {}
    SEAD_RTTI_OVERRIDE(CounterWidgetType, InOutWidget);
};
