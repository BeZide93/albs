#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// For voices that speak from afar.
// 0x154 bytes, as far as is known
class MessageWindowNenwa : public TalkWindow
{
public:
    MessageWindowNenwa();
    SEAD_RTTI_OVERRIDE(MessageWindowNenwa, TalkWindow);
};
