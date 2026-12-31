#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// Message window of the great fairy.
// 0x154 bytes
class MessageWindowYousei : public TalkWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowYousei, TalkWindow);
    MessageWindowYousei(); // 0046EA7C

};
