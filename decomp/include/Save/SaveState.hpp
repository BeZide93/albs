#pragma once

#include "Types.hpp"

enum SaveState
{
    cSaveState_None = 0,
    cSaveState_Idle = 1,
    cSaveState_Format = 2,
    cSaveState_Mount = 3,
    cSaveState_Load = 4,
    cSaveState_Loading = 5,
    cSaveState_Loaded = 6,
    cSaveState_Save = 7,
    cSaveState_SaveCommon = 8,
    cSaveState_Saving = 9,
    cSaveState_Saved = 10,
};
