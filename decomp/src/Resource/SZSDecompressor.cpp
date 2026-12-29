#include "Resource/SZSDecompressor.hpp"

#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/DirectResource.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/Heap.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006BDFDC[];
extern s32 data_006BDFEC[];

s32 decodeSZS(void* dst, void* src)
{
    const u8* in = (const u8*)src + 0x10; // behind the header
    u8* out = (u8*)dst;
    const s32 size = rev(((const s32*)src)[1]);
    s32 rest = size;
    u32 flags = 0; // one bit for each of the next eight steps, from the highest: whether it is a byte or a copy
    u32 flag = 0;
    do {
        flag >>= 1;
        if (flag == 0) {
            flags = *in++;
            flag = 0x80;
        }
        if ((flags & flag) != 0) {
            *out++ = *in++;
            --rest;
        } else {
            u32 pack = in[0] << 8 | in[1];
            in += 2;
            s32 distance = (pack & 0xFFF) + 1;
            s32 length = pack >> 12;
            if (length == 0) {
                length = *in++ + 0x12;
            } else {
                length += 2;
            }
            rest -= length;
            for (; length != 0; --length, ++out) *out = out[-distance];
        }
    } while (rest != 0);
    return size;
}

s32 sead::SZSDecompressor::streamDecomp(sead::SZSDecompContext* context, void* src, u32 len)
{
    s32 destCount;
    s32 headerLeft;
    if (context->mHeaderSize != 0) {
        void* headerSrc = src;
        u32 headerLen = len;
        s32 headerPos = 0;
        for (;;) {
            headerLeft = (u8)(context->mHeaderSize - 1);
            context->mHeaderSize = headerLeft;
            if (headerLeft == 0xF) {
                if (field<u8>(headerSrc, 0x0) == 0x59) goto L1C;
            } else if (headerLeft == 0xE) {
                if (field<u8>(headerSrc, 0x0) == 0x61) goto L1C;
            } else if (headerLeft == 0xD) {
                if (field<u8>(headerSrc, 0x0) == 0x7A) goto L1C;
            } else {
                if (headerLeft != 0xC) {
                    if ((u32)headerLeft < 8) goto L1C;
                    context->mDestCount = context->mDestCount | lsl(field<u8>(headerSrc, 0x0), (headerLeft << 3) - 64);
                    goto L1C;
                }
                if (field<u8>(headerSrc, 0x0) == 0x30) goto L1C;
            }
            headerPos = -1;
            goto L29;
        L1C:;
            headerLen = (s32)headerLen - 1;
            headerSrc = (u8*)headerSrc + 0x1;
            headerPos++;
            if ((s32)headerLen != 0) {
                if (headerLeft != 0) continue;
                break;
            }
            if (context->mHeaderSize == 0) break;
        L27:;
            if (headerPos >= 0) {
                u32 v3 = len;
                len -= headerPos;
                src = (u8*)src + headerPos;
                if ((s32)v3 != headerPos) goto L43;
                if (context->mHeaderSize != 0) return -1;
                destCount = context->mDestCount;
                return destCount;
            }
        L29:;
            destCount = headerPos;
            return destCount;
        }
        s32 forceDestCount = context->mForceDestCount;
        if (forceDestCount <= 0 || context->mDestCount <= forceDestCount) goto L27;
        context->mDestCount = forceDestCount;
        goto L27;
    }
L43:;
    s32 destCount2 = context->mDestCount;
    s32 step = context->mStep;
    u8* dest = context->mDest;
    s32 lzOffset = context->mLzOffset;
    s32 flagMask = context->mFlagMask;
    u8 flags = context->mFlags;
    u8 packHigh = context->mPackHigh;
    if (destCount2 > 0) {
        for (;;) {
            if (step == 2) {
                u8 v4 = field<u8>(src, 0x0);
                src = (u8*)src + 0x1;
                len = (s32)len - 1;
                s32 longCopyCount = v4 + 0x12;
                if ((u32)longCopyCount > (u32)destCount2) {
                    if (context->mForceDestCount == 0) break;
                    longCopyCount = (u16)destCount2;
                }
                destCount2 -= longCopyCount;
                if ((u32)longCopyCount <= 0x7FFFFFFF) {
                    if (longCopyCount <= 1) longCopyCount = 1;
                    u8* p2 = &dest[-1];
                    u8* p3 = &dest[lzOffset * -1 - 1];
                    if ((longCopyCount & 1) != 0) {
                        u8 p32 = p3[1];
                        p3 = &p3[1];
                        p2[1] = p32;
                        p2 = &p2[1];
                    }
                    s32 v5 = longCopyCount >> 1;
                    if (v5 != 0) {
                        do {
                            v5--;
                            p2[1] = p3[1];
                            u8 p33 = p3[2];
                            p3 = &p3[2];
                            p2[2] = p33;
                            p2 = &p2[2];
                        } while (v5 != 0);
                    }
                    dest = &dest[longCopyCount];
                } else {
                    do {
                        longCopyCount--;
                        *dest = dest[lzOffset * -1];
                        dest = &dest[1];
                    } while (longCopyCount != 0);
                }
            } else {
                if (step != 1) {
                    if (flagMask == 0) {
                        flags = field<u8>(src, 0x0);
                        src = (u8*)src + 0x1;
                        len = (s32)len - 1;
                        flagMask = 128;
                        if ((s32)len == 0) goto LBD;
                    }
                    if ((flags & flagMask) == 0) {
                        packHigh = field<u8>(src, 0x0);
                        src = (u8*)src + 0x1;
                        step = 1;
                    } else {
                        u8 literal = field<u8>(src, 0x0);
                        src = (u8*)src + 0x1;
                        destCount2--;
                        *dest = literal;
                        dest = &dest[1];
                    }
                    len = (s32)len - 1;
                    flagMask = (u32)flagMask >> 1;
                    goto LBA;
                }
                u8 v6 = field<u8>(src, 0x0);
                src = (u8*)src + 0x1;
                len = (s32)len - 1;
                s32 pack = v6 | packHigh << 8;
                lzOffset = (pack & ~0xF000) + 1;
                if ((s32)((u32)pack >> 0xC) == 0) {
                    step = 2;
                    goto LBA;
                }
                s32 copyCount = (s32)((u32)pack >> 0xC) + 2;
                if ((u32)copyCount > (u32)destCount2) {
                    if (context->mForceDestCount == 0) break;
                    copyCount = (u16)destCount2;
                }
                destCount2 -= copyCount;
                if ((u32)copyCount <= 0x7FFFFFFF) {
                    if (copyCount <= 1) copyCount = 1;
                    u8* p4 = &dest[-1];
                    u8* p5 = &dest[lzOffset * -1 - 1];
                    if ((copyCount & 1) != 0) {
                        u8 p52 = p5[1];
                        p5 = &p5[1];
                        p4[1] = p52;
                        p4 = &p4[1];
                    }
                    s32 v8 = copyCount >> 1;
                    if (v8 != 0) {
                        do {
                            v8--;
                            p4[1] = p5[1];
                            u8 p53 = p5[2];
                            p5 = &p5[2];
                            p4[2] = p53;
                            p4 = &p4[2];
                        } while (v8 != 0);
                    }
                    dest = &dest[copyCount];
                } else {
                    do {
                        copyCount--;
                        *dest = dest[lzOffset * -1];
                        dest = &dest[1];
                    } while (copyCount != 0);
                }
            }
            step = 0;
        LBA:;
            if ((s32)len == 0 || destCount2 <= 0) goto LBD;
        }
        return -2;
    }
LBD:;
    context->mDestCount = destCount2;
    context->mLzOffset = lzOffset;
    context->mStep = step;
    context->mDest = dest;
    context->mFlagMask = flagMask;
    context->mFlags = flags;
    context->mPackHigh = packHigh;
    if (destCount2 != 0 || context->mForceDestCount != 0 || len <= 32) return destCount2;
    return -1;
}

void sead::SZSDecompContext::initialize(void* dst)
{
    mDestCount = 0;
    mHeaderSize = 16;
    mForceDestCount = 0;
    mFlagMask = 0;
    mFlags = 0;
    mPackHigh = 0;
    mStep = 0;
    mLzOffset = 0;
    mDest = (u8*)dst;
}

u32 sead::SZSDecompressor::getDecompSize(void* src)
{
    return ((s32 (*)(s32))data_006BDFEC[sHostEndian])(field<s32>(src, 0x4));
}

u32 sead::SZSDecompressor::getDecompAlignment(void* src)
{
    return ((s32 (*)(s32))data_006BDFEC[sHostEndian])(field<s32>(src, 0x8));
}

u8* sead::SZSDecompressor::tryDecompFromDevice(sead::ResourceLoadArg* loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated)
{
    s32 fileHandle[15];
    sead::SZSDecompContext context;
    s32 magic;
    sead::FileDevice* originalDevice;
    sead::FileHandle* fileHandle2;
    s32 loadDataAlignment;
    s32 loadDataAlignment2;
    sead::FileDevice* fileDevice;
    sead::Heap* loadDataHeap = loadArg->mLoadDataHeap;
    sead::Heap* context2 = loadDataHeap;
    if (!loadDataHeap) context2 = sead::Heap::getCurrent();
    new (((sead::FileHandle*)fileHandle)) sead::IDisposer();
    ((sead::FileHandle*)fileHandle)->mDevice = NULL;
    ((sead::FileHandle*)fileHandle)->mOriginalDevice = NULL;
    field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
    ((sead::FileHandle*)fileHandle)->mDivSize = 0;
    sead::FileDevice* device = loadArg->mDevice;
    if (!device) {
        fileDevice = sFileDeviceMgr->tryOpen(((sead::FileHandle*)fileHandle), loadArg->mPath, 0, loadArg->mDivSize);
    } else {
        fileDevice = device->tryOpen(((sead::FileHandle*)fileHandle), loadArg->mPath, 0, loadArg->mDivSize);
    }
    if (!fileDevice) {
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
        originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        if (!originalDevice) goto LFD;
    } else {
        u8* workBuffer = mWorkBuffer;
        if (!workBuffer) {
            workBuffer = (u8*)operator new[](mWorkSize, context2, -0x20);
            if (!workBuffer) {
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
                originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!originalDevice) goto LFD;
                goto L33;
            }
        }
        u32 readBytes = ((sead::FileHandle*)fileHandle)->read(workBuffer, mWorkSize);
        u32 readSize = readBytes;
        if (readBytes >= 16) {
            s32 v8 = (sHostEndian << 2) + (s32)data_006BDFDC;
            u32 decompSize = ((s32 (*)(s32))field<s32>(v8, 0x10))(field<s32>(workBuffer, 0x4));
            s32 v11 = ((s32 (*)(s32))field<s32>(v8, 0x10))(field<s32>(workBuffer, 0x8));
            u32 loadDataBufferSize = loadArg->mLoadDataBufferSize;
            s32 v13 = v11;
            if (decompSize > loadDataBufferSize && (s32)loadDataBufferSize != 0) decompSize = loadDataBufferSize;
            u8* loadDataBuffer = loadArg->mLoadDataBuffer;
            s32 isAllocated = 0;
            s32 allocSize = (s32)decompSize + 0x1F & ~0x1F;
            if (!loadDataBuffer) {
                sead::DirectResource* directResource = sead::DynamicCast<sead::DirectResource>(resource);
                if (!directResource) {
                    loadDataAlignment = -((loadArg->mInstanceAlignment >= 0 ? 1 : -1) << 5);
                } else {
                    loadDataAlignment = loadArg->mLoadDataAlignment;
                    if (loadDataAlignment == 0) {
                        if (v13 != 0) {
                            loadDataAlignment2 = v13;
                        } else {
                            loadDataAlignment2 = directResource->getLoadDataAlignment();
                        }
                        s32 v16 = loadArg->mInstanceAlignment >= 0 ? 1 : -1;
                        if (loadDataAlignment2 <= 32) loadDataAlignment2 = 32;
                        loadDataAlignment = v16 * loadDataAlignment2;
                    } else if (loadDataAlignment <= 32) {
                        loadDataAlignment = 32;
                    }
                }
                loadDataBuffer = (u8*)operator new[](allocSize, context2, loadDataAlignment);
                if (!loadDataBuffer) {
                    if (!mWorkBuffer) deleteArray(workBuffer);
                    field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
                    originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
                    fileHandle2 = ((sead::FileHandle*)fileHandle);
                    if (!originalDevice) goto LFD;
                    goto L33;
                }
                isAllocated = 1;
            }
            if (mWorkSize <= readSize) {
                context.mFlagMask = 0;
                context.mFlags = 0;
                context.mHeaderSize = 16;
                context.mPackHigh = 0;
                context.mDestCount = 0;
                context.mDest = loadDataBuffer;
                context.mStep = 0;
                context.mLzOffset = 0;
                context.mForceDestCount = decompSize;
                for (;;) {
                    s32 left = sead::SZSDecompressor::streamDecomp(&context, workBuffer, readSize);
                    if (left == 0) goto L109;
                    if (left < 0) break;
                    readSize = ((sead::FileHandle*)fileHandle)->read(workBuffer, mWorkSize);
                    if ((s32)readSize == 0) goto L109;
                }
                if (isAllocated != 0) deleteArray(loadDataBuffer);
                if (!mWorkBuffer) deleteArray(workBuffer);
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
                originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (originalDevice) goto L33;
                goto LFD;
            }
            magic = ((s32 (*)(s32))field<s32>(v8, 0x10))(field<s32>(workBuffer, 0x0));
            if (magic != 0x59617A30 || (u32)allocSize < (u32)((s32 (*)(s32))field<s32>(v8, 0x10))(field<s32>(workBuffer, 0x4)) || decodeSZS(loadDataBuffer, workBuffer) < 0) {
                if (isAllocated != 0) deleteArray(loadDataBuffer);
                if (!mWorkBuffer) deleteArray(workBuffer);
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
                originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!originalDevice) goto LFD;
                goto L33;
            }
        L109:;
            if (!mWorkBuffer) deleteArray(workBuffer);
            if (outSize) *outSize = decompSize;
            if (outAllocSize) *outAllocSize = allocSize;
            if (outAllocated) *outAllocated = isAllocated;
            field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
            sead::FileDevice* originalDevice2 = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
            if (originalDevice2) originalDevice2->tryClose(((sead::FileHandle*)fileHandle));
            (((sead::IDisposer*)((sead::FileHandle*)fileHandle)))->sead::IDisposer::~IDisposer();
            return loadDataBuffer;
        }
        if (!mWorkBuffer) deleteArray(workBuffer);
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_006F4EA8;
        originalDevice = ((sead::FileHandle*)fileHandle)->mOriginalDevice;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        if (!originalDevice) goto LFD;
    }
L33:;
    originalDevice->tryClose(fileHandle2);
LFD:;
    (((sead::IDisposer*)fileHandle2))->sead::IDisposer::~IDisposer();
    return NULL;
}

// Handles files with the extension "szs"; without a buffer of its own one is made for each file.
sead::SZSDecompressor::SZSDecompressor(u32 workSize, u8* workBuffer)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListObject = this;
    mList = 0;
    mExt.mStringTop = &mExt.mBuffer[0];
    mExt.mBufferSize = 32;
    field<s32>(this, 0x20) = (s32)data_006F7088;
    ((char*)mExt.mStringTop)[31] = 0;
    field<s32>(this, 0x20) = (s32)data_006F6BB8;
    mExt.copy("szs");
    field<s32>(this, 0x20) = (s32)data_006F5BF8;
    if (workBuffer) {
        mWorkSize = workSize;
        mWorkBuffer = workBuffer;
    } else {
        mWorkSize = (s32)workSize + 0x1F & ~0x1F;
        mWorkBuffer = NULL;
    }
}
