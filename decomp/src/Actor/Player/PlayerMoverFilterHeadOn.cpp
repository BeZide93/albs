#include "Actor/Player/PlayerMoverFilterHeadOn.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerMover::filterHeadOn(ContactInfo* contact)
{
    return mIsHeadOnOnly && (u32)(s32)(s32)0xBF733333 > (u32)bits(mLineDirection.x * contact->mNormal.x + mLineDirection.y * contact->mNormal.y + mLineDirection.z * contact->mNormal.z) ? 0 : 1;
}
