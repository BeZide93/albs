#include "Gfx/TextWriter.hpp"
#include "Menu/StringIterator.hpp"
#include "Menu/TextMenuParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::TextWriter::TextWriter()
{
    mViewport = NULL;
    mProjection = NULL;
    mCamera = NULL;
    sead::FontBase* sDefaultFont2 = sDefaultFont;
    if (!sDefaultFont2) sDefaultFont2 = sFallbackFont;
    mFont = sDefaultFont2;
    mCursor.x = 0.0f;
    mCursor.y = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mColor.r = 1.0f;
    mColor.g = 1.0f;
    mColor.b = 1.0f;
    mColor.a = 1.0f;
    unk34 = 0.0f;
    mLineSpace = 0.0f;
    mMatrix = NULL;
    mWidthLimit = flt(0x7F800000);
    mFormatBuffer = NULL;
    mFormatBufferSize = 0;
    mBeginsByItself = true;
}
