#pragma once

#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x458 bytes
class MojWallBreakBigL : public WallBreakBase
{
public:
    MojWallBreakBigL(ActorParam* param, u8 sizeType, bool isSwordShapeInFront, const sead::Vector3f& offset, bool hasCollisionModel, bool isTilted) : WallBreakBase(param, sizeType, isSwordShapeInFront, offset, hasCollisionModel, isTilted) {}
    SEAD_RTTI_OVERRIDE(MojWallBreakBigL, WallBreakBase);
    ~MojWallBreakBigL(); // 0030A08C

};
