#include "Actor/Enemy/EnemyGiiboParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjBombBase.hpp"
#include "Actor/Object/ObjWinder.hpp"

bool ObjBombBase::onBodyHit(ContactInfo* contact)
{
    mHit->add(mHitAttr, contact);
    tryExplode(contact);
    return true;
}

void ObjBombBase::executeErase()
{

}
