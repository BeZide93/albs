#include "System/ThreadLocalStorage.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/FileLatency.hpp"
#include "Library/OpenFileDirectly.hpp"
#include "Library/RomFsArchive.hpp"
#include "Library/ServerFile.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/HeapFunctions.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

void func_0010E704(s32, s32, s32, s32);
void func_0010EAA0(s32, s32, s32, s32);

s32 sead::ThreadLocalStorage::getValue()
{
    return field<s32>(tls(), mSlot * 4);
}

// The heap that an address lies in, or NULL.
sead::Heap* sead::HeapMgr::findContainHeap(void* address)
{
    sead::Heap* found;
    sead::Heap** independentHeap;
    sead::Heap** independentHeapsEnd;
    sHeapTreeLock.lock();
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        s32 currentThread = sThreadMgr2->mCurrentThread.getValue();
        if (currentThread != 0) {
            sead::Heap* currentHeap = (sead::Heap*)field<s32>(currentThread, 0x68);
            if (currentHeap) {
                sead::Heap* foundInCurrent = ::findContainHeap(currentHeap, address);
                if (foundInCurrent) {
                    sHeapTreeLock.unlock();
                    return foundInCurrent;
                }
            }
        }
    }
    sead::Heap** rootHeap = sHeapMgrRootHeaps;
    sead::Heap** rootHeapsEnd = &rootHeap[sRootHeapNum];
    while (rootHeap != rootHeapsEnd) {
        found = ::findContainHeap(*rootHeap, address);
        if (found) goto L33;
        rootHeap = &rootHeap[1];
    }
    independentHeap = sIndependentHeaps;
    independentHeapsEnd = &independentHeap[sIndependentHeapNum];
    while (independentHeap != independentHeapsEnd) {
        found = ::findContainHeap(*independentHeap, address);
        if (found) goto L33;
        independentHeap = &independentHeap[1];
    }
    sHeapTreeLock.unlock();
    return NULL;
L33:;
    sHeapTreeLock.unlock();
    return found;
}

// Called when the game's state is put together for saving.
void MiniGameMgr::writeSaveData(void* dest)
{
    memcpy(dest, (void*)mRecords, 0x60);
}

// The compiler library's memcpy. If the destination is not on a word boundary while the source is, 0010E524 goes on.
void copyMemory(void* dest, void* src, u32 size)
{
    u32 v = size;
    if (v <= 8) {
        if ((s32)v == 8) {
            s32 v31 = field<s32>(src, 0x4);
            field<s32>(dest, 0x0) = field<s32>(src, 0x0);
            field<s32>(dest, 0x4) = v31;
            return;
        }
        u32 v32 = size;
        if (v32 > 4) {
            u32 v33 = size;
            if ((s32)v33 == 6) {
                u16 v34 = field<u16>(src, 0x4);
                field<s32>(dest, 0x0) = field<s32>(src, 0x0);
                field<u16>(dest, 0x4) = v34;
                return;
            }
            if (v33 < 6) {
                u8 v35 = field<u8>(src, 0x4);
                field<s32>(dest, 0x0) = field<s32>(src, 0x0);
                field<u8>(dest, 0x4) = v35;
                return;
            }
            u16 v36 = field<u16>(src, 0x4);
            field<s32>(dest, 0x0) = field<s32>(src, 0x0);
            u8 v37 = field<u8>(src, 0x6);
            field<u16>(dest, 0x4) = v36;
            field<u8>(dest, 0x6) = v37;
            return;
        }
        if ((s32)v32 == 4) {
            field<s32>(dest, 0x0) = field<s32>(src, 0x0);
            return;
        }
        u32 v38 = size;
        if (v38 < 2) {
            if (size >= 1) {
                u8 v39 = field<u8>(src, 0x0);
                src = (u8*)src + 0x1;
                field<u8>(dest, 0x0) = v39;
                dest = (u8*)dest + 0x1;
            }
            return;
        }
        if ((s32)v38 == 2) {
            field<u16>(dest, 0x0) = field<u16>(src, 0x0);
            return;
        }
        u8 v40 = field<u8>(src, 0x2);
        field<u16>(dest, 0x0) = field<u16>(src, 0x0);
        field<u8>(dest, 0x2) = v40;
        return;
    }
    s32 v2 = (s32)src & 1;
    if (v2 != 0) {
        size = (s32)size - 1;
        u8 v3 = field<u8>(src, 0x0);
        src = (u8*)src + 0x1;
        field<u8>(dest, 0x0) = v3;
        dest = (u8*)dest + 0x1;
    }
    s32 v4 = (s32)src & 2;
    s32 v5 = ((v >= 8) != 0);
    if (v4 != 0) {
        size = (s32)size - 2;
        u8 v6 = field<u8>(src, 0x0);
        u8 v7 = field<u8>(src, 0x1);
        src = (u8*)src + 0x2;
        field<u8>(dest, 0x0) = v6;
        field<u8>(dest, 0x1) = v7;
        dest = (u8*)dest + 0x2;
    }
    s32 v8 = (s32)dest & 3;
    if (v8 != 0) {
        copyMemoryToOffset1(dest, src, size, v8);
        return;
    }
    s32 v11 = (s32)size - 32;
    while ((u32)(v11 + 32) >= 32) {
        s32 v12 = field<s32>(src, 0x0);
        s32 v13 = field<s32>(src, 0x4);
        s32 v14 = field<s32>(src, 0x8);
        s32 v15 = field<s32>(src, 0xC);
        s32 v18 = field<s32>(src, 0x10);
        s32 v19 = field<s32>(src, 0x14);
        s32 v16 = field<s32>(src, 0x18);
        s32 v17 = field<s32>(src, 0x1C);
        src = (u8*)src + 0x20;
        v11 -= 32;
        field<s32>(dest, 0x0) = v12;
        field<s32>(dest, 0x4) = v13;
        field<s32>(dest, 0x8) = v14;
        field<s32>(dest, 0xC) = v15;
        field<s32>(dest, 0x10) = v18;
        field<s32>(dest, 0x14) = v19;
        field<s32>(dest, 0x18) = v16;
        field<s32>(dest, 0x1C) = v17;
        dest = (u8*)dest + 0x20;
    }
    s32 v20 = (u32)v11 >> 4 & 1;
    s32 v21 = v11 << 0x1C;
    if (v20 != 0) {
        v8 = field<s32>(src, 0x0);
        s32 v24 = field<s32>(src, 0x4);
        s32 v22 = field<s32>(src, 0x8);
        s32 v23 = field<s32>(src, 0xC);
        src = (u8*)src + 0x10;
        field<s32>(dest, 0x0) = v8;
        field<s32>(dest, 0x4) = v24;
        field<s32>(dest, 0x8) = v22;
        field<s32>(dest, 0xC) = v23;
        dest = (u8*)dest + 0x10;
    }
    if (v21 < 0) {
        v8 = field<s32>(src, 0x0);
        s32 v25 = field<s32>(src, 0x4);
        src = (u8*)src + 0x8;
        field<s32>(dest, 0x0) = v8;
        field<s32>(dest, 0x4) = v25;
        dest = (u8*)dest + 0x8;
    }
    s32 v26 = (u32)v11 >> 2 & 1;
    s32 v27 = v11 << 0x1E;
    if (v26 != 0) {
        v8 = field<s32>(src, 0x0);
        src = (u8*)src + 0x4;
        field<s32>(dest, 0x0) = v8;
        dest = (u8*)dest + 0x4;
    }
    if (v27 == 0) return;
    s32 v29 = v11 << 0x1F;
    s32 v28 = (u32)v11 >> 1 & 1;
    s32 v30 = v29;
    if (v28 != 0) {
        v8 = field<u16>(src, 0x0);
        src = (u8*)src + 0x2;
    }
    if (v30 < 0) {
        v29 = field<u8>(src, 0x0);
        src = (u8*)src + 0x1;
    }
    if (v28 != 0) {
        field<u16>(dest, 0x0) = v8;
        dest = (u8*)dest + 0x2;
    }
    if (v30 < 0) {
        field<u8>(dest, 0x0) = v29;
        dest = (u8*)dest + 0x1;
    }
}

// Copies whole words to a destination one byte past a word boundary; hands on what is two or three bytes past one.
// Copies to a place that is 1 to 3 bytes after a multiple of 4: each word gets its first bytes from the word before.
void copyMemoryToOffset1(void* dest, void* src, s32 size, u32 destOffset)
{
    u32* to = (u32*)((u32)dest & ~3);
    if (destOffset == 2) {
        copyMemoryToOffset2(to, src, size);
        return;
    }
    if (destOffset > 2) {
        copyMemoryToOffset3(to, src, size);
        return;
    }

    const u32* from = (const u32*)src;
    u32 kept = *to & 0xFF;
    for (; size >= 4; size -= 4) {
        u32 word = *from++;
        *to++ = kept | word << 8;
        kept = word >> 24;
    }

    // The byte that is kept and what is left.
    const u8* lastFrom = (const u8*)from - 1;
    u8* lastTo = (u8*)to;
    for (size = (size + 1) & 7; size != 0; --size) *lastTo++ = *lastFrom++;
}

void copyMemoryToOffset2(void* dest, void* src, s32 size)
{
    s32 r3;
    s32 v = (u16)field<s32>(dest, 0x0);
    s32 v2 = size - 32;
    while (v2 + 32 >= 32) {
        s32 v5 = field<s32>(src, 0x0);
        s32 v6 = field<s32>(src, 0x4);
        s32 v7 = field<s32>(src, 0x8);
        s32 v8 = field<s32>(src, 0xC);
        s32 v9 = field<s32>(src, 0x10);
        s32 v10 = field<s32>(src, 0x14);
        s32 v3 = field<s32>(src, 0x18);
        s32 v4 = field<s32>(src, 0x1C);
        src = (u8*)src + 0x20;
        s32 v11 = v | v5 << 16;
        r3 = (u32)v3 >> 16;
        v = (u32)v4 >> 16;
        field<s32>(dest, 0x0) = v11;
        field<s32>(dest, 0x4) = (u32)v5 >> 16 | v6 << 16;
        field<s32>(dest, 0x8) = (u32)v6 >> 16 | v7 << 16;
        field<s32>(dest, 0xC) = (u32)v7 >> 16 | v8 << 16;
        field<s32>(dest, 0x10) = (u32)v8 >> 16 | v9 << 16;
        field<s32>(dest, 0x14) = (u32)v9 >> 16 | v10 << 16;
        field<s32>(dest, 0x18) = (u32)v10 >> 16 | v3 << 16;
        field<s32>(dest, 0x1C) = r3 | v4 << 16;
        dest = (u8*)dest + 0x20;
        v2 -= 32;
    }
    s32 v12 = v2 + 0x1C;
    while (v12 + 4 >= 4) {
        r3 = field<s32>(src, 0x0);
        src = (u8*)src + 0x4;
        field<s32>(dest, 0x0) = v | r3 << 16;
        dest = (u8*)dest + 0x4;
        v = (u32)r3 >> 16;
        v12 -= 4;
    }
    func_0010E704((s32)dest, (s32)((u8*)src + -0x2), v12 + 6, r3);
}

void copyMemoryToOffset3(void* dest, void* src, s32 size)
{
    s32 v = field<s32>(dest, 0x0) & 0xFFFFFF;
    s32 v2 = size - 32;
    while (v2 + 32 >= 32) {
        s32 v5 = field<s32>(src, 0x0);
        s32 v6 = field<s32>(src, 0x4);
        s32 v7 = field<s32>(src, 0x8);
        s32 v8 = field<s32>(src, 0xC);
        s32 v9 = field<s32>(src, 0x10);
        s32 v10 = field<s32>(src, 0x14);
        s32 v3 = field<s32>(src, 0x18);
        s32 v4 = field<s32>(src, 0x1C);
        src = (u8*)src + 0x20;
        s32 v11 = v | v5 << 0x18;
        v = (u32)v4 >> 8;
        field<s32>(dest, 0x0) = v11;
        field<s32>(dest, 0x4) = (u32)v5 >> 8 | v6 << 0x18;
        field<s32>(dest, 0x8) = (u32)v6 >> 8 | v7 << 0x18;
        field<s32>(dest, 0xC) = (u32)v7 >> 8 | v8 << 0x18;
        field<s32>(dest, 0x10) = (u32)v8 >> 8 | v9 << 0x18;
        field<s32>(dest, 0x14) = (u32)v9 >> 8 | v10 << 0x18;
        field<s32>(dest, 0x18) = (u32)v10 >> 8 | v3 << 0x18;
        field<s32>(dest, 0x1C) = (u32)v3 >> 8 | v4 << 0x18;
        dest = (u8*)dest + 0x20;
        v2 -= 32;
    }
    s32 v12 = v2 + 0x1C;
    while (v12 + 4 >= 4) {
        s32 v13 = field<s32>(src, 0x0);
        src = (u8*)src + 0x4;
        field<s32>(dest, 0x0) = v | v13 << 0x18;
        dest = (u8*)dest + 0x4;
        v = (u32)v13 >> 8;
        v12 -= 4;
    }
    s32 v14 = (s32)((u8*)src + -0x3);
    s32 v15 = v12 + 7;
    if ((v15 & 4) != 0) {
        u8 v16 = field<u8>(v14, 0x1);
        field<u8>(dest, 0x0) = field<u8>(v14, 0x0);
        field<u8>(dest, 0x1) = v16;
        u8 v17 = field<u8>(v14, 0x2);
        u8 v18 = field<u8>(v14, 0x3);
        v14 += 4;
        field<u8>(dest, 0x2) = v17;
        field<u8>(dest, 0x3) = v18;
        dest = (u8*)dest + 0x4;
    }
    if ((v15 & 2) != 0) {
        u8 v19 = field<u8>(v14, 0x0);
        u8 v20 = field<u8>(v14, 0x1);
        v14 += 2;
        field<u8>(dest, 0x0) = v19;
        field<u8>(dest, 0x1) = v20;
        dest = (u8*)dest + 0x2;
    }
    if ((v15 & 1) != 0) {
        u8 v21 = field<u8>(v14, 0x0);
        v14++;
        field<u8>(dest, 0x0) = v21;
        dest = (u8*)dest + 0x1;
    }
}

// The compiler library's memmove: copies backward if the areas overlap.
void moveMemory(void* dest, void* src, u32 size)
{
    if (dest < src || size <= (u32)dest - (u32)src) {
        copyMemory(dest, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dest + size;
    u8* from = (u8*)src + size;
    if (size > 8) {
        if (((u32)from & 2) != 0) {
            *--to = *--from;
            *--to = *--from;
            size -= 2;
        }
        if (((u32)from & 1) != 0) {
            *--to = *--from;
            --size;
        }
        u32 destOffset = (u32)to & 3;
        if (destOffset != 0) {
            moveMemoryToOffset1(to, from, size, destOffset);
            return;
        }
        for (; size >= 32; size -= 32) {
            to -= 32;
            from -= 32;
            copy<8>(to, from);
        }
    }
    for (; size != 0; --size) *--to = *--from;
}

// Copies whole words backward, to a destination that ends one byte past a word boundary; hands on what ends two or three bytes past one.
// Moves to an end that is 1 to 3 bytes after a multiple of 4: each word gets its last bytes from the word after it.
void moveMemoryToOffset1(void* destEnd, void* srcEnd, s32 size, u32 destOffset)
{
    u32* to = (u32*)((u32)destEnd & ~3);
    if (destOffset == 2) {
        moveMemoryToOffset2(to, srcEnd, size);
        return;
    }
    if (destOffset > 2) {
        moveMemoryToOffset3(to, srcEnd, size);
        return;
    }

    const u32* from = (const u32*)srcEnd;
    u32 kept = *to & ~0xFF;
    for (; size >= 4; size -= 4) {
        u32 word = *--from;
        *to-- = kept | word >> 24;
        kept = word << 8;
    }

    // The three bytes that are kept and what is left.
    const u8* lastFrom = (const u8*)from + 3;
    u8* lastTo = (u8*)(to + 1);
    for (size = (size + 3) & 7; size != 0; --size) *--lastTo = *--lastFrom;
}

void moveMemoryToOffset2(void* destEnd, void* srcEnd, s32 size)
{
    s32 r3;
    s32 v = (u32)field<s32>(destEnd, 0x0) >> 16 << 16;
    s32 v2 = size - 32;
    while (v2 + 32 >= 32) {
        s32 v5 = field<s32>(srcEnd, -0x20);
        s32 v6 = field<s32>(srcEnd, -0x1C);
        s32 v7 = field<s32>(srcEnd, -0x18);
        s32 v8 = field<s32>(srcEnd, -0x14);
        s32 v9 = field<s32>(srcEnd, -0x10);
        s32 v10 = field<s32>(srcEnd, -0xC);
        s32 v3 = field<s32>(srcEnd, -0x8);
        s32 v4 = field<s32>(srcEnd, -0x4);
        srcEnd = (u8*)srcEnd + -0x20;
        s32 v11 = v | (u32)v4 >> 16;
        r3 = v6 << 16;
        v = v5 << 16;
        field<s32>(destEnd, -0x1C) = r3 | (u32)v5 >> 16;
        field<s32>(destEnd, -0x18) = v7 << 16 | (u32)v6 >> 16;
        field<s32>(destEnd, -0x14) = v8 << 16 | (u32)v7 >> 16;
        field<s32>(destEnd, -0x10) = v9 << 16 | (u32)v8 >> 16;
        field<s32>(destEnd, -0xC) = v10 << 16 | (u32)v9 >> 16;
        field<s32>(destEnd, -0x8) = v3 << 16 | (u32)v10 >> 16;
        field<s32>(destEnd, -0x4) = v4 << 16 | (u32)v3 >> 16;
        field<s32>(destEnd, 0x0) = v11;
        destEnd = (u8*)destEnd + -0x20;
        v2 -= 32;
    }
    s32 v12 = v2 + 0x1C;
    while (v12 + 4 >= 4) {
        r3 = field<s32>(srcEnd, -0x4);
        srcEnd = (u8*)srcEnd + -0x4;
        field<s32>(destEnd, 0x0) = v | (u32)r3 >> 16;
        destEnd = (u8*)destEnd + -0x4;
        v = r3 << 16;
        v12 -= 4;
    }
    func_0010EAA0((s32)((u8*)destEnd + 0x4), (s32)((u8*)srcEnd + 0x2), v12 + 6, r3);
}

void moveMemoryToOffset3(void* destEnd, void* srcEnd, s32 size)
{
    s32 v = (u32)field<s32>(destEnd, 0x0) >> 0x18 << 0x18;
    s32 v2 = size - 32;
    while (v2 + 32 >= 32) {
        s32 v5 = field<s32>(srcEnd, -0x20);
        s32 v6 = field<s32>(srcEnd, -0x1C);
        s32 v7 = field<s32>(srcEnd, -0x18);
        s32 v8 = field<s32>(srcEnd, -0x14);
        s32 v9 = field<s32>(srcEnd, -0x10);
        s32 v10 = field<s32>(srcEnd, -0xC);
        s32 v3 = field<s32>(srcEnd, -0x8);
        s32 v4 = field<s32>(srcEnd, -0x4);
        srcEnd = (u8*)srcEnd + -0x20;
        s32 v11 = v | (u32)v4 >> 8;
        v = v5 << 0x18;
        field<s32>(destEnd, -0x1C) = v6 << 0x18 | (u32)v5 >> 8;
        field<s32>(destEnd, -0x18) = v7 << 0x18 | (u32)v6 >> 8;
        field<s32>(destEnd, -0x14) = v8 << 0x18 | (u32)v7 >> 8;
        field<s32>(destEnd, -0x10) = v9 << 0x18 | (u32)v8 >> 8;
        field<s32>(destEnd, -0xC) = v10 << 0x18 | (u32)v9 >> 8;
        field<s32>(destEnd, -0x8) = v3 << 0x18 | (u32)v10 >> 8;
        field<s32>(destEnd, -0x4) = v4 << 0x18 | (u32)v3 >> 8;
        field<s32>(destEnd, 0x0) = v11;
        destEnd = (u8*)destEnd + -0x20;
        v2 -= 32;
    }
    s32 v12 = v2 + 0x1C;
    while (v12 + 4 >= 4) {
        s32 v13 = field<s32>(srcEnd, -0x4);
        srcEnd = (u8*)srcEnd + -0x4;
        field<s32>(destEnd, 0x0) = v | (u32)v13 >> 8;
        destEnd = (u8*)destEnd + -0x4;
        v = v13 << 0x18;
        v12 -= 4;
    }
    s32 v14 = (s32)((u8*)destEnd + 0x4);
    s32 v15 = (s32)((u8*)srcEnd + 0x1);
    s32 v16 = v12 + 5;
    if ((v16 & 4) != 0) {
        u8 v17 = field<u8>(v15, -0x2);
        field<u8>(v14, -0x1) = field<u8>(v15, -0x1);
        field<u8>(v14, -0x2) = v17;
        u8 v18 = field<u8>(v15, -0x3);
        u8 v19 = field<u8>(v15, -0x4);
        v15 -= 4;
        field<u8>(v14, -0x3) = v18;
        field<u8>(v14, -0x4) = v19;
        v14 -= 4;
    }
    if ((v16 & 2) != 0) {
        u8 v20 = field<u8>(v15, -0x1);
        u8 v21 = field<u8>(v15, -0x2);
        v15 -= 2;
        field<u8>(v14, -0x1) = v20;
        field<u8>(v14, -0x2) = v21;
        v14 -= 2;
    }
    if ((v16 & 1) != 0) {
        field<u8>(v14, -0x1) = field<u8>(v15, -0x1);
        v14--;
    }
}

s32 nn::svc::getThreadId(u32* outThreadId, s32 threadHandle)
{
    s32 v2;
    s32 v = ::svc<0x37, 0x2>(v2, threadHandle);
    *outThreadId = v2;
    return v;
}

// There is room for 32 archives; the name has up to seven characters and is kept as one 64-bit number.
s32 nn::fs::registerArchive(const char* archiveName, void* archive, bool a3, bool a4)
{
    s32 name[3];
    s32 nameLow;
    s32 nameHigh;
    s32 index;
    s32 v7;
    s32 v8;
    s32 result;
    nn::fs::ArchiveEntry* entry;
    s32 archiveName2;
    s32 i = 0;
    for (;;) {
        archiveName2 = (s8)archiveName[i];
        if (archiveName2 == 0 || archiveName2 == 0x3A) break;
        field<u8>(name, i) = archiveName2;
        i++;
        if (i < 8) continue;
        nndbgPanic();
        nameLow = 0;
        nameHigh = nameLow;
        index = nameLow;
        do {
            s8 v6 = data_006A6D34[index];
            v7 = v6;
            v8 = 0x3A;
            if (v7 == v8) goto L33;
            index++;
            s32 v9 = (u32)nameLow >> 0x18 | nameHigh << 8;
            v7 = index;
            v8 = 8;
            nameLow = v6 | nameLow << 8;
            nameHigh = v9 | v6 >> 0x1F;
        } while (v7 < v8);
    L31:;
        nameLow = 0;
        nameHigh = nameLow;
    L33:;
        if ((nameLow | nameHigh) != 0) {
            s32 j = 0;
            for (;;) {
                entry = &sArchiveEntries[j];
                void* entryArchive = entry->mArchive;
                if (!entryArchive) break;
                if ((entry->mName[0] ^ nameLow | entry->mName[1] ^ nameHigh) == 0) {
                    result = (s32)(s32)0xC82044B4;
                    return result;
                }
                j++;
                if (j >= 32) return (s32)(s32)0xD8604659;
            }
            nn::fs::ArchiveEntry* newEntry = &sArchiveEntries[j];
            newEntry->mName[0] = nameLow;
            newEntry->mName[1] = nameHigh;
            entry->mArchive = archive;
            entry->unkC = a3;
            entry->unkD = a4;
            return 0;
        }
        result = (s32)(s32)0xE0E046BC;
        return result;
    }
    nameLow = 0;
    field<u8>(name, i) = 0x3A;
    nameHigh = nameLow;
    s32 index2 = nameLow;
    for (;;) {
        s8 v11 = field<s8>(name, index2);
        v7 = v11;
        v8 = 0x3A;
        if (v7 == v8) goto L33;
        index2++;
        s32 v12 = (u32)nameLow >> 0x18 | nameHigh << 8;
        v7 = index2;
        v8 = 8;
        nameLow = v11 | nameLow << 8;
        nameHigh = v12 | v11 >> 0x1F;
        if (v7 >= v8) goto L31;
    }
}

s32 nn::fs::openRomArchive(void** outArchive, s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed, void* path)
{
    nn::fs::ServerFile* b40[2];
    s32 file[2];
    s32 b30[2];
    s32 session;
    s32 v5;
    nn::fs::RomFsArchive* romFsArchive = nn::fs::RomFsArchive::allocate();
    if (romFsArchive) {
        __aeabi_memclr(romFsArchive, 0x130);
        new (romFsArchive) nn::fs::RomFsArchive();
        if (romFsArchive) {
            b40[1] = (nn::fs::ServerFile*)maxFile;
            file[0] = 0;
            file[1] = 1;
            field<s32>(b30, 0x0) = (s32)b30;
            field<s32>(b30, 0x4) = 1;
            session = sFsSession;
            s32 v6 = nn::fs::openFileDirectly(&session, (s32*)file, 0, 3, 1, field<s32>(b30, 0x0), 1, 2, (s32)path, 0xC, 1, 0);
            s32 v8 = v6;
            if ((s32)((u32)v6 >> 0x1F) == 0) {
                b40[0] = NULL;
                s32 storageResult = romFsArchive->createStorage((nn::fs::ServerFile**)b40, file[0]);
                v8 = storageResult;
                if ((s32)((u32)storageResult >> 0x1F) == 0) {
                    s32 initializeResult = romFsArchive->initialize(b40[0], (s32)b40[1], maxDirectory, (s32)memory, memorySize, isCacheUsed);
                    v8 = initializeResult;
                    if ((s32)((u32)initializeResult >> 0x1F) == 0) {
                        v8 = 0;
                    } else {
                        s32 storage = (s32)b40[0];
                        vcall<void>(storage, 0x30);
                    }
                }
            }
            if ((v8 & (s32)0x80000000) < 0) {
                romFsArchive->destroy();
                return v8;
            }
            v5 = 0;
            *outArchive = romFsArchive;
            return v5;
        }
    }
    v5 = (s32)(s32)0xD8604659;
    return v5;
}
