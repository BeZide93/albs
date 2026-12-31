#include "Sound/GroupFileItem.hpp"

#include "Raw.hpp"
#include "Sound/GroupFileReader.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

bool nw::snd::internal::GroupFileReader::readItemLocationInfo(nw::snd::internal::GroupItemLocationInfo* info, u32 index)
{
    nw::snd::internal::InfoTable* itemTable = mItemTable;
    if (itemTable && itemTable->mCount > index) {
        u32 itemOffset = itemTable[index * 2 + 2].mCount;
        if ((s32)(s32)((u8*)itemTable + itemOffset) != 0) {
            info->mFileId = field<s32>(itemTable, itemOffset);
            s32 dataOffset = field<s32>(itemTable, itemOffset + 0x8);
            info->mAddress = dataOffset == -1 ? NULL : &mFileData[dataOffset];
            return true;
        }
    }
    return false;
}
