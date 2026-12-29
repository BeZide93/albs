#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x154 bytes, as far as is known
class MessageWindowNormal : public TalkWindow
{
public:
    MessageWindowNormal();
    SEAD_RTTI_OVERRIDE(MessageWindowNormal, TalkWindow);
};
