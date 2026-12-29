#include "Camera/CameraMgrDistance.hpp"

#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Cameras without a distance of their own give -1.
bool CameraMgr::hasDistance()
{
    s32 v;
    if (mCamera->getDistance() >= 0.0f) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool isGroundContact(u16* attribute, sead::Vector3f* normal, bool isSlopeAllowed)
{
    s32 floorCode;
    f32 y;
    u16 attribute2 = *attribute;
    switch (attribute2 & 0x1F) {
    case 0: case 1: case 2:
        return true;
    case 5: case 6:
        return false;
    case 7:
        floorCode = (u32)(attribute2 & 0x7E0) >> 5;
        if (floorCode != 0xC && floorCode != 0xB && floorCode != 6 && floorCode != 16) return false;
        break;
    case 3: case 4: default:
        break;
    }
    if (!isSlopeAllowed) {
        if (normal->y > 0.995f) return true;
    } else {
        if ((attribute2 & 0x1F) == 7) {
            s32 slopeFloorCode = (u32)(attribute2 & 0x7E0) >> 5;
            if (slopeFloorCode == 0xC || slopeFloorCode == 0xB || slopeFloorCode == 6) {
                if (normal->y > 0.995f) return true;
                return false;
            }
        }
        y = normal->y;
        if (!(y > 0.0f)) y = -y;
        if (y >= 0.01745f) return true;
    }
    return false;
}
