#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x154 bytes, as far as is known
class MessageWindowHilda : public TalkWindow
{
public:
    MessageWindowHilda();
    SEAD_RTTI_OVERRIDE(MessageWindowHilda, TalkWindow);
};
