#include "Actor/Object/KokkoParts.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Types.hpp"

void SaveData::resetFile(s32 file)
{
    ShadowLinkList* shadowLinks;
    s32 newFileId;
    SaveFile* saveFile = &mFiles[file];
    u16 fileId = saveFile->mShadowLinkProgress.mFileId;
    if (file != 0) {
        if (mFiles[0].mShadowLinkProgress.mFileId == fileId) goto L1F;
        if (file == 1) goto L18;
    }
    if (mFiles[1].mShadowLinkProgress.mFileId == fileId) goto L1F;
    if (file == 2) goto L1B;
L18:;
    if (mFiles[2].mShadowLinkProgress.mFileId == fileId) goto L1F;
L1B:;
    shadowLinks = sFileSelectShadowLinks;
    if (shadowLinks) ((FileSelectShadowLinkList*)shadowLinks)->deletePacket(fileId);
L1F:;
    for (;;) {
        newFileId = (u16)sGlobalRandom->getU32();
        if (newFileId != 0xDEAD) {
            if (file != 0) {
                if (mFiles[0].mShadowLinkProgress.mFileId == newFileId) continue;
                if (file == 1) goto L32;
            }
            if (mFiles[1].mShadowLinkProgress.mFileId == newFileId) continue;
            if (file == 2) break;
        L32:;
            if (mFiles[2].mShadowLinkProgress.mFileId != newFileId) break;
        }
    }
    saveFile->reset(newFileId);
    saveFile->mShadowLinkList.reset();
    __aeabi_memclr((u8*)saveFile + 0x1400, 0x200);
    saveFile->mLastBlockChecksum = calcCrc32((u8*)saveFile + 0x1400, 0x1FC);
    saveFile->mIsInactive = true;
    mFileFlags[file].mBits |= 8;
}
