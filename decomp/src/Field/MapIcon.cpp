#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapIcon.hpp"
#include "Types.hpp"

MapIcon::MapIcon()
{
    mPosition = *&sead::Vector3f::zero;
    f32 y = sVector2Zero.y;
    mScreenPosition.x = sVector2Zero.x;
    mScreenPosition.y = y;
    mKindFlags = 0x40000000;
    unk18 = 0;
    mFloor = 0;
    mMessage = NULL;
    mIndex = -1;
    mIsDarkWorld = false;
    unk28 = 0;
    unk2C = 0;
    unk2E = 0;
}
