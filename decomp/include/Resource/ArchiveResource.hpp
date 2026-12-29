#pragma once

#include "Heap/DisposerBase.hpp"
#include "Resource/ArchiveFileDevice.hpp"
#include "Resource/SharcArchiveRes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A compressed archive that was unpacked, with a file device for what is inside.
// 0x138 bytes
class ArchiveResource : public DisposerBase, public sead::SharcArchiveRes
{
public:
    ArchiveResource(); // 0025C060
    ~ArchiveResource(); // 0025C204
    SEAD_RTTI_OVERRIDE(ArchiveResource, sead::SharcArchiveRes);

    sead::FixedSafeString<128> mName; // 54
    u8 mLevel; // E0
    u8 mKind; // E1
    u8 unkE2[0x2];
    sead::ArchiveFileDevice mFileDevice; // E4
};
