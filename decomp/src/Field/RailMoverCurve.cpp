#include "Field/RailMoverCurve.hpp"

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The Bezier curve between two points of a rail; backward it takes the other control points.
sead::Vector3f* calcRailCurve(sead::Vector3f* out, RailPoint* from, RailPoint* to, bool isReverse, f32 rate)
{
    s32 work[27];
    f32 rate3 = rate * 3.0f;
    f32 restRate = 1.0f - rate;
    f32 toWeight = rate * rate * rate;
    f32 fromControlWeight = rate3 * restRate * restRate;
    f32 fromWeight = restRate * restRate * restRate;
    f32 toControlWeight = rate3 * rate * restRate;
    if (!isReverse) {
        ((sead::Vector3f*)((s32)work + 0x5C))->setMul(from->mPosition, fromWeight);
        copy<3>((void*)((s32)work + 0x3C), (void*)((s32)work + 0x5C));
        ((sead::Vector3f*)((s32)work + 0x58))->setMul(from->mControlPoints[1], fromControlWeight);
        copy<3>(work, (void*)((s32)work + 0x58));
        ((sead::Vector3f*)((s32)work + 0x58))->setAdd(*(sead::Vector3f*)((s32)work + 0x3C), *(sead::Vector3f*)work);
        copy<3>((void*)((s32)work + 0x30), (void*)((s32)work + 0x58));
        ((sead::Vector3f*)((s32)work + 0x54))->setMul(to->mControlPoints[0], toControlWeight);
        copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x54));
        ((sead::Vector3f*)((s32)work + 0x54))->setAdd(*(sead::Vector3f*)((s32)work + 0x30), *(sead::Vector3f*)((s32)work + 0x18));
        copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x54));
        ((sead::Vector3f*)((s32)work + 0x50))->setMul(to->mPosition, toWeight);
        copy<3>((void*)((s32)work + 0x24), (void*)((s32)work + 0x50));
        ((sead::Vector3f*)((s32)work + 0x50))->setAdd(*(sead::Vector3f*)((s32)work + 0xC), *(sead::Vector3f*)((s32)work + 0x24));
        copy<3>(out, (void*)((s32)work + 0x50));
        return (sead::Vector3f*)((s32)work + 0x50);
    }
    ((sead::Vector3f*)((s32)work + 0x5C))->setMul(from->mPosition, fromWeight);
    copy<3>((void*)((s32)work + 0x2C), (void*)((s32)work + 0x5C));
    ((sead::Vector3f*)((s32)work + 0x58))->setMul(from->mControlPoints[0], fromControlWeight);
    copy<3>((void*)((s32)work + 0x38), (void*)((s32)work + 0x58));
    ((sead::Vector3f*)((s32)work + 0x58))->setAdd(*(sead::Vector3f*)((s32)work + 0x2C), *(sead::Vector3f*)((s32)work + 0x38));
    copy<3>((void*)((s32)work + 32), (void*)((s32)work + 0x58));
    ((sead::Vector3f*)((s32)work + 0x54))->setMul(to->mControlPoints[1], toControlWeight);
    copy<3>((void*)((s32)work + 8), (void*)((s32)work + 0x54));
    ((sead::Vector3f*)((s32)work + 0x54))->setAdd(*(sead::Vector3f*)((s32)work + 32), *(sead::Vector3f*)((s32)work + 8));
    copy<3>((void*)((s32)work + 0x14), (void*)((s32)work + 0x54));
    ((sead::Vector3f*)((s32)work + 0x50))->setMul(to->mPosition, toWeight);
    copy<3>((void*)((s32)work + 0x44), (void*)((s32)work + 0x50));
    ((sead::Vector3f*)((s32)work + 0x50))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), *(sead::Vector3f*)((s32)work + 0x44));
    copy<3>(out, (void*)((s32)work + 0x50));
    return (sead::Vector3f*)((s32)work + 0x50);
}
