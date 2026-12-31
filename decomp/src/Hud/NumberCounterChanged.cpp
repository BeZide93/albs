#include "Hud/NumberCounterChanged.hpp"

#include "Hud/NumberCounter.hpp"
#include "Types.hpp"

s32 NumberCounter::isNumberChanged()
{
    s32 isChanged;
    s32 number = getNumber();
    if (number != -1) {
        s32 shownNumber = mShownNumber;
        if (shownNumber != -1) {
            isChanged = shownNumber != number ? 1 : 0;
            return isChanged;
        }
    }
    mShownNumber = number;
    isChanged = 0;
    return isChanged;
}
