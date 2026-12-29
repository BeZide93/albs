#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class GroupFileReader; } } }
namespace nw { namespace snd { namespace internal { class GroupItemInfoEx; } } }
namespace nw { namespace snd { namespace internal { class GroupItemLocationInfo; } } }
namespace nw { namespace snd { namespace internal { class InfoTable; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// Reads a CGRP file: several files of the sound archive in one.
// 0xc bytes, as far as is known
class nw::snd::internal::GroupFileReader
{
public:
    GroupFileReader(nw::ut::BinaryFileHeader* file); // 00410840
    bool readItemLocationInfo(nw::snd::internal::GroupItemLocationInfo* info, u32 index); // 0056AA80
    u32 getItemExCount(); // 0056AA30
    bool readItemInfoEx(nw::snd::internal::GroupItemInfoEx* info, u32 index); // 0056AA40
    static void* getInfoBlock(nw::ut::BinaryFileHeader* file); // 0056F2D0
    static void* getFileBlock(nw::ut::BinaryFileHeader* file); // 0056F268
    static void* getInfoExBlock(nw::ut::BinaryFileHeader* file); // 0056F33C

    nw::snd::internal::InfoTable* mItemTable; // 0
    u8* mFileData; // 4
    nw::snd::internal::InfoTable* mItemExTable; // 8
};
