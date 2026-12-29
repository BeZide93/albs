#include "Actor/TagDisableWallIn.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"

void TagDisableWallIn::calc()
{
    if (isFlagOn(0)) {
        sPlayerMgr->setWallInDisabled(false);
        mIsDead = true;
    }
}
