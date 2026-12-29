#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FileLoadArg; }
namespace sead { class Heap; }

// 0x28 bytes, as far as is known
class sead::FileLoadArg
{
public:
    sead::SafeString mPath; // 0
    u8* mBuffer; // 8
    u32 mBufferSize; // C
    sead::Heap* mHeap; // 10
    s32 mAlignment; // 14
    u32 mDivSize; // 18
    u32 mReadSize; // 1C
    u32 mRoundupSize; // 20
    bool mNeedUnload; // 24
    u8 unk25[0x3];
};
