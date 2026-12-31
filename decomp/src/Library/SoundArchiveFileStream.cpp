#include "Library/SoundArchiveFileStream.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Types.hpp"

void nw::ut::FilePosition::seek(s32 offset, s32 origin)
{
    if (origin != 0) {
        if (origin == 1 || origin != 2) goto L9;
        origin = mFileSize;
    }
    mPosition = origin;
L9:;
    if (offset != 0) {
        s32 newPosition = mPosition + offset;
        s32 fileSize = mFileSize;
        if (-(((u32)fileSize >= (u32)newPosition) ^ 1) >= 0) fileSize = 0 < 0 ? 0 : newPosition;
        mPosition = fileSize;
    }
}

s32 nw::ut::FilePosition::skip(s32 offset)
{
    if (offset != 0) {
        s32 newPosition = offset + mPosition;
        s32 fileSize = mFileSize;
        if (-(((u32)fileSize >= (u32)newPosition) ^ 1) < 0) {
            newPosition = fileSize;
        } else if (0 < 0) {
            newPosition = 0;
        }
        mPosition = newPosition;
    }
    return mPosition;
}

s32 nw::snd::internal::ArchiveFileStream::read(void* buffer, s32 size)
{
    s32 readSize;
    void* errorCallback;
    s32 result;
    s32 position = mFilePosition.mPosition;
    s32 sizeToRead = size;
    s32 end = mOffset + mSize;
    if ((u32)end < (u32)(position + sizeToRead)) sizeToRead = end - position + 0x1F & ~0x1F;
    if (!mFile->seek(position, 0)) {
        errorCallback = mErrorCallback;
        result = mFile->mResult;
        if (!errorCallback) return -1;
    } else {
        readSize = 0;
        if (mFile->read(buffer, sizeToRead, &readSize)) {
            s32 readSize2 = readSize;
            if (readSize2 > 0) mFilePosition.skip(readSize2);
            return readSize;
        }
        errorCallback = mErrorCallback;
        result = mFile->mResult;
        if (!errorCallback) return -1;
    }
    ((void (*)(s32, s32))errorCallback)(result, (s32)mErrorCallbackArg);
    return -1;
}

void nw::snd::internal::ArchiveFileStream::seek(s32 offset, s32 origin)
{
    s32 start;
    s32 position;
    if (origin == 0) {
        start = mOffset;
    } else {
        if (origin != 1) {
            if (origin != 2) return;
            position = mOffset + mSize - offset;
            goto LB;
        }
        start = mFilePosition.mPosition;
    }
    position = offset + start;
LB:;
    s32 limit = mOffset;
    if (limit <= position) {
        limit += mSize;
        if (limit >= position) goto L13;
    }
    position = limit;
L13:;
    mFilePosition.seek(position, 0);
}

void nw::snd::internal::ArchiveFileStream::close()
{
    if (mClosesFile) {
        bool isOpen = mIsOpen;
        if (isOpen) {
            nw::snd::internal::FileInputStream* file = mFile;
            s32 handle = file->mStream.mFileBase.mFile;
            if ((handle & ~1) != 0) {
                if ((handle & 1) != 0) nndbgPanic();
                nn::fs::closeFile((void*)(file->mStream.mFileBase.mFile & ~1));
                file->mStream.mFileBase.mFile = 0;
            }
            mIsOpen = false;
        }
    }
}

nw::snd::internal::ArchiveFileStream::ArchiveFileStream(const char* path, s32 offset, s32 size, bool isErrorAllowed, void* errorCallback, void* errorCallbackArg)
{
    s32 fileSize2[2];
    s32 fileSize[2];
    void* callback;
    s32 result;
    unk4 = 0;
    unkC = 0;
    unk10 = 0;
    mOwnFile.mStream.mFileBase.mFile = 0;
    mOwnFile.mStream.mFileBase.mPosition[0] = 0;
    mOwnFile.mStream.mFileBase.mPosition[1] = 0;
    mOwnFile.mStream.mFileBase.mSize[0] = 0;
    mOwnFile.mStream.mFileBase.mSize[1] = 0;
    s32 v = data_006EF950;
    field<s32>(this, 0x14) = v;
    field<s32>(this, field<s32>(v, -0x30) + 0x14) = data_006EF95C;
    mOwnFile.mResult = (s32)(s32)0xE7E3FFFF;
    mFilePosition.mFileSize = 0;
    mFilePosition.mPosition = 0;
    mOffset = offset;
    mSize = size;
    mErrorCallback = errorCallback;
    mErrorCallbackArg = errorCallbackArg;
    mIsOpen = false;
    mClosesFile = true;
    if (mOwnFile.open(path, isErrorAllowed)) {
        mFile = &mOwnFile;
        s32 wholeSize = 0;
        if (!mOwnFile.mIsErrorAllowed) {
            s32 sizeResult = mOwnFile.mStream.mFileBase.tryGetSize((s32*)fileSize);
            if ((s32)((u32)sizeResult >> 0x1F) != 0) nn::err::throwFatalErr(sizeResult, 0x40F870);
            wholeSize = field<s32>(fileSize, 0x0);
        } else {
            fileSize2[0] = 0;
            fileSize2[1] = 0;
            s32 triedSizeResult = mOwnFile.mStream.mFileBase.tryGetSize((s32*)fileSize2);
            mOwnFile.mResult = triedSizeResult;
            if ((triedSizeResult & (s32)0x80000000) >= 0) wholeSize = fileSize2[0];
            if ((triedSizeResult >> 0x1F) + 1 == 0) {
                callback = mErrorCallback;
                result = mFile->mResult;
                if (callback) goto L41;
                return;
            }
        }
        if (size == 0) mSize = wholeSize;
        mFilePosition.mFileSize = wholeSize;
        mFilePosition.seek(0, 0);
        unk52 = 1;
        mIsOpen = true;
        return;
    }
    callback = mErrorCallback;
    result = mOwnFile.mResult;
    if (!callback) return;
L41:;
    ((void (*)(s32, s32))callback)(result, (s32)mErrorCallbackArg);
}

nw::snd::internal::ArchiveFileStream::ArchiveFileStream(nw::snd::internal::FileInputStream* file, s32 offset, s32 size, void* errorCallback, void* errorCallbackArg)
{
    s32 fileSize2[2];
    s32 fileSize[2];
    unk4 = 0;
    unkC = 0;
    unk10 = 0;
    mOwnFile.mStream.mFileBase.mFile = 0;
    mOwnFile.mStream.mFileBase.mPosition[0] = 0;
    mOwnFile.mStream.mFileBase.mPosition[1] = 0;
    mOwnFile.mStream.mFileBase.mSize[0] = 0;
    mOwnFile.mStream.mFileBase.mSize[1] = 0;
    s32 v = data_006EF950;
    field<s32>(this, 0x14) = v;
    field<s32>(this, field<s32>(v, -0x30) + 0x14) = data_006EF95C;
    mOwnFile.mResult = (s32)(s32)0xE7E3FFFF;
    mFile = file;
    mFilePosition.mFileSize = 0;
    mFilePosition.mPosition = 0;
    mOffset = offset;
    mSize = size;
    mErrorCallback = errorCallback;
    mErrorCallbackArg = errorCallbackArg;
    mIsOpen = false;
    mClosesFile = false;
    if (false) {
        bool isOpen = mIsOpen;
        if (isOpen) {
            nw::snd::internal::FileInputStream* closedFile = mFile;
            s32 handle = closedFile->mStream.mFileBase.mFile;
            if ((handle & ~1) != 0) {
                if ((handle & 1) != 0) nndbgPanic();
                nn::fs::closeFile((void*)(closedFile->mStream.mFileBase.mFile & ~1));
                closedFile->mStream.mFileBase.mFile = 0;
            }
            mIsOpen = false;
        }
    }
    nw::snd::internal::FileInputStream* usedFile = mFile;
    s32 wholeSize = 0;
    if (!usedFile->mIsErrorAllowed) {
        s32 sizeResult = usedFile->mStream.mFileBase.tryGetSize((s32*)fileSize);
        if ((s32)((u32)sizeResult >> 0x1F) != 0) nn::err::throwFatalErr(sizeResult, 0x40FA04);
        wholeSize = field<s32>(fileSize, 0x0);
    } else {
        fileSize2[0] = 0;
        fileSize2[1] = 0;
        s32 triedSizeResult = usedFile->mStream.mFileBase.tryGetSize((s32*)fileSize2);
        usedFile->mResult = triedSizeResult;
        if ((triedSizeResult & (s32)0x80000000) >= 0) wholeSize = fileSize2[0];
        if ((triedSizeResult >> 0x1F) + 1 == 0) {
            void* callback = mErrorCallback;
            s32 result = mFile->mResult;
            if (callback) ((void (*)(s32, s32))callback)(result, (s32)mErrorCallbackArg);
            return;
        }
    }
    if (size == 0) mSize = wholeSize;
    mFilePosition.mFileSize = wholeSize;
    mFilePosition.seek(0, 0);
    unk52 = 0;
    mIsOpen = true;
}

s32 nw::snd::internal::ArchiveFileStream::getPosition()
{
    return mFilePosition.mPosition - mOffset;
}

bool nw::snd::internal::ArchiveFileStream::canRead()
{
    return true;
}

bool nw::snd::internal::ArchiveFileStream::canSeek()
{
    return true;
}

s32 nw::snd::internal::ArchiveFileStream::getSize()
{
    return mSize;
}
