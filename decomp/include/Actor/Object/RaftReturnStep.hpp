#pragma once

#include "Types.hpp"

enum RaftReturnStep : u8
{
    cRaftReturnStep_None = 0,
    cRaftReturnStep_Sink = 1,
    cRaftReturnStep_Rise = 2,
};
