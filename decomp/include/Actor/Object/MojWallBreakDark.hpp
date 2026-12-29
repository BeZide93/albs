#pragma once

#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x458 bytes
class MojWallBreakDark : public WallBreakBase
{
public:
    MojWallBreakDark(ActorParam* param, u8 sizeType, bool isSwordShapeInFront, const sead::Vector3f& offset, bool hasCollisionModel, bool isTilted) : WallBreakBase(param, sizeType, isSwordShapeInFront, offset, hasCollisionModel, isTilted) {}
    SEAD_RTTI_OVERRIDE(MojWallBreakDark, WallBreakBase);
    ~MojWallBreakDark(); // 0030A098

};
