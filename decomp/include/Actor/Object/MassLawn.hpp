#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x650 bytes
class MassLawn : public MassGrassBase
{
public:
    MassLawn();
    SEAD_RTTI_OVERRIDE(MassLawn, MassGrassBase);
    ~MassLawn(); // 004D463C
    virtual void onUnitBreak(s32 index); // 00235678 v6C
    void createUnits(); // 004D44F4

    ActorHeap mUnitHeap; // 64C
};
