#pragma once

#include "Types.hpp"

enum TagItemEventState : u8
{
    cTagItemEventState_Wait = 0,
    cTagItemEventState_Delay = 1,
    cTagItemEventState_Talk = 2,
};
