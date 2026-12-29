#pragma once

#include "Actor/Object/MassBlockColorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x648 bytes
class MassBlockColorBlue : public MassBlockColorBase
{
public:
    SEAD_RTTI_OVERRIDE(MassBlockColorBlue, MassBlockColorBase);
    MassBlockColorBlue(ActorParam* param); // 0035A0AC
    ~MassBlockColorBlue(); // 0035A284

};
