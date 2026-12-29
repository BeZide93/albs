void nn::svc::breakProgram(s32 reason)
{
    s32 unused;
    ::svc<0x3C, 1>(unused, reason);
}
