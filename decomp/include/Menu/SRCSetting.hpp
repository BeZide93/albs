#pragma once

#include "Net/ShadowLinkPacket.hpp"
#include "Types.hpp"

class SRCSetting;
struct S_C_006F2CB4_74;

// 0x4 bytes, as far as is known
struct S_C_006F2CB4_74
{
    u8 unk0[0x4];
};

// Goes to the setting windows and comes back with the result: 1 for canceled, 2 for decided.
// 0x40 bytes, as far as is known
class SRCSetting
{
public:
    u8 mResult; // 0
    u8 unk1[0x3];
    ShadowLinkPacket mPacket; // 4
};
