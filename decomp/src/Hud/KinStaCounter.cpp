#include "Hud/KinStaCounter.hpp"

#include "Hud/NumberCounter.hpp"
#include "Hud/NumberCounterWidget.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"

KinStaCounter::KinStaCounter()
    : NumberCounterWidget(3, 0x64, 5, 0x3C)
{
    ((NumberCounter&)*this).setSounds(sKinStaCounterSoundName);
}

sead::SafeString* KinStaCounter::getWindowPaneName()
{
    return &sKinStaCounterPaneName;
}
