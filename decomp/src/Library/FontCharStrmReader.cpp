#include "Library/FontCharStrmReader.hpp"

#include "Raw.hpp"
#include "Types.hpp"

u16 nw::font::CharStrmReader::readNextCharSjis()
{
    const char16* nextText;
    const char16* text = mText;
    s32 code = field<u8>(text, 0x0);
    if ((u32)(code - 0x81) >= 0x1F && (u32)code < 0xE0) {
        nextText = (const char16*)((u8*)text + 0x1);
    } else {
        nextText = &text[1];
        code = field<u8>(text, 0x1) | code << 8;
    }
    mText = nextText;
    return code;
}

u16 nw::font::CharStrmReader::readNextCharUtf8()
{
    const char16* nextText;
    const char16* text = mText;
    s32 code = field<u8>(text, 0x0);
    if ((code & 128) == 0) {
        mText = (const char16*)((u8*)text + 0x1);
    } else {
        if ((code & 0xE0) == 0xC0) {
            nextText = &text[1];
            code = field<u8>(text, 0x1) & 0x3F | (code & 0x1F) << 6;
        } else {
            nextText = (const char16*)((u8*)text + 0x3);
            code = (u16)(field<u8>(text, 0x2) & 0x3F | (code << 0xC | (field<u8>(text, 0x1) & 0x3F) << 6));
        }
        mText = nextText;
    }
    return code;
}

u16 nw::font::CharStrmReader::readNextCharUtf16()
{
    const char16* text = mText;
    char16 code = *text;
    mText = &text[1];
    return code;
}

u16 nw::font::CharStrmReader::readNextCharCp1252()
{
    const char16* text = mText;
    u8 code = field<u8>(text, 0x0);
    mText = (const char16*)((u8*)text + 0x1);
    return code;
}
