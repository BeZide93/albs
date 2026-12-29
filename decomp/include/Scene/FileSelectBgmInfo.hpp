#pragma once

#include "Types.hpp"

// The music of the file selection: the one that plays at first and the one that takes its place after ten minutes.
// 0xc bytes, as far as is known
class FileSelectBgmInfo
{
public:
    u8 unk0[0x4];
    const char* mTitleName; // 4
    const char* mSelectName; // 8
};
