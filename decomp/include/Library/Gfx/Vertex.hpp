#pragma once

#include "Library/Gfx/InterleaveInfo.hpp"
#include "Math/Matrix.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class BindSymbol; } }
namespace nn { namespace gr { class IndexStream; } }
namespace nn { namespace gr { class Vertex; } }
namespace sead { class Vector4f; }

// Where the vertex data come from, and the commands that tell the GPU.
// 0x790 bytes, as far as is known
class nn::gr::Vertex
{
public:
    Vertex() : mCommandSize(0) { memset(mCommand, 0, sizeof(mCommand)); for (s32 i = 0; i < 12; i++) { mIsAttributeEnabled[i] = 0; mInterleaveInfos[i].clear(); mConstAttributes[i].mDimension = 0; for (s32 j = 0; j < 4; j++) mConstAttributes[i].mValue[j] = 0.0f; } }
    void enableAttribute(const nn::gr::BindSymbol& symbol, s32 address, u8 dataType); // 00112D70
    void enableAttribute(const nn::gr::BindSymbol& symbol, u8 dimension, const sead::Vector4f& value); // 00112EA0
    void disableAttribute(s32 index); // 001138EC
    u32* makeFullCommand(u32* command); // 00113388
    u32* makeDrawCommand(u32* command, const nn::gr::IndexStream& stream); // 001132E8
    u32* makeDisableCommand(u32* command); // 005630C8

    s32 mCommandSize; // 0
    u32 mCommand[84]; // 4
    u8 mIsAttributeEnabled[12]; // 154
    nn::gr::InterleaveInfo mInterleaveInfos[12]; // 160
    nn::gr::ConstAttribute mConstAttributes[12]; // 6A0
};
