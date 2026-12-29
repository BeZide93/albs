#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// Message window of Yuga in Ganon's body.
// 0x154 bytes
class MessageWindowMedium : public TalkWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowMedium, TalkWindow);
    MessageWindowMedium(); // 00475E24

};
