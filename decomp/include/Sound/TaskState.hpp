#pragma once

#include "Types.hpp"

enum TaskState : u8
{
    cTaskState_Free = 0,
    cTaskState_Appended = 1,
    cTaskState_Done = 3,
    cTaskState_Canceled = 4,
};
