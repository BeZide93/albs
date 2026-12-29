#include "Hud/GameCoinCounter.hpp"

#include "Hud/NumberCounter.hpp"
#include "Hud/NumberCounterWidget.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"

GameCoinCounter::GameCoinCounter()
    : NumberCounterWidget(3, 0x12C, 5, 0x3C)
{
    ((NumberCounter&)*this).setSounds(sGameCoinCounterSoundName);
}

sead::SafeString* GameCoinCounter::getWindowPaneName()
{
    return &sGameCoinCounterWindowPaneName;
}
