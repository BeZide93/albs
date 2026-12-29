#pragma once

#include "Hud/NumberCounterWidget.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Shows how many of Mother Maiamai's children the player has.
// 0xa0 bytes
class KinStaCounter : public NumberCounterWidget
{
public:
    SEAD_RTTI_OVERRIDE(KinStaCounter, NumberCounterWidget);
    KinStaCounter(); // 0037B818
    virtual sead::SafeString* getWindowPaneName(); // 005598A8 v50
    virtual sead::SafeString* getPaneName(); // v5C
    virtual s32 getNumber(); // v60
    virtual s32 isHeld(); // v64

};

extern sead::SafeString sKinStaCounterSoundName;
