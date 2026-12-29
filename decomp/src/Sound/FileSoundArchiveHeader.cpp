#include "Sound/FileSoundArchive.hpp"
#include "Types.hpp"

bool nw::snd::FileSoundArchive::loadHeader(void* buffer, u32 size)
{
    s32 readSize;
    s32 infoBlockOffset_ = mReader.getInfoBlockOffset();
    s32 infoBlockSize = mReader.getInfoBlockSize();
    if ((u32)infoBlockSize <= size) {
        if (mFile.seek(infoBlockOffset_, 0)) {
            readSize = 0;
            if (mFile.read(buffer, infoBlockSize, &readSize)) {
                if (readSize != infoBlockSize) return false;
                mReader.setInfoBlock(buffer);
                return true;
            }
        }
        mResult = mFile.mResult;
        return false;
    }
    return false;
}
