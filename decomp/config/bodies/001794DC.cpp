const char16* MessageWriter::insertNumber(const char16* at, s32 digits, s32 number, s32 numberIndex)
{
    sead::WFixedSafeString<16> text;
    s32 value = number < 0 ? mNumbers[numberIndex] : number;
    switch (digits) {
    case 2:
        text.format(L"%02d", value);
        break;
    case 3:
        text.format(L"%03d", value);
        break;
    case 4:
        text.format(L"%04d", value);
        break;
    case 5:
        text.format(L"%05d", value);
        break;
    default:
        text.format(L"%d", value);
        break;
    }
    const char16* string = text.cstr();
    return insertText(at, string, text.calcLength() * sizeof(char16));
}
