#include "Math/NormalizeVector.hpp"

#include "Gfx/BillboardUpright.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Types.hpp"

// Returns the length; a zero vector leaves out as it was.
f32 normalizeVector(sead::Vector3f* out, const sead::Vector3f& vector)
{
    f32 x = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    f32 length = __builtin_sqrtf(x * x + y * y + z * z);
    if (length > 0.0f) {
        f32 scale = 1.0f / length;
        out->x = x * scale;
        out->y = vector.y * scale;
        out->z = vector.z * scale;
    }
    return length;
}
