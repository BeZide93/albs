void start()
{
    clearBss();
    nninitLocale();
    ((void (*)())nninitSystem)();
    nninitStartUp();
    __cpp_initialize__aeabi_();
    nninitCallStaticInitializers();
    nninitSetup();
    ((void (*)())nnMain)();
    for (;;) nnsvcExitProcess();
}
