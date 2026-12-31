#include "Actor/ActorSerialFilter.hpp"

#include "Actor/ActorBase.hpp"

bool ActorSerialFilter::matches(ActorBase* actor)
{
    return (actor->mId & 0x3FFFFF) == mSerial ? 1 : 0;
}
