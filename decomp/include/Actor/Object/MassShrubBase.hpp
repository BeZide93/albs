#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class MassShrubUnit;

// Shrubs whose top flies off when the sword cuts them. They burn and freeze as well.
// 0x634 bytes, as far as is known
class MassShrubBase : public MassBase
{
public:
    MassShrubBase();
    SEAD_RTTI_OVERRIDE(MassShrubBase, MassBase);
    ~MassShrubBase(); // 00239D68
    virtual void calc(); // 002395CC v1C
    void createUnits(); // 0023830C
    void createTopModels(); // 00238858

    sead::PtrArray<ActorModel> mTopModels; // 61C
    f32 mShapeOffsetY; // 628
    sead::Buffer<MassShrubUnit> mUnits; // 62C
};

inline MassShrubBase::~MassShrubBase()
{

}
