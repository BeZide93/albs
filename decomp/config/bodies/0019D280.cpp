DemoAnimList::DemoAnimList()
    : mNum(0), mResource(NULL)
{
    sead::FixedSafeString<30> empty("");
    for (s32 i = 0; i < 32; i++) mNames[i].copy(empty);
}
