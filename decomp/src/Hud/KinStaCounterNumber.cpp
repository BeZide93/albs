#include "Hud/KinStaCounterNumber.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/KinStaCounter.hpp"
#include "Hud/NumberCounterWidget.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 KinStaCounter::isHeld()
{
    s32 v = sMenuMgr->mCounterDisplay->mFlags & 8;
    if (v != 0) v = 1;
    return v;
}

s32 KinStaCounter::getNumber()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return -1;
    return sPlayerMgr2->getKinStaTotal();
}

sead::SafeString* KinStaCounter::getPaneName()
{
    return &sKinStaCounterNumberPaneName;
}

void NumberCounterWidget::holdCountSE(s32 soundId)
{
    if (soundId != -1) {
        SoundHandle handle;
        holdSE(soundId, &handle);
        handle.addPan(0.4f);
    }
}

void NumberCounterWidget::playEndSE(s32 soundId)
{
    if (soundId != -1) {
        SoundHandle handle;
        playSE(soundId, &handle);
        handle.addPan(0.4f);
    }
}
