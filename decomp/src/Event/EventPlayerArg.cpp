#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Raw.hpp"
#include "Types.hpp"

EventPlayerArg::EventPlayerArg(const char* name, EventPlayerHost* host)
{
    setUpEventPlayerArg(this, name, host);
    mVariation = -1;
    mMaterial = -1;
    unk20 = NULL;
}
