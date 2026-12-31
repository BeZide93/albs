#include "Sound/FileSoundArchiveParts.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Sound/CachedFileStream.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Sound/FileSoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 nn::fs::setFilePriority(void* file, s32 priority)
{
    if (!file) return (s32)(s32)0xE0E046BC;
    return vcall<s32>(file, 0x18, priority);
}

// The folder that the files of stream sounds are in; a slash is added if it has none.
void nw::snd::SoundArchive::setExternalFileRoot(const char* path)
{
    s32 maxLength;
    s32 length = getStringLength(path);
    const char* source = path;
    const char* destination = &mExternalFileRoot[0];
    s32 i = 0;
    if ((u32)length >= 0xFF || length != 0) {
        do {
            i++;
            *((char*)destination) = *source;
            destination = &destination[1];
            char character = source[1];
            source = &source[1];
            if (character == 0) break;
            maxLength = 0xFF > (u32)length ? length : 0xFF;
        } while ((u32)maxLength > (u32)i);
    }
    *((char*)destination) = 0;
    if (path[length - 1] != 0x2F) {
        s32 v4 = (s32)((u8*)this + length);
        length++;
        field<u8>(v4, 0xC) = 0x2F;
    }
    mExternalFileRoot[length] = 0;
}

void nw::snd::SoundArchive::finalize()
{
    mFileReader = NULL;
    mExternalFileRoot[0] = 0x2F;
    mExternalFileRoot[1] = 0;
}

bool nw::snd::internal::ArchiveFileStream::setPriority(s32 priority)
{
    s32 isSuccessful;
    nw::snd::internal::FileInputStream* file = mFile;
    void* fileHandle = (void*)(mFile->mStream.mFileBase.mFile & ~1);
    if (!file->mIsErrorAllowed) {
        s32 setResult = nn::fs::setFilePriority(fileHandle, priority);
        isSuccessful = 1;
        if ((s32)((u32)setResult >> 0x1F) != 0) nn::err::throwFatalErr(setResult, 0x40F598);
    } else {
        s32 priorityResult = nn::fs::setFilePriority(fileHandle, priority);
        file->mResult = priorityResult;
        isSuccessful = (priorityResult >> 0x1F) + 1;
        if ((priorityResult >> 0x1F) + 1 == 0) {
            void* errorCallback = mErrorCallback;
            s32 result = mFile->mResult;
            if (errorCallback) ((void (*)(s32, s32))errorCallback)(result, (s32)mErrorCallbackArg);
        }
    }
    return isSuccessful;
}

void nw::snd::internal::CachedFileStream::setCacheBuffer(void* buffer, u32 size)
{
    mCacheBuffer = buffer;
    mCacheSize = size;
    mCachePosition = -1;
    mPosition = -1;
}

nw::snd::internal::ArchiveFileStream* nw::snd::FileSoundArchive::openStream(void* buffer, s32 size, u32 begin, u32 length)
{
    void* stream;
    if (mIsOpen && (u32)size >= 0x54) {
        if (!buffer) {
            stream = NULL;
        } else {
            new (buffer) nw::snd::internal::ArchiveFileStream(&mFile, begin, length, (void*)&nw::snd::onFileStreamError, this);
            stream = buffer;
        }
        if (field<u8>(stream, 0x50) != 0) return (nw::snd::internal::ArchiveFileStream*)stream;
    }
    stream = NULL;
    return (nw::snd::internal::ArchiveFileStream*)stream;
}

bool nw::snd::FileSoundArchive::loadLabelStrings(void* buffer, u32 size)
{
    s32 readSize;
    s32 offset = mReader.getStringBlockOffset();
    s32 blockSize = mReader.getStringBlockSize();
    if (offset != -1 && (u32)blockSize <= size) {
        if (mFile.seek(offset, 0)) {
            readSize = 0;
            if (mFile.read(buffer, blockSize, &readSize)) {
                if (readSize != blockSize) return false;
                mReader.setStringBlock(buffer);
                return true;
            }
        }
        mResult = mFile.mResult;
        return false;
    }
    return false;
}

void nw::snd::onFileStreamError(s32 result, nw::snd::FileSoundArchive* archive)
{
    if (!archive) return;
    archive->mResultLock.enter();
    archive->mResult = result;
    archive->mResultLock.leave();
}

bool nw::snd::FileSoundArchive::open(const char* path)
{
    char folder[0x100];
    u8 headerBuffer[0x60];
    void* header = (void*)((s32)headerBuffer + 0x1F & ~0x1F);
    s32 readSize;
    char nextCharacter;
    const char* source = path;
    bool isOpened = mFile.open(path, mIsErrorAllowed);
    if (!isOpened) {
        mResult = mFile.mResult;
        return false;
    }
    mIsOpen = true;
    readSize = 0;
    bool isRead = mFile.read(header, 64, &readSize);
    if (!isRead) {
        mResult = mFile.mResult;
    } else if (readSize == 64) {
        mReader.initialize(header);
        initialize(&mReader);
        s32 slash = getStringLength(source) - 1;
        if (slash >= 0) {
            for (;;) {
                s32 character = (s8)source[slash];
                if (character == 0x2F || character == 0x5C) break;
                slash--;
                if (slash < 0) return true;
            }
            if (slash >= 0x100) return false;
            s32 destination = (s32)folder;
            s32 i = 0;
            do {
                s32 maxLength = 0xFF > (u32)slash ? slash : 0xFF;
                if ((u32)maxLength <= (u32)i) break;
                i++;
                field<u8>(destination, 0x0) = *source;
                destination++;
                nextCharacter = source[1];
                source = &source[1];
            } while (nextCharacter != 0);
            field<u8>(destination, 0x0) = 0;
            folder[slash] = 0;
            setExternalFileRoot(folder);
        }
        return true;
    }
    return false;
}

void nw::snd::FileSoundArchive::close()
{
    bool wasOpen = mIsOpen;
    if (wasOpen) {
        s32 file = mFile.mStream.mFileBase.mFile;
        if ((file & ~1) != 0) {
            if ((file & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(mFile.mStream.mFileBase.mFile & ~1));
            mFile.mStream.mFileBase.mFile = 0;
        }
        mReader.finalize();
        mIsOpen = false;
    }
    finalize();
}

nw::snd::FileSoundArchive::FileSoundArchive(bool isErrorAllowed)
{
    mFile.mStream.mFileBase.mFile = 0;
    mFile.mStream.mFileBase.mPosition[0] = 0;
    mFile.mStream.mFileBase.mPosition[1] = 0;
    mFile.mStream.mFileBase.mSize[0] = 0;
    mFile.mStream.mFileBase.mSize[1] = 0;
    s32 v2 = data_006EF950;
    field<s32>(this, 0x11C) = v2;
    field<s32>(this, field<s32>(v2, -0x30) + 0x11C) = data_006EF95C;
    mFile.mResult = (s32)(s32)0xE7E3FFFF;
    mResult = 0;
    mResultLock.mLock = 0;
    mResultLock.mLockCount = -1;
    mResultLock.mOwner = 0;
    mIsOpen = false;
    mIsErrorAllowed = isErrorAllowed;
    mResultLock.initialize();
}

nw::snd::FileSoundArchive::~FileSoundArchive()
{
    bool wasOpen = mIsOpen;
    if (wasOpen) {
        s32 file = mFile.mStream.mFileBase.mFile;
        if ((file & ~1) != 0) {
            if ((file & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(mFile.mStream.mFileBase.mFile & ~1));
            mFile.mStream.mFileBase.mFile = 0;
        }
        mReader.finalize();
        mIsOpen = false;
    }
    finalize();
    mResultLock.mLockCount = -1;
    s32 file2 = mFile.mStream.mFileBase.mFile;
    if ((file2 & ~1) != 0) {
        if ((file2 & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(mFile.mStream.mFileBase.mFile & ~1));
        mFile.mStream.mFileBase.mFile = 0;
    }
}

// Opens the file of a stream sound of its own; what is read goes through a cache if there is a buffer for it.
void* nw::snd::FileSoundArchive::openExternalStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority)
{
    void* stream;
    bool isPrioritySet;
    s32 cachedStream;
    if (mIsOpen && (u32)size >= 0x7C) {
        if (!buffer) {
            stream = NULL;
        } else {
            new (buffer) nw::snd::internal::ArchiveFileStream(path, 0, 0, mIsErrorAllowed, (void*)&nw::snd::onFileStreamError, this);
            stream = buffer;
        }
        s32 result = field<u8>(stream, 0x50);
        if (result != 0) {
            if (priority == 0) {
                isPrioritySet = ((nw::snd::internal::ArchiveFileStream*)stream)->setPriority(-0x10);
            } else if (priority == 1) {
                isPrioritySet = ((nw::snd::internal::ArchiveFileStream*)stream)->setPriority(-8);
            } else {
                if (priority != 2) return NULL;
                isPrioritySet = ((nw::snd::internal::ArchiveFileStream*)stream)->setPriority(8);
            }
            if (!isPrioritySet) return NULL;
            if ((s32)((u8*)buffer + 0x54) == 0) {
                cachedStream = 0;
            } else {
                new ((u8*)buffer + 0x54) nw::snd::internal::CachedFileStream((nw::snd::internal::ArchiveFileStream*)stream);
                cachedStream = (s32)((u8*)buffer + 0x54);
                if (cachedStream != 0 && cacheBuffer && (s32)cacheSize != 0) ((nw::snd::internal::CachedFileStream*)((u8*)buffer + 0x54))->setCacheBuffer(cacheBuffer, cacheSize);
            }
            result = cachedStream;
        }
        return (void*)result;
    }
    return NULL;
}

// The files aren't in memory, so there is no address.
void* nw::snd::FileSoundArchive::getFileAddress(u32 fileId)
{
    return NULL;
}
