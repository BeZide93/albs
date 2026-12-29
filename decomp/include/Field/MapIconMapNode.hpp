#pragma once

#include "System/SafeString.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

class MapIconMapNode;
struct S_C_006F4F70_24;
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }

// 0x10 bytes, as far as is known
struct S_C_006F4F70_24
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// A node of a sead::StrTreeMap together with its value and the room for its key.
// 0x6c bytes, as far as is known
class MapIconMapNode
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void erase(); // 00687548 v08

    sead::StrTreeMapNode* mLeft; // 4
    sead::StrTreeMapNode* mRight; // 8
    TreeMapNodeColor mColor; // C
    u8 unkD[0x3];
    sead::SafeString mKey; // 10
    f32 mX; // 18
    f32 mY; // 1C
    f32 mFrame; // 20
    sead::StrTreeMap* mMap; // 24
    char mKeyBuffer[65]; // 28
    u8 unk69[0x3];
};
