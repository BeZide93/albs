#include "Library/FontResFontBuffer.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/FontResFont.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/FontResFontResource.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::font::ResFont::initializeTexture()
{
    nw::font::FontTextureGlyph* glyph = mFontInfo->mGlyph;
    s32 sheetCount = getSheetCount();
    mTexture.set(0, glyph->mSheetImage, glyph->mSheetFormat, glyph->mSheetWidth, glyph->mSheetHeight, (u16)sheetCount, glyph->mSheetSize, true);
}

void nw::font::ResFont::setResourceBuffer(nw::ut::BinaryFileHeader* resource, nw::font::OldFontInformation* fontInfo, nw::font::FontKerningTable* kerningTable)
{
    mKerningTable = kerningTable;
    mResource = resource;
    mFontInfo = (nw::font::FontInformation*)fontInfo;
    if ((s32)resource->mSignature != 0x554E4643) {
        mSheetCount = field<u8>(fontInfo->mWidths, 0x2);
        mBaseline = field<u16>(fontInfo->mWidths, 0x8);
        return;
    }
    mConvertedFontInfo.mType = fontInfo->mType;
    mConvertedFontInfo.mHeight = fontInfo->mHeight;
    mConvertedFontInfo.mWidth = fontInfo->mWidth;
    mConvertedFontInfo.mAscent = fontInfo->mAscent;
    mConvertedFontInfo.mLineFeed = fontInfo->mLineFeed;
    mConvertedFontInfo.mAlternateGlyphIndex = fontInfo->mAlternateGlyphIndex;
    field<u16>(this, 0x34) = field<u16>(fontInfo, 0x4);
    mConvertedFontInfo.mDefaultWidths.mCharWidth = fontInfo->mDefaultWidths.mCharWidth;
    mConvertedFontInfo.mEncoding = fontInfo->mEncoding;
    mConvertedFontInfo.mGlyph = (nw::font::FontTextureGlyph*)fontInfo->mGlyph;
    mConvertedFontInfo.mWidths = fontInfo->mWidths;
    mConvertedFontInfo.mCodeMap = fontInfo->mCodeMap;
    mSheetCount = fontInfo->mGlyph->mSheetCount;
    mBaseline = fontInfo->mGlyph->mBaseline;
    mFontInfo = &mConvertedFontInfo;
}
