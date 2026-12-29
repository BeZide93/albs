#include "Actor/Player/PlayerStateSwordWallFilter.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Types.hpp"

bool PlayerStateSwordWallFilter::isWall(ContactInfo* contact)
{
    s32 kind = (u32)(contact->mAttribute & 0x7E0) >> 5;
    return kind != 0x11 && kind != 0x13 && (contact->mOtherFlags & 128) == 0 ? 1 : 0;
}
