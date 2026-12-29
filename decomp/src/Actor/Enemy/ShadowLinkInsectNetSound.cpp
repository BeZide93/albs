#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkInsectNet.hpp"
#include "System/SafeString.hpp"

void ShadowLinkInsectNet::stopSwingSE()
{
    if (mLevel < 2) {
        mOwner->stopSE(sead::SafeString("SE_PL_Net_SWING"), 0);
        return;
    }
    mOwner->stopSE(sead::SafeString("SE_PL_Net_SWING_Lv2"), 0);
}
