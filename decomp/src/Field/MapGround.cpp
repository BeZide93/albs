#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/MapRooms.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

f32 MapMgr::getGroundHeight(sead::Vector3f* start, sead::Vector3f* end, s32 layerMask)
{
    return mRooms->getGroundHeight(start, end, layerMask);
}

// The highest ground that a line meets, or the lowest number there is without one.
f32 MapRooms::getGroundHeight(sead::Vector3f* start, sead::Vector3f* end, s32 layerMask)
{
    s32 query[11];
    f32 y;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x1C) = (s32)end;
    mHighestGround.y = -3.40282347e38f;
    s32 isHit = sCollisionMgr->checkLine((SweepQuery*)query, layerMask);
    if (isHit != 0) y = mHighestGround.y;
    if (isHit == 0) y = -3.40282347e38f;
    return y;
}

f32 MapMgr::getGroundHeightAt(sead::Vector3f* position, s32 layerMask)
{
    return mRooms->getGroundHeightAt(position, layerMask);
}

// The highest ground between 1 above and 20 below a position, or the lowest number there is without one.
f32 MapRooms::getGroundHeightAt(sead::Vector3f* position, s32 layerMask)
{
    s32 query[11];
    sead::Vector3f start;
    s32 end[5];
    f32 y2;
    start = *position;
    s32 x = bits(position->x);
    s32 y = bits(position->y);
    field<s32>(end, 0x8) = bits(position->z);
    field<s32>(end, 0x0) = x;
    field<s32>(end, 0x4) = y;
    start.y += 1.0f;
    field<f32>(end, 0x4) = flt(y) - 20.0f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    mHighestGround.y = -3.40282347e38f;
    s32 isHit = sCollisionMgr->checkLine((SweepQuery*)query, layerMask);
    if (isHit != 0) y2 = mHighestGround.y;
    if (isHit == 0) y2 = -3.40282347e38f;
    return y2;
}
