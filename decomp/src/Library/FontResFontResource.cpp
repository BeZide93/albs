#include "Library/FontResFontResource.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/FontResFont.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/FontResFontBuffer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nw::font::ResFont::setResource(void* resource)
{
    u16 blockCount2;
    s32 j;
    s32 block;
    bool isValid;
    nw::font::FontInformation* fontInfo;
    if (!mResource) {
        s32 signature = field<s32>(resource, 0x0);
        nw::font::FontKerningTable* kerningTable = NULL;
        if (signature != 0x554E4643) {
            if (signature != 0x544E4643) {
                if (signature == 0x554E4646) {
                    u16 blockCount = field<u16>(resource, 0x10);
                    s32 i = 0;
                    block = (s32)((u8*)resource + field<u16>(resource, 0x6));
                    if (blockCount <= 0) goto L54;
                    for (;;) {
                        if (field<s32>(block, 0x0) == 0x464E4946) goto L33;
                        i++;
                        block += field<s32>(block, 0x4);
                        if (blockCount <= i) goto L54;
                    }
                }
                isValid = nw::ut::isValidBinaryFile((nw::ut::BinaryFileHeader*)resource, 0x544E4646, 0x4000000, 2);
                if (!isValid) return isValid;
            } else {
                isValid = nw::ut::isValidBinaryFile((nw::ut::BinaryFileHeader*)resource, 0x544E4643, 0x3000000, 2);
                if (!isValid) return isValid;
            }
            fontInfo = nw::font::ResFont::rebuild((nw::ut::BinaryFileHeader*)resource);
            goto L46;
        }
        blockCount2 = field<u16>(resource, 0x10);
        j = 0;
        block = (s32)((u8*)resource + field<u16>(resource, 0x6));
        if (blockCount2 <= 0) goto L54;
        while (field<s32>(block, 0x0) != 0x464E4946) {
            j++;
            block += field<s32>(block, 0x4);
            if (blockCount2 <= j) goto L54;
        }
    L33:;
        fontInfo = (nw::font::FontInformation*)(block + 8);
    L46:;
        if (fontInfo) {
            u16 blockCount3 = field<u16>(resource, 0x10);
            s32 k = 0;
            s32 block2 = (s32)((u8*)resource + field<u16>(resource, 0x6));
            if (blockCount3 > 0) {
                while (field<s32>(block2, 0x0) != 0x474E524B) {
                    k++;
                    block2 += field<s32>(block2, 0x4);
                    if (blockCount3 <= k) goto L5B;
                }
                kerningTable = (nw::font::FontKerningTable*)(block2 + 8);
            }
        L5B:;
            setResourceBuffer((nw::ut::BinaryFileHeader*)resource, (nw::font::OldFontInformation*)fontInfo, kerningTable);
            initializeTexture();
            return true;
        }
    }
L54:;
    isValid = false;
    return isValid;
}

nw::font::FontInformation* nw::font::ResFont::rebuild(nw::ut::BinaryFileHeader* file)
{
    s32 fontInfo = 0;
    s32 blockIndex = fontInfo;
    s32 block = (s32)((u8*)file + file->mHeaderSize);
    if (file->mBlockCount > 0) {
        for (;;) {
            s32 blockKind = field<s32>(block, 0x0);
            if (blockKind == 0x50414D43) {
                s32 nextCodeMap = field<s32>(block, 0x10);
                s32 codeMap = block + 8;
                if (nextCodeMap != 0) field<s32>(codeMap, 0x8) = (s32)((u8*)file + nextCodeMap);
            } else if (blockKind >= 0x50414D43) {
                if (blockKind + (s32)(s32)0xAFB3B8AC == 0) {
                    field<s32>(block, 0x1C) = (s32)((u8*)file + field<s32>(block, 0x1C));
                } else if (blockKind + (s32)(s32)0xAFB3B8AC != 0x1FB04F3) {
                    break;
                }
            } else if (blockKind + (s32)(s32)0xB9B1B6BA == 0) {
                fontInfo = block + 8;
                if ((s32)file->mSignature != 0x544E4643) {
                    field<s32>(fontInfo, 0xC) = (s32)((u8*)file + field<s32>(fontInfo, 0xC));
                    s32 widthsOffset = field<s32>(fontInfo, 0x10);
                    if (widthsOffset != 0) field<s32>(fontInfo, 0x10) = (s32)((u8*)file + widthsOffset);
                    s32 codeMapOffset = field<s32>(fontInfo, 0x14);
                    if (codeMapOffset != 0) field<s32>(fontInfo, 0x14) = (s32)((u8*)file + codeMapOffset);
                } else {
                    field<s32>(fontInfo, 0x8) = (s32)((u8*)file + field<s32>(fontInfo, 0x8));
                    s32 oldWidthsOffset = field<s32>(fontInfo, 0xC);
                    if (oldWidthsOffset != 0) field<s32>(fontInfo, 0xC) = (s32)((u8*)file + oldWidthsOffset);
                    s32 oldCodeMapOffset = field<s32>(fontInfo, 0x10);
                    if (oldCodeMapOffset != 0) field<s32>(fontInfo, 0x10) = (s32)((u8*)file + oldCodeMapOffset);
                }
            } else if (blockKind + (s32)(s32)0xB8B1ADB5 != 0) {
                if (blockKind + (s32)(s32)0xB7BBA8BD != 0) break;
                s32 nextWidths = field<s32>(block, 0xC);
                s32 widths = block + 8;
                if (nextWidths != 0) field<s32>(widths, 0x4) = (s32)((u8*)file + nextWidths);
            }
            blockIndex++;
            block += field<s32>(block, 0x4);
            if (file->mBlockCount <= blockIndex) goto L53;
        }
        return NULL;
    }
L53:;
    file->mSignature = (s32)file->mSignature == 0x544E4643 ? 0x554E4643 : 0x554E4646;
    return (nw::font::FontInformation*)fontInfo;
}
