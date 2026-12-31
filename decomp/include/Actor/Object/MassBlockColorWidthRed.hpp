#pragma once

#include "Actor/Object/MassBlockColorWidth.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x644 bytes
class MassBlockColorWidthRed : public MassBlockColorWidth
{
public:
    SEAD_RTTI_OVERRIDE(MassBlockColorWidthRed, MassBlockColorWidth);
    MassBlockColorWidthRed(ActorParam* param); // 003A445C
    ~MassBlockColorWidthRed(); // 003A4628

};
