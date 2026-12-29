#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/Material.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/ResControl.hpp"
#include "Layout/TextBox.hpp"
#include "Library/Font.hpp"
#include "Library/FontResFont.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/FontTagProcessor.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/PaneVisitor.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nw::lyt::TextBox::calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty)
{
    nw::lyt::Pane::calculateMatrix(context, isParentDirty);
    if (mTextLength != 0 && mFont && mMaterial && (mTextFlags & 4) != 0) {
        mDispStringBuffer->mAreCommandsMade = false;
        mTextFlags &= ~4;
    }
}

// Everything that decides what the text looks like goes to the writer.
void nw::lyt::TextBox::setUpTextWriter(nw::font::TextWriterBase* writer)
{
    f32 x;
    u8 textPosition;
    s32 horizontalPosition;
    writer->mCursorX = 0.0f;
    writer->mCursorY = 0.0f;
    writer->mFont = (nw::font::ResFontBase*)mFont;
    if (mFont) {
        writer->setFontSize(mFontSize.x, mFontSize.y);
        writer->mLineSpace = mLineSpace;
        writer->mCharSpace = mCharSpace;
        if ((mTextFlags & 64) != 0) {
            writer->mWidthLimit = mSize.x;
        } else {
            writer->mWidthLimit = 3.40282347e38f;
        }
    }
    nw::font::TagProcessorBase* tagProcessor = mTagProcessor;
    if (tagProcessor) writer->mTagProcessor = tagProcessor;
    s32 textAlignment = mTextFlags & 3;
    s32 drawFlags = 0;
    if (textAlignment == 1) {
        textPosition = mTextPosition;
        horizontalPosition = textPosition & 3;
        if (horizontalPosition != 0) goto L32;
    } else if (textAlignment == 2) {
        drawFlags = 1;
        textPosition = mTextPosition;
        horizontalPosition = textPosition & 3;
        if (horizontalPosition != 0) goto L32;
    } else {
        s32 v6 = textAlignment;
        s32 v7 = 3;
        if (v6 != v7) {
            s32 v9 = mTextPosition & 3;
            s32 v8 = ((u32)v6 >= (u32)v7);
            if (v9 == 0) {
                drawFlags = 1;
                textPosition = mTextPosition;
                horizontalPosition = textPosition & 3;
                if (horizontalPosition == 0) goto L30_1;
                goto L32;
            }
            v6 = v9;
            v7 = 2;
            if (v6 != v7) {
                textPosition = mTextPosition;
                horizontalPosition = textPosition & 3;
                if (horizontalPosition == 0) goto L30_1;
                goto L32;
            }
        }
        drawFlags = 2;
        textPosition = mTextPosition;
        horizontalPosition = textPosition & 3;
        if (horizontalPosition != 0) goto L32;
    }
L30_1:;
    drawFlags |= 16;
    goto L34;
L32:;
    if (horizontalPosition == 2) drawFlags |= 32;
L34:;
    s32 verticalPosition = (u32)(textPosition << 0x1C) >> 0x1E;
    if (verticalPosition == 0) {
        drawFlags |= 0x100;
    } else if (verticalPosition == 2) {
        drawFlags |= 0x200;
    }
    writer->mDrawFlags = drawFlags;
    copy<2>(writer, (void*)mTextColors);
    writer->mItalicRatio = mItalicRatio;
}

void nw::lyt::TextBox::initialize()
{
    mTextBuffer = NULL;
    mTextId = NULL;
    mTextBufferLength = 0;
    mTextLength = 0;
    mFont = NULL;
    mFontSize.x = 0.0f;
    mTextPosition = 0;
    mFontSize.y = 0.0f;
    mLineSpace = 0.0f;
    mCharSpace = 0.0f;
    mTagProcessor = NULL;
    mDispStringBuffer = NULL;
    mItalicRatio = 0.0f;
    mShadowOffset.x = 0.0f;
    mShadowOffset.y = 0.0f;
    mShadowScale.x = 1.0f;
    mShadowScale.y = 1.0f;
    mShadowTopColor.r = 0;
    mShadowTopColor.g = 0;
    mShadowTopColor.b = 0;
    mShadowTopColor.a = 0xFF;
    mShadowBottomColor.r = 0;
    mShadowBottomColor.g = 0;
    mShadowBottomColor.b = 0;
    mShadowBottomColor.a = 0xFF;
    mShadowItalicRatio = 0.0f;
    field<s32>(this, 0xF4) = 0;
}

u16 nw::lyt::TextBox::setString(const char16* string, s32 offset)
{
    u32 copyLength = wcslen(string);
    if (mFont) {
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) {
            s32 textBufferLength = mTextBufferLength;
            if (textBufferLength != 0) textBufferLength = (u16)(textBufferLength - 1);
            if ((u32)offset < (u32)textBufferLength) {
                s32 freeLength = textBufferLength - offset;
                if ((u32)freeLength < copyLength) copyLength = freeLength;
                memcpy((void*)&textBuffer[offset], (void*)string, copyLength << 1);
                if (*mTextBuffer != 0) {
                    mTextLength = offset + copyLength;
                } else {
                    mTextLength = 0;
                }
                ((char16*)mTextBuffer)[mTextLength] = 0;
                mTextFlags |= 4;
                return copyLength;
            }
        }
    }
    return 0;
}

u16 nw::lyt::TextBox::setString(const char16* string, s32 offset, s32 length)
{
    s32 copyLength = length;
    if (mFont) {
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) {
            s32 textBufferLength = mTextBufferLength;
            if (textBufferLength != 0) textBufferLength = (u16)(textBufferLength - 1);
            if ((u32)offset < (u32)textBufferLength) {
                s32 freeLength = textBufferLength - offset;
                if ((u32)freeLength < (u32)copyLength) copyLength = freeLength;
                memcpy((void*)&textBuffer[offset], (void*)string, copyLength << 1);
                if (*mTextBuffer != 0) {
                    mTextLength = offset + copyLength;
                } else {
                    mTextLength = 0;
                }
                ((char16*)mTextBuffer)[mTextLength] = 0;
                mTextFlags |= 4;
                return copyLength;
            }
        }
    }
    return 0;
}

// The text comes from the game if there is a searcher for it, else from the layout's file.
nw::lyt::TextBox::TextBox(nw::lyt::ResTextBox* block, nw::lyt::ResTextBox* overrideBlock, nw::lyt::BuildArgSet* args, bool isBufferless)
    : nw::lyt::Pane((nw::lyt::ResPane*)block, args)
{
    nw::lyt::TextInfo textInfo;
    f32 x;
    nw::lyt::BuildResSet* overrideResSet;
    nw::lyt::BuildResSet* resSet;
    s32 v11;
    nw::lyt::ResTextBox* resTextBox = overrideBlock;
    nw::lyt::ResTextBox* resTextBox2 = block;
    mFontSize.x = 0.0f;
    mFontSize.y = 0.0f;
    if (!resTextBox) {
        resSet = args->mResSet;
        resTextBox = resTextBox2;
        overrideResSet = resSet;
    } else {
        overrideResSet = args->mOverrideResSet;
        if ((field<u16>(args, 0x24) & 1) != 0) {
            resSet = args->mResSet;
        } else {
            resSet = args->mOverrideResSet;
            resTextBox2 = resTextBox;
        }
    }
    initialize();
    u16 textBufferBytes = resTextBox2->mTextBufferBytes;
    s32 isShadowEnabled = resTextBox2->mTextBoxFlags & 1;
    u16 textBytes = resTextBox->mTextBytes;
    s32 bufferCharNum = textBufferBytes >> 1;
    if (bufferCharNum != 0) bufferCharNum--;
    s32 textCharNum = textBytes >> 1;
    if (textCharNum != 0) textCharNum--;
    s32 i = 0;
    do {
        s32 v9 = (s32)((u8*)resTextBox2 + i * 4);
        s32 v10 = (((field<u8>(v9, 0x68) | v11 & ~0xFF) & ~0xFF00 | field<u8>(v9, 0x69) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(v9, 0x6A) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(v9, 0x6B) << 0x18;
        v11 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v11, 0xAC) = v10;
    } while (i < 2);
    mFontSize.x = resTextBox2->mFontSize.x;
    mFontSize.y = resTextBox2->mFontSize.y;
    mTextPosition = resTextBox2->mTextPosition;
    s32 alignmentFlags = mTextFlags & ~3 | resTextBox2->mTextAlignment & 3;
    mTextFlags = alignmentFlags;
    mCharSpace = resTextBox2->mCharSpace;
    mLineSpace = resTextBox2->mLineSpace;
    mItalicRatio = resTextBox2->mItalicRatio;
    mTextFlags = alignmentFlags & ~8 | isShadowEnabled << 3;
    mShadowOffset = resTextBox2->mShadowOffset;
    mShadowScale = resTextBox2->mShadowScale;
    s32 v13 = (((resTextBox2->mShadowColors[0].r | (s32)args & ~0xFF) & ~0xFF00 | resTextBox2->mShadowColors[0].g << 8 & 0xFF00) & ~0xFF0000 | resTextBox2->mShadowColors[0].b << 16 & 0xFF0000) & 0xFFFFFF | resTextBox2->mShadowColors[0].a << 0x18;
    field<s32>(this, 0xE8) = v13;
    field<s32>(this, 0xEC) = (((resTextBox2->mShadowColors[1].r | v13 & ~0xFF) & ~0xFF00 | resTextBox2->mShadowColors[1].g << 8 & 0xFF00) & ~0xFF0000 | resTextBox2->mShadowColors[1].b << 16 & 0xFF0000) & 0xFFFFFF | resTextBox2->mShadowColors[1].a << 0x18;
    mShadowItalicRatio = resTextBox2->mShadowItalicRatio;
    s32 borderFlags = mTextFlags & ~16 | (resTextBox2->mTextBoxFlags & 4) << 2;
    mTextFlags = borderFlags;
    mTextFlags = (borderFlags & ~32 | (resTextBox2->mTextBoxFlags & 8) << 2) & ~128 | 64 | isBufferless << 7;
    s32* fontOffsets = &resSet->mFontList->unkC;
    nw::lyt::ResourceAccessor* resourceAccessor = resSet->mResourceAccessor;
    mFont = resourceAccessor->getFont((const char*)((u8*)fontOffsets + fontOffsets[resTextBox2->mFontIndex]));
    nw::lyt::ResBlock* materialList = resSet->mMaterialList;
    nw::lyt::BuildResSet* buildResSet = resSet;
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)materialList + field<s32>(materialList, resTextBox2->mMaterialIndex * 4 + 0xC));
    void* newMaterial = nw::lyt::allocateMemory(0xA0, 4);
    if (newMaterial) new (newMaterial) nw::lyt::Material(resMaterial, buildResSet);
    mMaterial = (nw::lyt::Material*)newMaterial;
    s32 textIdOffset = resTextBox->mTextIdOffset;
    s32 isTextFound = 0;
    if (textIdOffset != 0) mTextId = (const char*)((u8*)resTextBox + textIdOffset);
    if (args->mTextSearcher) {
        textInfo.mBufferLength = 0;
        textInfo.mForcedTextLength = -1;
        textInfo.mText = NULL;
        textInfo.mTextLength = 0;
        if ((resTextBox2->mTextBoxFlags & 2) != 0) textInfo.mForcedTextLength = bufferCharNum;
        LayoutTextSearcher* textSearcher = args->mTextSearcher;
        textSearcher->searchText(&textInfo, mTextId, (s32)args->mLayout, (GameTextBox*)this, (GameLayout*)overrideResSet->unk10);
        if (textInfo.mText) {
            s32 v22 = textInfo.mTextLength << 16;
            s32 foundCharNum = (u32)v22 >> 16;
            if (foundCharNum == 0) {
                const char* text = textInfo.mText;
                s32 j = 0;
                while (field<u16>(text, 0x0) != 0) {
                    text = &text[2];
                    j++;
                }
                foundCharNum = (u16)j;
            }
            s32 bufferLength = textInfo.mBufferLength;
            if (bufferLength == 0) {
                allocateStringBuffer(foundCharNum);
            } else {
                allocateStringBuffer((u16)bufferLength);
            }
            if (mTextBuffer) setString((const char16*)textInfo.mText, 0, foundCharNum);
            isTextFound = 1;
            goto LF4;
        }
    }
    if ((u32)bufferCharNum < (u32)textCharNum) bufferCharNum = textCharNum;
    allocateStringBuffer((u16)bufferCharNum);
LF4:;
    if (textCharNum != 0 && mTextBuffer && isTextFound == 0) setString((const char16*)((u8*)resTextBox + resTextBox->mTextOffset), 0, (u16)textCharNum);
}
