#include "Library/FileIo.hpp"

#include "Library/FileLatency.hpp"
#include "Library/ThreadParam.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// The path starts with the archive's name and a colon.
s32 nn::fs::FileBase::tryOpen(const char16* path, s32 openMode)
{
    s32 file;
    s32 archivePath[3];
    char16 character;
    s32 result;
    void* archive = nn::fs::findArchive(path);
    if (!archive) {
        result = (s32)(s32)0xC8804465;
    } else {
        const char16* filePath = path;
        do {
            character = *filePath;
            filePath = &filePath[1];
        } while (character != 0x3A);
        field<s32>(archivePath, 0x4) = (s32)filePath;
        field<s32>(archivePath, 0x0) = 4;
        field<s32>(archivePath, 0x8) = ((s32)wcslen(filePath) + 1) * 2;
        result = vcall<s32>(archive, 0x0, (s32)&file, (s32)archivePath, openMode);
        if ((result & (s32)0x80000000) >= 0) mFile = file;
    }
    return result;
}

s32 nn::fs::readFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 result;
    if (!file || !buffer) {
        result = (s32)(s32)0xE0E046BC;
    } else {
        nn::fs::emulateLatency(true);
        result = vcall<s32>(file, 0x0, (s32)outSize, positionLow, positionHigh, (s32)buffer, size);
    }
    return result;
}

s32 nn::fs::writeFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    s32 result;
    if (outSize) {
        if (!file) {
            if (!file) goto LA_1;
            goto LC;
        }
    } else if (!outSize) {
        if (!outSize) goto LA_1;
        goto LC;
    }
    if (buffer) goto LC;
LA_1:;
    result = (s32)(s32)0xE0E046BC;
    return result;
LC:;
    nn::fs::emulateLatency(false);
    result = vcall<s32>(file, 0x4, (s32)outSize, positionLow, positionHigh, (s32)buffer, size, isFlushed);
    return result;
}

s32 nn::fs::tryCreateFile(const char16* path, s32 a1, s32 sizeLow, s32 sizeHigh)
{
    s32 archivePath[4];
    char16 character;
    s32 result;
    const char16* filePath = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) {
        result = (s32)(s32)0xC8804465;
    } else {
        do {
            character = *filePath;
            filePath = &filePath[1];
        } while (character != 0x3A);
        field<s32>(archivePath, 0x0) = 4;
        field<s32>(archivePath, 0x4) = (s32)filePath;
        field<s32>(archivePath, 0x8) = ((s32)wcslen(filePath) + 1) * 2;
        result = vcall<s32>(archive, 0x18, (s32)archivePath, sizeLow, sizeHigh);
    }
    return result;
}

s32 nn::fs::tryDeleteFile(const char16* path)
{
    s32 archivePath[4];
    s32 result;
    char16 character;
    const char16* filePath = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) {
        result = (s32)(s32)0xC8804465;
    } else {
        do {
            character = *filePath;
            filePath = &filePath[1];
        } while (character != 0x3A);
        field<s32>(archivePath, 0x0) = 4;
        field<s32>(archivePath, 0x4) = (s32)filePath;
        field<s32>(archivePath, 0x8) = ((s32)wcslen(filePath) + 1) * 2;
        result = vcall<s32>(archive, 0x8, (s32)archivePath);
    }
    return result;
}
