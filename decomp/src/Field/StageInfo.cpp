#include "Field/StageInfo.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

StageInfo::StageInfo()
    : mName((const char*)data_006C57E0), unk14((const char*)data_006C57E0)
{
    mSoundKind = cStageSoundKind_None;
    new ((u8*)this + 0xC) sead::SafeString((const char*)data_006C57E0);
    mFlags = 0;
}
