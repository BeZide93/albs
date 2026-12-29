#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;

// 0x650 bytes
class MassGrass : public MassGrassBase
{
public:
    MassGrass(ActorParam* param) : MassGrassBase(param) {}
    SEAD_RTTI_OVERRIDE(MassGrass, MassGrassBase);
    ~MassGrass(); // 00506748
    virtual s32 getAction(ActionInfo* info); // 0058BDA4 v4C
    virtual s32 startAction(ActionInfo* info); // 00505E00 v50
    virtual void onUnitBreak(s32 index); // 005066AC v6C
    void createUnits(); // 00506068

    ActorHeap mUnitHeap; // 64C
};
