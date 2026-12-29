#include "System/Startup.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MassYukaByun.hpp"
#include "Actor/PrintfState.hpp"
#include "Actor/S_007A912C.hpp"
#include "Effect/Emitter.hpp"
#include "Event/EventSoundCommands.hpp"
#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/GfxMemoryMgrDisposer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTextureInit.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Heap/New.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Input/PadStatus.hpp"
#include "Library/Applet.hpp"
#include "Library/AppletInquiry.hpp"
#include "Library/AppletNotifications.hpp"
#include "Library/AppletPosition.hpp"
#include "Library/AppletSession.hpp"
#include "Library/AppletSleepState.hpp"
#include "Library/AppletWakeUpState.hpp"
#include "Library/Config.hpp"
#include "Library/DateTime.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/FatalError.hpp"
#include "Library/Gfx/Displaybuffer.hpp"
#include "Library/GxLow.hpp"
#include "Library/NngxRequests.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsHandleObjects.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/PrintfFlag.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Svc.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrDisposer.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/AppFramework.hpp"
#include "System/BackgroundThreadMgrDisposer.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/FramebufferState.hpp"
#include "System/FrameworkArg.hpp"
#include "System/GameCoinData.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SleepMgrDisposer.hpp"
#include "System/SleepState.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern "C" void abort() __asm__("func_002FFFC0");
extern "C" s32 func_001002FE(const char* format, void* out, void* args, const void* put);
extern "C" void func_00100324(s32 character, char** out);
extern "C" void func_0010032E(s32 character, char** out);
extern "C" const u8** func_00300E2C();
extern "C" u32 func_00300E4A(const char16* format, void* out, void* args, const void* put);
extern "C" void func_00300E70(s32 character, char16** out);
extern "C" s32 func_00301084(char16* character, u8 byte, s32* state);
extern "C" s32* func_003010C4();
extern void terminate() __asm__("func_00100048");
extern const char* data_006A6D50;
extern s32 data_006A7FEC;
extern const char* data_006A7FF0;
extern u8 data_006EF63C[];
extern u8 data_006EF65C[];
extern u8 data_006EF66C[];
extern u8 data_006EF750[];
extern const s32 data_006FD2C0[];
extern const s32 data_006FE5F8[];
extern SleepMgr* sSleepMgrForCallbacks;
extern s8 data_00714858;
extern s32 data_007149EC;
extern s32 sHeapSize;
extern bool sIsMemoryBlockSpaceReady;
extern s32 sMainThreadGuard;
extern s32 data_0079D0E4;
extern nn::fnd::ExpHeap* data_0079D0E8;
extern u8 data_0079D0EC;
extern u8 data_0079D0ED;
extern u8 data_0079D0EE;
extern u8 data_0079D0F0[];
extern s32 data_0079D0F8;
extern u8 data_007A86F0[];
extern s32 data_007AF434[];
extern s32 data_007279F0[];

// The program's entry point.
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

void clearBss()
{
    for (s32* word = data_007279F0; word < data_007AF434; ++word) *word = 0;
}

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

// The C library: hands one conversion of a format string (the letter behind the %) to the code that prints it.
// Prints one conversion. The letter is a small one; the highest bit is set for numbers of 64 bits and for wide text.
// Returns how many words of the arguments it has used, 0 for what is no conversion.
s32 _printf_percent(PrintfState* state, s32 conversion, va_list args)
{
    switch (conversion) {
    case 'n': return _printf_charcount(state, conversion, args);
    case 'p': return _printf_hex_ptr(state, conversion, args);
    case 'f':
    case 'e':
    case 'g': return _printf_fp_dec(state, conversion, args);
    }
    if (state->mFlags & cPrintfFlag_LongLong) conversion |= 0x80;
    switch (conversion) {
    case 'i':
    case 'd':
    case 'u': return _printf_int_dec(state, conversion, args);
    case 'o': return _printf_int_oct(state, conversion, args);
    case 'x': return _printf_int_hex(state, conversion, args);
    case 'i' | 0x80:
    case 'd' | 0x80:
    case 'u' | 0x80: return _printf_longlong_dec(state, conversion, args);
    case 'o' | 0x80: return _printf_ll_oct(state, conversion, args);
    case 'x' | 0x80: return _printf_ll_hex(state, conversion, args);
    }
    if (state->mFlags & cPrintfFlag_Long) conversion |= 0x80;
    switch (conversion) {
    case 'c': return _printf_char(state, conversion, args);
    case 's': return _printf_string(state, conversion, args);
    case 'c' | 0x80: return _printf_wchar(state, conversion, args);
    case 's' | 0x80: return _printf_wstring(state, conversion, args);
    }
    return 0;
}

void nn::svc::exitProcess(s32 a0)
{
    nnsvcExitProcess();
}

s32 nnsvcExitProcess()
{
    s32 v2;
    s32 v = svc<0x3, 0x0>(v2);
    return v;
}

void nninitCallStaticInitializers()
{
    s32 v = (s32)data_006FE5F8;
    while ((u32)v < (s32)data_006FE5F8) {
        ((void (*)())field<s32>(v, 0x0))();
        v += 4;
    }
}

s32 nninitLocale()
{
    S_007A912C* s_007A912C = __rt_locale();
    s_007A912C->unk4 = _get_lc_ctype(0, NULL) + 1;
    s32 v2 = _get_lc_numeric(0, NULL);
    s_007A912C->mNumeric = (s32*)v2;
    return v2;
}

s32 nninitSetup()
{
    nn::srv::initializeAndStartNotification();
    func_00100E50(0);
    return nninitSetupDaemons(nninitSetupApplet(0));
}

s32 nninitSetupApplet(s32 attributes)
{
    s32 v3;
    if (!nn::applet::isInitializationSkipped()) {
        sIsGpuRightAssigned = true;
        nn::srv::registerNotificationHandler(&sAppletNotificationHandler, 0x100);
        v3 = nn::applet::initialize(0x300, attributes & ~7, 0xF);
        if ((v3 & (s32)0x80000000) < 0) return v3;
    }
    v3 = 0;
    return v3;
}

void nnMain(s32 a0)
{
    runProgram();
}

// Sets the library's services up, runs the game, and closes the program when the game returns.
void runProgram()
{
    nn::cfg::initialize();
    nn::fs::initialize();
    nn::fs::initializeLatencyEmulation();
    nn::hid::initialize();
    nn::applet::setApplicationCpuTimeLimit(0x14);
    nn::ptm::initialize();
    nn::applet::setSleepQueryCallback((void*)&onSleepQuery, 0);
    nn::applet::setAwakeCallback((void*)&onAwake, 0);
    nn::applet::enable(true);
    nn::applet::disableSleep(true);
    if (nn::applet::isOrderedToClose() || nn::applet::isCanceled()) {
        nn::applet::prepareToCloseApplication(false);
        nn::applet::closeApplication(0, 0, sNoHandle);
    }
    runGame();
    sSaveMgr->unmount();
    nngxFinalize();
    nn::ptm::finalize();
    nn::cfg::finalize(nn::hid::finalize());
    nn::applet::prepareToCloseApplication(false);
    nn::applet::closeApplication(0, 0, sNoHandle);
}

void nninitSystem(s32 a0)
{
    nn::init::initializeSystem();
}

void nn::init::initializeSystem()
{
    nn::os::initializeAddressArbiter();
    nn::os::storeMainThread();
    nn::os::initializeSharedMemorySpace();
    nn::os::initializeStackSpace();
    nn::os::initializeThreadEnvironment();
}

void nn::os::setupHeapForMemoryBlock(s32 size)
{
    S_00101DC4 address2;
    S_00101DC4 address;
    s32 result = size << 0x14;
    s32 v = (u32)size >> 0xC & 1;
    s32 v3 = result;
    if (v3 != 0) result = (s32)(s32)0xE0E01BF2;
    if (v3 == 0) {
        s32 oldSize = sHeapSize;
        if ((u32)size <= (u32)oldSize) {
            result = nn::svc::controlMemory(&address, size + 0x8000000, 0, oldSize - size, 1, 0);
            if ((result & (s32)0x80000000) < 0) goto L21;
        } else {
            result = nn::svc::controlMemory(&address2, oldSize + 0x8000000, 0, size - oldSize, 3, 3);
            if ((result & (s32)0x80000000) < 0) goto L21;
        }
        sHeapSize = size;
    }
L21:;
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailure(result);
    nn::os::initializeMemoryBlockSpace(0x8000000, sHeapSize);
    nn::os::setDefaultAutoStackManager();
}

void func_00100E50(s32 a0)
{
    data_00716118 = a0;
}

// Gives the program 384 KB of heap memory and the library's own allocator 256 KB of it.
void nninitStartUp()
{
    nn::os::setupHeapForMemoryBlock(0x60000);
    nn::init::initializeAllocator(0x40000);
}

void nn::init::initializeAllocator(s32 size)
{
    ((nn::os::SharedMemoryBlock*)data_0079D0F0)->createInHeap(size);
    nn::init::initializeAllocator(data_0079D0F8, size);
}

void onAwake()
{
    SleepMgr* sleepMgrForCallbacks = sSleepMgrForCallbacks;
    if (!sleepMgrForCallbacks) {
        nngxStartLcdDisplay();
        return;
    }
    sleepMgrForCallbacks->onAwake();
}

// Asked when the console is closed: 0 refuses to sleep, 1 agrees, 2 means the answer comes later.
s32 onSleepQuery()
{
    SleepMgr* sleepMgr;
    s32 v3;
    SleepMgr* sleepMgrForCallbacks = sSleepMgrForCallbacks;
    if (sleepMgrForCallbacks && !sleepMgrForCallbacks->request()) {
        PadMgr* padMgr = sPadMgr;
        if (!padMgr || !padMgr->mIsKeyboardShown) {
            SceneMgr* sSceneMgr2 = sSceneMgr;
            if (sSceneMgr2) {
                AppFramework* framework = sSceneMgr2->mFramework;
                if (framework && framework->mIsInHomeMenu) {
                    sleepMgr = sSleepMgr;
                    if (sleepMgr) goto L14;
                    return 1;
                }
            }
            v3 = 0;
            return v3;
        }
        sleepMgr = sSleepMgr;
        if (!sleepMgr) return 1;
    L14:;
        sleepMgr->setAsleep();
        return 1;
    }
    v3 = 2;
    return v3;
}

// Makes the root heap, the framework and the first managers, then stays in the framework's main loop.
void runGame()
{
    sead::TaskClassId createArg;
    s32 createSize[20];
    s32 runArg[2];
    s32 upperSize[2];
    s32 lowerSize[2];
    sead::Heap* previousHeap2;
    sead::Heap** rootHeapNum;
    sead::Heap* previousHeap;
    s32 memorySize = nn::os::getAppMemorySize();
    nn::os::setDeviceMemorySize((u32)(memorySize - nn::os::getUsingMemorySize() - 0x60000) >> 0xC << 0xC);
    sead::SystemInitializeArg initializeArg;
    initializeArg.mHeapSize = nn::os::getDeviceMemorySize();
    sead::initializeFramework(&initializeArg);
    sead::ExpHeap* rootHeap = sead::ExpHeap::tryCreate((void*)0x8040000, 0x20000, sead::SafeString("RootHeapMemory"), false);
    s32 rootHeapNum2 = sRootHeapNum;
    if (rootHeapNum2 >= sRootHeapMax) {
        rootHeapNum = (sead::Heap**)sRootHeapNum;
    } else {
        sHeapMgrRootHeaps[rootHeapNum2] = rootHeap;
        rootHeapNum = (sead::Heap**)(sRootHeapNum + 1);
        sRootHeapNum = (s32)rootHeapNum;
    }
    sead::Heap** p = rootHeapNum;
    if (p) rootHeapNum = sHeapMgrRootHeaps;
    sead::Heap* root = p ? *rootHeapNum : NULL;
    sead::ExpHeap* frameworkHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("Framework"), root, 1, false);
    if (!frameworkHeap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(frameworkHeap);
    }
    GfxMemoryMgr::createInstance(NULL);
    sead::Heap* heap3 = previousHeap;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    field<s32>(createSize, 0x0) = 0xF0;
    field<s32>(createSize, 0x4) = 0x190;
    // what GameFrameworkCtr copies to its fields from mTopBufferWidth on
    field<s32>(createSize, 0x8) = 0xF0;
    field<s32>(createSize, 0xC) = 0x140;
    field<s32>(createSize, 0x10) = 0;
    field<s32>(createSize, 0x14) = 0;
    field<s32>(createSize, 0x18) = 0;
    field<s32>(createSize, 0x1C) = 0;
    field<s32>(createSize, 0x20) = 1;
    field<f32>(createSize, 0x24) = 0.0f;
    field<f32>(createSize, 0x28) = 0.0f;
    field<f32>(createSize, 0x2C) = 0.0f;
    field<f32>(createSize, 0x30) = 1.0f;
    field<s32>(createSize, 0x34) = 0x100000;
    field<s32>(createSize, 0x38) = 0x100;
    field<s32>(createSize, 0x3C) = (s32)sGfxMemoryMgr;
    field<s32>(createSize, 0x40) = 0x600000;
    field<s32>(createSize, 0x44) = 0x8D62;
    field<s32>(createSize, 0x48) = 0;
    field<s32>(createSize, 0x4C) = 0x4000;
    void* framework2 = new (frameworkHeap, 4) AppFramework((s32)createSize);
    frameworkHeap->adjust();
    sead::ExpHeap* graphicsHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("GraphicSystem"), root, 1, false);
    sGfxMemoryMgr->mHeap = graphicsHeap;
    field<f32>(lowerSize, 0x0) = 320.0f;
    field<f32>(lowerSize, 0x4) = 240.0f;
    field<f32>(upperSize, 0x0) = 400.0f;
    field<f32>(upperSize, 0x4) = 240.0f;
    field<s32>(&createArg, 0x0) = 0;
    vcall<void>(framework2, 0x98, (s32)graphicsHeap, (s32)upperSize, (s32)lowerSize);
    ((AppFramework*)framework2)->setStereoDisplay(false);
    graphicsHeap->adjust();
    sGfxMemoryMgr->mHeap = NULL;
    s32 v24 = sRootHeapNum;
    sead::Heap* root2 = v24 != 0 ? *sHeapMgrRootHeaps : NULL;
    if (!root2) {
        previousHeap2 = (sead::Heap*)1;
    } else {
        previousHeap2 = sHeapMgr->setCurrentHeap(root2);
    }
    GameResourceMgr::createInstance(root2);
    BackgroundThreadMgr::createInstance(root2);
    SleepMgr::createInstance(root2);
    sSleepMgrForCallbacks = sSleepMgr;
    SoundMgr::createInstance(NULL);
    sead::Heap* heap7 = previousHeap2;
    if ((u32)(s32)previousHeap2 != (u32)1) sHeapMgr->setCurrentHeap(heap7);
    createArg.mFactory = (s32)&createTaskRoot;
    createArg.mType = 2;
    sead::TaskCreateArg taskCreateArg(&createArg);
    new (((sead::FrameworkRunArg*)runArg)) sead::FrameworkRunArg();
    vcall<void>(framework2, 0x10, (s32)root, (s32)&taskCreateArg, (s32)((sead::FrameworkRunArg*)runArg));
}

// Slows down reading as a developer's console is told to; does nothing on others.
bool nn::fs::initializeLatencyEmulation()
{
    s32 v = nn::cfg::getFsLatencyEmulationParam();
    s32 v3 = v * 0xA;
    sLatencyMilliSeconds[0] = v3;
    sLatencyMilliSeconds[1] = v3 >> 0x1F;
    if (nn::cfg::isDebugMode()) sIsLatencyRandom = true;
    bool v5 = sIsLatencyRandom;
    if (v5 || (sLatencyMilliSeconds[1] | sLatencyMilliSeconds[0]) != 0) sIsLatencyEmulated = true;
    return true;
}

void nn::os::initializeAddressArbiter()
{
    S_00101DE8 b10;
    if (sAddressArbiter == 0) {
        b10.unk0 = 0;
        if ((nn::svc::createAddressArbiter(&b10) & (s32)0x80000000) >= 0) sAddressArbiter = b10.unk0;
    }
}

void nn::os::initializeMemoryBlockSpace(s32 address, s32 size)
{
    if (sIsMemoryBlockSpaceReady) return;
    sIsMemoryBlockSpaceReady = true;
    sMemoryBlockSpace.initialize(address, size);
}

nn::os::AutoStackManager* nn::os::setDefaultAutoStackManager()
{
    nn::os::setAutoStackManager(&sDefaultAutoStackManager);
    return &sDefaultAutoStackManager;
}

void nn::os::initializeStackSpace()
{
    ((nn::os::AddressSpaceManager*)data_007A86F0)->initialize(0xE000000, 0x2000000);
}

void nn::os::initializeSharedMemorySpace()
{
    sSharedMemorySpace.initialize(0x10000000, 0x4000000);
}

void nn::os::storeMainThread()
{
    sMainThreadGuard = tls();
}

void nn::cfg::initialize()
{
    s32 v = nn::cfg::initializeUser();
    if ((v & (s32)0x80000000) >= 0 || (s32)((u32)v >> 0x1F) == 0) return;
    nn::err::throwFatalErr(v, 0x101424);
}

void nn::hid::initialize()
{
    sHidDevices.initialize(data_006A6D50);
}

s32 nn::hid::finalize()
{
    s32 r1;
    s32 r2;
    return (s32)sHidDevices.finalize(r1, r2);
}

s32 nninitSetupDaemons(s32 a0)
{
    return nn::ndm::setUpForApplication();
}

// Tells the network services which of their daemons may run while the game does.
s32 nn::ndm::setUpForApplication()
{
    AppletPosition v = (AppletPosition)nn::applet::isInitialized();
    if (v != cAppletPosition_Application) {
        v = nn::applet::getPosition();
        if (v == cAppletPosition_Application) {
            s32 v2 = nn::ndm::initialize();
            if ((s32)((u32)v2 >> 0x1F) != 0) nndbgPanic();
            nn::ndm::overrideDefaultDaemons(0xF);
            return nn::ndm::suspendDaemons(6);
        }
    }
    return v;
}

s32 nn::ptm::initialize()
{
    s32 v;
    const char* p = data_006A7FF0;
    if (sPtmSession == 0) {
        v = nn::srv::getServiceHandle(&sPtmSession, p, getStringLength(p), 0);
        if ((s32)((u32)v >> 0x1F) != 0) return v;
    }
    v = 0;
    return v;
}

s32 nn::ptm::finalize()
{
    s32 v;
    s32 v2;
    s32 ptmSession = sPtmSession;
    if (ptmSession != 0) {
        v = ::svc<0x23, 0x1>(v2, ptmSession);
        if ((s32)((u32)v >> 0x1F) != 0) return v;
        sPtmSession = data_006A7FEC;
    }
    v = 0;
    return v;
}

void nn::srv::initializeAndStartNotification()
{
    nn::srv::initialize();
    nn::srv::startNotification();
}

s32 nn::srv::startNotification()
{
    s32 arg;
    s32 b24;
    s32 b20[4];
    arg = 0;
    s32 result = nn::srv::cmdEnableNotification(&arg);
    if ((result & (s32)0x80000000) >= 0) sNotificationSemaphore = arg;
    if ((result & (s32)0x80000000) >= 0) {
        b24 = (s32)&nn::srv::notificationThread;
        field<s32>(b20, 0x0) = 4;
        field<s32>(b20, 0x4) = (s32)&nn::os::copyThreadParameter;
        field<s32>(b20, 0x8) = (s32)&nn::os::destroyThreadParameter;
        field<s32>(b20, 0xC) = (s32)(void (*)(s32, s32*))&nn::os::invokeThreadFunction;
        s32 v3 = nn::os::startThread((s32)&sNotificationThread, (s32)b20, (s32)(void (*)(s32))&nn::os::invokeThreadFunction, (s32)&b24, (s32)&sEffectRandom, 0x5109D500, -2, 0);
        if ((s32)((u32)v3 >> 0x1F) != 0) nn::err::handleFailure(v3);
    }
    return result;
}

s32 nn::srv::registerNotificationHandler(nn::srv::NotificationHandler* handler, s32 message)
{
    sSrvHandlerLock.enter();
    handler->mMessage = message;
    nn::fnd::IntrusiveLinkedListNode* notificationHandlers = sNotificationHandlers;
    nn::fnd::IntrusiveLinkedListNode* intrusiveLinkedListNode = handler ? &handler->mNode : NULL;
    if (!notificationHandlers) {
        nn::fnd::IntrusiveLinkedListNode* intrusiveLinkedListNode2 = handler ? &handler->mNode : NULL;
        handler->mNode.mNext = intrusiveLinkedListNode2;
        handler->mNode.mPrev = intrusiveLinkedListNode2;
        sNotificationHandlers = handler ? &handler->mNode : NULL;
    } else {
        intrusiveLinkedListNode->mNext = notificationHandlers;
        notificationHandlers->mPrev->mNext = intrusiveLinkedListNode;
        intrusiveLinkedListNode->mPrev = notificationHandlers->mPrev;
        notificationHandlers->mPrev = intrusiveLinkedListNode;
    }
    sSrvHandlerLock.leave();
    return 0;
}

void nn::init::initializeAllocator(s32 address, s32 size)
{
    s32 v = (u32)(address - 1) >> 2 << 2;
    nn::fnd::ExpHeap* expHeap = (nn::fnd::ExpHeap*)(v + 4);
    s32 v2 = (s32)((u8*)expHeap + 0x64);
    if (v + 4 == 0) {
        expHeap = NULL;
    } else {
        expHeap->unk4 = 0;
        expHeap->unk8 = 0;
        expHeap->unkC = 0;
        expHeap->unk10 = 0;
        expHeap->unk14 = 0;
        expHeap->mHead.mSignature = 0;
        expHeap->mAllocationNum = 0;
        expHeap->mLock.mLock = 0;
        expHeap->mLock.mOwner = 0;
        expHeap->mLock.mLockCount = -1;
        expHeap->unk0 = (s32)data_006EFCC8;
        expHeap->initialize(v2, address + size - v2, 0);
        expHeap->mLock.initialize();
    }
    data_007149E8 = expHeap;
    data_0079D0E4 = (s32)data_006EFCB0;
    data_0079D0E8 = expHeap;
    data_0079D0EC = 0;
    data_0079D0ED = 0;
    data_0079D0EE = 0;
    data_007149EC = (s32)&data_0079D0E4;
}

void nn::applet::disableSleep(bool isReplyReject)
{
    sIsSleepEnabled = false;
    if (!isReplyReject) return;
    nn::applet::setSleepState(cAppletSleepState_Rejected);
    nn::applet::sendSleepReply(0);
}

void nn::applet::setAwakeCallback(void* callback, s32 arg)
{
    sAwakeCallback = callback;
    sAwakeCallbackArg = arg;
}

void nn::applet::setSleepQueryCallback(void* callback, s32 arg)
{
    sSleepQueryCallback = callback;
    sSleepQueryCallbackArg = arg;
}

bool nn::applet::isInitializationSkipped()
{
    return data_00714858;
}

s32 nn::applet::closeApplication(s32 parameter, s32 parameterSize, s32 handle)
{
    s32 result;
    s32 closeResult;
    s32 v27;
    if (nn::applet::getState() != 9) {
        nn::applet::cancelLibraryApplet(false, NULL);
        nn::applet::setState(9);
        for (;;) {
            nn::applet::openSession();
            result = nn::applet::cmdPrepareToCloseApplication(0 ^ 1);
            nn::applet::closeSession();
            if (result != (s32)(s32)0xC8A0CFF0 && result != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
            nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
        }
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x101828);
    }
    nn::applet::callCloseCallbacks();
    nn::applet::assignGpuRight(false);
    for (;;) {
        nn::applet::openSession();
        closeResult = nn::applet::cmdCloseApplication(parameter, parameterSize, handle);
        nn::applet::closeSession();
        if (closeResult != (s32)(s32)0xC8A0CFF0 && closeResult != (s32)(s32)0xE0A0CC08 && closeResult != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    if ((s32)((u32)closeResult >> 0x1F) != 0) nn::err::throwFatalErr(closeResult, 0x101880);
    nn::applet::setInactive();
    s32 v26 = ::svc<0x3, 0x0>(v27);
    return closeResult;
}

s32 nn::applet::initialize(s32 id, s32 attributes, s32 threadPriority)
{
    s32 handles[3];
    s32 result;
    if (sIsAppletInitialized) {
        result = (s32)(s32)0xE0A0CFF9;
    } else {
        sIsAppletInitialized = true;
        nn::applet::connect();
        handles[0] = 0;
        s32 lockResult = nn::applet::cmdGetLockHandle((s32*)handles, attributes, &handles[2], &handles[1]);
        if ((lockResult & (s32)0x80000000) >= 0) {
            nn::applet::setLockHandle(handles[0]);
            s32 handles2 = handles[2];
            nn::applet::setPowerButtonClicked(handles[1] & 1);
            nn::applet::setOrderedToClose((u32)(handles[1] & 2) >> 1);
            nn::applet::disconnect();
            nn::applet::setAppletId(id);
            nn::applet::setAttribute(handles2);
            if (!nn::applet::isPosition6()) {
                nn::applet::openSession();
                nn::applet::setActive();
                handles[0] = 0;
                handles[1] = 0;
                s32 v17 = nn::applet::getAttribute();
                s32 initializeResult = nn::applet::cmdInitialize(nn::applet::getAppletId(), v17, &handles[1], (s32*)handles);
                if ((s32)((u32)initializeResult >> 0x1F) != 0) nn::err::throwUnlessStatus(initializeResult, 0x101A1C);
                nn::applet::clearCallbacks();
                nn::applet::startEventThread(threadPriority, handles[0], handles[1]);
                nn::applet::closeSession();
                if (!nn::applet::isApplication()) nn::gxlow::setSharedVram();
            }
            return 0;
        }
        nn::applet::disconnect();
        result = lockResult;
    }
    return result;
}

s32 nn::applet::prepareToCloseApplication(bool isPreloadCanceled)
{
    s32 result;
    nn::applet::cancelLibraryApplet(false, NULL);
    nn::applet::setState(9);
    for (;;) {
        nn::applet::openSession();
        result = nn::applet::cmdPrepareToCloseApplication(isPreloadCanceled ^ 1);
        nn::applet::closeSession();
        if (result != (s32)(s32)0xC8A0CFF0 && result != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, (s32)"R$");
    return result;
}

s32 nn::applet::enable(bool isSleepEnabled)
{
    s32 sender[3];
    s32 handle[2];
    if (isSleepEnabled) nn::applet::enableSleep(false);
    nn::applet::openSession();
    s32 result = nn::applet::cmdEnable(nn::applet::getAttribute());
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x101B44);
    nn::applet::closeSession();
    AppletWakeUpState v11 = (AppletWakeUpState)nn::applet::isApplication();
    if (v11 != cAppletWakeUpState_Skip) {
        v11 = (AppletWakeUpState)nn::applet::getAttribute();
        if ((v11 & 32) == 0) {
            nn::applet::setState(0x62);
            s32 buffer = nn::applet::getStartParamBuffer();
            copy<2>(&sender[1], (void*)&sInfiniteTimeoutLow);
            AppletWakeUpState wakeUpState = nn::applet::waitForStarting((s32*)sender, (void*)buffer, 0x1000, (s32*)handle, NULL, sender[0], sender[1], sender[2]);
            nn::applet::setStartSenderId(sender[0]);
            nn::applet::setStartParamSize(field<s32>(handle, 0x0));
            nn::applet::markAsEnabled();
            v11 = wakeUpState;
            nn::applet::setStartState(v11);
        }
    }
    return v11;
}

void SaveMgr::unmount()
{
    if (!mIsMounted) return;
    nn::fs::unmount(sSaveArchiveName);
}

void nngxFinalize()
{
    s32 r2;
    s32 r3;
    void* p;
    s32 v15;
    void* deallocator;
    s32 v;
    s32 v2;
    void* p2;
    s32 v20;
    void* deallocator2;
    if (sIsGxInitialized) {
        nngx::finalizeHardwareState();
        nngx::finalizeTextures(v, v2, r2, r3);
        nngx::finalizePrograms();
        nngx::finalizeBuffers();
        nngx::finalizeFramebuffers();
        s32 v11 = nngx::finalizeState();
        sIsGxInitialized = false;
        nn::gxlow::finalizeAll(v11);
        for (s32 i = 0; i < 32; i++) {
            nngx::Cmdlist* cmdlists = sCmdlists[i];
            if (cmdlists) {
                do {
                    s32 buffer = cmdlists->mBuffer;
                    nngx::Cmdlist* next = cmdlists->mNext;
                    if (buffer != 0) {
                        void* deallocator3 = sDeallocator;
                        p = deallocator3;
                        v15 = 0;
                        if ((u32)(s32)p == (u32)v15) goto L28;
                        ((void (*)(s32, s32, s32, s32))deallocator3)(0x10000, 0x105, cmdlists->mId, buffer);
                    }
                    deallocator = sDeallocator;
                    p = deallocator;
                    v15 = 0;
                    if ((u32)(s32)p != (u32)v15) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x100, 0, (s32)cmdlists);
                L28:;
                    cmdlists = next;
                } while (cmdlists);
            }
        }
        for (s32 j = 0; j < 32; j++) {
            nngx::Displaybuffer* displaybuffers = sDisplaybuffers[j];
            if (displaybuffers) {
                do {
                    s32 address = displaybuffers->mAddress;
                    nngx::Displaybuffer* next2 = displaybuffers->mNext;
                    if (address != 0) {
                        void* deallocator4 = sDeallocator;
                        p2 = deallocator4;
                        v20 = 0;
                        if ((u32)(s32)p2 == (u32)v20) goto L45;
                        ((void (*)(s32, s32, s32, s32))deallocator4)(displaybuffers->mMemoryArea, 0x104, displaybuffers->mId, address);
                    }
                    deallocator2 = sDeallocator;
                    p2 = deallocator2;
                    v20 = 0;
                    if ((u32)(s32)p2 != (u32)v20) ((void (*)(s32, s32, s32, s32))deallocator2)(0x10000, 0x100, 0, (s32)displaybuffers);
                L45:;
                    displaybuffers = next2;
                } while (displaybuffers);
            }
        }
        void* deallocator5 = sDeallocator;
        if (deallocator5) ((void (*)(s32, s32, s32, s32))deallocator5)(0x10000, 0x100, 0, (s32)sGlContext);
        sGlContext = NULL;
        sAllocator = NULL;
        sDeallocator = NULL;
    }
}

void nn::os::SharedMemoryBlock::createInHeap(s32 size)
{
    if (!this) return;
    mPrev = NULL;
    mNext = NULL;
    mAddress = 0;
    mSize = 0;
    mIsReadOnly = false;
    if (sIsMemoryBlockSpaceReady) {
        if (sMemoryBlockSpace.allocate(this, (u32)(size + 0xFFF) >> 0xC << 0xC, 0) == 0) nn::err::handleFailure((s32)(s32)0xD8601837);
        mIsReadOnly = false;
    }
}

s32 nn::svc::controlMemory(S_00101DC4* outAddress, s32 address0, s32 address1, s32 size, s32 operation, s32 permission)
{
    s32 v2;
    s32 v = ::svc<0x1, 0x1f>(v2, operation, address0, address1, size, permission);
    outAddress->unk0 = v2;
    return v;
}

s32 nn::svc::createAddressArbiter(S_00101DE8* outHandle)
{
    s32 v2;
    s32 v = ::svc<0x21, 0x0>(v2);
    outHandle->unk0 = v2;
    return v;
}

void GfxMemoryMgr::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sGfxMemoryMgr) {
        void* p = operator new[](0x2C, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x8);
        if (iDisposer) new (iDisposer) GfxMemoryMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sGfxMemoryMgrDisposer = iDisposer;
        if (p) {
            new (p) GfxMemoryMgr();
            p3 = p;
        } else {
            p3 = NULL;
        }
        sGfxMemoryMgr = (GfxMemoryMgr*)p3;
    }
}

void GameResourceMgr::createInstance(sead::Heap* heap)
{
    if (!sGameResourceMgr) {
        void* p = operator new[](0x1FF4, heap, 4);
        void* p2 = p;
        if (!p2) {
            sGameResourceMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) GameResourceMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sGameResourceMgrDisposer = (sead::IDisposer*)p;
            new (p2) GameResourceMgr();
            p = p2;
        }
        sGameResourceMgr = (GameResourceMgr*)p;
    }
}

void BackgroundThreadMgr::createInstance(sead::Heap* heap)
{
    if (!sBackgroundThreadMgr) {
        void* p = operator new[](0x4C, heap, 4);
        void* p2 = p;
        if (!p2) {
            sBackgroundThreadMgrDisposer = (BackgroundThreadMgrDisposer*)p2;
        } else {
            new (p) BackgroundThreadMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sBackgroundThreadMgrDisposer = (BackgroundThreadMgrDisposer*)p;
            field<s32>(p2, 0x14) = (s32)((u8*)p2 + 0x10);
            field<s32>(p2, 0x18) = 0;
            field<s32>(p2, 0x10) = (s32)((u8*)p2 + 0x10);
            field<s32>(p2, 0x1C) = -1;
            field<s32>(p2, 0x24) = (s32)((u8*)p2 + 0x20);
            field<s32>(p2, 0x28) = 0;
            field<s32>(p2, 0x20) = (s32)((u8*)p2 + 0x20);
            field<s32>(p2, 0x2C) = -1;
            new ((u8*)p2 + 0x30) sead::CriticalSection();
            p = p2;
            field<s32>(p, 0x1C) = 0x90;
            field<s32>(p, 0x2C) = 0x98;
        }
        sBackgroundThreadMgr = (BackgroundThreadMgr*)p;
    }
}

void SleepMgr::setAsleep()
{
    mState = cSleepState_Asleep;
}

bool SleepMgr::request()
{
    bool isEnabled = mIsEnabled;
    if (isEnabled) {
        isEnabled = nn::applet::isActive();
        if (isEnabled) {
            mIsAwake = false;
            mAwakeEvent.clearSignal();
            isEnabled = true;
            mState = (SleepState)isEnabled;
        }
    }
    return isEnabled;
}

SleepMgr* SleepMgr::createInstance(sead::Heap* heap)
{
    if (!sSleepMgr) {
        void* p = operator new[](64, heap, 4);
        void* p2 = p;
        if (!p2) {
            sSleepMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) SleepMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSleepMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x10) = 0;
            field<u8>(p2, 0x14) = 0;
            field<u8>(p2, 0x15) = 0;
            field<u8>(p2, 0x16) = 0;
            field<u8>(p2, 0x17) = 0;
            field<s32>(p2, 0x18) = 0;
            field<s32>(p2, 0x1C) = 0;
            field<s32>(p2, 0x20) = 0;
            ((sead::PtrArrayImpl*)((u8*)p2 + 0x18))->setBuffer(4, (u8*)p2 + 0x24);
            field<s32>(p2, 0x34) = 0xF;
            field<s32>(p2, 0x38) = 0;
            field<s32>(p2, 0x3C) = 0;
            ((nn::os::LightEvent*)((u8*)p2 + 0x38))->initialize(false);
        }
        sSleepMgr = (SleepMgr*)p2;
    }
    return sSleepMgr;
}

void* __aeabi_vec_ctor_nocookie_nodtor(void* array, const void* constructor, s32 size, s32 count)
{
    if (constructor != NULL) {
        for (u8* element = (u8*)array; count-- != 0; element += size) ((void (*)(void*))constructor)(element);
    }
    return array;
}

s32 vsnprintf(char* buffer, u32 size, const char* format, va_list args)
{
    char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };        // where the next one goes, and the end
    s32 length = func_001002FE(format, out, *(void**)&args, (const void*)func_0010032E);
    if (size != 0) func_00100324('\0', out);
    return length;
}

s32 __cxa_guard_acquire(s32* guard)
{
    if (*guard != 0) return 0;
    *guard = 1;
    return 1;
}

void _printf_str(PrintfState* state, const char* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                       // one is a character of %c, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != '\0';) ++size;
    }
    state->mWidth -= size;
    state->mCount += size;
    _printf_pre_padding(state);
    for (const char* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}

s32 _printf_int_dec(PrintfState* state, s32 conversion, va_list args)
{
    const char* sign = "";
    s32 signLength = 0;
    u32 value = va_arg(args, u32);
    if (conversion == 'u') {
        value = _printf_truncate_unsigned(value, state);
    } else {
        s32 number = _printf_truncate_signed(value, state);
        value = number;
        if (number < 0) {
            value = -number;
            sign = "-";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Plus) {
            sign = "+";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Space) {
            sign = " ";
            signLength = 1;
        }
    }
    s32 count = 0;
    for (; value != 0; value /= 10) state->mBuffer[count++] = '0' + value % 10;
    return _printf_int_common(state, count, sign, signLength);
}

s32 _printf_longlong_dec(PrintfState* state, s32 conversion, va_list args)
{
    const char* sign = "";
    s32 signLength = 0;
    u64 value = va_arg(args, u64);
    if (conversion != ('u' | 0x80)) {                                        // the highest bit says that the number has 64 bits
        if ((s64)value < 0) {
            value = -value;
            sign = "-";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Plus) {
            sign = "+";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Space) {
            sign = " ";
            signLength = 1;
        }
    }
    s32 count = 0;
    for (; value != 0; value /= 10) state->mBuffer[count++] = '0' + value % 10;
    return _printf_int_common(state, count, sign, signLength);
}

s32 _printf_charcount(PrintfState* state, s32 conversion, va_list args)
{
    void* count = va_arg(args, void*);
    if (state->mFlags & cPrintfFlag_Char) {
        *(s8*)count = state->mCount;
    } else if (state->mFlags & cPrintfFlag_Short) {
        *(s16*)count = state->mCount;
    } else if (state->mFlags & cPrintfFlag_LongLong) {
        *(s64*)count = state->mCount;
    } else {
        *(s32*)count = state->mCount;
    }
    return 1;
}

s32 _printf_input_char(PrintfState* state)
{
    const char* format = (const char*)state->mFormat;
    state->mFormat = (void*)(format + 1);
    return *format;
}

s32 _printf_char_common(const char* format, void* out, va_list args, const void* put)
{
    PrintfState state;
    state.mPut = (void*)put;
    state.mOut = out;
    state.mGet = (void*)_printf_input_char;
    state.mFormat = (void*)format;
    state.mIsWide = false;
    return __printf(&state, args);
}

void _sputc(s32 character, char** out)
{
    char* to = *out;
    *to = character;
    *out = to + 1;
}

void _snputc(s32 character, char** out)
{
    if (out[0] < out[1]) *out[0]++ = character;                              // where the next one goes, and the end
}

void _printf_wctomb(PrintfState* state, const char16* text, s32 length)
{
    // The first time only counts how many characters fit, and how many bytes they are.
    char bytes[8];
    s32 shift[2] = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != L'\0'); ++used) {
        u32 written = _wcrtomb(bytes, text[used], shift);
        if (written == -1) continue;
        if (hasPrecision && size + written > state->mPrecision) break;
        size += written;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift[0] = shift[1] = 0;
    for (s32 i = 0; i < used; ++i) {
        u32 written = _wcrtomb(bytes, text[i], shift);
        if (written == -1) continue;
        for (u32 j = 0; j < written; ++j) state->put(bytes[j]);
    }
    state->mCount += size;
    _printf_post_padding(state);
}

s32 _printf_longlong_oct(PrintfState* state, u64 value)
{
    s32 count = 0;
    for (; value != 0; value >>= 3) state->mBuffer[count++] = '0' + (value & 7);

    const char* prefix = "";
    s32 prefixLength = 0;
    if ((state->mFlags & cPrintfFlag_Alternate) && ((state->mFlags & cPrintfFlag_Precision) || count != 0)) {
        prefix = "0";
        prefixLength = 1;
        --state->mPrecision;
    }
    return _printf_int_common(state, count, prefix, prefixLength);
}

s32 _printf_int_oct(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_oct(state, _printf_truncate_unsigned(va_arg(args, u32), state));
}

s32 _printf_ll_oct(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_oct(state, va_arg(args, u64));
}

s32 _printf_longlong_hex(PrintfState* state, s32 conversion, u64 value)
{
    // The digits, and behind them what stands in front of a pointer and of a number.
    const char* digits = state->mFlags & cPrintfFlag_UpperCase ? "0123456789ABCDEF@0X" : "0123456789abcdef@0x";
    s32 count = 0;
    for (; value != 0; value >>= 4) state->mBuffer[count++] = digits[value & 15];

    const char* prefix = digits;
    s32 prefixLength = 0;
    if (state->mFlags & cPrintfFlag_Alternate) {
        if (conversion == 'p') {
            prefix = digits + 16;
            prefixLength = 1;
        } else if (count != 0) {
            prefix = digits + 17;
            prefixLength = 2;
        }
    }
    return _printf_int_common(state, count, prefix, prefixLength);
}

s32 _printf_int_hex(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_hex(state, conversion, _printf_truncate_unsigned(va_arg(args, u32), state));
}

s32 _printf_ll_hex(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_hex(state, conversion, va_arg(args, u64));
}

s32 _printf_hex_ptr(PrintfState* state, s32 conversion, va_list args)
{
    state->mFlags |= cPrintfFlag_Precision;
    state->mPrecision = 8;
    return _printf_longlong_hex(state, conversion, va_arg(args, u32));
}

s32 _printf_cs_common(PrintfState* state, const char* text, s32 length)
{
    if (state->mIsWide) {
        _printf_mbtowc(state, text, length);
    } else {
        _printf_str(state, text, length);
    }
    return 1;
}

s32 _printf_char(PrintfState* state, s32 conversion, va_list args)
{
    state->mBuffer[0] = va_arg(args, s32);
    state->mBuffer[1] = '\0';
    return _printf_cs_common(state, state->mBuffer, 1);
}

s32 _printf_string(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_cs_common(state, va_arg(args, const char*), -1);
}

s32 _printf_lcs_common(PrintfState* state, const char16* text, s32 length)
{
    if (state->mIsWide) {
        _printf_wstr(state, text, length);
    } else {
        _printf_wctomb(state, text, length);
    }
    return 1;
}

s32 _printf_wchar(PrintfState* state, s32 conversion, va_list args)
{
    char16* text = (char16*)state->mBuffer;
    text[0] = va_arg(args, s32);
    text[1] = L'\0';
    return _printf_lcs_common(state, text, 1);
}

s32 _printf_wstring(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_lcs_common(state, va_arg(args, const char16*), -1);
}

// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

struct BtodPower {
    BtodNumber mNumber; // 0
    s32 mRounding;      // C  1 rounded up, -1 rounded down
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");
VALUE_IN_REGS extern BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300750");
extern BtodNumber _btod_etento(s32 exponent, s32 rounding) __asm__("func_00100584");

// 10 to the power of 1, 2, 4, 8 and 16, which are exact.
static const BtodNumber cSmallPowers[] = {
    { 0x4002, 0xA0000000, 0x00000000 },
    { 0x4005, 0xC8000000, 0x00000000 },
    { 0x400C, 0x9C400000, 0x00000000 },
    { 0x4019, 0xBEBC2000, 0x00000000 },
    { 0x4034, 0x8E1BC9BF, 0x04000000 },
};

// 10 to the power of 55, 110, 220 and 440.
static const BtodPower cLargePowers[] = {
    { { 0x40B5, 0xD0CF4B50, 0xCFE20766 }, 1 },
    { { 0x416C, 0xAA51823E, 0x34A7EEDF }, 1 },
    { { 0x42D9, 0xE2A0B5DC, 0x971F303A }, -1 },
    { { 0x45B4, 0xC8A025FD, 0x4FC1A3E9 }, -1 },
};

BtodNumber _btod_etento(s32 exponent, s32 rounding)
{
    // The exponent is a multiple of 55 and a rest between -27 and 27.
    BtodNumber small = { 0x3FFF, 0x80000000, 0x00000000 };
    BtodNumber large = { 0x3FFF, 0x80000000, 0x00000000 };
    s32 multiple = (exponent + 128 * 55 + 27) / 55 - 128;
    s32 rest = (exponent + 128 * 55 + 27) % 55 - 27;
    bool isDivided = rest < 0;
    if (isDivided) rest = -rest;

    for (s32 i = 0; rest != 0; rest >>= 1, ++i) {
        if (rest & 1) small = _btod_emul(&small, &cSmallPowers[i], rounding);
    }
    for (s32 i = 0; multiple != 0; multiple >>= 1, ++i) {
        if ((multiple & 1) == 0) continue;
        BtodNumber power = cLargePowers[i].mNumber;
        if (cLargePowers[i].mRounding == -rounding) power.mLow += rounding;  // it was rounded the other way
        large = _btod_emul(&large, &power, rounding);
    }
    return isDivided ? _btod_ediv(&large, &small, rounding) : _btod_emul(&large, &small, rounding);
}

void _printf_fp_infnan(PrintfState* state, s32 conversion, s32 kind, s32 sign)
{
    const s32 notANumber = 7;
    const char* text;
    if (kind >= notANumber) {
        text = state->mFlags & cPrintfFlag_UpperCase ? "NAN" : "nan";
    } else {
        text = state->mFlags & cPrintfFlag_UpperCase ? "INF" : "inf";
    }
    state->mFlags &= ~cPrintfFlag_Zero;
    state->mWidth -= 3;
    if (sign != '\0') --state->mWidth;
    _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mCount;
    }
    state->mCount += 3;
    for (s32 i = 0; i < 3; ++i) state->put(text[i]);
    _printf_post_padding(state);
}

s32 tolower(s32 character)
{
    const u8 upper = 0x10;
    return ((*func_00300E2C())[character] & upper) != 0 ? character + ('a' - 'A') : character;
}

s32 vswprintf(char16* buffer, u32 size, const char16* format, va_list args)
{
    char16* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };      // where the next one goes, and the end
    u32 length = func_00300E4A(format, out, *(void**)&args, (const void*)func_00300E70);
    if (size != 0) {
        ++out[1];
        func_00300E70(L'\0', out);
    }
    return length < size ? length : -1;
}

s32 swprintf(char16* buffer, u32 size, const char16* format, ...)
{
    char16* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };      // where the next one goes, and the end
    va_list args;
    va_start(args, format);
    u32 length = func_00300E4A(format, out, *(void**)&args, (const void*)func_00300E70);
    va_end(args);
    if (size != 0) {
        ++out[1];
        func_00300E70(L'\0', out);
    }
    return length < size ? length : -1;
}

s32 mbsinit(const s32* state)
{
    return state == NULL || *state == 0;
}

u32 mbrlen(const char* text, u32 size, s32* state)
{
    return mbrtowc(NULL, text, size, state);
}

u32 mbrtowc(char16* character, const char* text, u32 size, s32* state)
{
    const s32 illegalSequence = 4;
    if (text == NULL) {
        character = NULL;
        text = "";
        size = 1;
    }
    char16 wide;
    for (u32 used = 1; size-- != 0; ++used) {
        s32 result = func_00301084(&wide, *text++, state);
        if (result == -1) {
            *func_003010C4() = illegalSequence;
            return -1;
        }
        if (result == -2) continue;                                          // the character goes on
        if (character != NULL) *character = wide;
        return wide != L'\0' ? used : 0;
    }
    return -2;
}

char* strncat(char* to, const char* from, u32 size)
{
    char* end = to;
    while (*end != '\0') ++end;
    while (size-- != 0) {
        if ((*end++ = *from++) == '\0') return to;
    }
    *end = '\0';
    return to;
}

s32 memcmp(const void* left, const void* right, u32 size)
{
    const u8* a = (const u8*)left;
    const u8* b = (const u8*)right;
    if ((((u32)a | (u32)b) & 3) == 0) {
        for (; size >= 4; size -= 4, a += 4, b += 4) {
            u32 wordA = *(const u32*)a;
            u32 wordB = *(const u32*)b;
            if (wordA == wordB) continue;
            for (s32 above = 24; above > 0; above -= 8) {
                s32 difference = (wordA << above >> above) - (wordB << above >> above);
                if (difference != 0) return difference;
            }
            return (wordA >> 24) - (wordB >> 24);
        }
    }
    for (; size != 0; --size) {
        s32 difference = *a++ - *b++;
        if (difference != 0) return difference;
    }
    return 0;
}

char16* wcsncpy(char16* to, const char16* from, u32 size)
{
    for (char16* out = to; size-- != 0; ++out) {
        *out = *from;
        if (*from != L'\0') ++from;                                          // the rest is filled with zeros
    }
    return to;
}

s32 wcsncmp(const char16* left, const char16* right, u32 size)
{
    for (; size != 0; --size, ++left, ++right) {
        if (*left == L'\0' || *left != *right) return *left - *right;
    }
    return 0;
}

u32 wcslen(const char16* text)
{
    u32 length = 0;
    while (text[length] != L'\0') ++length;
    return length;
}

void __cpp_initialize__aeabi_()
{
    // Each entry says how far its function is from the entry itself.
    for (const s32* entry = data_006FD2C0; entry != data_006FE5F8; ++entry) ((void (*)())((s32)entry + *entry))();
}

void __aeabi_vec_dtor(void* array, const void* destructor, s32 size, s32 count)
{
    if (count == 0) return;
    u8* element = (u8*)array + size * count;
    do {
        element -= size;
        ((void (*)(void*))destructor)(element);
    } while (element != array);
}

s32 __read_errno()
{
    return *func_003010C4();
}

void __set_errno(s32 error)
{
    *func_003010C4() = error;
}

void _printf_mbtowc(PrintfState* state, const char* text, s32 length)
{
    // The first time only counts how many bytes are needed, and how many characters they are.
    char16 character;
    s32 shift[2] = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != '\0'); ++used) {
        if (_mbrtowc(&character, text[used], shift) == 1) ++size;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift[0] = shift[1] = 0;
    for (s32 i = 0; i < used; ++i) {
        if (_mbrtowc(&character, text[i], shift) != 1) continue;
        state->put(character);
        ++state->mCount;
    }
    _printf_post_padding(state);
}

void _printf_wstr(PrintfState* state, const char16* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                       // one is a character of %lc, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != L'\0';) ++size;
    }
    state->mWidth -= size;
    state->mCount += size;
    _printf_pre_padding(state);
    for (const char16* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}

void __rt_SIGPVFN(s32 kind)
{
    const s32 pureVirtualCalled = 12;
    __rt_raise(pureVirtualCalled, kind);
}

void* __aeabi_vec_cctor_nocookie_nodtor(void* to, void* from, s32 size, s32 count, const void* constructor)
{
    if (constructor != NULL) {
        u8* source = (u8*)from;
        for (u8* element = (u8*)to; count-- != 0; element += size, source += size) ((void (*)(void*, void*))constructor)(element, source);
    }
    return to;
}

// __cxa_guard_acquire has marked the object as made already.
void __cxa_guard_release(s32* guard)
{
}

void __cxa_pure_virtual()
{
    __rt_SIGPVFN(0);
}
