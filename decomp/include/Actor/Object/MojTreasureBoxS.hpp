#pragma once

#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x53c bytes
class MojTreasureBoxS : public MojTreasureBoxBase
{
public:
    MojTreasureBoxS();
    SEAD_RTTI_OVERRIDE(MojTreasureBoxS, MojTreasureBoxBase);
    ~MojTreasureBoxS(); // 002CA928

};
