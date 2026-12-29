#include "Actor/Object/ObjWinderSegmentHit.hpp"

#include "Actor/Enemy/EnemyGiiboParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"

void func_00516F24()
{

}

bool ObjWinder::onSegmentHit(ContactInfo* contact)
{
    mHit->add(mHitAttr, contact);
    return false;
}
