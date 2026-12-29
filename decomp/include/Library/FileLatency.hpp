#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class ArchiveEntry; } }

// An archive that is in use, and the name that paths call it by.
// 0x10 bytes, as far as is known
class nn::fs::ArchiveEntry
{
public:
    ArchiveEntry(); // 003C8E3C

    s32 mName[2]; // 0
    void* mArchive; // 8
    bool unkC; // C
    bool unkD; // D
    u8 unkE[0x2];
};

namespace nn { namespace fs { void emulateLatency(bool isRead); } } // 003C8DAC
