#include "Actor/Player/HammerWallFilter.hpp"

#include "Actor/Object/ObjWinder.hpp"

bool HammerWallFilter::accepts(ContactInfo* contact)
{
    return (contact->mAttribute & 0x7E0) != 0x220 ? 1 : 0;
}
