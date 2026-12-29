#include "Message/MessageTag.hpp"

#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/TagOperation.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Called at each end of a line while the text is drawn; behind the last line of the page the page is done.
void MessageWriter::countDrawnLine()
{
    s32 v = (u16)(mDrawnLineNum + 1);
    u16 v2 = mLineNum;
    mDrawnLineNum = v;
    if (v2 <= (u32)v) {
        mIsPageDone = true;
        s32 letterNum = mLetterNum;
        if (letterNum != 0) {
            const char16* text = mText;
            while (text[letterNum] != 0xA) {
                letterNum--;
                if (letterNum == 0) return;
            }
            mLetterNum = letterNum;
        }
    }
}

void MessageWriter::startPause(u16 frames)
{
    u8 drawnPauseNum = mDrawnPauseNum;
    if (mPauseTimer == 0 && drawnPauseNum >= mPauseNum) mPauseTimer = frames;
    mDrawnPauseNum = drawnPauseNum + 1;
}

// Group 0: 2 size, 3 color. Group 1: 8 pause, 12 and 13 color on and off, 17 moves the cursor.
s32 GameTagProcessor::processTag(nw::font::PrintContext* context, MessageTag* tag, s32 a3)
{
    s32 color;
    s32 colorIndex;
    nw::font::TextWriterBase* writer2;
    u16 group = tag->mGroup;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (group == 0) {
        u16 kind = tag->mKind;
        if (kind == 1) return 0;
        if (kind == 2) {
            if (!mUsesSizes) return 0;
            if (!mIsScaleSaved) {
                mSavedScaleX = context->mWriter->mScaleX;
                mSavedScaleY = context->mWriter->mScaleY;
                mIsScaleSaved = true;
            }
            f32 scale = 1.0f;
            u16 size = field<u16>(tag, 0x8);
            if (size < 0x64) {
                scale = 0.9f;
            } else if (size > 0x64) {
                scale = 1.3f;
            }
            nw::font::TextWriterBase* writer = context->mWriter;
            f32 scaleY = mSavedScaleY * scale;
            writer->mScaleX = mSavedScaleX * scale;
            writer->mScaleY = scaleY;
            return 0;
        }
        if (kind != 3) return 0;
        if (field<u16>(tag, 0x8) >= 0xC) goto L69;
        if (!mIsColorSaved) {
            mSavedColor = field<s32>(context->mWriter, 0x0);
            mIsColorSaved = true;
        }
        writer2 = context->mWriter;
        colorIndex = field<u16>(tag, 0x8);
    } else {
        if (group != 1) return 0;
        MessageWriter* writer3 = mWriter;
        if (!writer3) return 0;
        u16 kind2 = tag->mKind;
        if (kind2 == 8) {
            writer3->startPause((u16)(tag->mArgs[0] + (tag->mArgs[1] << 8)));
            return 0;
        }
        if (kind2 != 0xC) {
            if (kind2 == 0xD) {
                if (!mUsesColors) return 0;
                goto L69;
            }
            if (kind2 != 0x11) return 0;
            f32* cursor = &context->mWriter->mCursorX;
            f32 cursorY = (f32)(s16)(tag->mArgs[2] + (tag->mArgs[3] << 8));
            *cursor = (f32)(s16)(tag->mArgs[0] + (tag->mArgs[1] << 8));
            cursor[1] = cursorY;
            return 0;
        }
        if (!mUsesColors) return 0;
        if (!mIsColorSaved) {
            mSavedColor = field<s32>(context->mWriter, 0x0);
            mIsColorSaved = true;
        }
        writer2 = context->mWriter;
        colorIndex = mUsesSecondColor ? 0xB : 9;
    }
    MessageMgr::getColor(&color, sMessageMgr2, colorIndex);
    field<s32>(writer2, 0x0) = color;
    field<s32>(writer2, 0x4) = color;
    return 0;
L69:;
    nw::font::TextWriterBase* writer4 = context->mWriter;
    s32 savedColor = mSavedColor;
    field<s32>(writer4, 0x0) = savedColor;
    field<s32>(writer4, 0x4) = savedColor;
    return 0;
}

TagOperation GameTagProcessor::process(s32 code, nw::font::PrintContext* context)
{
    s32 r3;
    const char16* next;
    f32 fixedWidth;
    if (code == 9) {
        nw::font::TextWriterBase* writer = context->mWriter;
        s32 tabWidth = writer->mTabWidth;
        if (tabWidth > 0) {
            if (writer->mIsWidthFixed) {
                fixedWidth = writer->mFixedWidth;
            } else {
                fixedWidth = writer->getFontWidth();
            }
            f32 originX = context->mOriginX;
            f32 tabSize = (f32)tabWidth * fixedWidth;
            writer->mCursorX = originX + tabSize * (f32)(toInt((writer->mCursorX - originX) / tabSize) + 1);
        }
        return cTagOperation_NoCharSpace;
    }
    if (code == 0xA) {
        nw::font::TextWriterBase* writer2 = context->mWriter;
        f32 originX2 = context->mOriginX;
        f32 lineHeight3 = writer2->getLineHeight();
        f32 cursorY = writer2->mCursorY;
        writer2->mCursorX = originX2;
        writer2->mCursorY = lineHeight3 + cursorY;
        MessageWriter* writer3 = mWriter;
        if (writer3) writer3->countDrawnLine();
        return cTagOperation_NextLine;
    }
    const char16* text = context->mText;
    char16 letter = text[-1];
    if (letter == 0xE) {
        next = (const char16*)((u8*)text + text[2] + 0x6);
    } else {
        if (letter != 0xF) {
            next = &text[-1];
            context->mText = &text[-1];
            goto L45;
        }
        next = &text[2];
    }
    context->mText = next;
    if (&text[-1]) return (TagOperation)processTag(context, (MessageTag*)&text[-1], r3);
L45:;
    context->mText = &next[1];
    return cTagOperation_Default;
}

TagOperation GameTagProcessor::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    f32 x3;
    f32 x4;
    const char16* next;
    f32 x6;
    f32 x7;
    f32 fixedWidth;
    if (code == 9) {
        nw::font::TextWriterBase* writer = context->mWriter;
        rect->mLeft = writer->mCursorX;
        nw::font::TextWriterBase* writer2 = context->mWriter;
        s32 tabWidth = writer2->mTabWidth;
        if (tabWidth > 0) {
            if (writer2->mIsWidthFixed) {
                fixedWidth = writer2->mFixedWidth;
            } else {
                fixedWidth = writer2->getFontWidth();
            }
            f32 originX = context->mOriginX;
            f32 tabSize = (f32)tabWidth * fixedWidth;
            writer2->mCursorX = originX + tabSize * (f32)(toInt((writer2->mCursorX - originX) / tabSize) + 1);
        }
        rect->mRight = writer->mCursorX;
        rect->mTop = writer->mCursorY;
        f32 fontHeight3 = writer->getFontHeight();
        f32 top = rect->mTop;
        f32 bottom = fontHeight3 + top;
        rect->mBottom = bottom;
        f32 left = rect->mLeft;
        f32 right = rect->mRight;
        if (!(right - left >= 0.0f)) {
            x3 = right;
            right = left;
        } else {
            x3 = left;
        }
        rect->mLeft = x3;
        rect->mRight = right;
        if (bottom - top >= 0.0f) {
            x4 = top;
            top = bottom;
        } else {
            x4 = bottom;
        }
        rect->mTop = x4;
        rect->mBottom = top;
        return cTagOperation_NoCharSpace;
    }
    if (code != 0xA) {
        const char16* text = context->mText;
        char16 letter = text[-1];
        if (letter == 0xE) {
            next = (const char16*)((u8*)text + text[2] + 0x6);
        } else {
            if (letter != 0xF) {
                next = &text[-1];
                context->mText = &text[-1];
                goto L7A;
            }
            next = &text[2];
        }
        context->mText = next;
        if (&text[-1]) return cTagOperation_Default;
    L7A:;
        context->mText = &next[1];
        return cTagOperation_Default;
    }
    nw::font::TextWriterBase* writer3 = context->mWriter;
    rect->mRight = writer3->mCursorX;
    rect->mTop = writer3->mCursorY;
    nw::font::TextWriterBase* writer4 = context->mWriter;
    f32 originX2 = context->mOriginX;
    f32 lineHeight3 = writer4->getLineHeight();
    f32 cursorY = writer4->mCursorY;
    writer4->mCursorX = originX2;
    writer4->mCursorY = lineHeight3 + cursorY;
    rect->mLeft = writer3->mCursorX;
    f32 fontHeight9 = context->mWriter->getFontHeight();
    f32 bottom2 = fontHeight9 + writer3->mCursorY;
    rect->mBottom = bottom2;
    f32 right2 = rect->mRight;
    f32 left2 = rect->mLeft;
    f32 top2 = rect->mTop;
    if (!(right2 - left2 >= 0.0f)) {
        x6 = right2;
        right2 = left2;
    } else {
        x6 = left2;
    }
    rect->mLeft = x6;
    rect->mRight = right2;
    if (!(bottom2 - top2 >= 0.0f)) {
        x7 = bottom2;
        bottom2 = top2;
    } else {
        x7 = top2;
    }
    rect->mTop = x7;
    rect->mBottom = bottom2;
    return cTagOperation_NextLine;
}

GameTagProcessor::GameTagProcessor(GameTextBox* textBox, MessageWriter* writer)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mWriter = writer;
    mSavedColor = (s32)(s32)0xFF000000;
    mIsColorSaved = false;
    mIsScaleSaved = false;
    mUsesColors = true;
    mUsesSizes = true;
    mUsesSecondColor = false;
    mSavedScaleX = 1.0f;
    mSavedScaleY = 1.0f;
    mTextBox = textBox;
}

void MessageMgr::getColor(s32* out, MessageMgr* mgr, s32 index)
{
    s32 v3;
    if (index >= 0) {
        MessageProject* project = mgr->mProject;
        if (project) {
            s32 v = project->mColorNum;
            if (v > index) {
                void* colors = project->mColors;
                if ((u32)v > (u32)index) colors = (u8*)colors + index * 4;
                s32 v2 = field<s32>(colors, 0x0);
                v3 = v2 << 0x18 | (u32)(v2 << 16) >> 0x18 << 16 | (u32)(v2 << 8) >> 0x18 << 8 | (u32)v2 >> 0x18;
                goto L14;
            }
        }
    }
    v3 = (s32)(s32)0xFF000000;
L14:;
    *out = v3;
}
