#include "Math/Orthonormalize.hpp"

#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Types.hpp"

// Keeps the direction of the first of the three axes and makes the others square to it.
void orthonormalizeFromX(sead::Vector3f* axes)
{
    axes->normalize();
    crossProduct((sead::Vector3f*)((u8*)axes + 0xC), (sead::Vector3f*)((u8*)axes + 0x18), axes);
    ((sead::Vector3f*)((u8*)axes + 0xC))->normalize();
    crossProduct((sead::Vector3f*)((u8*)axes + 0x18), axes, (sead::Vector3f*)((u8*)axes + 0xC));
}

// Keeps the direction of the third of the three axes and makes the others square to it.
void orthonormalizeFromZ(sead::Vector3f* axes)
{
    ((sead::Vector3f*)((u8*)axes + 0x18))->normalize();
    crossProduct(axes, (sead::Vector3f*)((u8*)axes + 0xC), (sead::Vector3f*)((u8*)axes + 0x18));
    axes->normalize();
    crossProduct((sead::Vector3f*)((u8*)axes + 0xC), (sead::Vector3f*)((u8*)axes + 0x18), axes);
}
