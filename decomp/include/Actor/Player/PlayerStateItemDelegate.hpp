#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerStateItem;

// 0x10 bytes, as far as is known
class PlayerStateItemDelegate
{
public:
    PlayerStateItemDelegate() {}
    PlayerStateItemDelegate(PlayerStateItem* owner, bool (PlayerStateItem::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerStateItem::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006861C8 v00

    PlayerStateItem* mOwner; // 4
    s32 mFunction[2]; // 8
};
