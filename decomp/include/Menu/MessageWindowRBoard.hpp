#pragma once

#include "Menu/MessageWindowBoard.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0xe4 bytes, as far as is known
class MessageWindowRBoard : public MessageWindowBoard
{
public:
    MessageWindowRBoard(s32 kind) : MessageWindowBoard(kind) {}
    SEAD_RTTI_OVERRIDE(MessageWindowRBoard, MessageWindowBoard);
};
