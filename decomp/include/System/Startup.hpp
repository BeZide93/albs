#pragma once

#include "Cutscene/DemoPainting.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SleepState.hpp"
#include "Types.hpp"
#include <stdarg.h>

class BackgroundThreadMgrDisposer;
class PrintfState;
struct S_00100118;
struct S_00100118_;
struct S_001006FC;
struct S_00100834;
struct S_001008E8;
struct S_00100910_10;
struct S_00100950;
struct S_00101DC4;
struct S_00101DE8;
struct S_00101F74_18;
struct S_00101F74_20;
class SleepMgr;
namespace nn { namespace os { class AddressSpaceManager; } }
namespace nn { namespace os { class AutoStackManager; } }
namespace nn { namespace os { class SharedMemoryBlock; } }
namespace nn { namespace srv { class NotificationHandler; } }
namespace nngx { class Displaybuffer; }
namespace sead { class Heap; }
namespace sead { class Thread; }

// 0x4 bytes, as far as is known
struct S_00101DC4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00101DE8
{
    s32 unk0; // 0
};

// Lets the console sleep when its lid is closed, but not while files are written or a scene is loading.
// 0x40 bytes, as far as is known
class SleepMgr
{
public:
    void setAsleep(); // 00101F74
    bool request(); // 00101F80
    static SleepMgr* createInstance(sead::Heap* heap); // 00101FBC
    void onAwake(); // 001049DC
    void update(); // 002DF2B4
    void startScenePreparation(); // 002DF3E4
    s32 removeBusyThread(sead::Thread* thread); // 002DF44C
    void addBusyThread(sead::Thread* thread); // 002DF504
    void endScenePreparation(); // 002DF5C4
    void enableSleep(); // 002DF3F0

    s32 unk0; // 0
    u8 unk4[0xc];
    SleepState mState; // 10
    bool mIsAnyThreadBusy; // 14
    bool mIsAwake; // 15
    bool mIsScenePreparing; // 16
    bool mIsEnabled; // 17
    sead::PtrArrayImpl mBusyThreads; // 18
    u8 unk24[0x10];
    s32 mWaitFrames; // 34
    nn::os::LightEvent mAwakeEvent; // 38
};

// 0xbe20 bytes, as far as is known
struct S_00100118_
{
    u8 unk0[0x1c8];
    DemoPainting unk1C8; // 1C8
    u8 unk268[0x4398];
    s32 unk4600; // 4600
    u8 unk4604[0x781c];
};

// The heap's plain memory blocks are the same without the last two fields.
// 0x1c bytes, as far as is known
class nn::os::SharedMemoryBlock
{
public:
    ~SharedMemoryBlock(); // 003CDB1C
    void createInHeap(s32 size); // 00101D4C
    void create(s32 address, s32 size, s32 permission, s32 otherPermission); // 003CD990
    s32 attachAndMap(s32 handle, s32 size, s32 permission, s32 otherPermission); // 003CDA24
    void attachAndMap(s32 handle, s32 size, bool isReadOnly); // 001081A4
    s32 map(s32 size, bool isReadOnly); // 001081CC
    s32 finalize(); // 003CDAC0
    s32 close(); // 00108250
    s32 allocateAddress(s32 size); // 003CDC3C
    void freeAddress(); // 003CDC2C
    void freeInHeap(); // 003CD794
    nn::os::SharedMemoryBlock* destructMapped(); // 003CD930

    nn::os::SharedMemoryBlock* mPrev; // 0
    nn::os::SharedMemoryBlock* mNext; // 4
    s32 mAddress; // 8
    s32 mSize; // C
    bool mIsReadOnly; // 10
    u8 unk11[0x3];
    s32 mHandle; // 14
    bool mIsMapped; // 18
    u8 unk19[0x3];
};

// 0x18 bytes, as far as is known
struct S_00100118
{
    sead::Vector3f unk0; // 0
    LayoutAnim unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00101F74_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00101F74_18
{
    u8 unk0[0x4];
};

// 0x588 bytes, as far as is known
struct S_00100950
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
    u8 unk1C[0x100];
    s32 unk11C; // 11C
    u8 unk120[0x460];
    s32 unk580; // 580
    u8 unk584[0x4];
};

// 0x100 bytes, as far as is known
struct S_00100834
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

// 0x4 bytes, as far as is known
struct S_00100910_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001008E8
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x10 bytes, as far as is known
class nn::srv::NotificationHandler
{
public:
    u8 unk0[0x4];
    nn::fnd::IntrusiveLinkedListNode mNode; // 4
    s32 mMessage; // C
};

// 0x8 bytes, as far as is known
struct S_001006FC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void start(); // 00100000
void clearBss(); // 00100024
void func_00100048(s32 a0); // 00100048
s32 _printf_percent(PrintfState* state, s32 conversion, va_list args); // 00100AC4
namespace nn { namespace svc { void exitProcess(s32 a0); } } // 00100B84
s32 nnsvcExitProcess(); // 00100B88
void nninitCallStaticInitializers(); // 00100B90
s32 nninitLocale(); // 00100BC4
s32 nninitSetup(); // 00100C18
s32 nninitSetupApplet(s32 attributes); // 00100C38
void nnMain(s32 a0); // 00100C90
void runProgram(); // 00100C94
void nninitSystem(s32 a0); // 00100D84
namespace nn { namespace init { void initializeSystem(); } } // 00100D88
namespace nn { namespace os { void setupHeapForMemoryBlock(s32 size); } } // 00100DA4
void func_00100E50(s32 a0); // 00100E50
void nninitStartUp(); // 00100E60
namespace nn { namespace init { void initializeAllocator(s32 size); } } // 00100E78
void onAwake(); // 00100EA4
s32 onSleepQuery(); // 00100EC4
void runGame(); // 00100F68
namespace nn { namespace fs { bool initializeLatencyEmulation(); } } // 00101300
namespace nn { namespace os { void initializeAddressArbiter(); } } // 00101354
namespace nn { namespace os { void initializeMemoryBlockSpace(s32 address, s32 size); } } // 00101390
namespace nn { namespace os { nn::os::AutoStackManager* setDefaultAutoStackManager(); } } // 001013C4
namespace nn { namespace os { void initializeStackSpace(); } } // 001013D0
namespace nn { namespace os { void initializeSharedMemorySpace(); } } // 001013E4
namespace nn { namespace os { void storeMainThread(); } } // 001013F8
namespace nn { namespace cfg { void initialize(); } } // 0010140C
namespace nn { namespace hid { void initialize(); } } // 00101434
namespace nn { namespace hid { s32 finalize(); } } // 0010144C
s32 nninitSetupDaemons(s32 a0); // 00101458
namespace nn { namespace ndm { s32 setUpForApplication(); } } // 0010145C
namespace nn { namespace ptm { s32 initialize(); } } // 0010149C
namespace nn { namespace ptm { s32 finalize(); } } // 001014EC
namespace nn { namespace srv { void initializeAndStartNotification(); } } // 00101528
namespace nn { namespace srv { s32 startNotification(); } } // 00101538
namespace nn { namespace srv { s32 registerNotificationHandler(nn::srv::NotificationHandler* handler, s32 message); } } // 001015FC
namespace nn { namespace init { void initializeAllocator(s32 address, s32 size); } } // 0010168C
namespace nn { namespace applet { void disableSleep(bool isReplyReject); } } // 0010173C
namespace nn { namespace applet { void setAwakeCallback(void* callback, s32 arg); } } // 00101774
namespace nn { namespace applet { void setSleepQueryCallback(void* callback, s32 arg); } } // 00101788
namespace nn { namespace applet { bool isInitializationSkipped(); } } // 0010179C
namespace nn { namespace applet { s32 closeApplication(s32 parameter, s32 parameterSize, s32 handle); } } // 001017AC
namespace nn { namespace applet { s32 initialize(s32 id, s32 attributes, s32 threadPriority); } } // 0010190C
namespace nn { namespace applet { s32 prepareToCloseApplication(bool isPreloadCanceled); } } // 00101A70
namespace nn { namespace applet { s32 enable(bool isSleepEnabled); } } // 00101B1C
void nngxFinalize(); // 00101BE8
namespace nn { namespace svc { s32 controlMemory(S_00101DC4* outAddress, s32 address0, s32 address1, s32 size, s32 operation, s32 permission); } } // 00101DC4
namespace nn { namespace svc { s32 createAddressArbiter(S_00101DE8* outHandle); } } // 00101DE8
s32 vsnprintf(char* buffer, u32 size, const char* format, va_list args); // 0010013C
s32 __cxa_guard_acquire(s32* guard); // 00100174
void _printf_str(PrintfState* state, const char* text, u32 length); // 00100186
s32 _printf_int_dec(PrintfState* state, s32 conversion, va_list args); // 001001E0
s32 _printf_longlong_dec(PrintfState* state, s32 conversion, va_list args); // 00100254
s32 _printf_charcount(PrintfState* state, s32 conversion, va_list args); // 001002CC
s32 _printf_input_char(PrintfState* state); // 001002F4
s32 _printf_char_common(const char* format, void* out, va_list args, const void* put); // 001002FE
void _sputc(s32 character, char** out); // 00100324
void _snputc(s32 character, char** out); // 0010032E
void _printf_wctomb(PrintfState* state, const char16* text, s32 length); // 00100340
s32 _printf_longlong_oct(PrintfState* state, u64 value); // 00100404
s32 _printf_int_oct(PrintfState* state, s32 conversion, va_list args); // 00100448
s32 _printf_ll_oct(PrintfState* state, s32 conversion, va_list args); // 00100460
s32 _printf_longlong_hex(PrintfState* state, s32 conversion, u64 value); // 0010047C
s32 _printf_int_hex(PrintfState* state, s32 conversion, va_list args); // 001004D4
s32 _printf_ll_hex(PrintfState* state, s32 conversion, va_list args); // 001004F0
s32 _printf_hex_ptr(PrintfState* state, s32 conversion, va_list args); // 001004FA
s32 _printf_cs_common(PrintfState* state, const char* text, s32 length); // 0010051C
s32 _printf_char(PrintfState* state, s32 conversion, va_list args); // 00100532
s32 _printf_string(PrintfState* state, s32 conversion, va_list args); // 00100542
s32 _printf_lcs_common(PrintfState* state, const char16* text, s32 length); // 00100554
s32 _printf_wchar(PrintfState* state, s32 conversion, va_list args); // 0010056A
s32 _printf_wstring(PrintfState* state, s32 conversion, va_list args); // 0010057A
s32 func_00100584(); // 00100584
void _printf_fp_infnan(PrintfState* state, s32 conversion, s32 kind, s32 sign); // 00100658
s32 tolower(s32 character); // 001006E0
s32 vswprintf(char16* buffer, u32 size, const char16* format, va_list args); // 001006FC
s32 swprintf(char16* buffer, u32 size, const char16* format, ...); // 00100744
s32 mbsinit(const s32* state); // 00100790
u32 mbrlen(const char* text, u32 size, s32* state); // 001007A2
u32 mbrtowc(char16* character, const char* text, u32 size, s32* state); // 001007C0
char* strncat(char* to, const char* from, u32 size); // 00100834
s32 memcmp(const void* left, const void* right, u32 size); // 00100858
char16* wcsncpy(char16* to, const char16* from, u32 size); // 001008CC
s32 wcsncmp(const char16* left, const char16* right, u32 size); // 001008E8
u32 wcslen(const char16* text); // 00100910
void __cpp_initialize__aeabi_(); // 00100924
void __aeabi_vec_dtor(void* array, const void* destructor, s32 size, s32 count); // 00100950
s32 __read_errno(); // 0010097C
void __set_errno(s32 error); // 00100986
void _printf_mbtowc(PrintfState* state, const char* text, s32 length); // 00100994
void _printf_wstr(PrintfState* state, const char16* text, u32 length); // 00100A24
void __rt_SIGPVFN(s32 kind); // 00100A7A
void* __aeabi_vec_cctor_nocookie_nodtor(void* to, void* from, s32 size, s32 count, const void* constructor); // 00100A86
void __cxa_guard_release(s32* guard); // 00100AB8
void __cxa_pure_virtual(); // 00100ABA

extern u8 data_006EFCB0[];
extern u8 data_006EFCC8[];
extern sead::IDisposer* sGameResourceMgrDisposer;
extern BackgroundThreadMgrDisposer* sBackgroundThreadMgrDisposer;
extern void* sGlContext;
extern bool sIsAppletInitialized;
extern bool sIsGpuRightAssigned;
extern bool sIsLatencyEmulated;
extern bool sIsLatencyRandom;
extern s32 sLatencyMilliSeconds[2];
extern bool sIsGxInitialized;
extern nngx::Displaybuffer* sDisplaybuffers[32];
extern nn::os::AddressSpaceManager sMemoryBlockSpace;
