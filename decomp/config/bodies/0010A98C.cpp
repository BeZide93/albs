// A failure that nobody handles. The error screen gets the address that this returns to.
void nn::err::handleFailure(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7, cLevel_Fatal = -1 };
    s32 level = result >> 27;
    if (((*(const u8*)0x1FF80014 & 1) | (s8)data_00716118) == 0) {
        if (level == cLevel_Fatal) nn::err::throwFatalError(result, 0, (s32)__builtin_return_address(0));
        nndbgPanic();
    } else if (level != cLevel_Status && level != cLevel_Info) {
        nn::err::throwFatalError(result, 0, (s32)__builtin_return_address(0));
    }
}
