#pragma once

#include "Menu/TextMenuItem.hpp"
#include "System/Container.hpp"

// 0x64 bytes, as far as is known
class TextMenuItemNode : public TextMenuItem
{
public:
    sead::ListNode mListNode; // 5C
};
