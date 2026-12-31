#include "Gfx/PrimitiveRenderer.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PrimitiveDrawMode.hpp"
#include "Gfx/ShaderType.hpp"
#include "Gfx/SymbolType.hpp"
#include "Gfx/Texture.hpp"
#include "Gfx/TextureCtr.hpp"
#include "Gfx/TextureFilter.hpp"
#include "Gfx/TextureType.hpp"
#include "Gfx/Vector4f.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/InterleaveInfo.hpp"
#include "Library/Gfx/Shader.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/LongDivision.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDeviceMgrLoad.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

extern u8 data_0069C786[];
extern u8 data_0069C792[];
extern s32 data_0070BD28;
extern s32 data_0070BD2C;
extern f32 data_0074F8B8;
extern f32 data_0074F8BC;
extern f32 data_0074F8C0;
extern f32 data_0074F8C4;
extern f32 data_0074F8C8;
extern f32 data_0074F8CC;
extern f32 data_0074F8D0;
extern f32 data_0074F8D4;
extern f32 data_0074F8D8;
extern f32 data_0074F8DC;
extern f32 data_0074F8E0;
extern f32 data_0074F8E4;
extern f32 data_0074F8E8;
extern f32 data_0074F8EC;
extern f32 data_0074F8F0;
extern f32 data_0074F8F4;
extern f32 data_0074F8F8;
extern f32 data_0074F8FC;
extern f32 data_0074F900;
extern f32 data_0074F904;
extern f32 data_0074F908;
extern f32 data_0074F90C;
extern f32 data_0074F910;
extern f32 data_0074F914;
extern f32 data_0074F918;
extern f32 data_0074F91C;
extern f32 data_0074F920;
extern f32 data_0074F924;
extern f32 data_0074F928;
extern f32 data_0074F92C;
extern f32 data_0074F930;
extern f32 data_0074F934;
extern f32 data_0074F938;
extern f32 data_0074F93C;
extern f32 data_0074F940;
extern f32 data_0074F944;
extern f32 data_0074F948;
extern f32 data_0074F94C;
extern f32 data_0074F950;
extern f32 data_0074F954;
extern f32 data_0074F958;
extern f32 data_0074F95C;
extern f32 data_0074F960;
extern f32 data_0074F964;
extern f32 data_0074F968;
extern f32 data_0074F96C;
extern f32 data_0074F970;
extern f32 data_0074F974;
extern f32 data_0074F978;
extern f32 data_0074F97C;
extern f32 data_0074F980;
extern f32 data_0074F984;
extern f32 data_0074F988;
extern f32 data_0074F98C;
extern f32 data_0074F990;
extern f32 data_0074F994;
extern f32 data_0074F998;
extern f32 data_0074F99C;
extern f32 data_0074F9A0;
extern f32 data_0074F9A4;
extern f32 data_0074F9A8;
extern f32 data_0074F9AC;
extern f32 data_0074F9B0;
extern f32 data_0074F9B4;
extern f32 data_0074F9B8;
extern f32 data_0074F9BC;
extern f32 data_0074F9C0;
extern f32 data_0074F9C4;
extern f32 data_0074F9C8;
extern f32 data_0074F9CC;
extern f32 data_0074F9D0;
extern f32 data_0074F9D4;
extern f32 data_0074F9D8;
extern f32 data_0074F9DC;
extern f32 data_0074F9E0;
extern f32 data_0074F9E4;
extern f32 data_0074F9E8;
extern f32 data_0074F9EC;
extern f32 data_0074F9F0;
extern f32 data_0074F9F4;
extern f32 data_0074F9F8;
extern f32 data_0074F9FC;
extern f32 data_0074FA00;
extern f32 data_0074FA04;
extern f32 data_0074FA08;
extern f32 data_0074FA0C;
extern f32 data_0074FA10;
extern f32 data_0074FA14;
extern f32 data_0074FA18;
extern f32 data_0074FA1C;
extern f32 data_0074FA20;
extern f32 data_0074FA24;
extern f32 data_0074FA28;
extern f32 data_0074FA2C;
extern f32 data_0074FA30;
extern f32 data_0074FA34;
extern f32 data_0074FA38;
extern f32 data_0074FA3C;
extern f32 data_0074FA40;
extern f32 data_0074FA44;
extern f32 data_0074FA48;
extern f32 data_0074FA4C;
extern f32 data_0074FA50;
extern f32 data_0074FA54;
extern f32 data_0074FA58;
extern f32 data_0074FA5C;
extern f32 data_0074FA60;
extern f32 data_0074FA64;

void copyMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m4 = in->m[0][2];
    f32 m5 = in->m[0][3];
    f32 m6 = in->m[1][0];
    f32 m7 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m2 = in->m[2][2];
    f32 m3 = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
}

void makeMatrix(sead::Matrix34f* out, sead::Matrix33f* rotation, sead::Vector3f* position)
{
    f32 m = rotation->m[0][1];
    f32 m2 = rotation->m[0][2];
    f32 m3 = rotation->m[1][0];
    f32 m4 = rotation->m[1][1];
    f32 m5 = rotation->m[1][2];
    f32 m7 = rotation->m[2][0];
    f32 m8 = rotation->m[2][1];
    f32 m6 = rotation->m[2][2];
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    out->m[0][0] = rotation->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[0][3] = x;
    out->m[1][0] = m3;
    out->m[1][1] = m4;
    out->m[1][2] = m5;
    out->m[1][3] = y;
    out->m[2][0] = m7;
    out->m[2][1] = m8;
    out->m[2][2] = m6;
    out->m[2][3] = z;
}

void copyMatrix2(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m4 = in->m[0][2];
    f32 m5 = in->m[0][3];
    f32 m6 = in->m[1][0];
    f32 m7 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m2 = in->m[2][2];
    f32 m3 = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
}

void copyMatrix(sead::Matrix44f* out, sead::Matrix44f* in)
{
    f32 m = in->m[0][1];
    f32 m4 = in->m[0][2];
    f32 m5 = in->m[0][3];
    f32 m6 = in->m[1][0];
    f32 m7 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m2 = in->m[2][2];
    f32 m3 = in->m[2][3];
    f32 m12 = in->m[3][0];
    f32 m13 = in->m[3][1];
    f32 m14 = in->m[3][2];
    f32 m15 = in->m[3][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
    out->m[3][0] = m12;
    out->m[3][1] = m13;
    out->m[3][2] = m14;
    out->m[3][3] = m15;
}

void makeMatrix(sead::Matrix44f* out, sead::Matrix34f* rows, sead::Vector4f* lastRow)
{
    f32 m = rows->m[0][1];
    f32 m4 = rows->m[0][2];
    f32 m5 = rows->m[0][3];
    f32 m6 = rows->m[1][0];
    f32 m7 = rows->m[1][1];
    f32 m8 = rows->m[1][2];
    f32 m9 = rows->m[1][3];
    f32 m10 = rows->m[2][0];
    f32 m11 = rows->m[2][1];
    f32 m2 = rows->m[2][2];
    f32 m3 = rows->m[2][3];
    f32 x = lastRow->x;
    f32 y = lastRow->y;
    f32 z = lastRow->z;
    f32 w = lastRow->w;
    out->m[0][0] = rows->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
    out->m[3][0] = x;
    out->m[3][1] = y;
    out->m[3][2] = z;
    out->m[3][3] = w;
}

void multiplyMatrix(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix44f* b)
{
    f32 m;
    f32 m15 = b->m[0][0];
    f32 m16 = b->m[0][1];
    m = b->m[0][2];
    f32 m2 = b->m[0][3];
    f32 m3 = b->m[1][0];
    f32 m4 = b->m[1][1];
    f32 m5 = b->m[1][2];
    f32 m6 = b->m[1][3];
    f32 m7 = b->m[2][0];
    f32 m8 = b->m[2][1];
    f32 m9 = b->m[2][2];
    f32 m10 = b->m[2][3];
    f32 m11 = b->m[3][0];
    f32 m12 = b->m[3][1];
    f32 m13 = b->m[3][2];
    f32 m14 = b->m[3][3];
    f32 m17 = a->m[0][0];
    f32 m18 = a->m[0][1];
    f32 m19 = a->m[0][2];
    f32 m20 = a->m[0][3];
    f32 m21 = a->m[1][0];
    f32 m22 = a->m[1][1];
    f32 m23 = a->m[1][2];
    f32 m24 = a->m[1][3];
    f32 m25 = a->m[2][0];
    f32 m26 = a->m[2][1];
    f32 m27 = a->m[2][2];
    f32 m28 = a->m[2][3];
    f32 m29 = a->m[3][0];
    f32 m30 = a->m[3][1];
    f32 m31 = a->m[3][2];
    f32 m32 = a->m[3][3];
    out->m[0][0] = m15 * m17 + m3 * m18 + m7 * m19 + m11 * m20;
    out->m[0][1] = m16 * m17 + m4 * m18 + m8 * m19 + m12 * m20;
    out->m[0][2] = m * m17 + m5 * m18 + m9 * m19 + m13 * m20;
    out->m[0][3] = m2 * m17 + m6 * m18 + m10 * m19 + m14 * m20;
    out->m[1][0] = m15 * m21 + m3 * m22 + m7 * m23 + m11 * m24;
    out->m[1][1] = m16 * m21 + m4 * m22 + m8 * m23 + m12 * m24;
    out->m[1][2] = m * m21 + m5 * m22 + m9 * m23 + m13 * m24;
    out->m[1][3] = m2 * m21 + m6 * m22 + m10 * m23 + m14 * m24;
    out->m[2][0] = m15 * m25 + m3 * m26 + m7 * m27 + m11 * m28;
    out->m[2][1] = m16 * m25 + m4 * m26 + m8 * m27 + m12 * m28;
    out->m[2][2] = m * m25 + m5 * m26 + m9 * m27 + m13 * m28;
    out->m[2][3] = m2 * m25 + m6 * m26 + m10 * m27 + m14 * m28;
    out->m[3][0] = m15 * m29 + m3 * m30 + m7 * m31 + m11 * m32;
    out->m[3][1] = m16 * m29 + m4 * m30 + m8 * m31 + m12 * m32;
    out->m[3][2] = m * m29 + m5 * m30 + m9 * m31 + m13 * m32;
    out->m[3][3] = m2 * m29 + m6 * m30 + m10 * m31 + m14 * m32;
}

void nn::gr::Shader::setupBinary(void* binary, s32 vertexProgram, s32 geometryProgram)
{
    s32 i = 0;
    s32 programNum = (u8)field<s32>(binary, 0x4);
    mProgramNum = programNum;
    mVertexBools = i;
    s32 v2 = (s32)((u8*)binary + 0x8);
    mGeometryBools = i;
    if (programNum != 0) {
        do {
            s32 v3 = field<s32>(v2, 0x0);
            v2 += 4;
            s32 v4 = (s32)((u8*)this + i * 4);
            programNum--;
            i++;
            field<s32>(v4, 0xC) = (s32)((u8*)binary + v3);
        } while (programNum != 0);
    }
    mCode = field<s32>(v2, 0x8) + v2;
    mCodeSize = field<s32>(v2, 0xC);
    s32 swizzleNum = field<s32>(v2, 0x14);
    s32 swizzles = v2 + field<s32>(v2, 0x10);
    mSwizzleNum = swizzleNum;
    if (swizzleNum != 0) {
        s32 j = 0;
        do {
            s32 swizzle = field<s32>(swizzles, 0x0);
            swizzles += 8;
            s32 v8 = (s32)((u8*)this + j * 4);
            swizzleNum--;
            j++;
            field<s32>(v8, 0x94) = swizzle;
        } while (swizzleNum != 0);
    }
    u8 primitiveMode = mPrimitiveMode;
    makeConstantCommand();
    mGeometryProgram = geometryProgram;
    mVertexProgram = vertexProgram;
    if (geometryProgram >= 0) mPrimitiveMode = 3;
    mOutputCommandSize = (s32)((u8*)makeOutputMapCommand(&mOutputCommand[0], vertexProgram, geometryProgram) + -(s32)this - 0x2A4) >> 2;
    if (mGeometryProgram < 0) mPrimitiveMode = primitiveMode;
}

u32* nn::gr::makeShaderPrologueCommand(u32* command, bool isGeometryUsed, s32 mode)
{
    *command = !isGeometryUsed ? mode << 8 : 0x300;
    command[1] = 0x2025E;
    command[2] = 0;
    s32 i = 5;
    command[3] = 0x900251;
    u32* p = &command[3];
    do {
        i--;
        p[1] = (s32)(s32)0xEAD0FEAD;
        p[2] = (s32)(s32)0xEAD0FEAD;
        p = &p[2];
    } while (i != 0);
    u32* p2 = &command[(0xA & 1) * -1 + 14];
    *p2 = 0;
    p2[1] = 0x1D00200;
    s32 j = 0xF;
    u32* p3 = &p2[1];
    do {
        j--;
        p3[1] = (s32)(s32)0xEAD0FEAD;
        p3[2] = (s32)(s32)0xEAD0FEAD;
        p3 = &p3[2];
    } while (j != 0);
    u32* p4 = &p2[(0x1E & 1) * -1 + 32];
    *p4 = isGeometryUsed ? 2 : 0;
    p4[1] = 0x10229;
    p4[2] = 0;
    p4[3] = 0x1D00200;
    s32 k = 0xF;
    u32* p5 = &p4[3];
    do {
        k--;
        p5[1] = (s32)(s32)0xEAD0FEAD;
        p5[2] = (s32)(s32)0xEAD0FEAD;
        p5 = &p5[2];
    } while (k != 0);
    u32* p6 = &p4[(0x1E & 1) * -1 + 34];
    *p6 = isGeometryUsed;
    p6[1] = 0x10244;
    return &p6[2];
}

void nn::gr::Shader::makeConstantCommand()
{
    s32 v11;
    s32 i = 0;
    if (mProgramNum > 0) {
        do {
            s32 v = (s32)((u8*)this + i * 4);
            s32 v2 = 0x2C0;
            s32 v3 = v2 - 0xF;
            s32* p = &mVertexBools;
            s32 v4 = (s32)((u8*)this + i * 2344);
            s32 v5 = field<s32>(v, 0xC);
            s32 v6 = v4 + 0x368;
            if (field<u8>(v5, 0x6) != 0) {
                v2 = 0x290;
                v3 = v2 - 0xF;
                p = &mGeometryBools;
            }
            s32 j = 0;
            s32 v7 = field<s32>(v5, 0x18) + v5;
            if (field<s32>(v5, 0x1C) != 0) {
                s32 v8 = v2 | (s32)0x803F0000;
                do {
                    s32 v9 = v7 + j * 0x14;
                    u16 v10 = field<u16>(v9, 0x0);
                    if (v10 == 0) {
                        *p = *p | lsl(field<s32>(v9, 0x4) & 1, field<u16>(v9, 0x2));
                    } else {
                        if (v10 == 1) {
                            field<s32>(v6, 0x0) = field<s32>(v9, 0xC) << 16 | field<s32>(v9, 0x10) << 0x18 | (field<s32>(v9, 0x4) | field<s32>(v9, 0x8) << 8);
                            v11 = v6 + 4;
                            field<s32>(v11, 0x0) = field<u16>(v9, 0x2) + v3 | 0xF0000;
                        } else {
                            if (v10 != 2) goto L56;
                            field<s32>(v6, 0x0) = field<u16>(v9, 0x2);
                            field<s32>(v6, 0x4) = v8;
                            field<s32>(v6, 0x8) = (u32)(field<s32>(v9, 0xC) << 8) >> 0x18 | field<s32>(v9, 0x10) << 8;
                            field<s32>(v6, 0xC) = (u16)((u32)field<s32>(v9, 0x8) >> 8) | field<s32>(v9, 0xC) << 16 & (-0x10000);
                            field<s32>(v6, 0x10) = field<s32>(v9, 0x4) & 0xFFFFFF | field<s32>(v9, 0x8) << 0x18;
                            field<s32>(v6, 0x14) = (s32)(s32)0xEAD0FEAD;
                            v11 = v6 + 0x14;
                        }
                        v6 = v11 + 4;
                    }
                L56:;
                    j++;
                } while ((u32)field<s32>(v5, 0x1C) > (u32)j);
            }
            i++;
            field<s32>(v, 0x12868) = v6 - v4 - 0x368 >> 2;
        } while (mProgramNum > i);
    }
}

nn::gr::Shader::Shader()
{
    mVertexProgram = 0;
    mGeometryProgram = -1;
    mProgramNum = 0;
    mCodeSize = 0;
    mSwizzleNum = 0;
    mPrimitiveMode = 3;
    mVertexBools = 0;
    mGeometryBools = 0;
    mOutputCommandSize = 0;
    __aeabi_memclr((void*)mConstantCommandSizes, 128);
}

nn::gr::ConstAttribute::ConstAttribute()
{
    mDimension = 0;
}

void nn::gr::InterleaveInfo::clear()
{
    s32 v = 0;
    mAddress = 0;
    do {
        s32 v2 = (s32)((u8*)this + v * 4);
        mDataTypes[v] = 0;
        field<s32>(v2, 0x10) = 0;
        v++;
        field<s32>(v2, 0x40) = -1;
    } while ((u32)v < 0xC);
}

nn::gr::InterleaveInfo::InterleaveInfo()
{
    mAddress = 0;
}

u32* nn::gr::makeDisableTextureCommand(u32* command, bool isDummyUsed)
{
    if (isDummyUsed) {
        *command = 0;
        command[1] = 0x200080;
        command[2] = 0;
        command[3] = 0;
        command = &command[4];
    }
    *command = 0x13000;
    command[1] = 0xF0080;
    return &command[2];
}

void nn::gr::TextureUnit::initTexture()
{
    mAddress = 0;
    mWidth = 0;
    mHeight = 0;
    mFormat = 0xC;
    mWrapT = 2;
    mWrapS = 2;
    mMagFilter = 0;
    mMinFilter = cTextureFilter_Nearest;
    mLodBias = 0.0f;
    mMinLod = 0;
    mMaxLod = 0;
    mBorderColor[0] = 0;
    mBorderColor[1] = 0;
    mBorderColor[2] = 0;
    mBorderColor[3] = 0;
}

nn::gr::TextureUnit::TextureUnit()
{
    initTexture();
    mType = cTextureType_Disabled;
    mCubeAddresses[0] = 0;
    mCubeAddresses[1] = 0;
    mCubeAddresses[2] = 0;
    mCubeAddresses[3] = 0;
    mCubeAddresses[4] = 0;
    mCubeAddresses[5] = 0;
    mParent = this;
    ((nn::gr::TextureUnit*)mUnits)->initTexture();
    mUnits[0].mIsEnabled = false;
    mUnits[0].mParent = this;
    ((nn::gr::TextureUnit*)&mUnits[1])->initTexture();
    mUnits[1].mIsEnabled = false;
    mUnits[1].mUsesTexCoord1 = false;
    mUnits[1].mParent = this;
    ((nn::gr::TextureUnit*)((u8*)this + 0x84))->initTexture();
    mIsProceduralEnabled = false;
    mProceduralTexCoord = 0;
    unkA4 = this;
}

void nn::gr::CombinerUnit::setPrimaryColor()
{
    mRgbFunction = 0;
    mRgbOperands[0] = 0;
    mRgbOperands[1] = 0;
    mRgbOperands[2] = 0;
    mRgbSources[0] = 0;
    mRgbSources[1] = 0;
    mRgbSources[2] = 0;
    mRgbScale = 0;
    field<u8>(this, 0x8) = 0;
    mAlphaFunction = 0;
    mAlphaOperands[0] = 0;
    mAlphaOperands[1] = 0;
    mAlphaOperands[2] = 0;
    mAlphaSources[0] = 0;
    mAlphaSources[1] = 0;
    mAlphaSources[2] = 0;
    mAlphaScale = 0;
    field<u8>(this, 0x11) = 0;
}

// Texture 0 times the vertex color.
void nn::gr::CombinerUnit::setModulate()
{
    mRgbFunction = 1;
    mRgbOperands[0] = 0;
    mRgbOperands[1] = 0;
    mRgbOperands[2] = 0;
    mRgbSources[0] = 0;
    mRgbSources[1] = 3;
    mRgbSources[2] = 0xF;
    mRgbScale = 0;
    field<u8>(this, 0x8) = 0;
    mAlphaFunction = 1;
    mAlphaOperands[0] = 0;
    mAlphaOperands[1] = 0;
    mAlphaOperands[2] = 0;
    mAlphaSources[0] = 0;
    mAlphaSources[1] = 3;
    mAlphaSources[2] = 0xF;
    mAlphaScale = 0;
    field<u8>(this, 0x11) = 0;
}

nn::gr::CombinerUnit::CombinerUnit()
{

}

// What a unit does until something else is set: it gives on what the one before it made.
static void resetUnit(nn::gr::CombinerUnit* unit, s32 index)
{
    enum { cSource_Constant = 14, cSource_Previous = 15 };
    static const u16 cRegisters[] = { 0xC0, 0xC8, 0xD0, 0xD8, 0xF0, 0xF8 };

    u8 source = index == 0 ? cSource_Constant : cSource_Previous;
    unit->mRgbFunction = 0;
    unit->mRgbScale = 0;
    unit->mAlphaFunction = 0;
    unit->mAlphaScale = 0;
    unit->unk8[0] = 0;
    unit->unk11[0] = 0;
    for (s32 i = 0; i < 3; ++i) {
        unit->mRgbOperands[i] = 0;
        unit->mRgbSources[i] = source;
        unit->mAlphaOperands[i] = 0;
        unit->mAlphaSources[i] = source;
    }
    for (s32 i = 0; i < 4; ++i) unit->mConstantColor[i] = 0;
    unit->mRegister = cRegisters[index];
}

nn::gr::Combiner::Combiner()
{
    for (s32 i = 0; i < 4; ++i) mBufferColor[i] = 0;
    for (s32 i = 0; i < 6; ++i) resetUnit(&mUnits[i], i);
}

// Adds the commands that draw a mesh; those of the vertex data only if they differ from the last mesh.
void sead::PrimitiveRendererCtr::draw(nn::gr::Vertex* vertex, const nn::gr::IndexStream& stream)
{
    nn::gr::Vertex* currentVertex = mCurrentVertex;
    if (currentVertex != vertex) {
        if (currentVertex) mCommandPtr = currentVertex->makeDisableCommand(mCommandPtr);
        u32* command = mCommandPtr;
        if (vertex->mCommandSize == 0) vertex->mCommandSize = (s32)((u8*)vertex->makeFullCommand(&vertex->mCommand[0]) + -(s32)vertex - 0x4) >> 2;
        memcpy(command, (void*)vertex->mCommand, vertex->mCommandSize << 2);
        mCommandPtr = &command[vertex->mCommandSize];
    }
    mCommandPtr = vertex->makeDrawCommand(mCommandPtr, stream);
    mCurrentVertex = vertex;
}

// Loads the shader file and prepares with it.
void sead::PrimitiveRendererCtr::prepareImpl(sead::Heap* heap, const sead::SafeString& path)
{
    sead::FileLoadArg fileName;
    s32 lastHeap;
    if (!heap) {
        lastHeap = 1;
    } else {
        lastHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    new (&fileName) sead::SafeString((const char*)data_006C57E0);
    fileName.mBuffer = NULL;
    fileName.mBufferSize = 0;
    fileName.mHeap = NULL;
    fileName.mAlignment = 0;
    fileName.mDivSize = 0;
    fileName.mReadSize = 0;
    fileName.mRoundupSize = 0;
    fileName.mNeedUnload = false;
    const char* stringTop = path.mStringTop;
    fileName.mAlignment = 32;
    fileName.mPath.mStringTop = stringTop;
    u8* p = sFileDeviceMgr->tryLoad(&fileName);
    vcall<void>(this, 0x0, (s32)heap, (s32)p, fileName.mReadSize);
    sead::Heap* heap2 = (sead::Heap*)lastHeap;
    if (lastHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void sead::PrimitiveRendererCtr::drawQuadImpl(const sead::Matrix34f& matrix, const sead::Color4f& color0, const sead::Color4f& color1)
{
    changeMode(cPrimitiveDrawMode_Color, NULL);
    u32* command = mCommandPtr;
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    writeMatrixUniform(&command[2], (sead::Matrix34f*)&matrix, 0xBF02C1);
    mCommandPtr = &command[16];
    u32* colorCommand = sead::makeUniformCommand(&command[16], mColor0Symbol.mStart, color0);
    mCommandPtr = colorCommand;
    mCommandPtr = sead::makeUniformCommand(colorCommand, mColor1Symbol.mStart, color1);
    draw(&mQuad.mVertex, mQuad.mIndexStream);
}

void sead::PrimitiveRendererCtr::drawTexturedQuadImpl(const sead::Matrix34f& matrix, sead::Texture* texture, const sead::Color4f& color0, const sead::Color4f& color1, const sead::Vector2f& uvStart, const sead::Vector2f& uvSize)
{
    f32 x;
    sead::TextureCtr* ctrTexture = sead::DynamicCast<sead::TextureCtr>(texture);
    changeMode(cPrimitiveDrawMode_Texture, ctrTexture);
    u32* command = mCommandPtr;
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    writeMatrixUniform(&command[2], (sead::Matrix34f*)&matrix, 0xBF02C1);
    mCommandPtr = &command[16];
    u32* colorCommand = sead::makeUniformCommand(&command[16], mColor0Symbol.mStart, color0);
    mCommandPtr = colorCommand;
    u32* texCoordCommand = sead::makeUniformCommand(colorCommand, mColor1Symbol.mStart, color1);
    mCommandPtr = texCoordCommand;
    s32 x9 = bits(uvStart.x);
    s32 y = bits(uvStart.y);
    *texCoordCommand = mTexCoordStartSymbol.mStart | (s32)0x80000000;
    texCoordCommand[1] = (s32)(s32)0x804F02C0;
    (f32&)texCoordCommand[2] = 0.0f;
    (f32&)texCoordCommand[3] = 0.0f;
    texCoordCommand[4] = y;
    texCoordCommand[5] = x9;
    mCommandPtr = &texCoordCommand[6];
    s32 x10 = bits(uvSize.x);
    s32 y2 = bits(uvSize.y);
    texCoordCommand[6] = mTexCoordSizeSymbol.mStart | (s32)0x80000000;
    texCoordCommand[7] = (s32)(s32)0x804F02C0;
    (f32&)texCoordCommand[8] = 0.0f;
    (f32&)texCoordCommand[9] = 0.0f;
    texCoordCommand[10] = y2;
    texCoordCommand[11] = x10;
    mCommandPtr = &texCoordCommand[12];
    draw(&mQuad.mVertex, mQuad.mIndexStream);
}

void sead::PrimitiveRendererCtr::allocBuffer(sead::Heap* heap, sead::PrimitiveBufferCtr* buffer, s32 vertexNum, s32 indexNum)
{
    void* p = operator new[](vertexNum * 0xC, heap, 4);
    if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&constructVector3f, 0xC, vertexNum);
    buffer->mPositions = (sead::Vector3f*)p;
    void* p3 = operator new[](vertexNum << 3, heap, 4);
    if (p3) __aeabi_vec_ctor_nocookie_nodtor(p3, (void*)&constructVector2f_0068A3E8, 8, vertexNum);
    buffer->mTexCoords = (sead::Vector2f*)p3;
    buffer->mColorRates = (f32*)operator new[](vertexNum << 2, heap, 4);
    buffer->mIndices = (u16*)operator new[](indexNum << 1, heap, 4);
}

// Keeps a copy of the camera's matrix.
void sead::PrimitiveRendererCtr::setCameraImpl(sead::Camera* camera)
{
    copyMatrix(&mViewMatrix, &camera->mMatrix);
}

void sead::PrimitiveRendererCtr::createLine(sead::Heap* heap)
{
    f32 x;
    allocBuffer(heap, &mLine, 2, 2);
    sead::Vector3f* positions = mLine.mPositions;
    positions->x = -0.5f;
    positions->y = 0.0f;
    positions->z = 0.0f;
    s32 v3 = (s32)((u8*)mLine.mPositions + 0xC);
    field<f32>(v3, 0x0) = 0.5f;
    field<f32>(v3, 0x4) = 0.0f;
    field<f32>(v3, 0x8) = 0.0f;
    sead::Vector2f* texCoords = mLine.mTexCoords;
    texCoords->x = 0.0f;
    texCoords->y = 0.5f;
    s32 v4 = (s32)((u8*)mLine.mTexCoords + 0x8);
    field<f32>(v4, 0x0) = 1.0f;
    field<f32>(v4, 0x4) = 0.5f;
    *mLine.mColorRates = 0.0f;
    mLine.mColorRates[1] = 1.0f;
    *mLine.mIndices = 0;
    mLine.mIndices[1] = 1;
    mLine.mVertex.enableAttribute(mLineVertexSymbol, nngxGetPhysicalAddr(mLine.mPositions), 0xB);
    mLine.mVertex.enableAttribute(mLineTexCoordSymbol, nngxGetPhysicalAddr(mLine.mTexCoords), 7);
    mLine.mVertex.enableAttribute(mLineColorRateSymbol, nngxGetPhysicalAddr(mLine.mColorRates), 3);
    mLine.mIndexStream.mAddress = nngxGetPhysicalAddr(mLine.mIndices);
    mLine.mIndexStream.mCount = 2;
    mLine.mIndexStream.mIsByte = 0;
}

// Splits the vertices into one array for each attribute and tells the GPU where they are.
void sead::PrimitiveRendererCtr::setupBuffer(sead::PrimitiveBufferCtr* buffer, sead::PrimitiveVertex* vertices, s32 vertexNum, s32 indexNum)
{
    s32 i = 0;
    if (vertexNum != 0) {
        do {
            sead::PrimitiveVertex* vertex = &vertices[i];
            sead::Vector3f* position = &buffer->mPositions[i];
            position->x = vertex->mPosition.x;
            position->y = vertex->mPosition.y;
            position->z = vertex->mPosition.z;
            sead::Vector2f* texCoords = buffer->mTexCoords;
            texCoords[i].x = vertex->mTexCoord.x;
            texCoords[i].y = vertex->mTexCoord.y;
            f32* colorRate = &buffer->mColorRates[i];
            i++;
            *colorRate = vertex->mColor.r;
        } while ((u32)vertexNum > (u32)i);
    }
    flushDataCache(buffer->mPositions, vertexNum * 0xC);
    flushDataCache(buffer->mTexCoords, vertexNum << 3);
    flushDataCache(buffer->mColorRates, vertexNum << 4);
    flushDataCache(buffer->mIndices, indexNum << 1);
    buffer->mVertex.enableAttribute(mVertexSymbol, nngxGetPhysicalAddr(buffer->mPositions), 0xB);
    buffer->mVertex.enableAttribute(mTexCoordSymbol, nngxGetPhysicalAddr(buffer->mTexCoords), 7);
    buffer->mVertex.enableAttribute(mColorRateSymbol, nngxGetPhysicalAddr(buffer->mColorRates), 3);
    buffer->mIndexStream.mAddress = nngxGetPhysicalAddr(buffer->mIndices);
    buffer->mIndexStream.mCount = indexNum;
    buffer->mIndexStream.mIsByte = 0;
}

// Keeps a copy of the projection's matrix for the screen.
void sead::PrimitiveRendererCtr::setProjectionImpl(sead::DirectProjection* projection)
{
    copyMatrix(&mProjectionMatrix, projection->getDeviceProjectionMatrix());
}

void sead::PrimitiveRendererCtr::drawSphere8x16Impl(const sead::Matrix34f& matrix, const sead::Color4f& color0, const sead::Color4f& color1)
{
    changeMode(cPrimitiveDrawMode_Color, NULL);
    u32* command = mCommandPtr;
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    writeMatrixUniform(&command[2], (sead::Matrix34f*)&matrix, 0xBF02C1);
    mCommandPtr = &command[16];
    u32* colorCommand = sead::makeUniformCommand(&command[16], mColor0Symbol.mStart, color0);
    mCommandPtr = colorCommand;
    mCommandPtr = sead::makeUniformCommand(colorCommand, mColor1Symbol.mStart, color1);
    draw(&mSphere8x16.mVertex, mSphere8x16.mIndexStream);
}

void sead::PrimitiveRendererCtr::createWireCubeIndices(sead::Heap* heap)
{
    void* p = operator new[](0x22, heap, 4);
    mWireCubeIndices = (u16*)p;
    field<u16>(p, 0x0) = 0;
    mWireCubeIndices[1] = 1;
    mWireCubeIndices[2] = 2;
    mWireCubeIndices[3] = 3;
    mWireCubeIndices[4] = 0;
    mWireCubeIndices[5] = 7;
    mWireCubeIndices[6] = 6;
    mWireCubeIndices[7] = 1;
    mWireCubeIndices[8] = 2;
    mWireCubeIndices[9] = 5;
    mWireCubeIndices[10] = 6;
    mWireCubeIndices[11] = 7;
    mWireCubeIndices[12] = 4;
    mWireCubeIndices[13] = 5;
    mWireCubeIndices[14] = 4;
    mWireCubeIndices[15] = 3;
    mWireCubeIndices[16] = 0;
    mWireCubeIndexStream.mAddress = nngxGetPhysicalAddr(mWireCubeIndices);
    mWireCubeIndexStream.mCount = 0x11;
    mWireCubeIndexStream.mIsByte = 0;
}

// The shader's commands, in memory that has just the size for them.
static u32* createCommand(nn::gr::Shader* shader, sead::Heap* heap, s32* outSize)
{
    sead::Heap* commandHeap = heap != NULL ? heap : sead::Heap::getCurrent();
    u32* command = (u32*)commandHeap->tryAlloc(commandHeap->getMaxAllocatableSize(4), 4);
    *outSize = shader->makeFullCommand(command) - command;
    return command;
}

void sead::PrimitiveRendererCtr::prepareFromBinaryImpl(sead::Heap* heap, void* binary)
{
    nn::gr::Shader* shader = new (heap, -0x20) nn::gr::Shader();
    shader->setupBinary(binary, 0, -1);
    shader->searchBindSymbol(&mWvpSymbol, "wvp");
    shader->searchBindSymbol(&mUserSymbol, "user");
    shader->searchBindSymbol(&mColor0Symbol, "color0");
    shader->searchBindSymbol(&mColor1Symbol, "color1");
    shader->searchBindSymbol(&mTexCoordStartSymbol, "uv_src");
    shader->searchBindSymbol(&mTexCoordSizeSymbol, "uv_size");
    shader->searchBindSymbol(&mVertexSymbol, "Vertex");
    shader->searchBindSymbol(&mTexCoordSymbol, "TexCoord0");
    shader->searchBindSymbol(&mColorRateSymbol, "ColorRate");
    mCommand = createCommand(shader, heap, &mCommandSize);
    mCommand = (u32*)(heap != NULL ? heap : sead::Heap::getCurrent())->resizeBack(mCommand, mCommandSize * sizeof(u32));

    shader->setupBinary(binary, 0, 1);
    shader->searchBindSymbol(&mLineWvpSymbol, "wvp");
    shader->searchBindSymbol(&mLineUserSymbol, "user");
    shader->searchBindSymbol(&mLineColor0Symbol, "color0");
    shader->searchBindSymbol(&mLineColor1Symbol, "color1");
    shader->searchBindSymbol(&mLineTexCoordStartSymbol, "uv_src");
    shader->searchBindSymbol(&mLineTexCoordSizeSymbol, "uv_size");
    shader->searchBindSymbol(&mLineVertexSymbol, "Vertex");
    shader->searchBindSymbol(&mLineTexCoordSymbol, "TexCoord0");
    shader->searchBindSymbol(&mLineColorRateSymbol, "ColorRate");
    shader->searchBindSymbol(&mLineWidthSymbol, "dmp_Line.width");
    mLineCommand = createCommand(shader, heap, &mLineCommandSize);
    mLineCommand = (u32*)(heap != NULL ? heap : sead::Heap::getCurrent())->resizeBack(mLineCommand, mLineCommandSize * sizeof(u32));

    allocBuffer(heap, &mQuad, 4, 6);
    {
        sead::PrimitiveVertex vertices[4];
        sead::setQuadVertex(vertices, mQuad.mIndices);
        setupBuffer(&mQuad, vertices, 4, 6);
    }

    createLine(heap);

    mBoxIndices = new (heap, 4) u16[5];
    mBoxIndices[0] = 0;
    mBoxIndices[1] = 1;
    mBoxIndices[2] = 3;
    mBoxIndices[3] = 2;
    mBoxIndices[4] = 0;
    mBoxIndexStream.mAddress = nngxGetPhysicalAddr(mBoxIndices);
    mBoxIndexStream.mCount = 5;
    mBoxIndexStream.mIsByte = 0;

    createWireCubeIndices(heap);

    allocBuffer(heap, &mCube, 8, 36);
    {
        sead::PrimitiveVertex vertices[8];
        sead::setCubeVertex(vertices, mCube.mIndices);
        setupBuffer(&mCube, vertices, 8, 36);
    }

    allocBuffer(heap, &mSphere4x8, 34, 192);
    {
        sead::PrimitiveVertex vertices[130];
        sead::setSphereVertex(vertices, mSphere4x8.mIndices, 8, 4);
        setupBuffer(&mSphere4x8, vertices, 34, 192);
    }

    allocBuffer(heap, &mSphere8x16, 130, 768);
    {
        sead::PrimitiveVertex vertices[130];
        sead::setSphereVertex(vertices, mSphere8x16.mIndices, 16, 8);
        setupBuffer(&mSphere8x16, vertices, 130, 768);
    }

    allocBuffer(heap, &mDisk16, 17, 48);
    {
        sead::PrimitiveVertex vertices[33];
        sead::setDiskVertex(vertices, mDisk16.mIndices, 16);
        setupBuffer(&mDisk16, vertices, 17, 48);
    }

    allocBuffer(heap, &mDisk32, 33, 96);
    {
        sead::PrimitiveVertex vertices[33];
        sead::setDiskVertex(vertices, mDisk32.mIndices, 32);
        setupBuffer(&mDisk32, vertices, 33, 96);
    }

    mCircle16Indices = new (heap, 4) u16[17];
    for (s32 i = 0; i < 16; i++) mCircle16Indices[i] = i;
    mCircle16Indices[16] = 0;
    mCircle16IndexStream.mAddress = nngxGetPhysicalAddr(mCircle16Indices);
    mCircle16IndexStream.mCount = 17;
    mCircle16IndexStream.mIsByte = 0;

    mCircle32Indices = new (heap, 4) u16[33];
    for (s32 i = 0; i < 32; i++) mCircle32Indices[i] = i;
    mCircle32Indices[32] = 0;
    mCircle32IndexStream.mAddress = nngxGetPhysicalAddr(mCircle32Indices);
    mCircle32IndexStream.mCount = 33;
    mCircle32IndexStream.mIsByte = 0;

    allocBuffer(heap, &mCylinder16, 34, 192);
    {
        sead::PrimitiveVertex vertices[66];
        sead::setCylinderVertex(vertices, mCylinder16.mIndices, 16);
        setupBuffer(&mCylinder16, vertices, 34, 192);
    }

    allocBuffer(heap, &mCylinder32, 66, 384);
    {
        sead::PrimitiveVertex vertices[66];
        sead::setCylinderVertex(vertices, mCylinder32.mIndices, 32);
        setupBuffer(&mCylinder32, vertices, 66, 384);
    }

    mNoTexture.mType = cTextureType_Disabled;
    mTexture.mMinFilter = cTextureFilter_Linear;
    mTexture.mMagFilter = 1;
    mTexture.mType = cTextureType_2D;
    mColorCombiner.mUnits[0].setPrimaryColor();
    mTextureCombiner.mUnits[0].setModulate();
    deleteObject(shader);
}

sead::PrimitiveBufferCtr::PrimitiveBufferCtr()
{
}

// Adds the shader and texture commands of a mode, unless it is the one in use.
void sead::PrimitiveRendererCtr::changeMode(PrimitiveDrawMode mode, sead::Texture* texture)
{
    s32 viewMatrix2[16];
    s32 wvpMatrix2[16];
    s32 viewMatrix[16];
    s32 wvpMatrix[16];
    PrimitiveDrawMode drawMode2;
    u32* p7;
    u32* p6;
    u32* p8;
    PrimitiveDrawMode drawMode;
    nn::gr::Vertex* p3;
    u32* p22;
    u32* p23;
    u32* p4;
    s32 v;
    sead::Matrix34f* matrix34f;
    sead::Matrix44f* matrix44f;
    nn::gr::Vertex** p;
    u32** p2;
    nn::gr::Vertex* p5;
    u32* p26;
    u32* p27;
    s32 v18;
    s32 v19;
    s32 v20;
    if (mode != cPrimitiveDrawMode_Color) {
        v = 0;
        matrix34f = &mViewMatrix;
        matrix44f = &mProjectionMatrix;
        p = &mCurrentVertex;
        p2 = &mCommandPtr;
        if (mode != cPrimitiveDrawMode_Texture) goto L10;
    } else {
        v = 0;
        matrix34f = &mViewMatrix;
        matrix44f = &mProjectionMatrix;
        p = &mCurrentVertex;
        p2 = &mCommandPtr;
        if (mode != cPrimitiveDrawMode_Color) goto L10;
    }
    drawMode = mDrawMode;
    if (drawMode == cPrimitiveDrawMode_Color || drawMode == cPrimitiveDrawMode_Texture) goto L95;
    p3 = *p;
    if (p3) {
        *p2 = p3->makeDisableCommand(*p2);
        *p = (nn::gr::Vertex*)v;
    }
    p22 = *p2;
    memcpy(p22, mCommand, mCommandSize << 2);
    *p2 = &p22[mCommandSize];
    makeMatrix(((sead::Matrix44f*)viewMatrix), matrix34f, (sead::Vector4f*)&data_007A93A8);
    multiplyMatrix(((sead::Matrix44f*)wvpMatrix), matrix44f, ((sead::Matrix44f*)viewMatrix));
    p23 = *p2;
    *p23 = mWvpSymbol.mStart | (s32)0x80000000;
    p23[1] = 0xF02C0;
    writeMatrixUniform(&p23[2], ((sead::Matrix44f*)wvpMatrix), 0xFF02C1);
    *p2 = &p23[20];
    p23[20] = mUserSymbol.mStart | (s32)0x80000000;
    p23[21] = 0xF02C0;
    writeMatrixUniform(&p23[22], &sIdentityMatrix44, 0xFF02C1);
    p4 = &p23[40];
    goto L8A;
L10:;
    if (mode != cPrimitiveDrawMode_Line) goto L95;
    if (mDrawMode == cPrimitiveDrawMode_Line) {
        u32* p24 = *p2;
        *p2 = &p24[1];
        *p24 = v;
        u32* p25 = *p2;
        *p2 = &p25[1];
        *p25 = 0x30280;
        goto L95;
    }
    p5 = *p;
    if (p5) {
        *p2 = p5->makeDisableCommand(*p2);
        *p = (nn::gr::Vertex*)v;
    }
    p26 = *p2;
    memcpy(p26, mLineCommand, mLineCommandSize << 2);
    *p2 = &p26[mLineCommandSize];
    makeMatrix(((sead::Matrix44f*)wvpMatrix2), matrix34f, (sead::Vector4f*)&data_007A93A8);
    multiplyMatrix(((sead::Matrix44f*)viewMatrix2), matrix44f, ((sead::Matrix44f*)wvpMatrix2));
    p27 = *p2;
    *p27 = mLineWvpSymbol.mStart | (s32)0x80000000;
    p27[1] = 0xF02C0;
    writeMatrixUniform(&p27[2], ((sead::Matrix44f*)viewMatrix2), 0xFF02C1);
    *p2 = &p27[20];
    p27[20] = mLineUserSymbol.mStart | (s32)0x80000000;
    p27[21] = 0xF02C0;
    writeMatrixUniform(&p27[22], &sIdentityMatrix44, 0xFF02C1);
    *p2 = &p27[40];
    v18 = (s32)((u8*)sGraphics + 0xDC);
    v19 = field<s32>(v18, 0x0);
    v20 = field<s32>(v18, 0x4);
    p27[40] = mLineWidthSymbol.mStart | (s32)0x80000000;
    p27[41] = (s32)(s32)0x804F0290;
    p27[42] = 0x40000000;
    (f32&)p27[43] = (f32)(u32)(v19 * v20);
    (f32&)p27[44] = (f32)(u32)v20;
    (f32&)p27[45] = (f32)(u32)v19;
    p4 = &p27[46];
L8A:;
    *p2 = p4;
L95:;
    if (mode != cPrimitiveDrawMode_Color) {
        if (mode == cPrimitiveDrawMode_Texture) {
            if (mLastTexture != texture) {
                mTexture.mAddress = vcall<s32>(texture, 0x18);
                mTexture.mWidth = vcall<s32>(texture, 0x10);
                mTexture.mHeight = vcall<s32>(texture, 0x14);
                mTexture.mFormat = vcall<s32>(texture, 0x1C);
                mTexture.mMaxLod = vcall<s32>(texture, 0x20);
                *p2 = mTexture.makeFullCommand(*p2, true);
            }
            if (mDrawMode == cPrimitiveDrawMode_Texture) goto LEE;
            p6 = mTextureCombiner.makeCommand(*p2);
            goto LED;
        }
        if (mode != cPrimitiveDrawMode_Line) goto LEE;
    }
    drawMode2 = mDrawMode;
    if (drawMode2 == cPrimitiveDrawMode_Color || drawMode2 == cPrimitiveDrawMode_Line) goto LEE;
    p7 = mNoTexture.makeFullCommand(*p2, true);
    *p2 = p7;
    p8 = mColorCombiner.makeCommand(p7);
    *p2 = p8;
    *p8 = mLineTexCoordStartSymbol.mStart | (s32)0x80000000;
    p8[1] = (s32)(s32)0x804F02C0;
    p8[2] = data_007A9404;
    p8[3] = data_007A9400;
    p8[4] = data_007A93FC;
    p8[5] = data_007A93F8;
    *p2 = &p8[6];
    p8[6] = mLineTexCoordSizeSymbol.mStart | (s32)0x80000000;
    p8[7] = (s32)(s32)0x804F02C0;
    p8[8] = data_007A93F4;
    p8[9] = data_007A93F0;
    p8[10] = data_007A93EC;
    p8[11] = data_007A93E8;
    p6 = &p8[12];
LED:;
    *p2 = p6;
LEE:;
    mDrawMode = mode;
    mLastTexture = texture;
}

// Adds the commands that let all vertex attributes start from scratch.
void sead::PrimitiveRendererCtr::beginImpl()
{
    mDrawMode = cPrimitiveDrawMode_None;
    mCurrentVertex = NULL;
    mLastTexture = NULL;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)&mCommandPtr);
    u32* commandPtr = mCommandPtr;
    mCommandStart = commandPtr;
    *commandPtr = 0;
    commandPtr[1] = 0xF0201;
    commandPtr[2] = 0;
    commandPtr[3] = 0xF0202;
    __aeabi_memclr(&commandPtr[4], 0x98);
    commandPtr[5] = (s32)(s32)0x823F0203;
    u32* p = &commandPtr[42];
    s32 i = 0;
    s32 j = 0xC;
    do {
        j--;
        p[1] = (s32)(s32)0x803F0232;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        *p = i;
        i++;
        p[5] = 0;
        p = &p[6];
    } while (j != 0);
    mCommandPtr = &commandPtr[114];
}

sead::PrimitiveRendererCtr::PrimitiveRendererCtr()
    : mCommand(NULL),
      mCommandSize(0),
      mVertexSymbol(cShaderType_Vertex, cSymbolType_Input),
      mTexCoordSymbol(cShaderType_Vertex, cSymbolType_Input),
      mColorRateSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineCommand(NULL),
      mLineCommandSize(0),
      mLineVertexSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineTexCoordSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineColorRateSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineWidthSymbol(cShaderType_Geometry, cSymbolType_Float),
      mDrawMode(cPrimitiveDrawMode_None)
{
}

void sead::setCubeVertex(sead::PrimitiveVertex* vertices, u16* indices)
{
    s32 v = data_0070BD2C;
    if ((v & 1) == 0) {
        v = __cxa_guard_acquire((s32*)&data_0070BD2C);
        if (v != 0) {
            data_0074F948 = -0.5f;
            data_0074F94C = -0.5f;
            data_0074F950 = -0.5f;
            data_0074F954 = 0.0f;
            data_0074F958 = 0.0f;
            data_0074F95C = 0.33333334f;
            data_0074F960 = 0.0f;
            data_0074F964 = 0.0f;
            data_0074F968 = 0.0f;
            data_0074F96C = -0.5f;
            data_0074F970 = 0.5f;
            data_0074F974 = -0.5f;
            data_0074F978 = 0.0f;
            data_0074F97C = 1.0f;
            data_0074F980 = 0.0f;
            data_0074F984 = 0.0f;
            data_0074F988 = 0.0f;
            data_0074F98C = 0.0f;
            data_0074F990 = -0.5f;
            data_0074F994 = 0.5f;
            data_0074F998 = 0.5f;
            data_0074F99C = 1.0f;
            data_0074F9A0 = 1.0f;
            data_0074F9A4 = 0.33333334f;
            data_0074F9A8 = 0.0f;
            data_0074F9AC = 0.0f;
            data_0074F9B0 = 0.0f;
            data_0074F9B4 = -0.5f;
            data_0074F9B8 = -0.5f;
            data_0074F9BC = 0.5f;
            data_0074F9C0 = 1.0f;
            data_0074F9C4 = 0.0f;
            data_0074F9C8 = 0.6666667f;
            data_0074F9CC = 0.0f;
            data_0074F9D0 = 0.0f;
            data_0074F9D4 = 0.0f;
            data_0074F9D8 = 0.5f;
            data_0074F9DC = -0.5f;
            data_0074F9E0 = 0.5f;
            data_0074F9E4 = 0.0f;
            data_0074F9E8 = 0.0f;
            data_0074F9EC = 1.0f;
            data_0074F9F0 = 0.0f;
            data_0074F9F4 = 0.0f;
            data_0074F9F8 = 0.0f;
            data_0074F9FC = 0.5f;
            data_0074FA00 = 0.5f;
            data_0074FA04 = 0.5f;
            data_0074FA08 = 0.0f;
            data_0074FA0C = 1.0f;
            data_0074FA10 = 0.6666667f;
            data_0074FA14 = 0.0f;
            data_0074FA18 = 0.0f;
            data_0074FA1C = 0.0f;
            data_0074FA20 = 0.5f;
            data_0074FA24 = 0.5f;
            data_0074FA28 = -0.5f;
            data_0074FA2C = 1.0f;
            data_0074FA30 = 1.0f;
            data_0074FA34 = 0.33333334f;
            data_0074FA38 = 0.0f;
            data_0074FA3C = 0.0f;
            data_0074FA40 = 0.0f;
            data_0074FA44 = 0.5f;
            data_0074FA48 = -0.5f;
            data_0074FA4C = -0.5f;
            data_0074FA50 = 1.0f;
            data_0074FA54 = 0.0f;
            data_0074FA58 = 0.6666667f;
            data_0074FA5C = 0.0f;
            data_0074FA60 = 0.0f;
            data_0074FA64 = 0.0f;
            v = (s32)&data_0070BD2C;
        }
    }
    if (vertices) memcpy(vertices, (void*)&data_0074F948, 0x120);
    if (!indices) return;
    memcpy(indices, (void*)data_0069C792, 0x48);
}

// The last vertex is the center.
void sead::setDiskVertex(sead::PrimitiveVertex* vertices, u16* indices, u16 divisions)
{
    u16* p = indices;
    if (vertices) {
        s32 i = 0;
        if (divisions > 0) {
            do {
                f32 angle = (f32)i * 6.2831855f / (f32)divisions;
                sead::PrimitiveVertex* vertex = &vertices[i];
                vertex->mPosition.x = cosF(angle) * 0.5f;
                f32 x8 = sinF(angle) * 0.5f;
                f32 x9 = vertex->mPosition.x;
                vertex->mPosition.z = 0.0f;
                i++;
                vertex->mPosition.y = x8;
                vertex->mTexCoord.x = x9;
                vertex->mColor.r = 1.0f;
                vertex->mTexCoord.y = 1.0f - x8;
            } while (divisions > i);
        }
        sead::PrimitiveVertex* centerVertex = &vertices[divisions];
        centerVertex->mPosition.x = 0.0f;
        centerVertex->mPosition.y = 0.0f;
        centerVertex->mPosition.z = 0.0f;
        centerVertex->mTexCoord.x = 0.5f;
        centerVertex->mTexCoord.y = 0.5f;
        centerVertex->mColor.r = 0.0f;
    }
    if (p && divisions > 0) {
        s32 v5 = divisions;
        s32 j = 1;
        s32 k = 0;
        do {
            *p = k;
            p[2] = divisions;
            p[1] = j % divisions;
            v5--;
            j++;
            p = &p[3];
            k++;
        } while (v5 != 0);
    }
}

void sead::setQuadVertex(sead::PrimitiveVertex* vertices, u16* indices)
{
    s32 v = data_0070BD28;
    if ((v & 1) == 0) {
        v = __cxa_guard_acquire((s32*)&data_0070BD28);
        if (v != 0) {
            data_0074F8C0 = 0.0f;
            data_0074F8B8 = -0.5f;
            data_0074F8BC = 0.5f;
            data_0074F8C4 = 0.0f;
            data_0074F8C8 = 1.0f;
            data_0074F8CC = 0.0f;
            data_0074F8D0 = 0.0f;
            data_0074F8D4 = 0.0f;
            data_0074F8D8 = 0.0f;
            data_0074F8DC = 0.5f;
            data_0074F8E0 = 0.5f;
            data_0074F8E4 = 0.0f;
            data_0074F8E8 = 1.0f;
            data_0074F8EC = 1.0f;
            data_0074F8F0 = 0.0f;
            data_0074F8F4 = 0.0f;
            data_0074F8F8 = 0.0f;
            data_0074F8FC = 0.0f;
            data_0074F900 = -0.5f;
            data_0074F904 = -0.5f;
            data_0074F908 = 0.0f;
            data_0074F90C = 0.0f;
            data_0074F910 = 0.0f;
            data_0074F914 = 1.0f;
            data_0074F918 = 0.0f;
            data_0074F91C = 0.0f;
            data_0074F920 = 0.0f;
            data_0074F924 = 0.5f;
            data_0074F928 = -0.5f;
            data_0074F92C = 0.0f;
            data_0074F930 = 1.0f;
            data_0074F934 = 0.0f;
            data_0074F938 = 1.0f;
            data_0074F93C = 0.0f;
            data_0074F940 = 0.0f;
            data_0074F944 = 0.0f;
            v = (s32)&data_0070BD28;
        }
    }
    if (vertices) memcpy(vertices, (void*)&data_0074F8B8, 0x90);
    if (!indices) return;
    memcpy(indices, (void*)data_0069C786, 0xC);
}

// The last two vertices are the bottom and the top.
void sead::setSphereVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 divisionsX, s32 divisionsY)
{
    f32 y;
    if (vertices) {
        for (s32 i = 0; i < divisionsY; i++) {
            f32 latitude = ((f32)(i + 1) / ((f32)divisionsY + 1.0f) - 0.5f) * 3.1415927f;
            y = sinF(latitude) * 0.5f;
            f32 radius = cosF(latitude) * 0.5f;
            s32 j = 0;
            if (divisionsX > 0) {
                do {
                    s32 v5 = i * divisionsX + j;
                    f32 longitude = (f32)j * 6.2831855f / (f32)divisionsX;
                    if ((i & 1) == 0) longitude = longitude - 6.2831855f / (f32)divisionsX * 0.5f;
                    f32 positionX = cosF(longitude) * radius;
                    s32 v10 = j;
                    f32 positionZ = sinF(longitude) * radius;
                    j++;
                    sead::PrimitiveVertex* vertex = &vertices[v5];
                    vertex->mPosition.x = positionX;
                    vertex->mPosition.y = y;
                    vertex->mPosition.z = positionZ;
                    vertex->mTexCoord.x = y + 0.5f;
                    vertex->mTexCoord.y = (f32)v10 / (f32)divisionsX;
                    vertex->mColor.r = 0.5f - y;
                } while (j < divisionsX);
            }
        }
        sead::PrimitiveVertex* bottomVertex = &vertices[divisionsX * divisionsY];
        bottomVertex->mPosition.x = 0.0f;
        bottomVertex->mPosition.y = -0.5f;
        bottomVertex->mPosition.z = 0.0f;
        bottomVertex->mTexCoord.x = 0.0f;
        bottomVertex->mTexCoord.y = 0.5f;
        bottomVertex->mColor.r = 1.0f;
        s32 top = divisionsX * divisionsY + 1;
        sead::PrimitiveVertex* topVertex = &vertices[top];
        topVertex->mPosition.x = 0.0f;
        topVertex->mPosition.y = 0.5f;
        topVertex->mPosition.z = 0.0f;
        topVertex->mTexCoord.x = 1.0f;
        topVertex->mTexCoord.y = 0.5f;
        topVertex->mColor.r = 0.0f;
    }
    if (indices) {
        if (divisionsX > 0) {
            u16* p = indices;
            s32 v12 = divisionsX;
            s32 k = 1;
            s32 m = 0;
            do {
                *p = divisionsX * divisionsY;
                p[1] = m;
                p[2] = k % divisionsX;
                v12--;
                k++;
                m++;
                p = &p[3];
            } while (v12 != 0);
        }
        s32 v13 = divisionsY - 1;
        s32 v14 = v13;
        for (s32 n = 0; v13 > n; n++) {
            s32 v15 = n - (n + ((u32)n >> 0x1F) & ~1);
            if (divisionsX > 0) {
                s32 v16 = 1;
                s32 v17 = 0;
                s32 v18 = divisionsX;
                u16* p2 = &indices[(n * 6 + 3) * divisionsX];
                s32 v19 = n + 1;
                do {
                    *p2 = n * divisionsX + v17;
                    s32 v20 = v19 * divisionsX + (v17 + v15) % divisionsX;
                    p2[1] = v20;
                    s32 v21 = n * divisionsX + v16 % divisionsX;
                    p2[2] = v21;
                    p2[3] = v20;
                    p2[5] = v21;
                    v18--;
                    p2[4] = v19 * divisionsX + (v16 + v15) % divisionsX;
                    v16++;
                    v17++;
                    p2 = &p2[6];
                } while (v18 != 0);
            }
            v13 = v14;
        }
        if (divisionsX > 0) {
            s32 v22 = divisionsX;
            s32 v23 = 1;
            s32 v24 = 0;
            u16* p3 = &indices[divisionsX * 3 + divisionsX * v13 * 6];
            do {
                *p3 = divisionsX * divisionsY + 1;
                s32 v25 = v23 % divisionsX;
                v22--;
                v23++;
                p3[1] = divisionsX * v14 + v25;
                s32 v26 = divisionsX * v14 + v24;
                v24++;
                p3[2] = v26;
                p3 = &p3[3];
            } while (v22 != 0);
        }
    }
}

// The top circle with its center, then the bottom one.
void sead::setCylinderVertex(sead::PrimitiveVertex* vertices, u16* indices, u16 divisions)
{
    s32 indexNum = divisions * 3;
    if (vertices) {
        s32 i = 0;
        if (divisions > 0) {
            do {
                f32 angle = (f32)i * 6.2831855f / (f32)divisions;
                sead::PrimitiveVertex* topVertex = &vertices[i];
                topVertex->mPosition.x = cosF(angle) * 0.5f;
                f32 x8 = sinF(angle) * -0.5f;
                topVertex->mPosition.z = x8;
                topVertex->mPosition.y = 0.5f;
                topVertex->mTexCoord.x = topVertex->mPosition.x;
                topVertex->mTexCoord.y = 1.0f - x8;
                topVertex->mColor.r = 0.0f;
                s32 v8 = i + divisions + 1;
                sead::PrimitiveVertex* bottomVertex = &vertices[v8];
                bottomVertex->mPosition.x = cosF(angle) * 0.5f;
                i++;
                bottomVertex->mPosition.z = sinF(angle) * -0.5f;
                bottomVertex->mPosition.y = -0.5f;
                bottomVertex->mTexCoord.x = topVertex->mPosition.x;
                bottomVertex->mTexCoord.y = 1.0f - topVertex->mPosition.z;
                bottomVertex->mColor.r = 1.0f;
            } while (divisions > i);
        }
        sead::PrimitiveVertex* topCenter = &vertices[divisions];
        topCenter->mPosition.x = 0.0f;
        topCenter->mPosition.y = 0.5f;
        topCenter->mPosition.z = 0.0f;
        topCenter->mTexCoord.x = 0.5f;
        topCenter->mTexCoord.y = 0.5f;
        topCenter->mColor.r = 0.0f;
        s32 last = divisions * 2 + 1;
        sead::PrimitiveVertex* bottomCenter = &vertices[last];
        bottomCenter->mPosition.x = 0.0f;
        bottomCenter->mPosition.y = -0.5f;
        bottomCenter->mPosition.z = 0.0f;
        bottomCenter->mTexCoord.x = 0.5f;
        bottomCenter->mTexCoord.y = 0.5f;
        bottomCenter->mColor.r = 1.0f;
    }
    if (indices) {
        if (divisions > 0) {
            u16* p = indices;
            s32 v12 = divisions;
            s32 j = 1;
            u16* p2 = &p[indexNum];
            s32 k = 0;
            do {
                *p = k;
                s32 v13 = j % divisions;
                p[1] = v13;
                p[2] = divisions;
                *p2 = k + divisions + 1;
                v12--;
                j++;
                p2[1] = divisions * 2 + 1;
                p2[2] = v13 + divisions + 1;
                p = &p[3];
                k++;
                p2 = &p2[3];
            } while (v12 != 0);
        }
        if (divisions > 0) {
            s32 v14 = divisions;
            s32 m = 1;
            s32 n = 0;
            u16* p3 = &indices[indexNum * 2];
            do {
                s32 v15 = n + divisions + 1;
                *p3 = n;
                p3[1] = v15;
                s32 v16 = m % divisions;
                p3[4] = v15;
                p3[2] = v16;
                p3[3] = v16;
                p3[5] = v16 + divisions + 1;
                v14--;
                m++;
                n++;
                p3 = &p3[6];
            } while (v14 != 0);
        }
    }
}

// Sets one register of the vertex shader.
u32* sead::makeUniformCommand(u32* command, s32 reg, const sead::Color4f& color)
{
    *command = reg | (s32)0x80000000;
    command[1] = (s32)(s32)0x804F02C0;
    command[2] = bits(color.a);
    command[3] = bits(color.b);
    command[4] = bits(color.g);
    command[5] = bits(color.r);
    return &command[6];
}

u32* nn::gr::Shader::makeFullCommand(u32* command)
{
    u32* p = nn::gr::makeShaderPrologueCommand(command, (mGeometryProgram >> 0x1F) + 1, mPrimitiveMode);
    if (mGeometryProgram >= 0) {
        *p = 0;
        p[1] = 0xF029B;
        u32* p2 = makeUploadCommand(&p[2], 0x29C, (u32*)mCode, mCodeSize);
        *p2 = 1;
        p2[1] = 0xF028F;
        p2[2] = 0;
        p2[3] = 0xF02A5;
        u32* p3 = makeUploadCommand(&p2[4], 0x2A6, (u32*)mSwizzles, mSwizzleNum);
        s32 geometryProgram = mGeometryProgram;
        memcpy(p3, (void*)mConstantCommands[geometryProgram], mConstantCommandSizes[geometryProgram] << 2);
        u32* p5 = &p3[mConstantCommandSizes[mGeometryProgram]];
        *p5 = mGeometryBools | 0x7FFF0000;
        p5[1] = 0xF0280;
        p = &p5[2];
    }
    *p = 0;
    p[1] = 0xF02CB;
    s32 codeSize = mCodeSize;
    u32* p6 = &p[2];
    if ((u32)codeSize >= 0x200) codeSize = 0x200;
    u32* p7 = makeUploadCommand(p6, 0x2CC, (u32*)mCode, codeSize);
    *p7 = 1;
    p7[1] = 0xF02BF;
    p7[2] = 0;
    p7[3] = 0xF02D5;
    u32* p8 = makeUploadCommand(&p7[4], 0x2D6, (u32*)mSwizzles, mSwizzleNum);
    s32 vertexProgram = mVertexProgram;
    memcpy(p8, (void*)mConstantCommands[vertexProgram], mConstantCommandSizes[vertexProgram] << 2);
    u32* p10 = &p8[mConstantCommandSizes[mVertexProgram]];
    *p10 = mVertexBools | 0x7FFF0000;
    p10[1] = 0xF02B0;
    p10[2] = mPrimitiveMode != 3 ? 0 : 0x100;
    s32 v7 = 0x100;
    p10[3] = 0x20229;
    if (mPrimitiveMode != 3) v7 = 0;
    p10[4] = v7;
    p10[5] = 0x20253;
    memcpy(&p10[6], (void*)mOutputCommand, mOutputCommandSize << 2);
    return &p10[mOutputCommandSize + 6];
}

// Sends words to one register, at most 128 with each command.
u32* nn::gr::Shader::makeUploadCommand(u32* command, s32 reg, u32* data, s32 size)
{
    u32 firstWord;
    s32 restSize = size;
    for (;;) {
        firstWord = *data;
        if ((u32)restSize <= 128) break;
        *command = firstWord;
        command[1] = reg | 0x7FF0000;
        memcpy(&command[2], &data[1], 0x1FC);
        command[129] = (s32)(s32)0xEAD0FEAD;
        data = &data[128];
        restSize -= 128;
        command = &command[130];
    }
    *command = firstWord;
    command[1] = (restSize << 0x14) + (s32)(s32)0xFFF00000 | reg | 0xF0000;
    memcpy(&command[2], &data[1], (restSize << 2) - 4);
    u32* p3 = &command[restSize + 1];
    if ((restSize & 1) == 0) {
        *p3 = (s32)(s32)0xEAD0FEAD;
        p3 = &p3[1];
    }
    return p3;
}

// Finds an input or uniform of the shader by its name.
bool nn::gr::Shader::searchBindSymbol(nn::gr::BindSymbol* symbol, const char* name)
{
    s32 entry;
    s32 symbolType;
    s32 program = mPrograms[(symbol->mShaderType == 1 ? mGeometryProgram : mVertexProgram)];
    s32 names = field<s32>(program, 0x38) + program;
    s32 symbols = field<s32>(program, 0x30) + program;
    s32 nameEnd = getStringLength(name);
    s32 i = 0;
    if (field<s32>(program, 0x34) != 0) {
        for (;;) {
            entry = symbols + (i << 3);
            s32 order = compareStrings(name, (const char*)(field<s32>(entry, 0x0) + names), nameEnd);
            if (order == 0) {
                s8 lastCharacter = field<s8>(field<s32>(entry, 0x0), names + nameEnd);
                if (lastCharacter == 0 || lastCharacter == 0x2E) break;
            }
            i++;
            if ((u32)field<s32>(program, 0x34) <= (u32)i) return false;
        }
        symbol->mName = (const char*)(field<s32>(entry, 0x0) + names);
        s32 start = (u8)field<s32>(entry, 0x4);
        symbol->mStart = start;
        s32 end = (u32)(field<s32>(entry, 0x4) << 8) >> 0x18;
        symbol->mEnd = end;
        if ((u32)start < 0x88) {
            if ((u32)start < 0x78) {
                if ((u32)start < 0x70) {
                    if ((u32)start < 16) {
                        symbolType = symbol->mSymbolType;
                        if (symbolType == 1) return symbolType;
                        return false;
                    }
                    u8 symbolType2 = symbol->mSymbolType;
                    symbol->mStart = start - 16;
                    symbol->mEnd = end - 16;
                    if (symbolType2 != 2) return false;
                } else {
                    u8 symbolType3 = symbol->mSymbolType;
                    symbol->mStart = start - 0x70;
                    symbol->mEnd = end - 0x70;
                    if (symbolType3 != 3) return false;
                }
            } else {
                u8 symbolType4 = symbol->mSymbolType;
                symbol->mStart = start - 0x78;
                symbol->mEnd = end - 0x78;
                if (symbolType4 != 4) return false;
            }
            symbolType = 1;
            return symbolType;
        }
    }
    return false;
}

u32* nn::gr::Vertex::makeDisableCommand(u32* command)
{
    u32* p2;
    u32* p = command;
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = i * 3;
        if (mInterleaveInfos[i].mAddress == 0) {
            *p = v;
            p[1] = v2 + 0x205 | 0xF0000;
            p2 = &p[1];
        } else {
            *p = v;
            p[1] = v2 + 0x203 | (s32)0x802F0000;
            p[2] = v;
            p2 = &p[3];
            *p2 = v;
        }
        p = &p2[1];
        if (mConstAttributes[i].mDimension != 0) {
            *p = i;
            p[1] = (s32)(s32)0x803F0232;
            p[2] = v;
            p[3] = v;
            p[4] = v;
            p[5] = v;
            p = &p[6];
        }
        i++;
    } while (i < 0xC);
    return p;
}

void sead::PrimitiveRendererCtr::endImpl()
{
    nngxMoveCommandbufferPointer((s32)((u8*)mCommandPtr + -(s32)mCommandStart) & ~3);
}
