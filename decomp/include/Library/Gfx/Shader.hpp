#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class BindSymbol; } }
namespace nn { namespace gr { class Shader; } }

// A shader binary with the commands that load it.
// 0x128e8 bytes, as far as is known
class nn::gr::Shader
{
public:
    Shader(); // 003CD294
    u32* makeProgramCommand(u32* command, bool isPrologueIncluded); // 00562F64
    void setupBinary(void* binary, s32 vertexProgram, s32 geometryProgram); // 003CC530
    u32* makeFullCommand(u32* command); // 00562B24
    u32* makeUploadCommand(u32* command, s32 reg, u32* data, s32 size); // 00562D5C
    bool searchBindSymbol(nn::gr::BindSymbol* symbol, const char* name); // 00562DFC
    void makeConstantCommand(); // 003CD0F0
    u32* makeOutputMapCommand(u32* command, s32 vertexProgram, s32 geometryProgram); // 003CC61C

    s32 mVertexProgram; // 0
    s32 mGeometryProgram; // 4
    u8 mProgramNum; // 8
    u8 unk9[0x3];
    s32 mPrograms[32]; // C
    s32 mCode; // 8C
    s32 mCodeSize; // 90
    s32 mSwizzles[128]; // 94
    s32 mSwizzleNum; // 294
    u8 mPrimitiveMode; // 298
    u8 unk299[0x3];
    s32 mVertexBools; // 29C
    s32 mGeometryBools; // 2A0
    u32 mOutputCommand[48]; // 2A4
    s32 mOutputCommandSize; // 364
    u32 mConstantCommands[32][586]; // 368
    s32 mConstantCommandSizes[32]; // 12868
};
