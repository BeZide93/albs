#pragma once

#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x458 bytes
class MojWallBreakHouseDark : public WallBreakBase
{
public:
    MojWallBreakHouseDark(ActorParam* param, u8 sizeType, bool isSwordShapeInFront, const sead::Vector3f& offset, bool hasCollisionModel, bool isTilted) : WallBreakBase(param, sizeType, isSwordShapeInFront, offset, hasCollisionModel, isTilted) {}
    SEAD_RTTI_OVERRIDE(MojWallBreakHouseDark, WallBreakBase);
    ~MojWallBreakHouseDark(); // 0039BF44

};
