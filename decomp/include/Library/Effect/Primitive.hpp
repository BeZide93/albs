#pragma once

#include "Library/Effect/PrimitiveBuffer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Types.hpp"

namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class Primitive; } }

// A model particles are drawn as instead of a flat picture.
// 0x810 bytes, as far as is known
class nw::eft::Primitive
{
public:
    bool mIsInitialized; // 0
    u8 unk1[0x3];
    s32 mIndexNum; // 4
    nw::eft::PrimitiveBuffer mPositions; // 8
    nw::eft::PrimitiveBuffer mColors; // 1C
    nw::eft::PrimitiveBuffer mTexCoords; // 30
    nw::eft::PrimitiveBuffer mIndices; // 44
    void* mUsedPositions; // 58
    void* mUsedColors; // 5C
    void* mUsedTexCoords; // 60
    u8 unk64[0x4];
    nn::gr::Vertex mVertex; // 68
    nn::gr::IndexStream mIndexStream; // 7F8
    void* mUsedIndices; // 804
    u8 mVramPlace; // 808
    bool mHasSingleColor; // 809
    u8 unk80A[0x2];
    nngx::Cmdlist* mCmdlist; // 80C
};
