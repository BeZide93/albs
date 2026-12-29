#pragma once

#include "Types.hpp"

class CommandReader;
class DynamicMesh;
class DynamicMeshBuffer;
class DynamicMeshTexCoords;
class DynamicMeshTriangle;
struct S_002C1294__4;
struct S_002C1294___;
struct S_002C1294___4_30;
struct S_002C1294___4_30_24;
struct S_002C1294___B0;
namespace sead { class Heap; }

// 0x28 bytes, as far as is known
struct S_002C1294___4_30
{
    u8 unk0[0x24];
    S_002C1294___4_30_24* unk24; // 24
};

// 0x44 bytes, as far as is known
struct S_002C1294___4_30_24
{
    s32 unk0; // 0
    u8 unk4[0x3c];
    s32 unk40; // 40
};

// The vertices of a DynamicMeshModel and the commands that draw them.
// 0x28 bytes, as far as is known
class DynamicMeshBuffer
{
public:
    DynamicMeshBuffer(); // 002C126C
    DynamicMesh* getMesh(DynamicMesh* outMesh, s32 triangleNum); // 002C1720

    s32 mTriangleNumMax; // 0
    DynamicMeshTriangle* mTriangles; // 4
    s32 mTexCoordNumMax; // 8
    DynamicMeshTexCoords* mTexCoords; // C
    s32 mNormalNumMax; // 10
    DynamicMeshTriangle* mNormals; // 14
    u32* mBoolUniforms; // 18
    u32* mVertexNum; // 1C
    u32* mCommands; // 20
    s32 mCommandNum; // 24
};

// Goes through commands for the graphics chip, one register at a time.
// 0x1c bytes, as far as is known
class CommandReader
{
public:
    void next(); // 003FAFD8

    u32* mStart; // 0
    s32 mNum; // 4
    u32* mCurrent; // 8
    bool mIsValid; // C
    u8 mByteMask; // D
    u8 mExtraNum; // E
    bool mIsConsecutive; // F
    u16 mRegister; // 10
    u8 unk12[0x2];
    u32* mValue; // 14
    u32* mExtraValues; // 18
};

// 0x4 bytes, as far as is known
struct S_002C1294__4
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_002C1294___B0
{
    u8* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002C1294___
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x1];
    u8 unk1D; // 1D
    u8 unk1E[0xa];
    sead::Heap* unk28; // 28
    sead::Heap* unk2C; // 2C
    s32 unk30; // 30
};
