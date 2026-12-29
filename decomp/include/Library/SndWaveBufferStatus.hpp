#pragma once

#include "Types.hpp"

enum SndWaveBufferStatus : u8
{
    cSndWaveBufferStatus_Free = 0,
    cSndWaveBufferStatus_Wait = 1,
    cSndWaveBufferStatus_Play = 2,
    cSndWaveBufferStatus_Done = 3,
    cSndWaveBufferStatus_Cancel = 4,
};
