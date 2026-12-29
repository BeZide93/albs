#include "Actor/Object/MassFireContact.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MassFire.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Types.hpp"

bool MassFire::isPlayerContact(ContactInfo* contact)
{
    s32 isPlayer;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (contact->mOtherId == playerId) {
            isPlayer = 1;
            return isPlayer;
        }
    }
    isPlayer = 0;
    return isPlayer;
}

bool MassFire::onHit(ContactInfo* contact)
{
    mHit->add(NULL, contact);
    return false;
}
