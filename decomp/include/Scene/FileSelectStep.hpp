#pragma once

#include "Types.hpp"

enum FileSelectStep : u8
{
    cFileSelectStep_Open = 0,
    cFileSelectStep_Select = 1,
    cFileSelectStep_Save = 2,
    cFileSelectStep_WaitSave = 3,
    cFileSelectStep_ChangeScene = 4,
    cFileSelectStep_Done = 5,
};
