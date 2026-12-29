#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Hud/LifeGauge.hpp"
#include "Hud/PlayerLifeGauge.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Types.hpp"

bool PlayerLifeGauge::isInDone()
{
    LayoutWindow* window = mWindow;
    return (u8)window->mState != 3 || (u8)window->mNextState != 3 ? 0 : 1;
}

void PlayerLifeGauge::startIn()
{
    LifeGauge::startIn();
    mNeedsReset = false;
}

void PlayerLifeGauge::initPosition()
{

}

void PlayerLifeGauge::onHidden()
{
    LifeGauge::onHidden();
    mNeedsReset = false;
}

void PlayerLifeGauge::moveCurrentHeart(s32 index)
{
    LifeGauge::moveCurrentHeart(index);
}

s32 PlayerLifeGauge::getLifeMax()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return (s32)sPlayerMgr2;
    return sPlayerMgr2->getLifeMax();
}

s32 PlayerLifeGauge::getLife()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return (s32)sPlayerMgr2;
    return sPlayerMgr2->getLife();
}

bool PlayerLifeGauge::needsReset()
{
    return mNeedsReset;
}
