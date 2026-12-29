void nngxWaitCmdlistDone()
{
    s64& timeoutTicks = (s64&)sGxTimeoutTicksLow; // 0: waits without end
    s64 startTick = 0;
    if (timeoutTicks != 0) startTick = nn::svc::getSystemTick();
    while (sIsCmdlistRunning) {
        if (timeoutTicks != 0 && nn::svc::getSystemTick() - startTick > timeoutTicks) {
            if (sGxTimeoutCallback != NULL) ((void (*)())sGxTimeoutCallback)();
            return;
        }
        nn::gxlow::waitForInterrupt();
    }
}
