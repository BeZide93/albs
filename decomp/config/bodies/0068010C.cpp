static u16 readNextChar(nw::font::CharStrmReader* reader)
{
    return (reader->*(u16 (nw::font::CharStrmReader::*&)())reader->mReadFunction)();
}

static nw::ut::Rect makeRect(f32 left, f32 top, f32 right, f32 bottom)
{
    nw::ut::Rect rect;
    rect.mLeft = left;
    rect.mTop = top;
    rect.mRight = right;
    rect.mBottom = bottom;
    return rect;
}

f32 nw::font::TextWriterBase::printImpl(const char16* text, s32 length)
{
    const bool hasWidthLimit = mWidthLimit < 3.40282347e38f;
    const char16* previousText = text;
    const char16* lineText = text;
    f32 lineWidth = 0.0f;
    bool hasCharSpace = false;
    bool endsLine = false;

    f32 startX = mCursorX;
    f32 startY = mCursorY;
    const f32 oldCursorY = startY;
    f32 textWidth = adjustCursor(&startX, &startY, text, length);
    const f32 offsetY = oldCursorY - mCursorY;

    nw::font::PrintContext context;
    context.mWriter = this;
    context.mText = text;
    context.mTextEnd = text + length;
    context.mOriginX = startX;
    context.mOriginY = startY;
    context.mScaleX = mScaleX;
    context.mScaleY = mScaleY;
    context.mFlags = 0;
    context.mPreviousCode = 0;

    nw::font::CharStrmReader reader = mFont->getCharStrmReader();
    reader.mText = text;
    mTagProcessor->beginPrint(&context);

    for (;;) {
        // A line that gets too long ends before the character that is too much.
        const u16 code = endsLine ? '\n' : readNextChar(&reader);
        endsLine = false;
        if (reader.mText - text > length) break;

        if (code < ' ') {
            context.mText = reader.mText;
            context.mFlags = hasCharSpace ? 0 : 1;

            if (hasWidthLimit && code != '\n' && previousText != lineText) {
                nw::font::PrintContext triedContext = context;
                nw::font::TextWriterBase writer = *this;
                nw::ut::Rect triedRect = makeRect(0.0f, 0.0f, 0.0f, 0.0f);
                triedContext.mWriter = &writer;
                mTagProcessor->calcRect(&triedRect, code, &triedContext);
                if (triedRect.mRight - triedRect.mLeft > 0.0f && writer.mCursorX - context.mOriginX > mWidthLimit) {
                    endsLine = true;
                    context.mPreviousCode = 0;
                    reader.mText = previousText;
                    continue;
                }
            }

            const TagOperation operation = mTagProcessor->process(code, &context);
            lineWidth = mCursorX - startX;
            if (operation == cTagOperation_NextLine) {
                const s32 align = mDrawFlags & 3;
                if (align == 1) {
                    const f32 width = calculateLineWidth(context.mText, length - (context.mText - text));
                    mCursorX = context.mOriginX + (ceilf(textWidth * 0.5f) - ceilf(width * 0.5f));
                } else if (align == 2) {
                    const f32 width = calculateLineWidth(context.mText, length - (context.mText - text));
                    mCursorX = context.mOriginX + (textWidth - width);
                } else {
                    const f32 width = mCursorX - context.mOriginX;
                    mCursorX = context.mOriginX;
                    textWidth = width > textWidth ? width : textWidth;
                }
                if (hasWidthLimit) lineText = reader.mText;
                hasCharSpace = false;
            } else if (operation == cTagOperation_NoCharSpace) {
                hasCharSpace = false;
            } else if (operation == cTagOperation_CharSpace) {
                hasCharSpace = true;
            } else if (operation == cTagOperation_EndDraw) {
                break;
            }
            reader.mText = context.mText;
        } else {
            const f32 cursorY = mCursorY;
            const f32 kerning = (f32)mFont->getKerning(context.mPreviousCode, code) * mScaleX;
            nw::font::Glyph glyph;
            mFont->getGlyph(&glyph, code);

            f32 nextWidth = lineWidth;
            if (hasCharSpace) nextWidth += mCharSpace;
            nextWidth += mIsWidthFixed ? mFixedWidth : (f32)(u32)glyph.mCharWidth * mScaleX;
            nextWidth += kerning;
            if (hasWidthLimit && previousText != lineText && nextWidth > mWidthLimit) {
                endsLine = true;
                context.mPreviousCode = 0;
                reader.mText = previousText;
                continue;
            }
            lineWidth = nextWidth;

            if (hasCharSpace) mCursorX += mCharSpace;
            hasCharSpace = true;
            mCursorX += kerning;
            mCursorY += (f32)-mFont->getBaselineOffset() * mScaleY;
            printGlyph(&glyph);
            mCursorY = cursorY;
            context.mPreviousCode = code;
        }
        if (hasWidthLimit) previousText = reader.mText;
    }

    const f32 width = mCursorX - context.mOriginX;
    textWidth = textWidth < width ? width : textWidth;
    const s32 verticalOrigin = mDrawFlags & 0x300;
    if (verticalOrigin == 0x100 || verticalOrigin == 0x200) {
        mCursorY = oldCursorY;
    } else {
        mCursorY += offsetY;
    }
    mTagProcessor->endPrint(&context);
    return textWidth;
}
