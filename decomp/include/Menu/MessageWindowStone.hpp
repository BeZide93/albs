#pragma once

#include "Menu/MessageWindowBoard.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0xe4 bytes, as far as is known
class MessageWindowStone : public MessageWindowBoard
{
public:
    MessageWindowStone(s32 kind) : MessageWindowBoard(kind) {}
    SEAD_RTTI_OVERRIDE(MessageWindowStone, MessageWindowBoard);
};
