s64 convertSpecialToS64(s32 raw)
{
    if ((u32)(raw << 1) > 0xFF000000) return 0;                             // not a number
    return saturateToS64(raw);
}
