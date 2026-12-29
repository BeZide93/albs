#include "Library/SoundArchiveFileStream.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

nw::snd::internal::ArchiveFileStream* nw::snd::SoundArchive::openFileStream(u32 fileId, void* buffer, s32 size, void* cacheBuffer, u32 cacheSize, const char* externalPath, s32 priority)
{
    nw::snd::FileInfo fileInfo;
    fileInfo.mFileSize = -1;
    fileInfo.mOffset = -1;
    fileInfo.mExternalPath = NULL;
    nw::snd::internal::ArchiveFileStream* archiveFileStream = (nw::snd::internal::ArchiveFileStream*)mFileReader->readFileInfo(fileId, &fileInfo);
    if (archiveFileStream) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook && parametersHook->mIsEnabled) parametersHook->readFileInfo(fileId, &fileInfo, 0);
        const char* externalPath2 = fileInfo.mExternalPath;
        if (!externalPath2) {
            if ((s32)fileInfo.mFileSize == -1 || (s32)fileInfo.mOffset == -1) return NULL;
            return openStream(buffer, size, fileInfo.mOffset + mFileBlockOffset, fileInfo.mFileSize);
        }
        if (!externalPath) return openExternalFileStream(buffer, size, externalPath2, cacheBuffer, cacheSize, priority);
        archiveFileStream = openExternalFileStream(buffer, size, externalPath, cacheBuffer, cacheSize, priority);
    }
    return archiveFileStream;
}
