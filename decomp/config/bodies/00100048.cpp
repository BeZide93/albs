extern void terminate() __asm__("func_00100048");
extern "C" void abort() __asm__("func_002FFFC0");

// What the C++ runtime knows of the exceptions of a thread.
struct EhGlobals {
    s32 mUncaughtExceptions;      // 0
    void (*mUnexpectedHandler)(); // 4
    void (*mTerminateHandler)();  // 8
    bool mHasCalledTerminate;     // C
    void (*mCallHook)();          // 10  for one call of terminate that comes from the runtime itself
    void* mCaughtExceptions;      // 14
    void* mPropagatingExceptions; // 18
    u8* mEmergencyBuffer;         // 1C  for an exception when there is no memory left
};

static const bool cHasEmergencyBuffer = false;

static u8* createEmergencyBuffer()
{
    u8* buffer = (u8*)allocateFromInitHeap(0x88);
    if (buffer != NULL) buffer[0] = false;                                  // whether it is taken
    return buffer;
}

static void* allocateFromEmergencyBuffer(u8* buffer, u32 size)
{
    if (size > 0x80 || buffer == NULL || buffer[0]) return NULL;
    buffer[0] = true;
    return buffer + 8;
}

static u8* freeToEmergencyBuffer(u8* buffer, void* memory)
{
    if (buffer == NULL || memory != buffer + 8) return NULL;
    buffer[0] = false;
    return buffer;
}

static EhGlobals* getEhGlobals()
{
    EhGlobals** slot = (EhGlobals**)func_0010CF70();
    if (*slot != NULL) return *slot;

    EhGlobals* globals = (EhGlobals*)allocateFromInitHeap(sizeof(EhGlobals));
    if (globals == NULL) abort();
    *slot = globals;
    globals->mUnexpectedHandler = NULL;
    globals->mUncaughtExceptions = 0;
    globals->mTerminateHandler = abort;
    globals->mHasCalledTerminate = false;
    globals->mCallHook = NULL;
    globals->mCaughtExceptions = NULL;
    globals->mPropagatingExceptions = NULL;
    globals->mEmergencyBuffer = cHasEmergencyBuffer ? createEmergencyBuffer() : NULL;
    return globals;
}

void terminate()
{
    EhGlobals* globals = getEhGlobals();
    if (globals->mCallHook != NULL) {
        void (*hook)() = globals->mCallHook;
        globals->mCallHook = NULL;
        hook();
    } else {
        globals->mTerminateHandler();
    }
    abort();
}
