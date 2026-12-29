#include "Menu/TextMenuItemParts.hpp"

#include "Math/Vector.hpp"
#include "Menu/TextMenuDrawer.hpp"
#include "Menu/TextMenuItem.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

void TextMenuItem::drawBack(TextMenuDrawer* drawer, sead::Vector3f* position, sead::Vector2f* size)
{
    drawer->drawItemBack(position, size);
}

void TextMenuItem::drawText(TextMenuDrawer* drawer, sead::Vector3f* position)
{
    sead::FixedSafeString<128> text;
    getText(&text);
    drawer->drawItemText(position, &text);
}

TextMenuItem::TextMenuItem()
    : mIndex(-1),
      unk8(-1),
      mIndent(0)
{
}

TextMenuItem::~TextMenuItem()
{

}

void TextMenuItem::getText(sead::BufferedSafeString* out)
{
    out->copy(mText);
}
