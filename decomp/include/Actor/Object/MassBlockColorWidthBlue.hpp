#pragma once

#include "Actor/Object/MassBlockColorWidth.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x644 bytes
class MassBlockColorWidthBlue : public MassBlockColorWidth
{
public:
    SEAD_RTTI_OVERRIDE(MassBlockColorWidthBlue, MassBlockColorWidth);
    MassBlockColorWidthBlue(ActorParam* param); // 003ACBE0
    ~MassBlockColorWidthBlue(); // 003ACDAC

};
