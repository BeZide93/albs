#include "Math/Matrix.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Vector4f.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void makeMatrix(sead::Matrix44f* out, sead::Matrix33f* rotation, sead::Vector3f* position, sead::Vector4f* lastRow)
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
    f32 x2 = lastRow->x;
    f32 y2 = lastRow->y;
    f32 z2 = lastRow->z;
    f32 w = lastRow->w;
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
    out->m[3][0] = x2;
    out->m[3][1] = y2;
    out->m[3][2] = z2;
    out->m[3][3] = w;
}

void multiplyMatrix(sead::Matrix22f* out, sead::Matrix22f* a, sead::Matrix22f* b)
{
    f32 m = a->m[0][0];
    f32 m2 = a->m[0][1];
    f32 m3 = a->m[1][0];
    f32 m4 = a->m[1][1];
    f32 m5 = b->m[0][0];
    f32 m6 = b->m[0][1];
    f32 m7 = b->m[1][0];
    f32 m8 = b->m[1][1];
    out->m[0][0] = m * m5 + m2 * m7;
    out->m[0][1] = m * m6 + m2 * m8;
    out->m[1][0] = m3 * m5 + m4 * m7;
    out->m[1][1] = m3 * m6 + m4 * m8;
}

// Gives the identity if the matrix has no inverse.
void invertMatrix(sead::Matrix33f* out, sead::Matrix33f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        return;
    }
    f32 x2 = 1.0f / x;
    out->m[0][0] = (m5 * m9 - m8 * m6) * x2;
    out->m[0][1] = -((m2 * m9 - m8 * m3) * x2);
    out->m[0][2] = (m2 * m6 - m5 * m3) * x2;
    out->m[1][0] = -((m4 * m9 - m7 * m6) * x2);
    out->m[1][1] = (m * m9 - m7 * m3) * x2;
    out->m[1][2] = -((m * m6 - m4 * m3) * x2);
    out->m[2][0] = (m4 * m8 - m7 * m5) * x2;
    out->m[2][1] = -((m * m8 - m7 * m2) * x2);
    out->m[2][2] = (m * m5 - m4 * m2) * x2;
}

// The transpose of the inverse, which turns normals; the identity if the matrix has no inverse.
void invertTransposeMatrix(sead::Matrix33f* out, sead::Matrix33f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        return;
    }
    f32 x2 = 1.0f / x;
    out->m[0][0] = (m5 * m9 - m8 * m6) * x2;
    out->m[0][1] = -((m4 * m9 - m7 * m6) * x2);
    out->m[0][2] = (m4 * m8 - m7 * m5) * x2;
    out->m[1][0] = -((m2 * m9 - m8 * m3) * x2);
    out->m[1][1] = (m * m9 - m7 * m3) * x2;
    out->m[1][2] = -((m * m8 - m7 * m2) * x2);
    out->m[2][0] = (m2 * m6 - m5 * m3) * x2;
    out->m[2][1] = -((m * m6 - m4 * m3) * x2);
    out->m[2][2] = (m * m5 - m4 * m2) * x2;
}

void multiplyMatrix(sead::Matrix33f* out, sead::Matrix33f* a, sead::Matrix33f* b)
{
    f32 m = b->m[0][0];
    f32 m2 = b->m[0][1];
    f32 m3 = b->m[0][2];
    f32 m4 = b->m[1][0];
    f32 m5 = b->m[1][1];
    f32 m6 = b->m[1][2];
    f32 m7 = a->m[0][0];
    f32 m8 = a->m[1][0];
    f32 m9 = a->m[2][0];
    f32 m10 = a->m[0][1];
    f32 m11 = a->m[1][1];
    f32 m12 = b->m[2][0];
    f32 m13 = b->m[2][1];
    f32 m14 = b->m[2][2];
    f32 m15 = a->m[2][1];
    f32 m16 = a->m[0][2];
    f32 m17 = a->m[1][2];
    f32 m18 = a->m[2][2];
    out->m[0][0] = m * m7 + m4 * m10 + m12 * m16;
    out->m[0][1] = m2 * m7 + m5 * m10 + m13 * m16;
    out->m[0][2] = m3 * m7 + m6 * m10 + m14 * m16;
    out->m[1][0] = m * m8 + m4 * m11 + m12 * m17;
    out->m[1][1] = m2 * m8 + m5 * m11 + m13 * m17;
    out->m[1][2] = m3 * m8 + m6 * m11 + m14 * m17;
    out->m[2][0] = m * m9 + m4 * m15 + m12 * m18;
    out->m[2][1] = m2 * m9 + m5 * m15 + m13 * m18;
    out->m[2][2] = m3 * m9 + m6 * m15 + m14 * m18;
}

void transposeMatrix(sead::Matrix33f* out, sead::Matrix33f* in)
{
    f32 m = in->m[0][1];
    f32 m2 = in->m[0][2];
    f32 m3 = in->m[1][0];
    f32 m4 = in->m[1][1];
    f32 m5 = in->m[1][2];
    f32 m6 = in->m[2][0];
    f32 m7 = in->m[2][1];
    f32 m8 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[1][0] = m;
    out->m[2][0] = m2;
    out->m[0][1] = m3;
    out->m[1][1] = m4;
    out->m[2][1] = m5;
    out->m[0][2] = m6;
    out->m[1][2] = m7;
    out->m[2][2] = m8;
}

void clearMatrix(sead::Matrix33f* out)
{
    out->m[0][0] = 0.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 0.0f;
}

// Gives the identity if the matrix has no inverse.
void invertMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        out->m[2][3] = 0.0f;
        return;
    }
    f32 x2 = 1.0f / x;
    f32 x3 = (m5 * m9 - m8 * m6) * x2;
    f32 x4 = -((m2 * m9 - m8 * m3) * x2);
    f32 x5 = (m2 * m6 - m5 * m3) * x2;
    f32 x6 = -((m4 * m9 - m7 * m6) * x2);
    f32 x7 = (m * m9 - m7 * m3) * x2;
    f32 x8 = -((m * m6 - m4 * m3) * x2);
    f32 x9 = (m4 * m8 - m7 * m5) * x2;
    f32 m10 = in->m[0][3];
    f32 x10 = -((m * m8 - m7 * m2) * x2);
    f32 x11 = (m * m5 - m4 * m2) * x2;
    f32 m11 = in->m[1][3];
    f32 m12 = in->m[2][3];
    out->m[0][0] = x3;
    out->m[0][1] = x4;
    out->m[0][2] = x5;
    out->m[0][3] = -(x3 * m10) - x4 * m11 - x5 * m12;
    out->m[1][0] = x6;
    out->m[1][1] = x7;
    out->m[1][2] = x8;
    out->m[1][3] = -(x6 * m10) - x7 * m11 - x8 * m12;
    out->m[2][0] = x9;
    out->m[2][1] = x10;
    out->m[2][2] = x11;
    out->m[2][3] = -(x9 * m10) - x10 * m11 - x11 * m12;
}

// The transpose of the inverse, without a position; the identity if the matrix has no inverse.
void invertTransposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        out->m[2][3] = 0.0f;
        return;
    }
    f32 x2 = 1.0f / x;
    out->m[0][0] = (m5 * m9 - m8 * m6) * x2;
    out->m[0][1] = -((m4 * m9 - m7 * m6) * x2);
    out->m[0][2] = (m4 * m8 - m7 * m5) * x2;
    out->m[0][3] = 0.0f;
    out->m[1][0] = -((m2 * m9 - m8 * m3) * x2);
    out->m[1][1] = (m * m9 - m7 * m3) * x2;
    out->m[1][2] = -((m * m8 - m7 * m2) * x2);
    out->m[1][3] = 0.0f;
    out->m[2][0] = (m2 * m6 - m5 * m3) * x2;
    out->m[2][1] = -((m * m6 - m4 * m3) * x2);
    out->m[2][2] = (m * m5 - m4 * m2) * x2;
    out->m[2][3] = 0.0f;
}

void multiplyMatrix(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b)
{
    f32 m = b->m[0][0];
    f32 m2 = b->m[0][1];
    f32 m3 = b->m[0][2];
    f32 m4 = b->m[0][3];
    f32 m5 = a->m[0][0];
    f32 m6 = a->m[1][0];
    f32 m7 = a->m[2][0];
    f32 m8 = b->m[1][0];
    f32 m9 = b->m[1][1];
    f32 m10 = b->m[1][2];
    f32 m11 = b->m[1][3];
    f32 m12 = a->m[0][1];
    f32 m13 = b->m[2][0];
    f32 m14 = b->m[2][1];
    f32 m15 = b->m[2][2];
    f32 m16 = b->m[2][3];
    f32 m17 = a->m[1][1];
    f32 m18 = a->m[2][1];
    f32 m19 = a->m[0][2];
    f32 m20 = a->m[1][2];
    f32 x = a->m[0][3] + m4 * m5 + m11 * m12 + m16 * m19;
    f32 m21 = a->m[2][2];
    f32 x2 = a->m[1][3] + m4 * m6 + m11 * m17 + m16 * m20;
    f32 x3 = a->m[2][3] + m4 * m7 + m11 * m18 + m16 * m21;
    out->m[0][0] = m * m5 + m8 * m12 + m13 * m19;
    out->m[0][1] = m2 * m5 + m9 * m12 + m14 * m19;
    out->m[0][2] = m3 * m5 + m10 * m12 + m15 * m19;
    out->m[0][3] = x;
    out->m[1][0] = m * m6 + m8 * m17 + m13 * m20;
    out->m[1][1] = m2 * m6 + m9 * m17 + m14 * m20;
    out->m[1][2] = m3 * m6 + m10 * m17 + m15 * m20;
    out->m[1][3] = x2;
    out->m[2][0] = m * m7 + m8 * m18 + m13 * m21;
    out->m[2][1] = m2 * m7 + m9 * m18 + m14 * m21;
    out->m[2][2] = m3 * m7 + m10 * m18 + m15 * m21;
    out->m[2][3] = x3;
}

void transposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m2 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[1][0] = m;
    out->m[2][0] = m3;
    out->m[0][3] = 0.0f;
    out->m[0][1] = m4;
    out->m[1][1] = m5;
    out->m[2][1] = m6;
    out->m[1][3] = 0.0f;
    out->m[0][2] = m7;
    out->m[1][2] = m8;
    out->m[2][2] = m2;
    out->m[2][3] = 0.0f;
}

void clearMatrix(sead::Matrix34f* out)
{
    out->m[0][0] = 0.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 0.0f;
    out->m[2][3] = 0.0f;
}

void makeIdentity(sead::Matrix34f* out)
{
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 0.0f;
}
