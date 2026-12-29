#pragma once

#include "Layout/WidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class CurrentHeartIcon;
class HeartEffect;
class PaneBatch;

// The hearts of the player or of Shadow Link: 19 that are full or empty, and one that loses and gets quarters and goes from place to place.
// 0x198 bytes
class LifeGauge : public Widget
{
public:
    SEAD_RTTI_OVERRIDE(LifeGauge, Widget);
    LifeGauge(AnimLayout* layout, sead::FixedSafeString<32>* names); // 0038AAF4
    virtual void updateLayout(); // 0038A5C0 v08
    virtual void update(); // 0038A948 v0C
    virtual void startIn(); // 001B692C v14
    virtual void updateWait(); // 0038A61C v28
    virtual void startOut(); // 0038A88C v2C
    virtual void onHidden(); // 0038AA68 v34
    virtual s32 getLife() = 0; // v38
    virtual s32 getLifeMax() = 0; // v3C
    virtual void initPosition(); // 0038A8EC v40
    virtual void moveCurrentHeart(s32 index); // 0038A85C v44
    virtual bool needsReset(); // 0055B294 v48
    void reset(); // 0038A674
    void setLayout(AnimLayout* layout, s16 anim); // 0038A928
    void updateMove(); // 00389F74
    void updateLife(); // 0038A2D4
    void startHeartEffect(s32 index); // 0038A4C8

    sead::PtrArrayImpl mHearts; // 1C
    void* mHeartBuffer[19]; // 28
    CurrentHeartIcon* mCurrentHeart; // 74
    s32 mCurrentIndex; // 78
    s32 mNextIndex; // 7C
    PaneBatch* mFullBatch; // 80
    PaneBatch* mEmptyBatch; // 84
    HeartEffect* mEffects; // 88
    sead::Vector3f mHeartPositions[20]; // 8C
    LayoutAnim mPositionAnim; // 17C
    s32 mLifeMax; // 188
    s32 mLife; // 18C
    f32 mAnimRate; // 190
    u8 mGaugeFlags; // 194
    bool mNeedsReset; // 195
    u8 unk196[0x2];
};
