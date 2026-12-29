#pragma once

#include "System/SafeString.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

class LayoutTextureMapNode;
struct S_C_006F4F84_1C;
namespace nw { namespace lyt { class TextureInfo; } }
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }

// 0x10 bytes, as far as is known
struct S_C_006F4F84_1C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// A node of a sead::StrTreeMap together with its value and the room for its key.
// 0x64 bytes, as far as is known
class LayoutTextureMapNode
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void erase(); // 00687568 v08

    sead::StrTreeMapNode* mLeft; // 4
    sead::StrTreeMapNode* mRight; // 8
    TreeMapNodeColor mColor; // C
    u8 unkD[0x3];
    sead::SafeString mKey; // 10
    nw::lyt::TextureInfo* mTextureInfo; // 18
    sead::StrTreeMap* mMap; // 1C
    char mKeyBuffer[65]; // 20
    u8 unk61[0x3];
};
