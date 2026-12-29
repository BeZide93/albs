#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class BindSymbol; } }

// Where a shader keeps one of its inputs or uniforms.
// 0x8 bytes, as far as is known
class nn::gr::BindSymbol
{
public:
    BindSymbol(u8 shaderType, u8 symbolType) : mShaderType(shaderType), mSymbolType(symbolType), mStart(0xFF), mEnd(0xFF), mName(NULL) {}
    BindSymbol(); // 003CBE60

    u8 mShaderType; // 0
    u8 mSymbolType; // 1
    u8 mStart; // 2
    u8 mEnd; // 3
    const char* mName; // 4
};
