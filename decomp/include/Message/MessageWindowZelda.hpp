#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x154 bytes, as far as is known
class MessageWindowZelda : public TalkWindow
{
public:
    MessageWindowZelda();
    SEAD_RTTI_OVERRIDE(MessageWindowZelda, TalkWindow);
};
