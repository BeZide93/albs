#include "Layout/TextDrawRect.hpp"
#include "Library/FontTagProcessor.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/TagOperation.hpp"
#include "Message/MessageTag.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::font::TagProcessorBase::beginPrint(nw::font::PrintContext* context)
{

}

TagOperation nw::font::TagProcessorBase::process(s32 code, nw::font::PrintContext* context)
{
    f32 fixedWidth;
    s32 operation;
    if (code != 9) {
        if (code != 0xA) {
            operation = 0;
        } else {
            nw::font::TextWriterBase* writer2 = context->mWriter;
            f32 originX2 = context->mOriginX;
            f32 lineHeight3 = writer2->getLineHeight();
            f32 cursorY = writer2->mCursorY;
            writer2->mCursorX = originX2;
            operation = 3;
            writer2->mCursorY = lineHeight3 + cursorY;
        }
        return (TagOperation)operation;
    }
    nw::font::TextWriterBase* writer = context->mWriter;
    s32 tabWidth = writer->mTabWidth;
    if (tabWidth > 0) {
        if (writer->mIsWidthFixed) {
            fixedWidth = writer->mFixedWidth;
        } else {
            fixedWidth = writer->getFontWidth();
        }
        f32 originX = context->mOriginX;
        f32 tabLength = (f32)tabWidth * fixedWidth;
        writer->mCursorX = originX + tabLength * (f32)(toInt((writer->mCursorX - originX) / tabLength) + 1);
    }
    return cTagOperation_NoCharSpace;
}

TagOperation nw::font::TagProcessorBase::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    f32 newTop;
    f32 newLineLeft;
    f32 newLineTop;
    s32 operation;
    f32 fixedWidth;
    f32 newLeft;
    if (code != 9) {
        if (code != 0xA) {
            operation = 0;
        } else {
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
            f32 newLineBottom = fontHeight9 + writer3->mCursorY;
            rect->mBottom = newLineBottom;
            f32 left2 = rect->mLeft;
            f32 top2 = rect->mTop;
            f32 right2 = rect->mRight;
            if (right2 - left2 >= 0.0f) {
                newLineLeft = left2;
                left2 = right2;
            } else {
                newLineLeft = right2;
            }
            rect->mLeft = newLineLeft;
            rect->mRight = left2;
            if (!(newLineBottom - top2 >= 0.0f)) {
                newLineTop = newLineBottom;
                newLineBottom = top2;
            } else {
                newLineTop = top2;
            }
            rect->mTop = newLineTop;
            operation = 3;
            rect->mBottom = newLineBottom;
        }
        return (TagOperation)operation;
    }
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
        f32 tabLength = (f32)tabWidth * fixedWidth;
        writer2->mCursorX = originX + tabLength * (f32)(toInt((writer2->mCursorX - originX) / tabLength) + 1);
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
        newLeft = right;
        right = left;
    } else {
        newLeft = left;
    }
    rect->mLeft = newLeft;
    rect->mRight = right;
    if (bottom - top >= 0.0f) {
        newTop = top;
        top = bottom;
    } else {
        newTop = bottom;
    }
    rect->mTop = newTop;
    rect->mBottom = top;
    return cTagOperation_NoCharSpace;
}

void nw::font::TagProcessorBase::endPrint(nw::font::PrintContext* context)
{

}

nw::font::TagProcessorBase::TagProcessorBase()
{

}

nw::font::TagProcessorBase::~TagProcessorBase()
{

}
