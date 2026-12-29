#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// For the ghosts that sell hints.
// 0x154 bytes, as far as is known
class MessageWindowObake : public TalkWindow
{
public:
    MessageWindowObake();
    SEAD_RTTI_OVERRIDE(MessageWindowObake, TalkWindow);
};
