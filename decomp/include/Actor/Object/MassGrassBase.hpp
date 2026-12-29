#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassGrassBreakKind.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class MassBlock;
class MassGrassUnit;

// Tufts of grass or lawn that sway when they are touched and can be cut, burned, frozen or lifted.
// 0x64c bytes
class MassGrassBase : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassGrassBase, MassBase);
    MassGrassBase(ActorParam* param); // 002375D4
    ~MassGrassBase(); // 00237704
    virtual void calc(); // 00235ED4 v1C
    virtual void onUnitBreak(s32 index); // 00235674 v6C
    void dropContents(s32 index); // 002356D4
    void spawnEnemyOrItem(MassBlock* block, bool hidesNoEnemy); // 002357B8
    s32 breakUnit(s32 index, MassGrassBreakKind kind); // 00237288
    void initUnitShape(s32 index, sead::Vector3f* position, CollisionShape* shape); // 002353B8
    void initUnitModel(s32 index); // 0023542C

    f32 unk61C; // 61C
    f32 mShapeOffsetY; // 620
    s32 mCheckPhase; // 624
    s32 mCheckPhaseMax; // 628
    f32 unk62C; // 62C
    sead::Buffer<MassGrassUnit> mUnits; // 630
    sead::Random mRandom; // 638
    bool mCanTwist; // 648
    bool mIsLawn; // 649
    u8 mSpawnedEnemyNum; // 64A
    u8 mBurnColorKind; // 64B
};

inline MassGrassBase::~MassGrassBase()
{

}
