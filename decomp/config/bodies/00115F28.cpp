s64 nn::svc::getSystemTick()
{
    s32 high;
    s32 low = ::svc<0x28, 0x0>(high);
    return join(low, high);
}
