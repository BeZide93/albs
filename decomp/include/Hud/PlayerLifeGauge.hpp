#pragma once

#include "Hud/LifeGauge.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// 0x198 bytes, as far as is known
class PlayerLifeGauge : public LifeGauge
{
public:
    PlayerLifeGauge(AnimLayout* layout, sead::FixedSafeString<32>* names) : LifeGauge(layout, names) {}
    SEAD_RTTI_OVERRIDE(PlayerLifeGauge, LifeGauge);
    virtual void startIn(); // 00273ADC v14
    virtual bool isInDone(); // 00273ABC v18
    virtual void onHidden(); // 00273AF8 v34
    virtual s32 getLife(); // 0053AE18 v38
    virtual s32 getLifeMax(); // 0053ADFC v3C
    virtual void initPosition(); // 00273AF4 v40
    virtual void moveCurrentHeart(s32 index); // 0038A858 v44
    virtual bool needsReset(); // 0053AE34 v48

};
