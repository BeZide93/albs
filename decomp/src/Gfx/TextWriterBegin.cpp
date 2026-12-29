#include "Gfx/TextWriter.hpp"
#include "Menu/StringIterator.hpp"

void sead::TextWriter::beginDraw()
{
    sead::FontBase* font = mFont;
    font->begin();
    mBeginsByItself = false;
}
