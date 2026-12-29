#include "Library/FileBase.hpp"

#include "Library/Applet.hpp"
#include "Library/FileIo.hpp"
#include "Library/LinearTextureFormat.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern void* sGdErrorCallback;

s32 nn::fs::checkInitialized()
{
    if (data_007149B8 == 0) nndbgPanic();
    return data_007149B8;
}

s32 nn::fs::FileBase::trySetPositionFromStart(s32 a1, s32 positionLow, s32 positionHigh)
{
    s32 fileSize[3];
    s32 r5;
    s32 r6;
    s32 result;
    if (positionHigh >= 0) {
        s32 sizeHigh = mSize[1];
        s32 sizeLow = mSize[0];
        if (positionHigh - sizeHigh - (((u32)positionLow >= (u32)sizeLow) ^ 1) >= 0) {
            result = nn::fs::getFileSize((s32*)fileSize, (void*)(mFile & ~1));
            if ((result & (s32)0x80000000) < 0) {
                mSize[0] = 0;
                mSize[1] = 0;
            } else {
                r5 = fileSize[1];
                r6 = fileSize[0];
                mSize[1] = r5;
                mSize[0] = r6;
            }
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            if (r5 - positionHigh - (((u32)r6 >= (u32)positionLow) ^ 1) < 0) goto L1F;
        }
        mPosition[0] = positionLow;
        mPosition[1] = positionHigh;
        return 0;
    }
L1F:;
    result = (s32)(s32)0xE0E046C1;
    return result;
}

s32 nn::fs::FileStream::tryRead(s32* outSize, void* buffer, s32 size)
{
    return mFileBase.tryRead(outSize, buffer, size);
}

s32 nn::fs::FileBase::tryRead(s32* outSize, void* buffer, s32 size)
{
    s32 readSize;
    s32 result;
    s32 remainingSize = size;
    void* destination = buffer;
    s32 totalSize = 0;
    if (remainingSize != 0) {
        for (;;) {
            result = nn::fs::readFile(&readSize, (void*)(mFile & ~1), mPosition[0], mPosition[1], destination, remainingSize);
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            s32 currentReadSize = readSize;
            s32 position = mPosition[0];
            totalSize += currentReadSize;
            s32 v5 = mPosition[1] + (currentReadSize >> 0x1F) + ((u32)(position + currentReadSize) < (u32)currentReadSize);
            mPosition[0] = position + currentReadSize;
            mPosition[1] = v5;
            if (currentReadSize == remainingSize || currentReadSize == 0) break;
            destination = (u8*)destination + currentReadSize;
            remainingSize -= currentReadSize;
        }
    }
    result = 0;
    *outSize = totalSize;
    return result;
}

s32 nn::fs::FileBase::trySetPosition(s32 a1, s32 positionLow, s32 positionHigh, s32 origin)
{
    s32 fileSize[2];
    s32 r4;
    s32 r5;
    s32 result;
    s32 targetLow = positionLow;
    s32 targetHigh = positionHigh;
    if (origin != 0) {
        if (origin != 1) {
            if (origin != 2) {
                result = (s32)(s32)0xE0E046BD;
            } else {
                result = nn::fs::getFileSize((s32*)fileSize, (void*)(mFile & ~1));
                if ((result & (s32)0x80000000) < 0) {
                    mSize[0] = 0;
                    mSize[1] = 0;
                } else {
                    r4 = fileSize[1];
                    r5 = fileSize[0];
                    mSize[1] = r4;
                    mSize[0] = r5;
                }
                a1 = (u32)result >> 0x1F;
                if (a1 == 0) {
                    s32 v6 = targetLow;
                    targetLow += r5;
                    targetHigh = targetHigh + r4 + ((u32)(v6 + r5) < (u32)r5);
                    return trySetPositionFromStart(a1, targetLow, targetHigh);
                }
            }
            return result;
        }
        s32 position = mPosition[0];
        a1 = mPosition[1];
        s32 v3 = targetLow;
        targetLow += position;
        targetHigh = a1 + positionHigh + ((u32)(v3 + position) < (u32)position);
    }
    return trySetPositionFromStart(a1, targetLow, targetHigh);
}

s32 nn::fs::FileBase::tryWrite(s32* outSize, void* buffer, s32 size, bool isFlushed)
{
    s32 b34[2];
    s32 writtenSize[2];
    s32 result;
    s32 remainingSize = size;
    s32 totalSize = 0;
    if (remainingSize != 0) {
        void* source = buffer;
        for (;;) {
            s32 position = mPosition[0];
            s32 position2 = mPosition[1];
            s32 file = mFile;
            s32 v3 = !isFlushed ? file | 1 : file & ~1;
            mFile = v3;
            field<s32>(b34, 0x0) = remainingSize;
            field<s32>(b34, 0x4) = isFlushed;
            result = nn::fs::writeFile((s32*)writtenSize, (void*)(v3 & ~1), position, position2, source, field<s32>(b34, 0x0), field<s32>(b34, 0x4));
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            s32 currentWrittenSize = field<s32>(writtenSize, 0x0);
            s32 position3 = mPosition[0];
            totalSize += currentWrittenSize;
            s32 v7 = mPosition[1] + (currentWrittenSize >> 0x1F) + ((u32)(position3 + currentWrittenSize) < (u32)currentWrittenSize);
            mPosition[0] = position3 + currentWrittenSize;
            mPosition[1] = v7;
            if (currentWrittenSize == remainingSize || currentWrittenSize == 0) break;
            source = (u8*)source + currentWrittenSize;
            remainingSize -= currentWrittenSize;
        }
    }
    result = 0;
    *outSize = totalSize;
    return result;
}

void func_003C9E74(S_003C9E74* a0)
{
    a0->unk4 = 0;
    a0->unk0 = 0;
    a0->unk8 = 0;
    a0->unkC = 0;
}

// Puts the rows of a picture into the blocks of 8 by 8 pixels that the graphics chip reads, bottom row first.
s32 nn::gd::convertLinearTexture(LinearTextureFormat format, u32 width, u32 height, void* source, void* destination, s32* outBlockFormat)
{
    void* input;
    s32 row;
    s32 blockFormat;
    s32 bitsPerPixel;
    s32 isInPlace;
    void* p = source;
    if (!p || !destination) {
        nn::gd::reportError((s32)(s32)0xE0E13002, NULL);
        return (s32)(s32)0xE0E13002;
    }
    if ((s32)width == 0 || (s32)height == 0 || (s32)(width & 7) != 0 || (s32)(height & 7) != 0) {
        nn::gd::reportError((s32)(s32)0xE0E1300A, NULL);
        return (s32)(s32)0xE0E1300A;
    }
    s32 isByteSwapped = 0;
    switch (format - 0x64) {
    case 0:
        blockFormat = 0;
        bitsPerPixel = 32;
        break;
    case 1:
        blockFormat = 1;
        bitsPerPixel = 0x18;
        break;
    case 2:
        blockFormat = 2;
        goto L40;
    case 3:
        blockFormat = 3;
        goto L40;
    case 4:
        blockFormat = 4;
        goto L40;
    case 5:
        blockFormat = 5;
        bitsPerPixel = 16;
        isByteSwapped = 1;
        goto L4E;
    case 6:
        blockFormat = 7;
        goto L45;
    case 7:
        blockFormat = 8;
        goto L45;
    case 8:
        blockFormat = 9;
        bitsPerPixel = 8;
        goto L4E;
    case 9:
        blockFormat = 0xA;
        goto L4D;
    case 10:
        blockFormat = 0xB;
        goto L4D;
    case 11:
        blockFormat = 6;
        goto L40;
    default:
        nn::gd::reportError((s32)(s32)0xE0E1300C, NULL);
        return (s32)(s32)0xE0E1300C;
    }
    isByteSwapped = 1;
    goto L4E;
L45:;
    bitsPerPixel = 8;
    goto L4E;
L4D:;
    bitsPerPixel = 4;
    goto L4E;
L40:;
    bitsPerPixel = 16;
L4E:;
    s32 result = 0x13000;
    if (outBlockFormat) *outBlockFormat = blockFormat;
    s32 bytesPerPixel = (u32)bitsPerPixel >> 3;
    void* output = destination;
    s32 swappedSource = 0;
    s32 temporaryDestination = 0;
    s32 dataSize = width * height * bytesPerPixel;
    if (p == destination) {
        isInPlace = 1;
        void* sAllocator2 = sAllocator;
        if (sAllocator2) {
            s32 v12 = ((s32 (*)(s32, s32, s32, s32))sAllocator2)(0x10000, 0x100, 0, dataSize);
            temporaryDestination = v12;
            if (v12 != 0) {
                output = (void*)v12;
                goto L70;
            }
        }
        result = (s32)(s32)0xD8613004;
        goto L116;
    }
    isInPlace = 0;
L70:;
    input = p;
    if (isByteSwapped != 0) {
        void* sAllocator3 = sAllocator;
        if (sAllocator3) {
            s32 v14 = ((s32 (*)(s32, s32, s32, s32))sAllocator3)(0x10000, 0x100, 0, dataSize);
            swappedSource = v14;
            if (v14 != 0) {
                input = (void*)v14;
                if (format == cLinearTextureFormat_Rgba8) {
                    s32 v16 = swappedSource;
                    s32 i = 0;
                    if ((s32)(width * height) == 0) goto LB7;
                    for (;;) {
                        s32 v17 = field<s32>(p, 0x0);
                        p = (u8*)p + 0x4;
                        i++;
                        field<s32>(v16, 0x0) = rev(v17);
                        v16 += 4;
                        if (width * height <= (u32)i) goto LB7;
                    }
                }
                if (format == cLinearTextureFormat_Rgb8) {
                    s32 v18 = swappedSource;
                    s32 j = 0;
                    if ((s32)(width * height) == 0) goto LB7;
                    for (;;) {
                        s32 v19 = j * 3;
                        j++;
                        field<u8>(v18, 0x0) = field<u8>(p, v19 + 0x2);
                        field<u8>(v18, 0x1) = field<u8>(p, v19 + 0x1);
                        field<u8>(v18, 0x2) = field<u8>(p, v19);
                        v18 += 3;
                        if (width * height <= (u32)j) goto LB7;
                    }
                }
                if (format != cLinearTextureFormat_La8) goto LB7;
                s32 v20 = swappedSource;
                s32 k = 0;
                if ((s32)(width * height) == 0) goto LB7;
                for (;;) {
                    u16 v21 = field<u16>(p, 0x0);
                    p = (u8*)p + 0x2;
                    k++;
                    field<u16>(v20, 0x0) = rev16(v21);
                    v20 += 2;
                    if (width * height <= (u32)k) goto LB7;
                }
            }
        }
        result = (s32)(s32)0xD8613004;
        goto LFE;
    }
LB7:;
    row = 0;
    if ((s32)height != 0) {
        s32 v22 = (s32)((u8*)input + -0x1);
        s32 v23 = (s32)((u8*)output + -0x1);
        do {
            s32 flippedRow = (s32)(height - row) - 1;
            for (s32 column = 0; (u32)column < width; column++) {
                s32 sourceIndex = row * width + column;
                s32 bit = 0;
                s32 blockIndex = (((u32)flippedRow >> 3) * (width >> 3) + ((u32)column >> 3)) * 64;
                s32 bitMask = 1;
                do {
                    bit++;
                    blockIndex = ((column & bitMask) + ((flippedRow & bitMask) << 1)) * bitMask + blockIndex;
                    bitMask = lsl(1, bit);
                } while ((u32)bitMask < 8);
                if (bitsPerPixel == 4) {
                    s32 destinationByte = (s32)((u8*)output + ((u32)blockIndex >> 1));
                    s32 sourceByte = (s32)((u8*)input + ((u32)sourceIndex >> 1));
                    field<u8>(destinationByte, 0x0) = (column & 1) == 0 ? field<u8>(sourceByte, 0x0) & 0xF : field<u8>(sourceByte, 0x0) & 0xF0 | field<u8>(destinationByte, 0x0) & 0xF;
                } else if (bytesPerPixel != 0) {
                    s32 sourcePixel = sourceIndex * bytesPerPixel + v22;
                    s32 destinationPixel = blockIndex * bytesPerPixel + v23;
                    if ((bytesPerPixel & 1) != 0) {
                        u8 v33 = field<u8>(sourcePixel, 0x1);
                        sourcePixel++;
                        field<u8>(destinationPixel, 0x1) = v33;
                        destinationPixel++;
                    }
                    s32 v34 = (u32)bytesPerPixel >> 1;
                    if (v34 != 0) {
                        do {
                            v34--;
                            field<u8>(destinationPixel, 0x1) = field<u8>(sourcePixel, 0x1);
                            u8 v35 = field<u8>(sourcePixel, 0x2);
                            sourcePixel += 2;
                            field<u8>(destinationPixel, 0x2) = v35;
                            destinationPixel += 2;
                        } while (v34 != 0);
                    }
                }
            }
            row++;
        } while ((u32)row < height);
    }
    if (isInPlace != 0) memcpy(destination, output, dataSize);
LFE:;
    if (temporaryDestination != 0) {
        void* sDeallocator2 = sDeallocator;
        if (sDeallocator2) ((void (*)(s32, s32, s32, s32))sDeallocator2)(0x10000, 0x100, 0, temporaryDestination);
    }
    if (swappedSource != 0) {
        void* sDeallocator3 = sDeallocator;
        if (sDeallocator3) ((void (*)(s32, s32, s32, s32))sDeallocator3)(0x10000, 0x100, 0, swappedSource);
    }
L116:;
    s32 v42 = result;
    if ((v42 & (s32)0x80000000) == 0) return v42;
    nn::gd::reportError(v42, NULL);
    return v42;
}

s32 nn::gd::reportError(s32 result, const char* text)
{
    void* sGdErrorCallback2 = sGdErrorCallback;
    if (sGdErrorCallback2) ((void (*)(s32, const char*))sGdErrorCallback2)(result, text);
    return result;
}
