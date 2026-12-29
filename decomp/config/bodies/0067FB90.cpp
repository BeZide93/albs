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

bool nw::font::TextWriterBase::calculateLineRect(nw::ut::Rect* rect, const char16** text, s32 length)
{
    const char16* const end = *text + length;
    const bool hasWidthLimit = mWidthLimit < 3.40282347e38f;
    const char16* previousText = NULL;
    const f32 startX = 0.0f;
    f32 x = startX;
    bool hasCharSpace = false;
    bool isLimitReached = false;
    bool endsLine = false;

    nw::font::PrintContext context;
    context.mWriter = this;
    context.mText = *text;
    context.mTextEnd = end;
    context.mOriginX = 0.0f;
    context.mOriginY = 0.0f;
    context.mScaleX = mScaleX;
    context.mScaleY = mScaleY;
    context.mFlags = 0;
    context.mPreviousCode = 0;

    nw::font::CharStrmReader reader = mFont->getCharStrmReader();

    const f32 height = mLineSpace + (f32)(mFont != NULL ? mFont->getLineFeed() : 0) * mScaleY - mLineSpace;
    rect->mLeft = 0.0f;
    rect->mRight = 0.0f;
    rect->mTop = height < 0.0f ? height : 0.0f;
    rect->mBottom = height > 0.0f ? height : 0.0f;

    reader.mText = *text;
    for (;;) {
        // A line that gets too long ends before the character that is too much.
        const u16 code = endsLine ? '\n' : readNextChar(&reader);
        endsLine = false;
        if (reader.mText > end) break;

        if (code < ' ') {
            nw::ut::Rect tagRect = makeRect(x, 0.0f, 0.0f, 0.0f);
            context.mText = reader.mText;
            context.mFlags = hasCharSpace ? 0 : 1;
            mCursorX = x;

            if (hasWidthLimit && code != '\n' && previousText != NULL) {
                nw::font::PrintContext triedContext = context;
                nw::font::TextWriterBase writer = *this;
                nw::ut::Rect triedRect = makeRect(0.0f, 0.0f, 0.0f, 0.0f);
                triedContext.mWriter = &writer;
                mTagProcessor->calcRect(&triedRect, code, &triedContext);
                if (triedRect.mRight - triedRect.mLeft > 0.0f && writer.mCursorX - context.mOriginX > mWidthLimit) {
                    isLimitReached = true;
                    endsLine = true;
                    context.mPreviousCode = 0;
                    reader.mText = previousText;
                    continue;
                }
            }

            const TagOperation operation = mTagProcessor->calcRect(&tagRect, code, &context);
            reader.mText = context.mText;
            rect->mLeft = rect->mLeft > tagRect.mLeft ? tagRect.mLeft : rect->mLeft;
            rect->mTop = rect->mTop > tagRect.mTop ? tagRect.mTop : rect->mTop;
            rect->mRight = rect->mRight < tagRect.mRight ? tagRect.mRight : rect->mRight;
            rect->mBottom = rect->mBottom < tagRect.mBottom ? tagRect.mBottom : rect->mBottom;
            x = mCursorX;

            if (operation == cTagOperation_EndDraw) {
                *text += length;
                return false;
            }
            if (operation == cTagOperation_NextLine) break;
            if (operation == cTagOperation_NoCharSpace) {
                hasCharSpace = false;
            } else if (operation == cTagOperation_CharSpace) {
                hasCharSpace = true;
            }
        } else {
            f32 nextX = x;
            if (hasCharSpace) nextX += mCharSpace;
            if (mIsWidthFixed) {
                nextX += mFixedWidth;
            } else {
                nextX += (f32)mFont->getCharWidth(code) * mScaleX;
            }
            nextX += (f32)mFont->getKerning(context.mPreviousCode, code) * mScaleX;
            if (hasWidthLimit && previousText != NULL && nextX - startX > mWidthLimit) {
                isLimitReached = true;
                endsLine = true;
                context.mPreviousCode = 0;
                reader.mText = previousText;
                continue;
            }
            x = nextX;
            rect->mLeft = rect->mLeft > x ? x : rect->mLeft;
            rect->mRight = rect->mRight < x ? x : rect->mRight;
            hasCharSpace = true;
            context.mPreviousCode = code;
        }
        if (hasWidthLimit) previousText = reader.mText;
    }
    *text = reader.mText;
    return isLimitReached;
}
