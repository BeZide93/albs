#include "Actor/AreaDropOnSwitch.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "System/SafeString.hpp"

void AreaDropOnSwitch::drop()
{

}

AreaDropOnSwitch::~AreaDropOnSwitch()
{

}

sead::SafeString* AreaDropOnSwitch::getEventPlayerName()
{
    return &sEmptyString;
}
