#pragma once

#include "Gfx/DrawableListNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CommandWriter;

// One mesh of a model, or something else in a list of WorldRenderer.
// 0x8c bytes
class Drawable
{
public:
    SEAD_RTTI_BASE(Drawable);
    virtual bool draw(s32 pass, CommandWriter* writer) = 0; // v08
    void update(bool isForced); // 001710CC

    DrawableListNode mNodes[7]; // 4
    u8 unk74[0x4];
    s32 mMaterialSortKey; // 78
    u32 mSortKey; // 7C
    s32 mMaterialId; // 80
    u8 mLightSetIndex; // 84
    u8 mShaderIndex; // 85
    u8 mMeshKey; // 86
    u8 mPriority; // 87
    bool mIsTranslucent; // 88
    u8 mLayer; // 89
    u8 unk8A[0x2];
};
