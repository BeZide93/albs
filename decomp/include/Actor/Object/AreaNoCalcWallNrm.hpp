#pragma once

#include "Actor/Object/AreaDisableWallIn.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AreaNoCalcWallNrm;
class AreaWall;
class AreaWallList;
class KclShape;

// The walls near an area, collected once so that a WallTracer doesn't have to look for them.
// 0xc bytes, as far as is known
class AreaWallList
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    AreaWall* mWalls; // 8
};

// 0x70 bytes, as far as is known
class AreaWall
{
public:
    CollisionTriangle mTriangle; // 0
    s32 mOwnerId; // 68
    s32 mLayer; // 6C
};

// While the player is in it, the painting takes its walls from a list made at the start (ARG 0 = 1) and doesn't look again for the normals of the walls beside it.
// 0x438 bytes
class AreaNoCalcWallNrm : public AreaDisableWallIn
{
public:
    AreaNoCalcWallNrm();
    SEAD_RTTI_OVERRIDE(AreaNoCalcWallNrm, AreaDisableWallIn);
    ~AreaNoCalcWallNrm(); // 003280C0
    virtual void init(); // 00327BC0 v14
    virtual void onPlayerInside(); // 00327C3C v4C
    void collectWalls(); // 00327C50
    void addWall(KclShape* shape, s32 a2, s32 a3); // 00327D4C

    AreaWallList* mWallList; // 424
    sead::Vector3f mCenter; // 428
    f32 mRadius; // 434
};
