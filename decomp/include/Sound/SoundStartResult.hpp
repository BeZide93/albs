#pragma once

#include "Types.hpp"

enum SoundStartResult : u8
{
    cSoundStartResult_Success = 0,
    cSoundStartResult_LowPriority = 1,
    cSoundStartResult_InvalidSoundId = 3,
    cSoundStartResult_NoSequenceData = 5,
    cSoundStartResult_NoWaveSoundData = 7,
    cSoundStartResult_NoWaveData = 8,
    cSoundStartResult_ArchiveNotAvailable = 11,
    cSoundStartResult_NoFreeInstance = 13,
    cSoundStartResult_InvalidActorPlayerId = 14,
    cSoundStartResult_InvalidSequenceLabel = 15,
    cSoundStartResult_ActorNotAvailable = 16,
};
