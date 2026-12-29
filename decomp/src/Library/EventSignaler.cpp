#include "Library/EventSignaler.hpp"

#include "Resource/ResourceMgrCreate.hpp"

void nn::os::EventSignaler::signal()
{
    mEvent->signal();
}
