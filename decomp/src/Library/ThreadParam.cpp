#include "Library/ThreadParam.hpp"

#include "Library/FileLatency.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

void* nn::fs::findArchive(const char16* path)
{
    nn::fs::ArchiveEntry* found;
    s32 v4;
    s32 v5;
    void* archive;
    s32 nameLow = 0;
    s32 nameHigh = nameLow;
    s32 length = nameLow;
    for (;;) {
        char16 character = path[length];
        v4 = character;
        v5 = 0x3A;
        if (v4 == v5) break;
        length++;
        s32 shiftedHigh = (u32)nameLow >> 0x18 | nameHigh << 8;
        v4 = length;
        v5 = 8;
        nameLow = (s8)character | nameLow << 8;
        nameHigh = shiftedHigh | (s8)character >> 0x1F;
        if (v4 >= v5) {
            nameLow = 0;
            nameHigh = nameLow;
            break;
        }
    }
    s32 v7 = ((u32)v4 >= (u32)v5);
    s32 isNamed = nameLow | nameHigh;
    if (isNamed != 0) {
        s32 entry = 0;
        nn::fs::ArchiveEntry* archiveEntry = &sArchiveEntries[entry];
        s32 v10 = (v7 != 0);
        s32 difference = archiveEntry->mName[0] ^ nameLow | archiveEntry->mName[1] ^ nameHigh;
        if (difference != 0) {
            while ((field<s32>(archiveEntry, 0x14) ^ nameHigh | field<s32>(archiveEntry, 0x10) ^ nameLow) != 0) {
                entry += 2;
                s32 v12 = entry;
                if (v12 >= 32) goto L2F;
                archiveEntry = &sArchiveEntries[entry];
                v10 = ((u32)v12 >= 32);
                difference = archiveEntry->mName[0] ^ nameLow | archiveEntry->mName[1] ^ nameHigh;
                if (difference == 0) goto L1E;
            }
            found = &sArchiveEntries[entry + 1];
            goto L28;
        }
    L1E:;
        found = &sArchiveEntries[entry];
    L28:;
        if (found) {
            archive = found->mArchive;
            return archive;
        }
    }
L2F:;
    archive = NULL;
    return archive;
}

// Puts what a new thread's function will be called with on that thread's stack.
void nn::os::copyThreadParam(s32* param, s32* copy)
{
    if (copy) *copy = *param;
}

// The same for a function that gets a pointer.
void nn::os::copyThreadParamPointer(void** param, void** copy)
{
    if (copy) *copy = *param;
}

void nn::os::callThreadFunction(s32 function, s32* param)
{
    ((void (*)(s32, s32))function)(*param, (s32)param);
}

void nn::os::destroyThreadParam(void* param)
{

}

bool sead::BlockingQueue::tryPop(s32* out)
{
    mLock.enter();
    if (mNum <= 0) {
        mLock.leave();
        return false;
    }
    *out = mBuffer[mFirst];
    mFirst = (u32)(mFirst + 1) % (u32)mCapacity;
    mNum--;
    if (mWaitingPushNum > 0) mRoomSemaphore.release(1);
    mLock.leave();
    return true;
}
