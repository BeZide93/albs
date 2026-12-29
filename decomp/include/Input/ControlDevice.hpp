#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ControlDevice; }

// Something that controllers get their input from.
// 0x4 bytes, as far as is known
class sead::ControlDevice
{
public:
    SEAD_RTTI_BASE(sead::ControlDevice);
};
