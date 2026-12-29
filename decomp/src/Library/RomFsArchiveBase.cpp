#include "Library/RomFsArchiveBase.hpp"

#include "Library/FsPathType.hpp"
#include "Library/RomFsArchive.hpp"
#include "Library/RomFsDirectory.hpp"
#include "Library/RomFsFile.hpp"
#include "Library/ServerFile.hpp"
#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/RuntimeDivide.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006EFA48[];
extern u8 data_006EFA8C[];

// Not possible in a RomFS image.
s32 nn::fs::RomFsArchiveBase::createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh)
{
    return (s32)(s32)0xE0C046F8;
}

// Not possible in a RomFS image.
s32 nn::fs::RomFsArchiveBase::deleteFile(nn::fs::Path* path)
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsSubStorage::read(s32 a1, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 readSize[2];
    s32 result;
    u8* memory = mMemory;
    if (!memory) {
        nn::fs::RomFsArchive* archive = mArchive;
        if (archive) {
            s32 storageIndex = archive->mPriority;
            s32 archivePriority = storageIndex;
            if (archivePriority == 0) storageIndex = 2;
            if (archivePriority >= 0) {
                if (archivePriority > 0) storageIndex = storageIndex <= 8 ? 3 : 4;
            } else {
                storageIndex = storageIndex >= -8 ? 1 : 0;
            }
            nn::fs::ServerFile* storagesByPriority = archive->mStoragesByPriority[storageIndex];
            result = storagesByPriority->read((s32*)readSize, mOffset + positionLow, 0, buffer, size);
            if ((s32)((u32)result >> 0x1F) != 0) return result;
        }
    } else {
        memcpy(buffer, &memory[positionLow], size);
    }
    result = 0;
    return result;
}

s32 nn::fs::RomFsArchiveBase::openDirectory(nn::fs::RomFsDirectory** outDirectory, nn::fs::Path* path)
{
    s32 b58[16];
    s32 r5;
    s32 r6;
    field<s32>(b58, 0x4) = (s32)(path->mType == cFsPathType_Char16 ? path->mData : NULL);
    field<s32>(b58, 0x0) = 1;
    s32 result = mTables.findPath((nn::fs::RomFsEntryKey*)((s32)b58 + 0x24), (nn::fs::RomFsDirectoryInfo*)((s32)b58 + 0x30), (nn::fs::RomFsEntryKey*)((s32)b58 + 0x18), field<s32>(b58, 0x0), (const char16*)field<s32>(b58, 0x4));
    if ((result & (s32)0x80000000) >= 0) {
        r5 = -1;
        r6 = r5;
        result = mTables.getDirectory((s32*)((s32)b58 + 0x14), (nn::fs::RomFsDirectoryInfo*)b58, (nn::fs::RomFsEntryKey*)((s32)b58 + 0x18));
        if ((result & (s32)0x80000000) >= 0) {
            result = 0;
            r5 = field<s32>(b58, 0x4);
            r6 = field<s32>(b58, 0x8);
        }
    }
    if ((s32)((u32)result >> 0x1F) == 0) {
        void* newDirectory = mDirectoryHeap.allocate();
        if (newDirectory) {
            field<s32>(newDirectory, 0x0) = (s32)data_006EFA8C;
            field<s32>(newDirectory, 0x4) = (s32)this;
            field<s32>(newDirectory, 0x8) = r5;
            field<s32>(newDirectory, 0xC) = r6;
            field<s32>(newDirectory, 0x14) = mPriority;
        }
        *outDirectory = (nn::fs::RomFsDirectory*)newDirectory;
        result = (s32)(!newDirectory ? (void*)(s32)0xD8604659 : NULL);
    }
    return result;
}

s32 nn::fs::RomFsArchiveBase::openLinkFile(s32* outFile)
{
    nn::fs::ServerFile* storage = mStorage;
    return storage->openLinkFile(outFile);
}

s32 nn::fs::RomFsArchiveBase::openFile(nn::fs::RomFsFile** outFile, nn::fs::Path* path, s32 openMode)
{
    s32 b7c[22];
    s32 va0;
    s32 r4;
    s32 r5;
    s32 r8;
    s32 result = mTables.findPath((nn::fs::RomFsEntryKey*)((s32)b7c + 32), (nn::fs::RomFsDirectoryInfo*)((s32)b7c + 0x2C), (nn::fs::RomFsEntryKey*)b7c, 0, path->mType == cFsPathType_Char16 ? (const char16*)path->mData : NULL);
    if ((result & (s32)0x80000000) >= 0) {
        const char16* name = (const char16*)field<s32>(b7c, 0x8);
        s32 v3 = (s32)&name[field<s32>(b7c, 0x4)] - (s32)name;
        s32 hash = 0x75BCD15 ^ field<s32>(b7c, 0x0);
        s32 v5 = (v3 >> 1) - 1;
        if (v5 > 0) {
            const char16* p2 = &name[-1];
            if (v3 << 0x1E >= 0) {
                char16 p22 = p2[1];
                p2 = &p2[1];
                hash = p22 ^ ror(hash, 5);
            }
            char16 p23 = p2[1];
            s32 v6 = v5 >> 1;
            if (v6 != 0) {
                do {
                    char16 p24 = p2[2];
                    p2 = &p2[2];
                    s32 v7 = p23 ^ ror(hash, 5);
                    p23 = p2[1];
                    v6--;
                    hash = p24 ^ ror(v7, 5);
                } while (v6 != 0);
            }
        }
        if ((v3 >> 1) - 1 >= 0) hash = name[(v3 >> 1) - 1] ^ ror(hash, 5);
        result = mTables.mFiles.findFileEntry((s32*)((s32)b7c + 0x48), (nn::fs::RomFsFileInfo*)((s32)b7c + 0xC), (nn::fs::RomFsEntryKey*)b7c, hash, name, field<s32>(b7c, 0x4) << 1);
        if ((result & (s32)0x80000000) < 0 && (s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) {
            const char16* directoryName = (const char16*)field<s32>(b7c, 0x8);
            s32 v9 = field<s32>(b7c, 0x4);
            s32 v10 = (s32)&directoryName[v9] - (s32)directoryName;
            s32 directoryHash = 0x75BCD15 ^ field<s32>(b7c, 0x0);
            s32 v12 = (v10 >> 1) - 1;
            if (v12 > 0) {
                const char16* p4 = &directoryName[-1];
                if (v10 << 0x1E >= 0) {
                    char16 p42 = p4[1];
                    p4 = &p4[1];
                    directoryHash = p42 ^ ror(directoryHash, 5);
                }
                char16 p43 = p4[1];
                s32 v13 = v12 >> 1;
                if (v13 != 0) {
                    do {
                        char16 p44 = p4[2];
                        p4 = &p4[2];
                        s32 v14 = p43 ^ ror(directoryHash, 5);
                        p43 = p4[1];
                        v13--;
                        directoryHash = p44 ^ ror(v14, 5);
                    } while (v13 != 0);
                }
            }
            if ((v10 >> 1) - 1 >= 0) directoryHash = directoryName[(v10 >> 1) - 1] ^ ror(directoryHash, 5);
            result = mTables.mDirectories.findDirectoryEntry((s32*)((s32)b7c + 0x4C), (nn::fs::RomFsDirectoryInfo*)((s32)b7c + 0x38), (nn::fs::RomFsEntryKey*)b7c, directoryHash, directoryName, v9 << 1);
            if ((result & (s32)0x80000000) >= 0) {
                result = (s32)(s32)0xE0C04702;
            } else if ((s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) {
                result = (s32)(s32)0xC8804470;
            }
        }
        if ((result & (s32)0x80000000) >= 0) {
            r4 = field<s32>(b7c, 0x10);
            r5 = field<s32>(b7c, 0x14);
            r8 = field<s32>(b7c, 0x18);
            va0 = field<s32>(b7c, 0x1C);
            result = 0;
        }
    }
    if ((s32)((u32)result >> 0x1F) == 0) {
        void* newFile = mFileHeap.allocate();
        if (newFile) {
            s32 bodyOffset = mBodyOffset;
            field<s32>(newFile, 0x0) = (s32)data_006EFA48;
            field<s32>(newFile, 0x14) = r5 + va0 + ((u32)(r4 + r8) < (u32)r8) + ((u32)(r4 + r8 + bodyOffset) < (u32)bodyOffset);
            field<s32>(newFile, 0x8) = bodyOffset + r4;
            field<s32>(newFile, 0x4) = (s32)this;
            field<s32>(newFile, 0xC) = r5 + ((u32)(bodyOffset + r4) < (u32)r4);
            field<s32>(newFile, 0x10) = r4 + r8 + bodyOffset;
            field<s32>(newFile, 0x18) = mPriority;
        }
        *outFile = (nn::fs::RomFsFile*)newFile;
        if (!newFile) {
            result = (s32)(s32)0xD8604659;
        } else {
            s32 priorityResult = vcall<s32>(newFile, 0x18, mPriority);
            result = (u32)priorityResult >> 0x1F;
            if (result != 0) {
                nn::fs::RomFsFile* outFile2 = *outFile;
                outFile2->destroy();
                *outFile = NULL;
                result = priorityResult;
            }
        }
    }
    return result;
}

s32 nn::fs::RomFsPathParser::initialize(const char16* path)
{
    const char16* next;
    s32 result;
    if (*path != 0x2F) {
        result = (s32)(s32)0xE0E046C9;
    } else {
        while (path[1] == 0x2F) {
            path = &path[1];
        }
        mNameStart = path;
        mNameEnd = path;
        mNext = &path[1];
        if (path[1] == 0x2F) {
            do {
                next = &mNext[1];
                mNext = next;
            } while (*next == 0x2F);
        }
        result = 0;
    }
    return result;
}

s32 nn::fs::RomFsPathParser::getNextDirectoryName(nn::fs::RomFsEntryName* out)
{
    char16 character;
    const char16* end;
    s32 result;
    const char16* p2;
    out->mLength = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    out->mName = mNameStart;
    const char16* next = mNext;
    s32 i = 0;
    mNameStart = next;
    for (;;) {
        character = next[i];
        if (character == 0x2F) break;
        if (character != 0) {
            i++;
            continue;
        }
        end = &next[i];
        mNameEnd = end;
        mIsFinished = true;
        mNext = end;
    L16:;
        result = 0;
        return result;
    }
    if ((u32)i >= 0x100) {
        result = (s32)(s32)0xE0E046C8;
        return result;
    }
    const char16* separator = &next[i];
    mNameEnd = separator;
    mNext = &separator[1];
    if (separator[1] == 0x2F) {
        do {
            p2 = &mNext[1];
            mNext = p2;
        } while (*p2 == 0x2F);
    }
    if (*mNext != 0) goto L16;
    mIsFinished = true;
    goto L16;
}

void nn::fs::RomFsPathParser::clear()
{
    mNameStart = NULL;
    mNameEnd = NULL;
    mNext = NULL;
    mIsFinished = false;
}

// Goes back in the path from a directory's name to its parent's, past "." and "..".
s32 nn::fs::getParentDirectoryName(nn::fs::RomFsEntryName* out, nn::fs::RomFsEntryName* name, const char16* path)
{
    char16 previous;
    s32 result;
    s32 length = name->mLength;
    const char16* nameStart = name->mName;
    s32 levels = 1;
    const char16* nameEnd = &nameStart[length - 1];
    if (length == 2 && *nameStart == 0x2E && nameStart[1] == 0x2E) levels = 2;
    if (nameStart > path) {
        const char16* position = &nameStart[-1];
        s32 partLength = 0;
        if (position >= path) {
            for (;;) {
                if (*position == 0x2F) {
                    if (partLength == 1) {
                        if (position[1] == 0x2E) levels++;
                    } else if (partLength == 2 && position[1] == 0x2E && position[2] == 0x2E) {
                        levels += 2;
                    }
                    if (levels == 0) break;
                    do {
                        previous = position[-1];
                        position = &position[-1];
                    } while (previous == 0x2F);
                    nameEnd = position;
                    partLength = 0;
                    levels--;
                }
                position = &position[-1];
                partLength++;
                if (path > position) goto L30;
            }
            nameStart = &position[1];
            goto L35;
        }
    L30:;
        if (levels != 0) {
            result = (s32)(s32)0xE0E046C9;
            return result;
        }
    L35:;
        if (position == path) nameStart = &path[1];
    }
    if (path >= nameEnd) {
        out->mLength = 0;
        out->mName = path;
    } else {
        out->mLength = ((s32)((u8*)nameEnd + -(s32)nameStart) >> 1) + 1;
        out->mName = nameStart;
    }
    result = 0;
    return result;
}

s32 nn::fs::RomFsPathParser::getAsFileName(nn::fs::RomFsEntryName* out)
{
    s32 result;
    s32 length = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    if ((u32)length <= 0x100) {
        out->mLength = length;
        out->mName = mNameStart;
        result = 0;
    } else {
        result = (s32)(s32)0xE0E046C7;
    }
    return result;
}

// Whether the path ends in a slash, "." or "..".
bool nn::fs::RomFsPathParser::isDirectoryPath()
{
    const char16* next = mNext;
    char16 character = *next;
    if ((character == 0 && next[-1] == 0x2F) || (character == 0x2E && next[1] == 0) || (character == 0x2E && next[1] == 0x2E && next[2] == 0)) return true;
    return false;
}

s32 nn::fs::RomFsPathParser::getAsDirectoryName(nn::fs::RomFsEntryName* out)
{
    s32 result;
    s32 length = (s32)((u8*)mNameEnd + -(s32)mNameStart) >> 1;
    if ((u32)length <= 0x100) {
        out->mLength = length;
        out->mName = mNameStart;
        result = 0;
    } else {
        result = (s32)(s32)0xE0E046C8;
    }
    return result;
}

s32 nn::fs::RomFsTable::findDirectoryEntry(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key, u32 hash, const char16* name, s32 nameSize)
{
    s32 entryName[64];
    s32 entry[6];
    s32 b3c[2];
    s32 v = 0;
    s32 bucketOffset = mBucketOffset[0];
    s32 bucketPosition = hash % mBucketNum << 2;
    s32 result = mBucketStorage->read(4, bucketOffset + bucketPosition, mBucketOffset[1] + ((u32)(bucketOffset + bucketPosition) < (u32)bucketPosition), b3c, 4);
    s32 v5 = result & (s32)0x80000000;
    if (v5 >= 0) {
        s32 position = field<s32>(b3c, 0x0);
        if (position != -1) {
            field<s32>(b3c, 0x4) = (u32)nameSize >> 1;
            for (;;) {
                s32 entryOffset = mEntryOffset[0];
                s32 entryNameSize = 0;
                s32 entryPositionHigh = mEntryOffset[1] + ((u32)(entryOffset + position) < (u32)position);
                s32 entryPosition = entryOffset + position;
                result = mEntryStorage->read(v5, entryOffset + position, entryPositionHigh, entry, 0x18);
                s32 v11 = (u32)result >> 0x1F;
                if (v11 == 0) {
                    entryNameSize = field<s32>(entry, 0x14);
                    if (entryNameSize != 0) {
                        result = mEntryStorage->read(v11, entryPosition + 0x18, entryPositionHigh + ((u32)(entryPosition + 0x18) < (u32)0x18), entryName, entryNameSize);
                        if ((s32)((u32)result >> 0x1F) != 0) goto L38;
                    }
                    result = 0;
                }
            L38:;
                if ((s32)((u32)result >> 0x1F) != 0) goto L4B;
                v5 = (s32)entryName;
                if (key->mParent == field<s32>(entry, 0x0) && nameSize == entryNameSize && wcsncmp(name, (const char16*)v5, field<s32>(b3c, 0x4)) == 0) break;
                position = field<s32>(entry, 0x10);
                if (position == -1) goto L4A;
            }
            result = 0;
            v = position;
            goto L4B;
        }
    L4A:;
        result = (s32)(s32)0xC880446F;
    }
L4B:;
    if ((result & (s32)0x80000000) >= 0) {
        *outPosition = v;
        copy<3>(outInfo, (void*)((s32)entry + 4));
        result = 0;
    }
    return result;
}

s32 nn::fs::RomFsTable::getDirectoryEntry(s32* outParent, nn::fs::RomFsDirectoryInfo* outInfo, void* nameBuffer, s32* outNameSize, s32 position)
{
    s32 entry[6];
    s32 entryOffset = mEntryOffset[0];
    s32 positionHigh = mEntryOffset[1] + ((u32)(entryOffset + position) < (u32)position);
    s32 result = mEntryStorage->read((s32)entry, entryOffset + position, positionHigh, entry, 0x18);
    s32 v4 = result & (s32)0x80000000;
    if (v4 >= 0) {
        if (nameBuffer && outNameSize) {
            *outNameSize = field<s32>(entry, 0x14);
            s32 nameSize = field<s32>(entry, 0x14);
            if (nameSize != 0) {
                result = mEntryStorage->read(v4, entryOffset + position + 0x18, positionHigh + ((u32)(entryOffset + position + 0x18) < (u32)0x18), nameBuffer, nameSize);
                if ((result & (s32)0x80000000) < 0) goto L26;
            }
        }
        result = 0;
    }
L26:;
    if ((result & (s32)0x80000000) >= 0) {
        *outParent = field<s32>(entry, 0x0);
        copy<3>(outInfo, (void*)((s32)entry + 4));
        result = 0;
    }
    return result;
}

s32 nn::fs::RomFsTable::findFileEntry(s32* outPosition, nn::fs::RomFsFileInfo* outInfo, nn::fs::RomFsEntryKey* key, u32 hash, const char16* name, s32 nameSize)
{
    s32 b190[87];
    field<s32>(b190, 0x148) = (s32)key;
    field<s32>(b190, 0x144) = 0;
    field<s32>(b190, 0x128) = (s32)name;
    s32 bucketOffset = mBucketOffset[0];
    s32 bucketPosition = hash % mBucketNum << 2;
    s32 result = mBucketStorage->read(4, bucketOffset + bucketPosition, mBucketOffset[1] + ((u32)(bucketOffset + bucketPosition) < (u32)bucketPosition), (void*)((s32)b190 + 0x14C), 4);
    if ((result & (s32)0x80000000) >= 0) {
        s32 position = field<s32>(b190, 0x14C);
        if (position != -1) {
            field<s32>(b190, 0x12C) = (u32)nameSize >> 1;
            for (;;) {
                s32 entryOffset = mEntryOffset[0];
                s32 entryPositionHigh = mEntryOffset[1] + ((u32)(entryOffset + position) < (u32)position);
                s32 entryNameSize = 0;
                s32 entryPosition = entryOffset + position;
                result = mEntryStorage->read(entryOffset, entryOffset + position, entryPositionHigh, (void*)((s32)b190 + 0x100), 32);
                s32 v9 = (u32)result >> 0x1F;
                if (v9 == 0) {
                    entryNameSize = field<s32>(b190, 0x11C);
                    if (entryNameSize != 0) {
                        result = mEntryStorage->read(v9, entryPosition + 32, entryPositionHigh + ((u32)(entryPosition + 32) < (u32)32), b190, entryNameSize);
                        if ((s32)((u32)result >> 0x1F) != 0) goto L39;
                    }
                    result = 0;
                }
            L39:;
                if ((s32)((u32)result >> 0x1F) != 0) goto L4C;
                s32 v11 = field<s32>(b190, 0x128);
                if (field<s32>(field<s32>(b190, 0x148), 0x0) == field<s32>(b190, 0x100) && nameSize == entryNameSize && wcsncmp((const char16*)v11, (const char16*)b190, field<s32>(b190, 0x12C)) == 0) break;
                position = field<s32>(b190, 0x118);
                if (position == -1) goto L4B;
            }
            result = 0;
            field<s32>(b190, 0x144) = position;
            goto L4C;
        }
    L4B:;
        result = (s32)(s32)0xC880446F;
    }
L4C:;
    if ((result & (s32)0x80000000) >= 0) {
        *outPosition = field<s32>(b190, 0x144);
        s32 v13 = field<s32>(b190, 0x104);
        s32 v15 = field<s32>(b190, 0x108);
        s32 v16 = field<s32>(b190, 0x10C);
        s32 v14 = field<s32>(b190, 0x110);
        outInfo->mSize[1] = field<s32>(b190, 0x114);
        outInfo->mNext = v13;
        outInfo->mOffset[0] = v15;
        outInfo->mOffset[1] = v16;
        outInfo->mSize[0] = v14;
        result = 0;
    }
    return result;
}

s32 nn::fs::RomFsTables::getParentDirectory(s32* outPosition, nn::fs::RomFsEntryKey* outKey, nn::fs::RomFsDirectoryInfo* outInfo, s32 parent, s32 nameLength, const char16* name, const char16* path)
{
    s32 grandParent;
    nn::fs::RomFsDirectoryInfo info;
    s32 args[] = { parent, nameLength, (s32)name, (s32)path };
    const char16* p = (const char16*)field<s32>(args, 0xC);
    s32 result = ((nn::fs::RomFsTable*)this)->getDirectoryEntry(&grandParent, &info, NULL, NULL, field<s32>(args, 0x0));
    if ((result & (s32)0x80000000) >= 0) {
        outKey->mParent = grandParent;
        result = nn::fs::getParentDirectoryName(&outKey->mName, (nn::fs::RomFsEntryName*)((s32)args + 4), p);
        if ((result & (s32)0x80000000) >= 0) {
            result = getDirectory(outPosition, outInfo, outKey);
            if ((result & (s32)0x80000000) >= 0) result = 0;
        }
    }
    return result;
}

// Goes down the path, directory by directory, and gives the key of what stands at its end.
s32 nn::fs::RomFsTables::findPath(nn::fs::RomFsEntryKey* outParentKey, nn::fs::RomFsDirectoryInfo* outParentInfo, nn::fs::RomFsEntryKey* outKey, s32 isDirectory, const char16* path)
{
    s32 ba8[29];
    s32 v11;
    ((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->clear();
    s32 result = ((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->initialize(path);
    if ((result & (s32)0x80000000) >= 0) {
        s32 directory_ = 0;
        field<s32>(ba8, 0x5C) = (s32)this;
        field<s32>(ba8, 0x34) = (s32)ba8 + 64;
        field<s32>(ba8, 0x18) = (s32)outParentInfo;
        field<s32>(ba8, 0xC) = directory_;
        field<s32>(ba8, 0x0) = directory_;
        result = ((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->getNextDirectoryName((nn::fs::RomFsEntryName*)((s32)ba8 + 4));
        if ((result & (s32)0x80000000) >= 0) {
            result = ((nn::fs::RomFsTables*)field<s32>(ba8, 0x5C))->getDirectory((s32*)((s32)ba8 + 0xC), (nn::fs::RomFsDirectoryInfo*)((s32)ba8 + 0x50), (nn::fs::RomFsEntryKey*)ba8);
            if ((result & (s32)0x80000000) >= 0) {
            L68:;
                for (;;) {
                    field<s32>(ba8, 0x14) = field<s32>(ba8, 0xC);
                    while (field<s8>(field<s32>(ba8, 0x34), 0xC) == 0) {
                        s32 previousParent = field<s32>(ba8, 0x0);
                        s32 previousLength = field<s32>(ba8, 0x4);
                        s32 previousName = field<s32>(ba8, 0x8);
                        result = ((nn::fs::RomFsPathParser*)field<s32>(ba8, 0x34))->getNextDirectoryName((nn::fs::RomFsEntryName*)((s32)ba8 + 4));
                        if ((s32)((u32)result >> 0x1F) != 0) goto L31;
                        if (field<s32>(ba8, 0x4) == 1 && field<u16>(field<s32>(ba8, 0x8), 0x0) == 0x2E) {
                            field<s32>(ba8, 0x0) = previousParent;
                            field<s32>(ba8, 0x4) = previousLength;
                            field<s32>(ba8, 0x8) = previousName;
                        } else {
                            if (field<s32>(ba8, 0x4) != 2 || field<u16>(field<s32>(ba8, 0x8), 0x0) != 0x2E || field<u16>(field<s32>(ba8, 0x8), 0x2) != 0x2E) {
                                field<s32>(ba8, 0x0) = field<s32>(ba8, 0x14);
                                result = ((nn::fs::RomFsTables*)field<s32>(ba8, 0x5C))->getDirectory((s32*)((s32)ba8 + 0xC), (nn::fs::RomFsDirectoryInfo*)((s32)ba8 + 0x50), (nn::fs::RomFsEntryKey*)ba8);
                                if ((s32)((u32)result >> 0x1F) != 0) goto L31;
                                goto L68;
                            }
                            if (field<s32>(ba8, 0x14) == 0) {
                                result = (s32)(s32)0xE0C04702;
                                goto L31;
                            }
                            s32 v7 = field<s32>(ba8, 0x4);
                            s32 v8 = field<s32>(ba8, 0x8);
                            field<s32>(ba8, 0x64) = (s32)path;
                            field<s32>(ba8, 0x38) = (s32)ba8 + 0x14;
                            nn::fs::RomFsTable* romFsTable = (nn::fs::RomFsTable*)field<s32>(ba8, 0x5C);
                            s32 v9 = field<s32>(ba8, 0x0);
                            field<s32>(ba8, 0x2C) = v7;
                            field<s32>(ba8, 0x30) = v8;
                            result = romFsTable->getDirectoryEntry((s32*)((s32)ba8 + 0x60), (nn::fs::RomFsDirectoryInfo*)((s32)ba8 + 0x68), NULL, NULL, v9);
                            if ((result & (s32)0x80000000) >= 0) {
                                field<s32>(ba8, 0x0) = field<s32>(ba8, 0x60);
                                result = nn::fs::getParentDirectoryName((nn::fs::RomFsEntryName*)((s32)ba8 + 4), (nn::fs::RomFsEntryName*)((s32)ba8 + 0x2C), (const char16*)field<s32>(ba8, 0x64));
                                if ((result & (s32)0x80000000) >= 0) {
                                    result = ((nn::fs::RomFsTables*)romFsTable)->getDirectory((s32*)field<s32>(ba8, 0x38), (nn::fs::RomFsDirectoryInfo*)((s32)ba8 + 0x50), (nn::fs::RomFsEntryKey*)ba8);
                                    if ((result & (s32)0x80000000) >= 0) result = 0;
                                }
                            }
                            if ((s32)((u32)result >> 0x1F) != 0) goto L31;
                        }
                    }
                    v11 = field<s32>(ba8, 0x18);
                    directory_ = field<s32>(ba8, 0x14);
                    copy<3>(outParentKey, ba8);
                    copy<3>((void*)v11, (void*)((s32)ba8 + 0x50));
                    result = 0;
                    goto L31;
                }
                v11 = field<s32>(ba8, 0x18);
                directory_ = field<s32>(ba8, 0x14);
                copy<3>(outParentKey, ba8);
                copy<3>((void*)v11, (void*)((s32)ba8 + 0x50));
                result = 0;
            }
        }
    L31:;
        if ((result & (s32)0x80000000) >= 0) {
            if (isDirectory != 0) {
                result = ((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->getAsDirectoryName((nn::fs::RomFsEntryName*)((s32)ba8 + 8));
                if ((result & (s32)0x80000000) < 0) return result;
                s32 nameLength = field<s32>(ba8, 0x8);
                if (nameLength == 1) {
                    if (field<u16>(field<s32>(ba8, 0xC), 0x0) == 0x2E) {
                        const char16* name = outParentKey->mName.mName;
                        s32 parent = outParentKey->mParent;
                        s32 length = outParentKey->mName.mLength;
                        outKey->mName.mName = name;
                        outKey->mParent = parent;
                        outKey->mName.mLength = length;
                        if (parent == 0) return 0;
                        field<s32>(ba8, 0x0) = (s32)name;
                        field<s32>(ba8, 0x4) = (s32)path;
                        result = getParentDirectory((s32*)((s32)ba8 + 16), outParentKey, outParentInfo, parent, length, (const char16*)field<s32>(ba8, 0x0), (const char16*)field<s32>(ba8, 0x4));
                        if ((result & (s32)0x80000000) < 0) return result;
                        return 0;
                    }
                } else if (nameLength == 2 && field<u16>(field<s32>(ba8, 0xC), 0x0) == 0x2E && field<u16>(field<s32>(ba8, 0xC), 0x2) == 0x2E) {
                    if (directory_ == 0) goto LE2;
                    field<s32>(ba8, 0x4) = (s32)path;
                    s32 v14 = outParentKey->mName.mLength;
                    field<s32>(ba8, 0x0) = (s32)outParentKey->mName.mName;
                    result = getParentDirectory((s32*)((s32)ba8 + 16), outKey, (nn::fs::RomFsDirectoryInfo*)((s32)ba8 + 0x14), outParentKey->mParent, v14, (const char16*)field<s32>(ba8, 0x0), (const char16*)field<s32>(ba8, 0x4));
                    if ((result & (s32)0x80000000) < 0) return result;
                    s32 parent2 = outKey->mParent;
                    if (parent2 == 0) return 0;
                    field<s32>(ba8, 0x4) = (s32)path;
                    s32 v15 = outKey->mName.mLength;
                    field<s32>(ba8, 0x0) = (s32)outKey->mName.mName;
                    result = getParentDirectory((s32*)((s32)ba8 + 16), outParentKey, outParentInfo, parent2, v15, (const char16*)field<s32>(ba8, 0x0), (const char16*)field<s32>(ba8, 0x4));
                    if ((result & (s32)0x80000000) < 0) return result;
                    return 0;
                }
                s32 v16 = field<s32>(ba8, 0x8);
                s32 v17 = field<s32>(ba8, 0xC);
                outKey->mName.mLength = v16;
                outKey->mName.mName = (const char16*)v17;
                if (v16 == 0) directory_ = 0;
                outKey->mParent = directory_;
                return 0;
            }
            if (!((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->isDirectoryPath()) {
                outKey->mParent = directory_;
                result = ((nn::fs::RomFsPathParser*)((s32)ba8 + 64))->getAsFileName(&outKey->mName);
                if ((result & (s32)0x80000000) < 0) return result;
                return 0;
            }
        LE2:;
            result = (s32)(s32)0xE0C04702;
            return result;
        }
    }
    return result;
}

s32 nn::fs::RomFsTables::getDirectory(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key)
{
    nn::fs::RomFsFileInfo fileInfo;
    s32 filePosition;
    const char16* name = key->mName.mName;
    s32 length = key->mName.mLength;
    s32 nameSize = (s32)&name[length] - (s32)name;
    s32 hash = key->mParent ^ 0x75BCD15;
    s32 v3 = (nameSize >> 1) - 1;
    if (v3 > 0) {
        const char16* p = &name[-1];
        if (nameSize << 0x1E >= 0) {
            char16 p2 = p[1];
            p = &p[1];
            hash = p2 ^ ror(hash, 5);
        }
        s32 v4 = v3 >> 1;
        char16 p3 = p[1];
        if (v4 != 0) {
            do {
                char16 p4 = p[2];
                p = &p[2];
                s32 v5 = p3 ^ ror(hash, 5);
                p3 = p[1];
                v4--;
                hash = p4 ^ ror(v5, 5);
            } while (v4 != 0);
        }
    }
    if ((nameSize >> 1) - 1 >= 0) hash = name[(nameSize >> 1) - 1] ^ ror(hash, 5);
    s32 result = ((nn::fs::RomFsTable*)this)->findDirectoryEntry(outPosition, outInfo, key, hash, name, length << 1);
    if ((result & (s32)0x80000000) < 0 && (s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) {
        s32 length2 = key->mName.mLength;
        const char16* name2 = key->mName.mName;
        s32 fileHash = key->mParent ^ 0x75BCD15;
        s32 fileNameSize = (s32)&name2[length2] - (s32)name2;
        s32 v10 = (fileNameSize >> 1) - 1;
        if (v10 > 0) {
            const char16* p5 = &name2[-1];
            if (fileNameSize << 0x1E >= 0) {
                char16 p52 = p5[1];
                p5 = &p5[1];
                fileHash = p52 ^ ror(fileHash, 5);
            }
            char16 p53 = p5[1];
            s32 v11 = v10 >> 1;
            if (v11 != 0) {
                do {
                    char16 p54 = p5[2];
                    p5 = &p5[2];
                    s32 v12 = p53 ^ ror(fileHash, 5);
                    p53 = p5[1];
                    v11--;
                    fileHash = p54 ^ ror(v12, 5);
                } while (v11 != 0);
            }
        }
        if ((fileNameSize >> 1) - 1 >= 0) fileHash = name2[(fileNameSize >> 1) - 1] ^ ror(fileHash, 5);
        result = mFiles.findFileEntry(&filePosition, &fileInfo, key, fileHash, name2, length2 << 1);
        if ((result & (s32)0x80000000) >= 0) {
            result = (s32)(s32)0xE0C04702;
        } else if ((s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) == 0x6F) {
            result = (s32)(s32)0xC8804471;
        }
    }
    return result;
}
