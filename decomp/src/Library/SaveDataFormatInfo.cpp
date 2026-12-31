#include "Library/SaveDataFormatInfo.hpp"

#include "Library/FsPathType.hpp"
#include "Library/RomFsArchiveBase.hpp"
#include "Library/ServerArchive.hpp"
#include "Save/FileOutputStream.hpp"
#include "Types.hpp"

// What the save data was formatted with.
s32 nn::fs::getSaveDataFormatInfo(s32* outFileNumMax, s32* outDirectoryNumMax, bool* outIsDuplicateAll)
{
    s32 session = sFsSession;
    s32 totalSize;
    nn::fs::Path emptyPath;
    emptyPath.mType = cFsPathType_Empty;
    emptyPath.mData = &emptyPath.mData;
    emptyPath.mSize = 1;
    return nn::fs::cmdGetFormatInfo(&session, &totalSize, outDirectoryNumMax, outFileNumMax, outIsDuplicateAll, 4, emptyPath.mType, emptyPath.mData, emptyPath.mSize);
}
