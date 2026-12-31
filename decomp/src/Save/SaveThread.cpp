#include "Save/FileOutputStream.hpp"

#include "Actor/Object/KokkoParts.hpp"
#include "Cutscene/DemoMgrRead3.hpp"
#include "Heap/Heap.hpp"
#include "Library/Crc32.hpp"
#include "Library/FileBase.hpp"
#include "Library/FileIo.hpp"
#include "Library/FileLatency.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServerArchive.hpp"
#include "Library/ThreadParam.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/UnitHeap.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkListSaveData.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveRequest.hpp"
#include "Save/SaveState.hpp"
#include "Save/SaveThread.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/BackgroundThread.hpp"
#include "System/BitFlag32.hpp"
#include "System/Byaml.hpp"
#include "System/GameCoinData.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern u8 data_006D697C[];
extern s32 data_006EF9C0;
extern s32 data_006EF9CC;
extern const char* sSaveCommonFileName;

void FileSelectShadowLinkList::removeBox()
{
    mCrossMgr->removeBox();
}

void SaveThread::execute()
{
    ShadowLinkList* sFileSelectShadowLinks2;
    switch (mRequest) {
    case cSaveRequest_Format:
        if ((nn::fs::formatSaveData(4, 1, true) & (s32)0x80000000) >= 0) mRequest = cSaveRequest_Mount;
        sFileSelectShadowLinks2 = sFileSelectShadowLinks;
        if (sFileSelectShadowLinks2) {
            ((FileSelectShadowLinkList*)sFileSelectShadowLinks2)->removeBox();
            return;
        }
        break;
    case cSaveRequest_Mount:
        mount();
        return;
    case cSaveRequest_Load:
        load();
        return;
    case cSaveRequest_Create:
        createFiles();
        return;
    case cSaveRequest_Save:
        save();
        return;
    case cSaveRequest_SaveCommon:
        saveCommon();
        return;
    case cSaveRequest_None: default:
        break;
    }
}

void SaveThread::saveCommon()
{
    s32 writtenSize;
    nn::fs::FileOutputStream stream;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    sead::FixedSafeString<48> path;
    path.format("%s/%s", sSaveArchiveName, sSaveCommonFileName);
    stream.mFileBase.mFile = 0;
    stream.mFileBase.mPosition[0] = 0;
    stream.mFileBase.mPosition[1] = 0;
    stream.mFileBase.mSize[0] = 0;
    stream.mFileBase.mSize[1] = 0;
    s32 vtable = data_006EF9C0;
    stream.unk0 = vtable;
    field<s32>(&stream, field<s32>(vtable, -0x30)) = data_006EF9CC;
    if ((stream.tryInitialize(path.cstr(), false) & (s32)0x80000000) >= 0) {
        sSaveMgr2->mSaveData.mCommonChecksum = calcCrc32(&sSaveMgr2->mSaveData.mVersion, 0x1FC);
        writtenSize = 0;
        stream.mFileBase.tryWrite(&writtenSize, &sSaveMgr2->mSaveData.mVersion, 0x200, true);
    }
    commit(false);
    if ((stream.mFileBase.mFile & ~1) != 0) {
        if ((stream.mFileBase.mFile & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(stream.mFileBase.mFile & ~1));
        stream.mFileBase.mFile = 0;
    }
}

bool SaveThread::requestSaveCommon()
{
    s32 v;
    if (mRequest != cSaveRequest_None) {
        v = 0;
    } else {
        mRequest = cSaveRequest_SaveCommon;
        if (mIsAsleep) {
            wakeUp();
            sSleepMgr->addBusyThread(this);
        }
        v = 1;
    }
    return v;
}

// Formats the save data when it has never been formatted or is broken; what is not allowed is a fatal error.
s32 SaveThread::mount()
{
    s32 formatResult;
    s32 errorAddress;
    s32 result = nn::fs::mountSaveData(sSaveArchiveName);
    s32 lastResult = result;
    if ((result & (s32)0x80000000) < 0) {
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if (module == 0x11) {
            s32 description = result & 0x3FF;
            if (description >= 0x154 && description < 0x168) goto L13;
        }
        if (module == 0x11) {
            s32 description2 = result & 0x3FF;
            if (description2 >= 0x168 && description2 <= 0x185) goto L13;
        }
        if (module == 0x11) {
            s32 description3 = result & 0x3FF;
            if (description3 >= 0x186 && description3 < 0x190) goto L13;
        }
        if (module == 0x11) {
            s32 description4 = result & 0x3FF;
            if (description4 >= 0xE6 && description4 < 0x154) {
                errorAddress = 0x25C598;
                if ((s32)((u32)result >> 0x1F) == 0) goto L40;
                goto L38;
            }
        }
        errorAddress = 0x25C5B8;
        if ((s32)((u32)result >> 0x1F) == 0) goto L40;
    L38:;
        nn::err::throwFatalErr(result, errorAddress);
        goto L40;
    L13:;
        formatResult = nn::fs::formatSaveData(4, 1, true);
        lastResult = formatResult;
        if ((formatResult & (s32)0x80000000) >= 0) {
            result = nn::fs::mountSaveData(sSaveArchiveName) & (s32)0x80000000;
            if (result < 0) return result;
            goto L4B;
        }
    L40:;
        result = lastResult;
        if ((s32)((u32)lastResult >> 0x1F) == 0) return result;
        return nn::err::throwFatalErr(result, 0x25C5C8);
    }
L4B:;
    mRequest = cSaveRequest_Load;
    return result;
}

// Writes only the parts of the file that changed: 1 the player's save, 2 the Shadow Link list, 4 the last block, 8 everything.
void SaveThread::save()
{
    s32 writtenSize4;
    s32 writtenSize3;
    s32 writtenSize2;
    s32 writtenSize;
    nn::fs::FileOutputStream stream;
    s32 commonWrittenSize;
    s32 listWrittenSize;
    s32 v4;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    s32 fileNum = sSaveMgr2->mFileNum;
    SaveFile* file = sSaveMgr2->mFile;
    u32 bits = sSaveMgr2->mSaveData.mFileFlags[fileNum].mBits;
    sead::FixedSafeString<48> path;
    path.format("%s/Save_%d.bin", sSaveArchiveName, fileNum);
    if ((s32)(bits & 7) != 0) {
        stream.mFileBase.mFile = 0;
        stream.mFileBase.mPosition[0] = 0;
        stream.mFileBase.mPosition[1] = 0;
        stream.mFileBase.mSize[0] = 0;
        stream.mFileBase.mSize[1] = 0;
        s32 vtable = data_006EF9C0;
        stream.unk0 = vtable;
        field<s32>(&stream, field<s32>(vtable, -0x30)) = data_006EF9CC;
        s32 openError = stream.tryInitialize(path.cstr(), false) & (s32)0x80000000;
        if (openError < 0) {
            createFile(path, &sSaveMgr2->mSaveData.mFiles[fileNum]);
            stream.tryInitialize(path.cstr(), false);
        }
        s32 missingFlags = 7 & ~bits;
        if (missingFlags == 0) {
            writtenSize = 0;
            stream.mFileBase.tryWrite(&writtenSize, file, 0x1604, true);
        } else if ((s32)(3 & ~bits) == 0) {
            writtenSize2 = 0;
            stream.mFileBase.tryWrite(&writtenSize2, file, 0x1400, true);
        } else {
            if ((s32)(bits & 1) != 0) {
                writtenSize3 = 0;
                stream.mFileBase.trySetPosition(v4, 0, 0, 0);
                stream.mFileBase.tryWrite(&writtenSize3, file, 0xE00, false);
            }
            if ((s32)(bits & 2) != 0) {
                listWrittenSize = 0;
                stream.mFileBase.trySetPosition(v4, 0xE00, 0, 0);
                stream.mFileBase.tryWrite(&listWrittenSize, &file->mShadowLinkList, 0x600, false);
            }
            if ((s32)(bits & 4) != 0) {
                writtenSize4 = 0;
                stream.mFileBase.trySetPosition(v4, 0x1400, 0, 0);
                stream.mFileBase.tryWrite(&writtenSize4, (u8*)file + 0x1400, 0x200, false);
            }
            stream.mFileBase.tryFlush();
        }
        if ((stream.mFileBase.mFile & ~1) != 0) {
            if ((stream.mFileBase.mFile & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(stream.mFileBase.mFile & ~1));
            stream.mFileBase.mFile = 0;
        }
        path.format("%s/%s", sSaveArchiveName, sSaveCommonFileName);
        stream.tryInitialize(path.cstr(), false);
        if (!sSaveMgr2->mKeepsLastFile) sSaveMgr2->mSaveData.mLastFile = fileNum;
        sSaveMgr2->mSaveData.mCommonChecksum = calcCrc32(&sSaveMgr2->mSaveData.mVersion, 0x1FC);
        commonWrittenSize = 0;
        stream.mFileBase.tryWrite(&commonWrittenSize, &sSaveMgr2->mSaveData.mVersion, 0x200, true);
        if ((stream.mFileBase.mFile & ~1) != 0) {
            if ((stream.mFileBase.mFile & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(stream.mFileBase.mFile & ~1));
            stream.mFileBase.mFile = 0;
        }
    }
    commit(false);
}

void SaveThread::commit(bool isLoad)
{
    SaveMgr* sSaveMgr2 = sSaveMgr;
    s32 result = nn::fs::commitSaveData(sSaveArchiveName);
    if ((result & (s32)0x80000000) >= 0) {
        mRequest = cSaveRequest_None;
    } else if (((s32)((u32)(result & 0x3FC00) >> 0xA) != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) && (s32)((u32)result >> 0x1F) != 0) {
        nn::err::throwFatalErr(result, 0x25C990);
    }
    sSaveMgr2->mState = (SaveState)(isLoad ? 6 : 0xA);
    sSleepMgr->removeBusyThread(this);
    mIsSleepRequested = true;
}

// A file with a wrong size or checksum has all three created again; a broken Shadow Link list is only cleared.
namespace {

void widen(char16* out, const char* text)
{
    s32 state[2] = {0, 0};
    mbsinit(state);
    for (;;) {
        u32 length = mbrlen(text, 0x105, state);
        if (length == 0 || mbrtowc(out, text, length, state) == 0) break;
        out++;
        text += length;
    }
    *out = 0;
}

struct InputStream : public nn::fs::FileInputStream {
    InputStream()
    {
        mFileBase.mFile = 0;
        clearPosition();
    }

    ~InputStream() { close(); }

    void clearPosition()
    {
        mFileBase.mPosition[0] = 0;
        mFileBase.mPosition[1] = 0;
        mFileBase.mSize[0] = 0;
        mFileBase.mSize[1] = 0;
    }

    bool open(const sead::SafeString& path)
    {
        char16 widePath[262];
        widen(widePath, path.cstr());
        clearPosition();
        return mFileBase.tryOpen(widePath, 1) >= 0;
    }

    void close()
    {
        if ((mFileBase.mFile & ~1) == 0) return;
        if ((mFileBase.mFile & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(mFileBase.mFile & ~1));
        mFileBase.mFile = 0;
    }
};

// Whether it was right.
bool updateChecksum(s32* checksum, const void* data, s32 size)
{
    s32 saved = *checksum;
    *checksum = calcCrc32((void*)data, size);
    return *checksum == saved;
}

} // namespace

void SaveThread::load()
{
    SaveMgr* saveMgr = sSaveMgr;
    SaveData& data = saveMgr->mSaveData;
    InputStream stream;
    sead::FixedSafeString<48> path;
    path.format("%s/%s", sSaveArchiveName, sSaveCommonFileName);
    if (!stream.open(path)) {
        mRequest = cSaveRequest_Create;
        return;
    }

    // The file is shorter than that.
    s32 commonSize = 0;
    if (stream.mFileBase.tryRead(&commonSize, &data.mVersion, sizeof(SaveFile)) < 0) {
        mRequest = cSaveRequest_Create;
        return;
    }
    stream.close();
    if (!updateChecksum(&data.mCommonChecksum, &data.mVersion, 0x1FC) || data.mVersion != 4) {
        mRequest = cSaveRequest_Create;
        return;
    }

    for (u32 i = 0; i < 3; i++) {
        path.format("%s/Save_%d.bin", sSaveArchiveName, i);
        if (!stream.open(path)) {
            mRequest = cSaveRequest_Create;
            return;
        }

        SaveFile* file = &data.mFiles[i];
        s32 size = 0;
        stream.mFileBase.tryRead(&size, file, sizeof(SaveFile));
        stream.close();
        if (size != sizeof(SaveFile)) {
            mRequest = cSaveRequest_Create;
            return;
        }

        bool isValid = updateChecksum(&file->mChecksum, file, 0xDFC);
        if (isValid) {
            ShadowLinkListSaveData* shadowLinks = &file->mShadowLinkList;
            if (!updateChecksum(&shadowLinks->mChecksum, shadowLinks, 0x5FC)) shadowLinks->reset();
            if (!updateChecksum(&file->mLastBlockChecksum, file->unk1400, sizeof(file->unk1400))) {
                memset(file->unk1400, 0, sizeof(file->unk1400) + sizeof(file->mLastBlockChecksum));
                file->mLastBlockChecksum = calcCrc32(file->unk1400, sizeof(file->unk1400));
            }
        }
        if (!isValid) {
            mRequest = cSaveRequest_Create;
            return;
        }
        data.mFileFlags[i].mBits |= 8;
    }

    saveMgr->mState = cSaveState_Loaded;
    mRequest = cSaveRequest_None;
    sSleepMgr->removeBusyThread(this);
    mIsSleepRequested = true;
}

void SaveThread::createFiles()
{
    s32 stack[170];
    s32 v30;
    s32 openError;
    s32 vtable;
    s32 handle;
    s32 v11;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    sSaveMgr2->mSaveData.reset();
    sSaveMgr2->mNeedsLoad = true;
    field<s32>(stack, 0x23C) = (s32)stack + 0x244;
    field<s32>(stack, 0x240) = 0x30;
    field<u8>(stack, 0x273) = 0;
    field<u8>(stack, 0x244) = 0;
    field<s32>(stack, 0x238) = (s32)data_006F5C5C;
    ((sead::BufferedSafeString*)((s32)stack + 0x238))->format("%s/%s", sSaveArchiveName, sSaveCommonFileName);
    field<s32>(stack, 0x28C) = (s32)&sSaveMgr2->mSaveData.mVersion;
    field<s32>(stack, 0x294) = (s32)sSaveMgr;
    const char* character = ((sead::SafeString*)((s32)stack + 0x238))->cstr();
    nn::fs::checkInitialized();
    field<s32>(stack, 0x298) = 0;
    field<s32>(stack, 0x29C) = 0;
    field<s32>(stack, 0x27C) = 0;
    field<s32>(stack, 0x280) = 0x200;
    s32 v7 = (s32)stack;
    mbsinit((s32*)((s32)stack + 0x298));
    for (;;) {
        u32 length = mbrlen(character, 0x105, (s32*)((s32)stack + 0x298));
        if ((s32)length == 0 || (s32)mbrtowc((char16*)v7, character, length, (s32*)((s32)stack + 0x298)) == 0) break;
        v7 += 2;
        character = &character[length];
    }
    field<u16>(v7, 0x0) = 0;
    s32 result = nn::fs::tryCreateFile((const char16*)stack, v11, field<s32>(stack, 0x280), field<s32>(stack, 0x27C));
    if ((result & (s32)0x80000000) < 0) {
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if (module != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) {
            if (module == 0x11 && (result & 0x3FF) >= 0x186 && (result & 0x3FF) < 0x190) {
                mRequest = cSaveRequest_Format;
                field<s32>(field<s32>(stack, 0x294), 0x9C0) = 5;
                goto LE3;
            }
            if (module == 0x11 && (result & 0x3FF) >= 0xB4 && (result & 0x3FF) <= 0xC7) {
                const char* character2 = ((sead::SafeString*)((s32)stack + 0x238))->cstr();
                nn::fs::checkInitialized();
                s32 wideCharacter2 = (s32)stack;
                field<s32>(stack, 0x298) = 0;
                field<s32>(stack, 0x29C) = 0;
                mbsinit((s32*)((s32)stack + 0x298));
                for (;;) {
                    u32 length2 = mbrlen(character2, 0x105, (s32*)((s32)stack + 0x298));
                    if ((s32)length2 == 0 || (s32)mbrtowc((char16*)wideCharacter2, character2, length2, (s32*)((s32)stack + 0x298)) == 0) break;
                    wideCharacter2 += 2;
                    character2 = &character2[length2];
                }
                field<u16>(wideCharacter2, 0x0) = 0;
                if ((nn::fs::tryDeleteFile((const char16*)stack) & (s32)0x80000000) >= 0) {
                    const char* character3 = ((sead::SafeString*)((s32)stack + 0x238))->cstr();
                    nn::fs::checkInitialized();
                    field<s32>(stack, 0x280) = 0;
                    s32 wideCharacter3 = (s32)stack;
                    field<s32>(stack, 0x278) = 0x200;
                    field<s32>(stack, 0x298) = 0;
                    field<s32>(stack, 0x29C) = 0;
                    mbsinit((s32*)((s32)stack + 0x298));
                    for (;;) {
                        u32 length3 = mbrlen(character3, 0x105, (s32*)((s32)stack + 0x298));
                        if ((s32)length3 == 0 || (s32)mbrtowc((char16*)wideCharacter3, character3, length3, (s32*)((s32)stack + 0x298)) == 0) break;
                        wideCharacter3 += 2;
                        character3 = &character3[length3];
                    }
                    field<u16>(wideCharacter3, 0x0) = 0;
                    nn::fs::tryCreateFile((const char16*)stack, v30, field<s32>(stack, 0x278), field<s32>(stack, 0x280));
                }
            }
        }
    }
    field<s32>(stack, 0x224) = 0;
    field<s32>(stack, 0x228) = 0;
    field<s32>(stack, 0x22C) = 0;
    field<s32>(stack, 0x230) = 0;
    field<s32>(stack, 0x234) = 0;
    vtable = data_006EF9C0;
    field<s32>(stack, 0x220) = vtable;
    field<s32>(stack, field<s32>(vtable, -0x30) + 0x220) = data_006EF9CC;
    openError = ((nn::fs::FileOutputStream*)((s32)stack + 0x220))->tryInitialize(((sead::SafeString*)((s32)stack + 0x238))->cstr(), true) & (s32)0x80000000;
    if (openError >= 0) {
        field<s32>(stack, 0x0) = 1;
        field<s32>(stack, 0x4) = 0;
        ((nn::fs::FileBase*)((s32)stack + 0x224))->tryWrite((s32*)((s32)stack + 4), (void*)field<s32>(stack, 0x28C), 0x200, field<s32>(stack, 0x0));
    }
    handle = field<s32>(stack, 0x224) & ~1;
    if (handle != 0) {
        if ((field<s32>(stack, 0x224) & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(stack, 0x224) & ~1));
        field<s32>(stack, 0x224) = 0;
    }
    if ((field<s32>(stack, 0x224) & ~1) != 0) {
        if ((field<s32>(stack, 0x224) & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(stack, 0x224) & ~1));
        field<s32>(stack, 0x224) = 0;
    }
LE3:;
    for (s32 i = 0; (u32)i < 3; i++) {
        ((sead::BufferedSafeString*)((s32)stack + 0x238))->format("%s/Save_%d.bin", sSaveArchiveName, i);
        createFile(*(sead::SafeString*)((s32)stack + 0x238), &sSaveMgr2->mSaveData.mFiles[i]);
    }
    commit(true);
    sSaveMgr2->mWasCreated = true;
}

bool SaveThread::requestMount()
{
    s32 v;
    if (mRequest != cSaveRequest_None) {
        v = 0;
    } else {
        mRequest = cSaveRequest_Mount;
        if (mIsAsleep) {
            wakeUp();
            sSleepMgr->addBusyThread(this);
        }
        v = 1;
    }
    return v;
}

bool SaveThread::requestSave()
{
    s32 v;
    if (mRequest != cSaveRequest_None) {
        v = 0;
    } else {
        mRequest = cSaveRequest_Save;
        if (mIsAsleep) {
            wakeUp();
            sSleepMgr->addBusyThread(this);
        }
        v = 1;
    }
    return v;
}

bool SaveThread::requestFormat()
{
    s32 v;
    if (mRequest != cSaveRequest_None) {
        v = 0;
    } else {
        mRequest = cSaveRequest_Format;
        if (mIsAsleep) {
            wakeUp();
            sSleepMgr->addBusyThread(this);
        }
        v = 1;
    }
    return v;
}

bool SaveThread::requestLoad()
{
    s32 v;
    if (mRequest != cSaveRequest_None) {
        v = 0;
    } else {
        mRequest = cSaveRequest_Load;
        if (mIsAsleep) {
            wakeUp();
            sSleepMgr->addBusyThread(this);
        }
        v = 1;
    }
    return v;
}

SaveThread::SaveThread(sead::Heap* heap)
    : BackgroundThread("Save", heap, 0x12, 0x2800, 2, 0)
{
    mRequest = cSaveRequest_None;
    unk18 = (s32)data_006D697C;
}

SaveThread::~SaveThread()
{

}

void SaveData::reset()
{
    s32 i = 1;
    mFileIds[0] = sGlobalRandom->getU32();
    do {
        s32 fileId = (u16)sGlobalRandom->getU32();
        if (fileId != 0xDEAD) {
            for (s32 j = 0; (u32)i > (u32)j; j++) {
                if (mFileIds[j] == fileId) goto L1C;
            }
            u16* fileIdSlot = &mFileIds[i];
            i++;
            *fileIdSlot = fileId;
        }
    L1C:;
    } while ((u32)i < 3);
    s32 k = 0;
    do {
        SaveFile* saveFile = &mFiles[k];
        saveFile->reset(mFileIds[k]);
        saveFile->mShadowLinkList.reset();
        __aeabi_memclr((u8*)saveFile + 0x1400, 0x200);
        saveFile->mLastBlockChecksum = calcCrc32((u8*)saveFile + 0x1400, 0x1FC);
        sead::BitFlag32* fileFlags = &mFileFlags[k];
        saveFile->mIsInactive = true;
        k++;
        fileFlags->mBits |= 8;
    } while ((u32)k < 3);
    __aeabi_memclr(&mVersion, 0x200);
    mVersion = 4;
    mCommonChecksum = calcCrc32(&mVersion, 0x1FC);
}

s32 nn::fs::mountSaveData(const char* archiveName)
{
    void* archive;
    s32 v;
    if (sSaveArchive) {
        v = (s32)(s32)0xC92044E7;
    } else {
        s32 result = nn::fs::openArchive(&archive, 4);
        s32 lastResult = result;
        if ((result & (s32)0x80000000) >= 0) {
            s32 registerResult = nn::fs::registerArchive(archiveName, archive, false, false);
            lastResult = registerResult;
            s32 archivePointer = (s32)archive;
            if ((registerResult & (s32)0x80000000) >= 0) {
                sSaveArchive = (void*)archivePointer;
            } else {
                vcall<void>(archivePointer, 0x30);
            }
        }
        v = lastResult;
    }
    return v;
}

s32 nn::fs::commitSaveData(const char* archiveName)
{
    s32 session;
    s32 input[1];
    s32 output[1];
    s32 result;
    void* archive = nn::fs::findArchive(archiveName);
    if (!archive) {
        result = (s32)(s32)0xC8804465;
    } else {
        s32 archiveLow = field<s32>(archive, 0x8);
        s32 archiveHigh = field<s32>(archive, 0xC);
        session = sFsSession;
        result = nn::fs::cmdControlArchive(&session, (s32)output, archiveLow, archiveHigh, 0, input, 1, output, 1);
    }
    return result;
}

s32 nn::fs::formatSaveData(s32 fileNumMax, s32 directoryNumMax, bool isDuplicateAll)
{
    s32 path[2];
    s32 session[2];
    s32 directoryBucketNum = nn::fs::getBucketNum(directoryNumMax);
    s32 fileBucketNum = nn::fs::getBucketNum(fileNumMax);
    field<s32>(path, 0x0) = (s32)path;
    field<s32>(path, 0x4) = 1;
    field<s32>(session, 0x0) = sFsSession;
    return nn::fs::cmdFormatSaveData((s32*)session, 4, 1, path, 1, 0x200, directoryNumMax, fileNumMax, directoryBucketNum, fileBucketNum, isDuplicateAll);
}

s32 nn::fs::FileInputStream::read(void* buffer, s32 size, s32 a3)
{
    s32 readSize;
    readSize = a3;
    s32 result = mFileBase.tryRead(&readSize, buffer, size);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3C7D1C);
    return readSize;
}

s32 nn::fs::FileOutputStream::tryInitialize(const char* path, bool createsIfMissing)
{
    s32 widePath[132];
    s32 convertState[2];
    const char* character = path;
    s32 wideCharacter = (s32)widePath;
    convertState[0] = 0;
    convertState[1] = 0;
    mbsinit((s32*)convertState);
    for (;;) {
        u32 length = mbrlen(character, 0x105, (s32*)convertState);
        if ((s32)length == 0 || (s32)mbrtowc((char16*)wideCharacter, character, length, (s32*)convertState) == 0) break;
        wideCharacter += 2;
        character = &character[length];
    }
    field<u16>(wideCharacter, 0x0) = 0;
    mFileBase.mSize[0] = 0;
    mFileBase.mSize[1] = 0;
    mFileBase.mPosition[0] = 0;
    mFileBase.mPosition[1] = 0;
    return mFileBase.tryOpen((const char16*)widePath, (createsIfMissing ? 4 : 0) | 2);
}

s32 nn::fs::openArchive(void** outArchive, s32 archiveId)
{
    s32 path;
    s32 archiveHandle[2];
    s32 emptyPath[2];
    s32 session;
    s32 v3;
    field<s32>(emptyPath, 0x0) = (s32)emptyPath;
    field<s32>(emptyPath, 0x4) = 1;
    session = sFsSession;
    s32 result = nn::fs::cmdOpenArchive(&session, (s32*)archiveHandle, archiveId, 1, (void*)field<s32>(emptyPath, 0x0), 1);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 handleHigh = archiveHandle[1];
        s32 handleLow = archiveHandle[0];
        s32 sFsSession2 = sFsSession;
        void* archive = sServerArchiveUnitHeap.allocate();
        if (archive) {
            v3 = (s32)data_006EFB60;
            field<s32>(archive, 0x0) = v3;
            field<s32>(archive, 0x4) = sFsSession2;
            field<s32>(archive, 0xC) = handleHigh;
            field<s32>(archive, 0x8) = handleLow;
        }
        s32 v4 = (s32)(!archive ? (void*)(s32)0xD8604659 : NULL);
        *outArchive = archive;
        result = (u32)v4 >> 0x1F;
        if (result != 0) {
            s32 archiveHandle4 = archiveHandle[0];
            s32 archiveHandle5 = archiveHandle[1];
            path = sFsSession;
            nn::fs::cmdCloseArchive(&path, v3, archiveHandle4, archiveHandle5);
            result = v4;
        }
    }
    return result;
}

s32 nn::fs::cmdControlArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh, s32 action, void* input, s32 inputSize, void* output, s32 outputSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80D0144;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    field<s32>(tls(), 0x8C) = action;
    field<s32>(tls(), 0x90) = inputSize;
    field<s32>(tls(), 0x94) = outputSize;
    field<s32>(tls(), 0x98) = 0xA | inputSize << 4;
    field<s32>(tls(), 0x9C) = (s32)input;
    field<s32>(tls(), 0xA0) = 0xC | outputSize << 4;
    field<s32>(tls(), 0xA4) = (s32)output;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdFormatSaveData(s32* session, s32 archiveId, s32 pathType, void* path, s32 pathSize, s32 blockNum, s32 directoryNumMax, s32 fileNumMax, s32 directoryBucketNum, s32 fileBucketNum, bool isDuplicateAll)
{
    s32 args[] = { pathSize, blockNum, directoryNumMax, fileNumMax, directoryBucketNum, fileBucketNum, isDuplicateAll };
    s32 v8;
    s32 v2 = field<s32>(args, 0x0);
    s32 v3 = field<s32>(args, 0x4);
    s32 v4 = field<s32>(args, 0x8);
    s32 v5 = field<s32>(args, 0xC);
    s32 v6 = field<s32>(args, 0x10);
    s32 v = field<s32>(args, 0x14);
    field<s32>(tls(), 0x80) = 0x84C0242;
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = v2;
    field<s32>(tls(), 0x90) = v3;
    field<s32>(tls(), 0x94) = v4;
    field<s32>(tls(), 0x98) = v5;
    field<s32>(tls(), 0x9C) = v6;
    field<s32>(tls(), 0xA0) = v;
    field<u8>(tls(), 0xA4) = field<u8>(args, 0x18);
    field<s32>(tls(), 0xA8) = 0 | v2 << 0xE | 2;
    field<s32>(tls(), 0xAC) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v8, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::getBucketNum(s32 num)
{
    s32 candidate;
    if ((u32)num <= 3) {
        candidate = 3;
    } else {
        if ((u32)num > 0x13) {
            for (s32 i = 0; (u32)i < 0x64; i++) {
                candidate = num + i;
                if ((candidate & 1) != 0) {
                    s32 v2 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)candidate)) >> 32) >> 1;
                    if (v2 - (v2 << 2) + candidate != 0) {
                        s32 v3 = -((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)candidate)) >> 32) >> 2);
                        if (v3 * 5 + candidate != 0) {
                            s32 v4 = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)candidate * (u32)0x49249249)) >> 32) >> 1;
                            if (v4 - (v4 << 3) + candidate != 0 && (s32)(((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xBA2E8BA3 * (u32)candidate)) >> 32) >> 3) * (-0xB) + candidate) != 0 && (s32)(((u32)(s32)(((s64)((u64)(u32)0x4EC4EC4F * (u32)candidate)) >> 32) >> 2) * (-0xD) + candidate) != 0) {
                                s32 v5 = -((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xF0F0F0F1 * (u32)candidate)) >> 32) >> 4);
                                if (v5 * 0x11 + candidate != 0) return candidate;
                            }
                        }
                    }
                }
            }
        }
        candidate = num | 1;
    }
    return candidate;
}

void SaveThread::createFile(const sead::SafeString& path, SaveFile* file)
{
    s32 stack[144];
    s32 v26;
    s32 v7;
    field<s32>(stack, 0x21C) = (s32)sSaveMgr;
    const char* character = path.cstr();
    nn::fs::checkInitialized();
    s32 wideCharacter = (s32)stack;
    field<s32>(stack, 0x238) = 0;
    field<s32>(stack, 0x23C) = 0;
    mbsinit((s32*)((s32)stack + 0x238));
    for (;;) {
        u32 length = mbrlen(character, 0x105, (s32*)((s32)stack + 0x238));
        if ((s32)length == 0 || (s32)mbrtowc((char16*)wideCharacter, character, length, (s32*)((s32)stack + 0x238)) == 0) break;
        wideCharacter += 2;
        character = &character[length];
    }
    field<u16>(wideCharacter, 0x0) = 0;
    s32 result = nn::fs::tryCreateFile((const char16*)stack, v7, 0x1604, 0);
    if ((result & (s32)0x80000000) < 0) {
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if (module != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) {
            if (module == 0x11 && (result & 0x3FF) >= 0x186 && (result & 0x3FF) < 0x190) {
                mRequest = cSaveRequest_Format;
                field<s32>(field<s32>(stack, 0x21C), 0x9C0) = 5;
                return;
            }
            if (module == 0x11 && (result & 0x3FF) >= 0xB4 && (result & 0x3FF) <= 0xC7) {
                const char* character2 = path.cstr();
                nn::fs::checkInitialized();
                s32 wideCharacter2 = (s32)stack;
                field<s32>(stack, 0x238) = 0;
                field<s32>(stack, 0x23C) = 0;
                mbsinit((s32*)((s32)stack + 0x238));
                for (;;) {
                    u32 length2 = mbrlen(character2, 0x105, (s32*)((s32)stack + 0x238));
                    if ((s32)length2 == 0 || (s32)mbrtowc((char16*)wideCharacter2, character2, length2, (s32*)((s32)stack + 0x238)) == 0) break;
                    wideCharacter2 += 2;
                    character2 = &character2[length2];
                }
                field<u16>(wideCharacter2, 0x0) = 0;
                if ((nn::fs::tryDeleteFile((const char16*)stack) & (s32)0x80000000) >= 0) {
                    const char* character3 = path.cstr();
                    nn::fs::checkInitialized();
                    s32 wideCharacter3 = (s32)stack;
                    field<s32>(stack, 0x238) = 0;
                    field<s32>(stack, 0x23C) = 0;
                    mbsinit((s32*)((s32)stack + 0x238));
                    for (;;) {
                        u32 length3 = mbrlen(character3, 0x105, (s32*)((s32)stack + 0x238));
                        if ((s32)length3 == 0 || (s32)mbrtowc((char16*)wideCharacter3, character3, length3, (s32*)((s32)stack + 0x238)) == 0) break;
                        wideCharacter3 += 2;
                        character3 = &character3[length3];
                    }
                    field<u16>(wideCharacter3, 0x0) = 0;
                    nn::fs::tryCreateFile((const char16*)stack, v26, 0x1604, 0);
                }
            }
        }
    }
    field<s32>(stack, 0x224) = 0;
    field<s32>(stack, 0x228) = 0;
    field<s32>(stack, 0x22C) = 0;
    field<s32>(stack, 0x230) = 0;
    field<s32>(stack, 0x234) = 0;
    s32 vtable = data_006EF9C0;
    field<s32>(stack, 0x220) = vtable;
    field<s32>(stack, field<s32>(vtable, -0x30) + 0x220) = data_006EF9CC;
    s32 openError = ((nn::fs::FileOutputStream*)((s32)stack + 0x220))->tryInitialize(path.cstr(), true) & (s32)0x80000000;
    if (openError >= 0) {
        field<s32>(stack, 0x0) = 1;
        field<s32>(stack, 0x4) = 0;
        ((nn::fs::FileBase*)((s32)stack + 0x224))->tryWrite((s32*)((s32)stack + 4), file, 0x1604, field<s32>(stack, 0x0));
    }
    s32 handle = field<s32>(stack, 0x224) & ~1;
    if (handle != 0) {
        if ((field<s32>(stack, 0x224) & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(stack, 0x224) & ~1));
        field<s32>(stack, 0x224) = 0;
    }
    if ((field<s32>(stack, 0x224) & ~1) != 0) {
        if ((field<s32>(stack, 0x224) & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(stack, 0x224) & ~1));
        field<s32>(stack, 0x224) = 0;
    }
}

void* nn::fs::findArchive(const char* path)
{
    nn::fs::ArchiveEntry* archiveEntry2;
    void* archive;
    s32 v4;
    s32 v5;
    s32 nameLow = 0;
    s32 nameHigh = nameLow;
    s32 length = nameLow;
    for (;;) {
        s32 character = (s8)path[length];
        v4 = character;
        v5 = 0x3A;
        if (v4 == v5) break;
        length++;
        s32 v6 = (u32)nameLow >> 0x18 | nameHigh << 8;
        v4 = length;
        v5 = 8;
        nameLow = character | nameLow << 8;
        nameHigh = v6 | character >> 0x1F;
        if (v4 >= v5) {
            nameLow = 0;
            nameHigh = nameLow;
            break;
        }
    }
    s32 v7 = ((u32)v4 >= (u32)v5);
    s32 v8 = nameLow | nameHigh;
    if (v8 != 0) {
        s32 i = 0;
        nn::fs::ArchiveEntry* mount = &sArchiveEntries[i];
        s32 v10 = (v7 != 0);
        s32 v11 = nameHigh ^ mount->mName[1] | nameLow ^ mount->mName[0];
        if (v11 != 0) {
            while ((field<s32>(mount, 0x14) ^ nameHigh | nameLow ^ field<s32>(mount, 0x10)) != 0) {
                i += 2;
                s32 v12 = i;
                if (v12 >= 32) goto L2C;
                mount = &sArchiveEntries[i];
                v10 = ((u32)v12 >= 32);
                v11 = nameHigh ^ mount->mName[1] | nameLow ^ mount->mName[0];
                if (v11 == 0) goto L1B;
            }
            archiveEntry2 = &sArchiveEntries[i + 1];
            goto L25;
        }
    L1B:;
        archiveEntry2 = &sArchiveEntries[i];
    L25:;
        if (archiveEntry2) {
            archive = archiveEntry2->mArchive;
            return archive;
        }
    }
L2C:;
    archive = NULL;
    return archive;
}
