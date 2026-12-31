#pragma once

#include "Types.hpp"

enum EnvStatus : u8
{
    cEnvStatus_Attack = 0,
    cEnvStatus_Hold = 1,
    cEnvStatus_Decay = 2,
    cEnvStatus_Sustain = 3,
    cEnvStatus_Release = 4,
};
