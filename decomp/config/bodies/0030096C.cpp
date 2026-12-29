s32 _printf_fp_dec_real(PrintfState* state, s32 conversion, va_list args)
{
    const s32 infinite = 3;
    const s32 notANumber = 7;
    const s32 mostDigits = 17;
    const s32 noExponent = 0x80000000;

    f64 value = va_arg(args, f64);
    s32 kind = __ARM_fpclassify(((const s32*)&value)[0], ((const s32*)&value)[1]);
    s32 sign = '\0';
    if (((const s32*)&value)[1] < 0) {
        sign = '-';
    } else if (state->mFlags & cPrintfFlag_Plus) {
        sign = '+';
    } else if (state->mFlags & cPrintfFlag_Space) {
        sign = ' ';
    }
    if (kind == infinite || kind >= notANumber) {
        _printf_fp_infnan(state, conversion, kind, sign);
        return 2;
    }

    s32 precision = state->mFlags & cPrintfFlag_Precision ? state->mPrecision : 6;
    char digits[32];
    FpDigits found;
    s32 length = 0;                                                          // how many digits are printed
    s32 point = 0;                                                           // how many of them are in front of the point
    s32 first = 0;                                                           // where they start: zeros where digits has none
    s32 exponent = noExponent;
    switch (conversion) {
    case 'e':
        found = _fp_digits((u8*)digits, &value, precision < mostDigits ? precision + 1 : mostDigits, false);
        length = precision + 1;
        point = 1;
        exponent = found.mExponent;
        break;
    case 'f':
        found = _fp_digits((u8*)digits, &value, precision, true);
        length = found.mIsFixed ? found.mCount : found.mExponent + precision + 1;
        if (length <= precision) {
            first = length - precision - 1;
            length = precision + 1;
        }
        point = length - precision;
        break;
    case 'g':
        if (precision < 1) precision = 1;
        found = _fp_digits((u8*)digits, &value, precision > mostDigits ? mostDigits : precision, false);
        length = precision;
        if ((state->mFlags & cPrintfFlag_Alternate) == 0) {
            if (found.mCount < length) length = found.mCount;
            while (length > 1 && digits[length - 1] == '0') --length;
        }
        if (found.mExponent >= precision || found.mExponent < -4) {
            point = 1;
            exponent = found.mExponent;
        } else {
            if (found.mExponent <= 0) {
                first = found.mExponent;
                length -= found.mExponent;
            } else if (length < found.mExponent + 1) {
                length = found.mExponent + 1;
            }
            point = found.mExponent - first + 1;
        }
        break;
    }
    if ((state->mFlags & cPrintfFlag_Alternate) == 0 && point >= length) point = -1;      // nothing behind it

    char buffer[8];
    char* const end = buffer + sizeof(buffer) - 1;
    char* text = end;
    *text = '\0';
    if (exponent != noExponent) {
        char exponentSign = '+';
        if (exponent < 0) {
            exponent = -exponent;
            exponentSign = '-';
        }
        for (s32 least = 2; least > 0 || exponent != 0; --least, exponent /= 10) *--text = '0' + exponent % 10;
        *--text = exponentSign;
        *--text = state->mFlags & cPrintfFlag_UpperCase ? 'E' : 'e';
    }

    state->mWidth -= (sign != '\0') + length + (point >= 0) + (end - text);
    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mCount;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);
    for (; length > 0; --length, ++first) {
        state->put(first >= 0 && first < found.mCount ? digits[first] : '0');
        ++state->mCount;
        if (--point == 0) {
            const s32* numeric = __rt_locale()->mNumeric;                    // starts with where the text of the point is
            state->put(((const char*)numeric)[*numeric]);
            ++state->mCount;
        }
    }
    while (text < end) {
        state->put(*text++);
        ++state->mCount;
    }
    _printf_post_padding(state);
    return 2;
}
