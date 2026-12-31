// Prints one conversion. The letter is a small one; the highest bit is set for numbers of 64 bits and for wide text.
// Returns how many words of the arguments it has used, 0 for what is no conversion.
s32 _printf_percent(PrintfState* state, s32 conversion, va_list args)
{
    switch (conversion) {
    case 'n': return _printf_charcount(state, conversion, args);
    case 'p': return _printf_hex_ptr(state, conversion, args);
    case 'f':
    case 'e':
    case 'g': return _printf_fp_dec(state, conversion, args);
    }
    if (state->mFlags & cPrintfFlag_LongLong) conversion |= 0x80;
    switch (conversion) {
    case 'i':
    case 'd':
    case 'u': return _printf_int_dec(state, conversion, args);
    case 'o': return _printf_int_oct(state, conversion, args);
    case 'x': return _printf_int_hex(state, conversion, args);
    case 'i' | 0x80:
    case 'd' | 0x80:
    case 'u' | 0x80: return _printf_longlong_dec(state, conversion, args);
    case 'o' | 0x80: return _printf_ll_oct(state, conversion, args);
    case 'x' | 0x80: return _printf_ll_hex(state, conversion, args);
    }
    if (state->mFlags & cPrintfFlag_Long) conversion |= 0x80;
    switch (conversion) {
    case 'c': return _printf_char(state, conversion, args);
    case 's': return _printf_string(state, conversion, args);
    case 'c' | 0x80: return _printf_wchar(state, conversion, args);
    case 's' | 0x80: return _printf_wstring(state, conversion, args);
    }
    return 0;
}
