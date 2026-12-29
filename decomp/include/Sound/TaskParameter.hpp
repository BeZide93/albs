#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TaskParameter; }

// What a task can be handed when it is made; each kind of task knows its own child of this.
// 0x4 bytes, as far as is known
class sead::TaskParameter
{
public:
    SEAD_RTTI_BASE(sead::TaskParameter);
};
