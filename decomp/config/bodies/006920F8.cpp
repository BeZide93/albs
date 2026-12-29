u64 convertSpecialToU64(s32 raw)
{
    if ((u32)(raw << 1) > 0xFF000000) return 0;                             // not a number
    return saturateToU64(raw);
}
