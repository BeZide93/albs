#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class ConstAttribute; } }
namespace sead { class Matrix22f; }
namespace sead { class Matrix33f; }
namespace sead { class Matrix44f; }
namespace sead { class PrimitiveVertex; }
namespace sead { class Vector4f; }

// 0x14 bytes, as far as is known
class nn::gr::ConstAttribute
{
public:
    ConstAttribute(); // 003CD2E0

    u8 mDimension; // 0
    u8 unk1[0x3];
    f32 mValue[4]; // 4
};

// Only the red part of the color is used: it mixes the two colors of the shape.
// 0x24 bytes, as far as is known
class sead::PrimitiveVertex
{
public:
    sead::Vector3f mPosition; // 0
    sead::Vector2f mTexCoord; // C
    sead::Color4f mColor; // 14
};

// 0x10 bytes, as far as is known
class sead::Matrix22f
{
public:
    f32 m[2][2]; // 0
};

// Three rows of three numbers: a rotation, perhaps with a scale.
// 0x24 bytes, as far as is known
class sead::Matrix33f
{
public:
    f32 m[3][3]; // 0
};

void makeMatrix(sead::Matrix44f* out, sead::Matrix33f* rotation, sead::Vector3f* position, sead::Vector4f* lastRow); // 00115244
void multiplyMatrix(sead::Matrix22f* out, sead::Matrix22f* a, sead::Matrix22f* b); // 00115268
void invertMatrix(sead::Matrix33f* out, sead::Matrix33f* in); // 0011529C
void invertTransposeMatrix(sead::Matrix33f* out, sead::Matrix33f* in); // 001153A0
void multiplyMatrix(sead::Matrix33f* out, sead::Matrix33f* a, sead::Matrix33f* b); // 0011549C
void transposeMatrix(sead::Matrix33f* out, sead::Matrix33f* in); // 00115544
void clearMatrix(sead::Matrix33f* out); // 00115570
void invertMatrix(sead::Matrix34f* out, sead::Matrix34f* in); // 0011558C
void invertTransposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in); // 001156D4
void multiplyMatrix(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b); // 001157FC
void transposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in); // 001158E0
void clearMatrix(sead::Matrix34f* out); // 0011591C
void makeIdentity(sead::Matrix34f* out); // 0011593C
