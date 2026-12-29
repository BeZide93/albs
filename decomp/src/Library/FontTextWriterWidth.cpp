#include "Library/FontTextWriterWidth.hpp"

#include "Library/FontResFontBase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Types.hpp"

f32 nw::font::TextWriterBase::getFontWidth()
{
    nw::font::ResFontBase* font = mFont;
    s32 width = font->getWidth();
    return (f32)width * mScaleX;
}
