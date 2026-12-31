#pragma once

#include "Hud/NumberCounterWidget.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Shows the number of Play Coins.
// 0xa0 bytes
class GameCoinCounter : public NumberCounterWidget
{
public:
    SEAD_RTTI_OVERRIDE(GameCoinCounter, NumberCounterWidget);
    GameCoinCounter(); // 003A1098
    virtual sead::SafeString* getWindowPaneName(); // 0055D770 v50
    virtual sead::SafeString* getPaneName(); // v5C
    virtual s32 getNumber(); // v60
    virtual s32 isHeld(); // v64

};

extern sead::SafeString sGameCoinCounterWindowPaneName;
