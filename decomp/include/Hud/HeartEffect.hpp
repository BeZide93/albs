#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class AnimLayout;

// 0x2c bytes, as far as is known
class HeartEffect : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(HeartEffect, LayoutWidget);
    HeartEffect(); // 004A51FC
    virtual void startIn(); // 004A519C v14
    virtual void onHidden(); // 004A51D0 v34
    void init(AnimLayout* parent, const sead::SafeString& name); // 004A50E8

    LayoutAnim mAnim; // 20
};
