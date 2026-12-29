#include "Actor/Enemy/EnemyGiiboParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojGuruGuruBar.hpp"
#include "Actor/Object/ObjWinder.hpp"

bool MojGuruGuruBar::onHit(ContactInfo* contact)
{
    mHitInfo->add(mHitAttr, contact);
    return false;
}
