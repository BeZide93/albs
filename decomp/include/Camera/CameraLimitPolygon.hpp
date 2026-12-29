#pragma once

#include "Camera/CameraLimitArea.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraLimitPolygon;
class CameraLimitWall;
class MapRoom;
struct S_003A16F0;
struct S_003A16F0_;
struct S_C_006E820C_18;
struct S_C_006E820C_18_0;

// 0x34 bytes, as far as is known
struct S_C_006E820C_18
{
    S_C_006E820C_18_0* unk0; // 0
    sead::Matrix34f unk4; // 4
};

// 0xc bytes, as far as is known
struct S_003A16F0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003A16F0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x58 bytes, as far as is known
struct S_C_006E820C_18_0
{
    u8 unk0[0x18];
    sead::Vector3f unk18; // 18
    u8 unk24[0x30];
    f32 unk54; // 54
};

// Keeps the camera inside the closed rails of a room, or outside of them.
// 0x2c bytes
class CameraLimitPolygon : public CameraLimitArea
{
public:
    SEAD_RTTI_OVERRIDE(CameraLimitPolygon, CameraLimitArea);
    CameraLimitPolygon(MapRoom* room, sead::PtrArrayImpl* rails); // 003A1FB0
    virtual void start(); // 003A16D0 v08
    virtual void limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition); // 003A11D0 v0C
    virtual void limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition); // 003A16F0 v10

    s32 mType; // 4
    s32 mAreaId; // 8
    MapRoom* mRoom; // C
    s32 mWallNum; // 10
    s32 mWallNumMax; // 14
    CameraLimitWall* mWalls; // 18
    sead::Vector3f mPrevCameraPosition; // 1C
    bool mIsFirst; // 28
    bool mKeepsCameraOut; // 29
    u8 unk2A[0x2];
};
