#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Message/KenjaKind.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// Message window for the seven sages and Ravio, with a picture of who speaks.
// 0x160 bytes
class MessageWindowKenja : public TalkWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowKenja, TalkWindow);
    MessageWindowKenja(); // 004615D4
    virtual void setKenja(KenjaKind kenja); // 00461574 v50

    LayoutAnim mColorAnim; // 154
};
