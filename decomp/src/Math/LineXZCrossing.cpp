#include "Actor/Boss/LineXZ.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool LineXZ::isCrossing(sead::Vector3f* start1, sead::Vector3f* end1, sead::Vector3f* start2, sead::Vector3f* end2)
{
    s32 lines[50];
    s32 isCrossed;
    ((LineXZ*)((s32)lines + 0x28))->set(start1, end1);
    ((LineXZ*)((s32)lines + 0x50))->set(start2, end2);
    ((LineXZ*)lines)->set((sead::Vector3f*)((s32)lines + 0x28), (sead::Vector3f*)((s32)lines + 0x34));
    ((LineXZ*)((s32)lines + 0x78))->set((sead::Vector3f*)((s32)lines + 0x28), (sead::Vector3f*)((s32)lines + 0x50));
    ((LineXZ*)((s32)lines + 0xA0))->set((sead::Vector3f*)((s32)lines + 0x28), (sead::Vector3f*)((s32)lines + 0x5C));
    f32 side_ = ((LineXZ*)lines)->getSide((LineXZ*)((s32)lines + 0x78));
    if (!(side_ * ((LineXZ*)lines)->getSide((LineXZ*)((s32)lines + 0xA0)) > 0.0f)) {
        ((LineXZ*)lines)->set((sead::Vector3f*)((s32)lines + 0x50), (sead::Vector3f*)((s32)lines + 0x5C));
        ((LineXZ*)((s32)lines + 0x78))->set((sead::Vector3f*)((s32)lines + 0x50), (sead::Vector3f*)((s32)lines + 0x28));
        ((LineXZ*)((s32)lines + 0xA0))->set((sead::Vector3f*)((s32)lines + 0x50), (sead::Vector3f*)((s32)lines + 0x34));
        f32 side2_ = ((LineXZ*)lines)->getSide((LineXZ*)((s32)lines + 0x78));
        if (!(0.0f < side2_ * ((LineXZ*)lines)->getSide((LineXZ*)((s32)lines + 0xA0)))) {
            isCrossed = 1;
            return isCrossed;
        }
    }
    isCrossed = 0;
    return isCrossed;
}
