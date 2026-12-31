#include "Actor/AreaPlayerStateCheck.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/LMS_Color.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaPlayerStateCheck::calc()
{
    if (mIsDone != 0) return;
    checkHitInRoom(mShape, (ContactDelegate*)&mTouchDelegate, 0x100, NULL, NULL);
}

bool AreaPlayerStateCheck::onTouch(ContactInfo* contact)
{
    if (sPlayerMgr->isDashing()) {
        setFlag(0, true);
        mIsDone = 1;
    }
    return false;
}

AreaPlayerStateCheck::~AreaPlayerStateCheck()
{

}

sead::SafeString* AreaPlayerStateCheck::getEventPlayerName()
{
    return &sEmptyString;
}
