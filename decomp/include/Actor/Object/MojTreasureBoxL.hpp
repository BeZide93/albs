#pragma once

#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x53c bytes
class MojTreasureBoxL : public MojTreasureBoxBase
{
public:
    MojTreasureBoxL();
    SEAD_RTTI_OVERRIDE(MojTreasureBoxL, MojTreasureBoxBase);
    ~MojTreasureBoxL(); // 002CA900

};
