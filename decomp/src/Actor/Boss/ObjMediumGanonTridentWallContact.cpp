#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Types.hpp"

bool ObjMediumGanonTrident::onWallContact(ContactInfo* contact)
{
    mHasHit = true;
    f32 hitX = contact->mPosition.x;
    f32 hitY = contact->mPosition.y;
    mHitPosition.z = contact->mPosition.z;
    mHitPosition.x = hitX;
    mHitPosition.y = hitY;
    return true;
}
