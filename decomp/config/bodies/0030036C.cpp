static const u8 cPrintfFlags[] = {                                           // from ' ' to '0'
    cPrintfFlag_Space, 0, 0, cPrintfFlag_Alternate, 0, 0, 0, 0, 0, 0, 0, cPrintfFlag_Plus, 0, cPrintfFlag_Left, 0, 0, cPrintfFlag_Zero
};

s32 __printf(PrintfState* state, va_list args)
{
    state->mCount = 0;
    for (;;) {
        s32 character = state->get();
        if (character == '\0') return state->mCount;
        if (character != '%') {
            state->put(character);
            ++state->mCount;
            continue;
        }

        u32 flags = 0;
        for (character = state->get(); character >= ' ' && character <= '0' && cPrintfFlags[character - ' '] != 0; character = state->get()) {
            flags |= cPrintfFlags[character - ' '];
        }
        if (flags & cPrintfFlag_Plus) flags &= ~cPrintfFlag_Space;

        state->mPrecision = 0;
        state->mWidth = 0;
        for (s32 i = 0; i < 2; ++i) {                                        // the width, and behind a point the precision
            s32& number = i == 0 ? state->mWidth : state->mPrecision;
            if (character == '*') {
                number = va_arg(args, s32);
                character = state->get();
                if (i == 1 && number < 0) flags &= ~cPrintfFlag_Precision;
            } else {
                for (; _is_digit(character); character = state->get()) number = number * 10 + character - '0';
            }
            if (i == 1 || character != '.') break;
            character = state->get();
            flags |= cPrintfFlag_Precision;
        }
        if (state->mWidth < 0) {
            state->mWidth = -state->mWidth;
            flags |= cPrintfFlag_Left;
        }
        if (flags & cPrintfFlag_Left) flags &= ~cPrintfFlag_Zero;

        switch (character) {
        case 'l':
            character = state->get();
            if (character == 'l') {
                flags |= cPrintfFlag_LongLong;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Long;
            }
            break;
        case 'h':
            character = state->get();
            if (character == 'h') {
                flags |= cPrintfFlag_Char;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Short;
            }
            break;
        case 'j':
            flags |= cPrintfFlag_LongLong;
            character = state->get();
            break;
        case 'L':
        case 't':
        case 'z':
            character = state->get();
            break;
        }
        if (character == '\0') return state->mCount;
        if (character >= 'A' && character <= 'Z') {
            flags |= cPrintfFlag_UpperCase;
            character += 'a' - 'A';
        }
        state->mFlags = flags;

        switch (_printf_percent(state, character, args)) {                   // how many words of the arguments it has used
        case 0:
            state->put(character);
            ++state->mCount;
            break;
        case 1:
            va_arg(args, s32);
            break;
        default:
            va_arg(args, s64);
            break;
        }
    }
}
