// Frees the stack that it runs on: there is no way back.
s32 nn::os::destructAutoStack(s32 stackBottom)
{
    vcall<void>(sAutoStackManager, 0xC, stackBottom, false);
    for (;;) nn::svc::exitThread();
}
