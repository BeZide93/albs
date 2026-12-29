#pragma once

#include "Library/FaderTaskBase.hpp"

namespace sead { class SystemMgrTaskArg; }
namespace sead { class TaskClassId; }

// For a task that belongs to the system: it shrinks its heaps and takes only the primary one.
// 0x80 bytes, as far as is known
class sead::SystemMgrTaskArg : public sead::TaskCreateArg
{
public:
    SystemMgrTaskArg(sead::TaskClassId* classId); // 0049F920

};
