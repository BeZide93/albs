#pragma once

#include "Camera/CameraLimitArea.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraLimitRail;
class CameraLimitRailSegment;
class MapRoom;
class RailPoint;
struct S_0037DCFC_94;
struct S_0037DE88;
struct S_0037DE88_;
struct S_0037DE88__;
struct S_0043781C;
struct S_0043781C_0;
struct S_0049EEDC__;
struct S_C_006E5F34_10;
struct S_C_006E5F34_18;
struct S_C_006E5F34_38;
struct S_C_006E5F34_40;
class Segment2f;
namespace sead { class TreeNode; }

// 0x4 bytes, as far as is known
struct S_C_006E5F34_18
{
    sead::TreeNode* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E5F34_10
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0037DE88__
{
    s32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0037DE88_
{
    f32 unk0; // 0
    u8 unk4[0x4];
    S_C_006E5F34_18* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0037DE88
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0043781C
{
    S_0043781C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0043781C_0
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
class Segment2f
{
public:
    sead::Vector2f mStart; // 0
    sead::Vector2f mEnd; // 8
};

// 0x8 bytes, as far as is known
struct S_0049EEDC__
{
    f32 unk0; // 0
    sead::Vector2f* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0037DCFC_94
{
    RailPoint* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E5F34_40
{
    sead::TreeNode* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E5F34_38
{
    u8 unk0[0x4];
};

// Keeps the camera near the rails of a room. The first number of each rail point says how far away from it the camera may be.
// 0x44 bytes
class CameraLimitRail : public CameraLimitArea
{
public:
    SEAD_RTTI_OVERRIDE(CameraLimitRail, CameraLimitArea);
    CameraLimitRail(MapRoom* room, sead::PtrArrayImpl* rails); // 0037E190
    virtual void start(); // 0037E16C v08
    virtual void limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition); // 0037DE88 v0C
    virtual void limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition) { limitCamera(offset, cameraPosition, playerPosition); } // v10
    void addSegment(RailPoint* start, RailPoint* end); // 0037DCFC

    s32 mType; // 4
    s32 mAreaId; // 8
    MapRoom* mRoom; // C
    sead::PtrArrayImpl mSegments; // 10
    CameraLimitRailSegment* mSegment; // 1C
    f32 mSegmentRate; // 20
    f32 unk24; // 24
    sead::Vector3f mCameraPosition; // 28
    f32 unk34; // 34
    sead::PtrArrayImpl mRootSegments; // 38
};

void countNextPoints(s32* count, RailPoint* point); // 0043781C
f32 calcSegmentDistanceSq(sead::Vector2f* point, Segment2f* segment, f32* outRate); // 0049EEDC
