#include "Layout/TextDrawRect.hpp"

#include "Layout/TextBox.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/FontTagProcessor.hpp"
#include "Library/PaneVisitor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::ut::Rect getTextDrawRect(nw::lyt::TextBox* textBox)
{
    nw::ut::Rect result;
    s32 writer[18];
    sead::Vector2f textSize;
    nw::ut::Rect rect;
    s32 v;
    f32 x;
    F2 q1;
    F2 q2;
    F2 q3;
    if (!textBox->mFont) {
        result.mLeft = 0.0f;
        result.mTop = 0.0f;
        result.mRight = 0.0f;
        result.mBottom = 0.0f;
        return result;
    }
    ((nw::font::TextWriterBase*)writer)->construct();
    ((nw::font::TextWriterBase*)writer)->mCursorX = 0.0f;
    ((nw::font::TextWriterBase*)writer)->mCursorY = 0.0f;
    ((nw::font::TextWriterBase*)writer)->mFont = (nw::font::ResFontBase*)textBox->mFont;
    if (textBox->mFont) {
        ((nw::font::TextWriterBase*)writer)->setFontSize(textBox->mFontSize.x, textBox->mFontSize.y);
        ((nw::font::TextWriterBase*)writer)->mLineSpace = textBox->mLineSpace;
        ((nw::font::TextWriterBase*)writer)->mCharSpace = textBox->mCharSpace;
        if ((textBox->mTextFlags & 64) != 0) {
            ((nw::font::TextWriterBase*)writer)->mWidthLimit = textBox->mSize.x;
        } else {
            ((nw::font::TextWriterBase*)writer)->mWidthLimit = 3.40282347e38f;
        }
    }
    nw::font::TagProcessorBase* tagProcessor = textBox->mTagProcessor;
    if (tagProcessor) ((nw::font::TextWriterBase*)writer)->mTagProcessor = tagProcessor;
    rect.mLeft = 0.0f;
    rect.mTop = 0.0f;
    rect.mRight = 0.0f;
    rect.mBottom = 0.0f;
    ((nw::font::TextWriterBase*)writer)->calcStringRect(&rect, textBox->mTextBuffer, textBox->mTextLength);
    f32 height = rect.mBottom - rect.mTop;
    textSize.x = rect.mRight - rect.mLeft;
    textSize.y = height;
    q1 = textBox->getVtxPos();
    f32 paneX = q1.v[0];
    f32 paneY = q1.v[1];
    q2 = textBox->getTextOffset(&textBox->mSize, false);
    f32 boxOffsetX = q2.v[0];
    f32 boxOffsetY = q2.v[1];
    q3 = textBox->getTextOffset(&textSize, true);
    f32 textOffsetX = q3.v[0];
    f32 textOffsetY = q3.v[1];
    f32 top = paneY - (boxOffsetY - textOffsetY);
    f32 left = boxOffsetX - textOffsetX + paneX;
    rect.mLeft = left;
    f32 right = left + textSize.x;
    f32 bottom = top - textSize.y;
    result.mLeft = left;
    result.mTop = top;
    result.mRight = right;
    result.mBottom = bottom;
    ((nw::font::TextWriterBase*)writer)->~TextWriterBase();
    return result;
}
