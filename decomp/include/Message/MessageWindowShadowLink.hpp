#pragma once

#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// Message window of a shadow Link.
// 0x154 bytes
class MessageWindowShadowLink : public TalkWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowShadowLink, TalkWindow);
    MessageWindowShadowLink(); // 00473070

};
