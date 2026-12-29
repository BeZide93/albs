#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class FileDevice; }
namespace sead { class FileHandle; }

// Nintendo's sead::FileHandle: an open file.
// 0x3c bytes, as far as is known
class sead::FileHandle : public sead::IDisposer
{
public:
    ~FileHandle(); // 0048A218
    u32 read(u8* buffer, u32 size); // 0048A1AC
    bool tryRead(u32* outReadSize, u8* buffer, u32 size); // 0048A1EC
    u32 getFileSize(); // 0048A16C

    sead::FileDevice* mDevice; // 10
    sead::FileDevice* mOriginalDevice; // 14
    u8 mStreamBuffer[28]; // 18
    u8 mOpenFlag; // 34
    u8 unk35[0x3];
    u32 mDivSize; // 38
};
