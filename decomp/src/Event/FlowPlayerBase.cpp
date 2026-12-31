#include "Event/FlowPlayerBase.hpp"

#include "System/SafeString.hpp"
#include "Types.hpp"

FlowPlayerBase::~FlowPlayerBase()
{

}

void sead::WBufferedSafeString::assureTermination() const
{
    ((char16*)mStringTop)[mBufferSize - 1] = 0;
}
