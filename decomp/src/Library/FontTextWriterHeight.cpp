#include "Library/FontTextWriterHeight.hpp"

#include "Library/FontResFontBase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Types.hpp"

f32 nw::font::TextWriterBase::getFontHeight()
{
    nw::font::ResFontBase* font = mFont;
    s32 height = font->getHeight();
    return (f32)height * mScaleY;
}
