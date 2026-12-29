#pragma once

#include "Types.hpp"

// A word of the cutscene scripts and the function of DemoMgr that reads the rest of its line.
// 0xc bytes, as far as is known
class DemoCommandReader
{
public:
    const char* mWord; // 0
    s32 mFunction[2]; // 4
};
