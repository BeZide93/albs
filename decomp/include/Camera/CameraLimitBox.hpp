#pragma once

#include "Camera/CameraLimitArea.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraLimitBox;
class MapRoom;
struct S_C_006E5F14_C;

// 0x3d0 bytes, as far as is known
struct S_C_006E5F14_C
{
    u8 unk0[0x3c4];
    sead::Vector3f unk3C4; // 3C4
};

// Keeps the camera inside a box.
// 0x28 bytes, as far as is known
class CameraLimitBox : public CameraLimitArea
{
public:
    SEAD_RTTI_OVERRIDE(CameraLimitBox, CameraLimitArea);
    virtual void start(); // 0029FAA4 v08
    virtual void limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition); // 0037DC1C v0C
    virtual void limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition); // 0029FAA8 v10

    u8 unk4[0x4];
    s32 mAreaId; // 8
    MapRoom* mRoom; // C
    sead::Vector3f mMin; // 10
    sead::Vector3f mMax; // 1C
};
