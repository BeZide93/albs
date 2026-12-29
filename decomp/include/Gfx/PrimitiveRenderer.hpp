#pragma once

#include "Gfx/Matrix44f.hpp"
#include "Gfx/PrimitiveDrawMode.hpp"
#include "Gfx/TextureFilter.hpp"
#include "Gfx/TextureType.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/SmallTextureUnit.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_003CC530_;
struct S_00496958;
struct S_00496ABC;
struct S_00496ABC_;
struct S_0049790C_;
struct S_005630C8;
struct S_C_006F6DBC_0;
struct S_C_006F6DBC_1268;
struct S_C_006F6DBC_1278;
struct S_C_006F6DBC_127C;
struct S_C_006F6DBC_1280;
struct S_C_006F6DBC_38E0;
struct S_C_006F6DBC_38F0;
struct S_C_006F6DBC_3900;
struct S_C_006F6DBC_3910;
namespace nn { namespace gr { class Combiner; } }
namespace nn { namespace gr { class CombinerUnit; } }
namespace nn { namespace gr { class TextureUnit; } }
namespace sead { class Camera; }
namespace sead { class Color4f; }
namespace sead { class DirectProjection; }
namespace sead { class Heap; }
namespace sead { class Matrix33f; }
namespace sead { class PrimitiveBufferCtr; }
namespace sead { class PrimitiveRendererCtr; }
namespace sead { class PrimitiveVertex; }
namespace sead { class Texture; }
namespace sead { class Vector4f; }

// 0x8 bytes, as far as is known
struct S_003CC530_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// The settings of the four texture units.
// 0xa8 bytes, as far as is known
class nn::gr::TextureUnit
{
public:
    TextureUnit(); // 003CD3DC
    u32* makeFullCommand(u32* command, bool isEnableIncluded); // 00563710
    void initTexture(); // 003CD388
    u32* makeEnableCommand(u32* command, bool isDummyIncluded); // 00563220
    u32* makeUnit0Command(u32* command, bool isEnableIncluded); // 005632B0

    s32 mAddress; // 0
    u16 mWidth; // 4
    u16 mHeight; // 6
    u8 mFormat; // 8
    u8 mWrapT; // 9
    u8 mWrapS; // A
    u8 mMagFilter; // B
    TextureFilter mMinFilter; // C
    u8 unkD[0x3];
    f32 mLodBias; // 10
    u8 mMinLod; // 14
    u8 mMaxLod; // 15
    u8 mBorderColor[4]; // 16
    u8 unk1A[0x2];
    TextureType mType; // 1C
    u8 unk1D[0x3];
    s32 mCubeAddresses[6]; // 20
    nn::gr::TextureUnit* mParent; // 38
    nn::gr::SmallTextureUnit mUnits[2]; // 3C
    u8 unk84[0x1c];
    bool mIsProceduralEnabled; // A0
    u8 mProceduralTexCoord; // A1
    u8 unkA2[0x2];
    nn::gr::TextureUnit* unkA4; // A4
};

// One step that mixes textures and colors.
// 0x18 bytes, as far as is known
class nn::gr::CombinerUnit
{
public:
    CombinerUnit(); // 003CD524
    void setPrimaryColor(); // 003CD45C
    void setModulate(); // 003CD4B4

    u8 mRgbFunction; // 0
    u8 mRgbOperands[3]; // 1
    u8 mRgbSources[3]; // 4
    u8 mRgbScale; // 7
    u8 unk8[0x1];
    u8 mAlphaFunction; // 9
    u8 mAlphaOperands[3]; // A
    u8 mAlphaSources[3]; // D
    u8 mAlphaScale; // 10
    u8 unk11[0x1];
    u8 mConstantColor[4]; // 12
    u16 mRegister; // 16
};

// 0x8 bytes, as far as is known
struct S_C_006F6DBC_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00496958
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00496ABC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00496ABC_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The vertices and indices of one shape.
// 0x7ac bytes, as far as is known
class sead::PrimitiveBufferCtr
{
public:
    PrimitiveBufferCtr(); // 0049790C

    nn::gr::Vertex mVertex; // 0
    u16* mIndices; // 790
    nn::gr::IndexStream mIndexStream; // 794
    sead::Vector3f* mPositions; // 7A0
    sead::Vector2f* mTexCoords; // 7A4
    f32* mColorRates; // 7A8
};

// 0xc bytes, as far as is known
struct S_C_006F6DBC_1278
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_C_006F6DBC_127C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006F6DBC_1280
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006F6DBC_1268
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x22 bytes, as far as is known
struct S_C_006F6DBC_38F0
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
    u16 unkA; // A
    u16 unkC; // C
    u16 unkE; // E
    u16 unk10; // 10
    u16 unk12; // 12
    u16 unk14; // 14
    u16 unk16; // 16
    u16 unk18; // 18
    u16 unk1A; // 1A
    u16 unk1C; // 1C
    u16 unk1E; // 1E
    u16 unk20; // 20
};

// 0xa bytes, as far as is known
struct S_C_006F6DBC_38E0
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
};

// 0x22 bytes, as far as is known
struct S_C_006F6DBC_3900
{
    u16 unk0; // 0
    u8 unk2[0x1e];
    u16 unk20; // 20
};

// 0x42 bytes, as far as is known
struct S_C_006F6DBC_3910
{
    u16 unk0; // 0
    u8 unk2[0x3e];
    u16 unk40; // 40
};

// 0xf58 bytes, as far as is known
struct S_0049790C_
{
    u8 unk0[0x7ac];
    sead::PrimitiveBufferCtr unk7AC; // 7AC
};

// The six steps that mix textures and colors.
// 0x94 bytes, as far as is known
class nn::gr::Combiner
{
public:
    Combiner(); // 003CD588
    u32* makeCommand(u32* command); // 00563918

    nn::gr::CombinerUnit mUnits[6]; // 0
    u8 mBufferColor[4]; // 90
};

// 0x18 bytes, as far as is known
struct S_005630C8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// Draws simple shapes in one color or with a texture: quads, boxes, spheres, disks, cylinders and lines.
// 0x48f4 bytes
class sead::PrimitiveRendererCtr
{
public:
    PrimitiveRendererCtr(); // 00497E80
    virtual void prepareFromBinaryImpl(sead::Heap* heap, void* binary); // 004970E8 v00
    virtual void prepareImpl(sead::Heap* heap, const sead::SafeString& path); // 00496958 v04
    virtual void setCameraImpl(sead::Camera* camera); // 00496CBC v08
    virtual void setProjectionImpl(sead::DirectProjection* projection); // 00496F2C v0C
    virtual void beginImpl(); // 00497DBC v10
    virtual void endImpl(); // 00601354 v14
    virtual void drawQuadImpl(const sead::Matrix34f& matrix, const sead::Color4f& color0, const sead::Color4f& color1); // 00496A28 v18
    virtual void drawTexturedQuadImpl(const sead::Matrix34f& matrix, sead::Texture* texture, const sead::Color4f& color0, const sead::Color4f& color1, const sead::Vector2f& uvStart, const sead::Vector2f& uvSize); // 00496ABC v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual void drawSphere8x16Impl(const sead::Matrix34f& matrix, const sead::Color4f& color0, const sead::Color4f& color1); // 00496F50 v34
    void draw(nn::gr::Vertex* vertex, const nn::gr::IndexStream& stream); // 004968B4
    void allocBuffer(sead::Heap* heap, sead::PrimitiveBufferCtr* buffer, s32 vertexNum, s32 indexNum); // 00496C18
    void createLine(sead::Heap* heap); // 00496CCC
    void setupBuffer(sead::PrimitiveBufferCtr* buffer, sead::PrimitiveVertex* vertices, s32 vertexNum, s32 indexNum); // 00496DE4
    void createWireCubeIndices(sead::Heap* heap); // 00496FEC
    void changeMode(PrimitiveDrawMode mode, sead::Texture* texture); // 004979CC

    u32* mCommand; // 4
    s32 mCommandSize; // 8
    nn::gr::BindSymbol mWvpSymbol; // C
    nn::gr::BindSymbol mUserSymbol; // 14
    nn::gr::BindSymbol mColor0Symbol; // 1C
    nn::gr::BindSymbol mColor1Symbol; // 24
    nn::gr::BindSymbol mTexCoordStartSymbol; // 2C
    nn::gr::BindSymbol mTexCoordSizeSymbol; // 34
    nn::gr::BindSymbol mVertexSymbol; // 3C
    nn::gr::BindSymbol mTexCoordSymbol; // 44
    nn::gr::BindSymbol mColorRateSymbol; // 4C
    u32* mLineCommand; // 54
    s32 mLineCommandSize; // 58
    nn::gr::BindSymbol mLineWvpSymbol; // 5C
    nn::gr::BindSymbol mLineUserSymbol; // 64
    nn::gr::BindSymbol mLineColor0Symbol; // 6C
    nn::gr::BindSymbol mLineColor1Symbol; // 74
    nn::gr::BindSymbol mLineTexCoordStartSymbol; // 7C
    nn::gr::BindSymbol mLineTexCoordSizeSymbol; // 84
    nn::gr::BindSymbol mLineVertexSymbol; // 8C
    nn::gr::BindSymbol mLineTexCoordSymbol; // 94
    nn::gr::BindSymbol mLineColorRateSymbol; // 9C
    nn::gr::BindSymbol mLineWidthSymbol; // A4
    nn::gr::TextureUnit mNoTexture; // AC
    nn::gr::TextureUnit mTexture; // 154
    nn::gr::Combiner mColorCombiner; // 1FC
    nn::gr::Combiner mTextureCombiner; // 290
    PrimitiveDrawMode mDrawMode; // 324
    u8 unk325[0x3];
    sead::Texture* mLastTexture; // 328
    sead::PrimitiveBufferCtr mQuad; // 32C
    sead::PrimitiveBufferCtr mLine; // AD8
    sead::PrimitiveBufferCtr mCube; // 1284
    sead::PrimitiveBufferCtr mSphere4x8; // 1A30
    sead::PrimitiveBufferCtr mSphere8x16; // 21DC
    sead::PrimitiveBufferCtr mDisk16; // 2988
    sead::PrimitiveBufferCtr mDisk32; // 3134
    u16* mBoxIndices; // 38E0
    nn::gr::IndexStream mBoxIndexStream; // 38E4
    u16* mWireCubeIndices; // 38F0
    nn::gr::IndexStream mWireCubeIndexStream; // 38F4
    u16* mCircle16Indices; // 3900
    nn::gr::IndexStream mCircle16IndexStream; // 3904
    u16* mCircle32Indices; // 3910
    nn::gr::IndexStream mCircle32IndexStream; // 3914
    sead::PrimitiveBufferCtr mCylinder16; // 3920
    sead::PrimitiveBufferCtr mCylinder32; // 40CC
    nn::gr::Vertex* mCurrentVertex; // 4878
    u32* mCommandPtr; // 487C
    u32* mCommandStart; // 4880
    sead::Matrix34f mViewMatrix; // 4884
    sead::Matrix44f mProjectionMatrix; // 48B4
};

void copyMatrix(sead::Matrix34f* out, sead::Matrix34f* in); // 001151EC
void makeMatrix(sead::Matrix34f* out, sead::Matrix33f* rotation, sead::Vector3f* position); // 001151F8
void copyMatrix2(sead::Matrix34f* out, sead::Matrix34f* in); // 00115218
void copyMatrix(sead::Matrix44f* out, sead::Matrix44f* in); // 00115224
void makeMatrix(sead::Matrix44f* out, sead::Matrix34f* rows, sead::Vector4f* lastRow); // 00115234
void multiplyMatrix(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix44f* b); // 00115960
namespace nn { namespace gr { u32* makeShaderPrologueCommand(u32* command, bool isGeometryUsed, s32 mode); } } // 003CD000
namespace nn { namespace gr { u32* makeDisableTextureCommand(u32* command, bool isDummyUsed); } } // 003CD350
namespace sead { void setCubeVertex(sead::PrimitiveVertex* vertices, u16* indices); } // 00498700
namespace sead { void setDiskVertex(sead::PrimitiveVertex* vertices, u16* indices, u16 divisions); } // 004988D4
namespace sead { void setQuadVertex(sead::PrimitiveVertex* vertices, u16* indices); } // 004989EC
namespace sead { void setSphereVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 divisionsX, s32 divisionsY); } // 00498B18
namespace sead { void setCylinderVertex(sead::PrimitiveVertex* vertices, u16* indices, u16 divisions); } // 00498E5C
namespace sead { u32* makeUniformCommand(u32* command, s32 reg, const sead::Color4f& color); } // 004A1828

extern f32 data_007A93A8;
extern s32 data_007A93E8;
extern s32 data_007A93EC;
extern s32 data_007A93F0;
extern s32 data_007A93F4;
extern s32 data_007A93F8;
extern s32 data_007A93FC;
extern s32 data_007A9400;
extern s32 data_007A9404;
