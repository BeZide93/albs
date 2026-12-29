#include "Sound/SoundArchiveUserParam.hpp"

#include "Library/SoundArchiveFileStream.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

u32 nw::snd::SoundArchive::getSoundUserParam(u32 soundId)
{
    u32 soundUserParam = mFileReader->getSoundUserParam(soundId);
    nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
    if (!parametersHook || !parametersHook->mIsEnabled) return soundUserParam;
    return parametersHook->getSoundUserParam(soundId, soundUserParam);
}

nw::snd::internal::ArchiveFileStream* nw::snd::SoundArchive::openExternalFileStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority)
{
    s32 fullPath[65];
    void* stream;
    s32 limit;
    const char* filePath = path;
    if (*path != 0x2F) {
        s32 pathLength = getStringLength(path);
        s32 rootLength = getStringLength(&mExternalFileRoot[0]);
        if ((u32)(pathLength + rootLength) >= 0x100) {
            stream = NULL;
            return (nw::snd::internal::ArchiveFileStream*)stream;
        }
        s32 target = (s32)fullPath;
        const char* root = &mExternalFileRoot[0];
        s32 length = 0;
        if ((u32)(rootLength + 1) >= 0xFF || rootLength + 1 != 0) {
            do {
                length++;
                field<u8>(target, 0x0) = *root;
                target++;
                char nextCharacter = root[1];
                root = &root[1];
                if (nextCharacter == 0) break;
                limit = 0xFF > (u32)(rootLength + 1) ? rootLength + 1 : 0xFF;
            } while ((u32)limit > (u32)length);
        }
        s32 copyLength = pathLength + 1;
        field<u8>(target, 0x0) = 0;
        s32 usedLength = getStringLength((const char*)fullPath);
        if ((u32)(usedLength + copyLength) >= 0x100) copyLength = 0xFF - usedLength;
        strncat((char*)fullPath, filePath, copyLength);
        path = (const char*)fullPath;
        field<u8>(fullPath, 0xFF) = 0;
    }
    stream = openExternalStream(buffer, size, path, cacheBuffer, cacheSize, priority);
    return (nw::snd::internal::ArchiveFileStream*)stream;
}
