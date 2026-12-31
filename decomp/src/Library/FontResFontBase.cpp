#include "Library/FontResFontBase.hpp"

#include "Library/Font/CharWidths.hpp"
#include "Library/FontMapMethod.hpp"
#include "Library/FontResFontBuffer.hpp"
#include "Library/FontResFontResource.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::font::ResFontBase::ResFontBase()
{
    mResource = NULL;
    mFontInfo = NULL;
    mTexture.set(0, NULL, 8, 0, 0, 0, 0, true);
    mKerningTable = NULL;
    unk24 = 6;
    if (mResource) {
        if (mTexture.mName != 0) mTexture.mName = 0;
        nw::font::FontTextureGlyph* glyph = mFontInfo->mGlyph;
        s32 sheetCount = getSheetCount();
        mTexture.set(0, glyph->mSheetImage, glyph->mSheetFormat, glyph->mSheetWidth, glyph->mSheetHeight, (u16)sheetCount, glyph->mSheetSize, true);
    }
}

nw::font::ResFontBase::~ResFontBase()
{
    mTexture.set(0, NULL, 8, 0, 0, 0, 0, true);
}

s32 nw::font::ResFontBase::getKerning(u16 first, u16 second)
{
    s32 secondMiddle;
    s32 middle;
    nw::font::FontKerningTable* kerningTable = mKerningTable;
    if (kerningTable && mIsKerningEnabled) {
        s32 high = kerningTable->mFirstCodeCount;
        s32 low = 0;
        for (;;) {
            middle = (u32)(low + high) >> 1;
            u16 middleCode = field<u16>(kerningTable, middle * 4 + 0x2);
            if (middleCode == first) break;
            if (middleCode >= first) {
                if (high == middle) return 0;
                high = middle;
            } else {
                if (low == middle) return 0;
                low = middle;
            }
        }
        s32 secondLow = 0;
        s32 secondTable = (s32)((u8*)kerningTable + field<u16>(kerningTable, middle * 4 + 0x4) * 2);
        s32 secondHigh = field<u16>(secondTable, 0x0);
        for (;;) {
            secondMiddle = (u32)(secondLow + secondHigh) >> 1;
            u16 secondCode = field<u16>(secondTable, secondMiddle * 4 + 0x2);
            if (secondCode == second) break;
            if (secondCode >= second) {
                if (secondHigh == secondMiddle) return 0;
                secondHigh = secondMiddle;
            } else {
                if (secondLow == secondMiddle) return 0;
                secondLow = secondMiddle;
            }
        }
        return field<s16>(secondTable, secondMiddle * 4 + 0x4);
    }
    return 0;
}

s32 nw::font::ResFontBase::getLineFeed()
{
    return mFontInfo->mLineFeed;
}

s32 nw::font::ResFontBase::getCharWidth(u16 code)
{
    return (u32)(getCharWidths(code) << 8) >> 0x18;
}

s32 nw::font::ResFontBase::getCharWidths(u16 code)
{
    nw::font::CharWidths* charWidths;
    s32 glyphIndex = findGlyphIndex(code);
    nw::font::FontInformation* fontInfo = mFontInfo;
    nw::font::FontWidthTable* widths = fontInfo->mWidths;
    if (glyphIndex - 0xFF00 == 0xFF) glyphIndex = mFontInfo->mAlternateGlyphIndex;
    if (widths) {
        while (widths->mFirstIndex > (u32)glyphIndex || (u32)glyphIndex > widths->mLastIndex) {
            widths = widths->mNext;
            if (!widths) goto L19;
        }
        s32 widthIndex = glyphIndex - widths->mFirstIndex;
        charWidths = (nw::font::CharWidths*)((u8*)widths + widthIndex * 3 + 0x8);
        return field<u16>(charWidths, 0x0) | charWidths->mCharWidth << 16;
    }
L19:;
    charWidths = &fontInfo->mDefaultWidths;
    return field<u16>(charWidths, 0x0) | charWidths->mCharWidth << 16;
}

s32 nw::font::ResFontBase::findGlyphIndex(u16 code)
{
    s32 middle;
    s32 glyphIndex = 0xFFFF;
    nw::font::FontCodeMap* codeMap = mFontInfo->mCodeMap;
    if (codeMap) {
        while (codeMap->mFirstCode > code || code > codeMap->mLastCode) {
            codeMap = codeMap->mNext;
            if (!codeMap) return glyphIndex;
        }
        FontMapMethod method = codeMap->mMethod;
        if (method == cFontMapMethod_Direct) return (u16)(codeMap->mInfo + (code - codeMap->mFirstCode));
        if (method == cFontMapMethod_Table) return field<u16>(codeMap, code * 2 - codeMap->mFirstCode * 2 + 0xC);
        if (method == cFontMapMethod_Scan) {
            s32 first = (s32)((u8*)codeMap + 0xE);
            s32 last = (s32)((u8*)codeMap + codeMap->mInfo * 4 + 0xA);
            if ((u32)first <= (u32)last) {
                for (;;) {
                    s32 v4 = last - first >> 2;
                    middle = first + ((s32)(v4 + ((u32)v4 >> 0x1F)) >> 1 << 2);
                    u16 middleCode = field<u16>(middle, 0x0);
                    if (middleCode > code) {
                        last = middle - 4;
                    } else {
                        if (middleCode >= code) break;
                        first = middle + 4;
                        if (middleCode == code) break;
                    }
                    if ((u32)first > (u32)last) return glyphIndex;
                }
                glyphIndex = field<u16>(middle, 0x2);
            }
        }
    }
    return glyphIndex;
}

s32 nw::font::ResFontBase::getBaselineOffset()
{
    return field<s16>(this, 0x46);
}

s32 nw::font::ResFontBase::getEncoding()
{
    return mFontInfo->mEncoding;
}

s32 nw::font::ResFontBase::getSheetCount()
{
    return field<u16>(this, 0x44);
}

void nw::font::ResFontBase::getGlyph(nw::font::Glyph* glyph, u16 code)
{
    s32 glyphIndex = findGlyphIndex(code);
    if (glyphIndex - 0xFF00 == 0xFF) glyphIndex = mFontInfo->mAlternateGlyphIndex;
    getGlyphByIndex(glyph, glyphIndex);
}

void nw::font::ResFontBase::getGlyphByIndex(nw::font::Glyph* glyph, u32 index)
{
    nw::font::CharWidths* charWidths;
    nw::font::FontTextureGlyph* glyphInfo = mFontInfo->mGlyph;
    s32 sheet = index / (u32)(glyphInfo->mSheetRow * glyphInfo->mSheetLine);
    glyph->mTexture = &glyphInfo->mSheetImage[glyphInfo->mSheetSize * sheet];
    nw::font::FontInformation* fontInfo = mFontInfo;
    nw::font::FontWidthTable* widths = fontInfo->mWidths;
    if (widths) {
        while (widths->mFirstIndex > index || index > widths->mLastIndex) {
            widths = widths->mNext;
            if (!widths) goto L22;
        }
        s32 widthIndex = index - widths->mFirstIndex;
        charWidths = (nw::font::CharWidths*)((u8*)widths + widthIndex * 3 + 0x8);
        goto L23;
    }
L22:;
    charWidths = &fontInfo->mDefaultWidths;
L23:;
    field<u16>(glyph, 0x4) = field<u16>(charWidths, 0x0);
    glyph->mCharWidth = charWidths->mCharWidth;
    glyph->mTextureObject = &mTexture;
    glyph->mSheet = sheet;
    u16 sheetRow = glyphInfo->mSheetRow;
    s32 cellIndex = index % (u32)(sheetRow * glyphInfo->mSheetLine);
    u8 cellHeight = glyphInfo->mCellHeight;
    u8 cellWidth = glyphInfo->mCellWidth;
    glyph->mHeight = cellHeight;
    glyph->mTextureFormat = glyphInfo->mSheetFormat;
    glyph->mTextureWidth = glyphInfo->mSheetWidth;
    glyph->mTextureHeight = glyphInfo->mSheetHeight;
    glyph->mCellX = (s32)((cellWidth + 1) * ((u32)cellIndex % sheetRow)) + 1;
    glyph->mCellY = (s32)((cellHeight + 1) * ((u32)cellIndex / sheetRow)) + 1;
}

s32 nw::font::ResFontBase::getDefaultCharWidths()
{
    return field<s32>(mFontInfo, 0x8);
}

bool nw::font::ResFontBase::hasBorder()
{
    return mFontInfo->mType == 2 ? 1 : 0;
}

s32 nw::font::ResFontBase::getWidth()
{
    return mFontInfo->mWidth;
}

s32 nw::font::ResFontBase::getAscent()
{
    return mFontInfo->mAscent;
}

s32 nw::font::ResFontBase::getHeight()
{
    return mFontInfo->mHeight;
}
