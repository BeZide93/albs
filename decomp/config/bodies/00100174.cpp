s32 __cxa_guard_acquire(s32* guard)
{
    if (*guard != 0) return 0;
    *guard = 1;
    return 1;
}
