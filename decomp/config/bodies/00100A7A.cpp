void __rt_SIGPVFN(s32 kind)
{
    const s32 pureVirtualCalled = 12;
    __rt_raise(pureVirtualCalled, kind);
}
