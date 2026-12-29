#pragma once

#include "Library/RomFsArchiveBase.hpp"
#include "Types.hpp"

namespace nn { namespace fs { class RomFsArchive; } }
namespace nn { namespace fs { class ServerFile; } }

// The files inside a RomFS image, found by the hash tables at its start.
// 0x130 bytes, as far as is known
class nn::fs::RomFsArchive : public nn::fs::RomFsArchiveBase
{
public:
    RomFsArchive(); // 0010F708
    virtual void destroy(); // 003C946C v30
    virtual s32 createStorage(nn::fs::ServerFile** out, s32 file); // 003C9420 v3C
    s32 initialize(nn::fs::ServerFile* storage, s32 maxFiles, s32 maxDirectories, s32 workBuffer, s32 workBufferSize, bool isCacheUsed); // 0010F240
    static nn::fs::RomFsArchive* allocate(); // 0010F620

};
