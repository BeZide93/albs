#include "Sound/GroupFileReader.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

nw::snd::internal::GroupFileReader::GroupFileReader(nw::ut::BinaryFileHeader* file)
{
    mItemTable = NULL;
    mFileData = NULL;
    mItemExTable = NULL;
    if ((s32)file->mSignature == 0x50524743 && (u32)(file->mVersion + (s32)(s32)0xFF000000) <= 0x10000) {
        void* p = nw::snd::internal::GroupFileReader::getInfoBlock(file);
        void* p2 = nw::snd::internal::GroupFileReader::getFileBlock(file);
        void* infoExBlock = nw::snd::internal::GroupFileReader::getInfoExBlock(file);
        if (p && p2) {
            mItemTable = (nw::snd::internal::InfoTable*)((u8*)p + 0x8);
            mFileData = (u8*)((u8*)p2 + 0x8);
            if (infoExBlock) mItemExTable = (nw::snd::internal::InfoTable*)((u8*)infoExBlock + 0x8);
        }
    }
}
