#pragma once

#include "Actor/AreaLoad.hpp"
#include "Types.hpp"

// The flags of the save file that a place behind the file selection is shown with.
// 0x34 bytes, as far as is known
class FileSelectBackgroundFlags
{
public:
    StageLocation mLocation; // 0
    u16 mProgressFlags[5]; // C
    u16 mEventFlags[5]; // 16
    s32 mMapFlags[5]; // 20
};
