#include "Library/ApplicationIcon.hpp"

#include "Library/FsPathType.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomFsArchiveBase.hpp"
#include "Library/ServerArchive.hpp"
#include "Library/ServerFile.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Save/FileOutputStream.hpp"
#include "Types.hpp"

void func_003C7ED8()
{
    nn::err::throwFatalErr((s32)(s32)0xC88044AA, 0x3C7EE4);
}

void func_003C7EE8()
{

}

// How a file of the program itself is named: its section (2 has the code and the icon) and its name there.
struct IconPath {
    s32 mKind;     // 0
    char mName[8]; // 4
};

static void close(nn::fs::ServerArchive* archive)
{
    if ((archive->mArchive[0] | archive->mArchive[1]) != 0) {
        s32 session = archive->getSession();
        nn::fs::cmdCloseArchive(&session, 0, archive->mArchive[0], archive->mArchive[1]);
        archive->mArchive[0] = 0;
        archive->mArchive[1] = 0;
    }
}

s32 nn::cfg::readApplicationIcon(nn::cfg::ApplicationIcon* out)
{
    nn::fs::ServerArchive archive;
    archive.mSession = 0;

    nn::fs::Path emptyPath;
    emptyPath.mType = cFsPathType_Empty;
    emptyPath.mData = &emptyPath.mData;
    emptyPath.mSize = 1;
    s32 session = sFsSession;
    s32 handle[2];
    s32 result = nn::fs::cmdOpenArchive(&session, handle, 3, emptyPath.mType, emptyPath.mData, emptyPath.mSize);
    if (result < 0) return result;
    archive.mSession = sFsSession;
    archive.mArchive[0] = handle[0];
    archive.mArchive[1] = handle[1];

    IconPath iconPath = { 2, "icon" };
    nn::fs::Path path;
    path.mType = cFsPathType_Binary;
    path.mData = &iconPath;
    path.mSize = sizeof(iconPath);
    nn::fs::ServerFile* file;
    result = archive.openFile(&file, &path, 1);
    if (result < 0) return result;

    s32 readSize;
    result = file->read(&readSize, 0, 0, out, 0x36C0);
    file->destroy();
    close(&archive);
    return result < 0 ? result : 0;
}
