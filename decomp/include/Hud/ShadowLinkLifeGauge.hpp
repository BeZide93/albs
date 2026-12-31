#pragma once

#include "Hud/LifeGauge.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// 0x198 bytes, as far as is known
class ShadowLinkLifeGauge : public LifeGauge
{
public:
    ShadowLinkLifeGauge(AnimLayout* layout, sead::FixedSafeString<32>* names) : LifeGauge(layout, names) {}
    SEAD_RTTI_OVERRIDE(ShadowLinkLifeGauge, LifeGauge);
    virtual s32 getLife(); // 0054F3CC v38
    virtual s32 getLifeMax(); // 0054F3AC v3C

};
