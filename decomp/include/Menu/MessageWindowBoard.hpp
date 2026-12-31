#pragma once

#include "Message/MessageWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// The text of a signpost; its children are the one of a stone and one of another kind of board.
// 0xe4 bytes
class MessageWindowBoard : public MessageWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowBoard, MessageWindow);
    MessageWindowBoard(s32 kind); // 00486CB4
    virtual void startIn(); // 00486BF8 v14
    virtual void startOut(); // 00486C5C v2C

};
