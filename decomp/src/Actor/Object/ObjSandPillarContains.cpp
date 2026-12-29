#include "Actor/Object/ObjSandPillarContains.hpp"

#include "Actor/Object/ObjSandPillar.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ObjSandPillar::contains(sead::Vector3f* position)
{
    s32 shape;
    if (mHasBody) {
        shape = (s32)(!mIsBreaking ? mShape : mBreakShape);
        if (shape == 0) return shape;
        f32 x = position->x;
        s32 min = shape + 0x34;
        if (field<f32>(shape, 0x34) <= x) {
            f32 z = position->z;
            if (field<f32>(min, 0x8) <= z + 0.0f) {
                s32 max = shape + 64;
                if (field<f32>(shape, 0x40) >= x - 0.0f && field<f32>(max, 0x8) >= z - 0.0f) {
                    f32 y = position->y;
                    if (field<f32>(shape, 0x38) <= y + 0.0f && field<f32>(max, 0x4) >= y - 0.0f) {
                        shape = 1;
                        return shape;
                    }
                }
            }
        }
    }
    shape = 0;
    return shape;
}
