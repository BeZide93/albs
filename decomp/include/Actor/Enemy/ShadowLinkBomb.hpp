#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"

class EnemyShadowLink;

// Nothing to hold: the bombs are actors of their own.
// 0x10 bytes, as far as is known
class ShadowLinkBomb : public ShadowLinkWeapon
{
public:
    ShadowLinkBomb(EnemyShadowLink* owner); // 00399A2C

};
