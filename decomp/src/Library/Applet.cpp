#include "Library/Applet.hpp"

#include "Heap/Heap.hpp"
#include "Library/AppletCommand.hpp"
#include "Library/AppletSession.hpp"
#include "Library/AppletWakeUpState.hpp"
#include "Library/Config.hpp"
#include "Library/DateTime.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FatalError.hpp"
#include "Library/FileLatency.hpp"
#include "Library/Gfx/Buffer.hpp"
#include "Library/Gfx/GlState.hpp"
#include "Library/Gfx/ProgramState.hpp"
#include "Library/Gfx/ShaderBinary.hpp"
#include "Library/Gfx/Texture2D.hpp"
#include "Library/Gfx/TextureCubeMap.hpp"
#include "Library/Gfx/TextureState.hpp"
#include "Library/Gfx/VertexBufferState.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsHandleObjects.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/S_00715498_1008_10.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Svc.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrDisposer.hpp"
#include "System/AppFramework.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/TaskClassId.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern s32 data_006A6D48;
extern s32 data_006A7DFC;
extern s32 data_006A7E04;
extern u8 data_006F80D8[];
extern s32 data_007148C8;
extern s32 data_007148CC;
extern s32 data_00714908;
extern s32 data_0071490C;
extern bool sIsHidInitialized;
extern s32 sDeviceMemorySize;
extern u8 data_00715858;
extern u8 data_00715859;
extern s32 sAppletStartSenderId;
extern s32 sAppletStartParamSize;
extern u8 data_0079F2C4[];
extern const char data_006B47B8[];

// Tells the file service which library version is used and remembers the session.
s32 nn::fs::initializeSession(s32 session)
{
    s32 b8;
    sFsSession = session;
    b8 = session;
    nn::fs::cmdInitializeWithSdkVersion(&b8, 0x50201C8);
    return 0;
}

s32 nn::fs::cmdSetPriority(s32* session, s32 priority)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8620040;
    field<s32>(tls(), 0x84) = priority;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void func_00102120(s32 a0)
{
    data_007149B8 = a0;
}

s32 nn::fs::unmount(const char* archiveName)
{
    s32 name[3];
    s32 nameLow;
    s32 nameHigh;
    s32 v5;
    s32 v7;
    s32 v8;
    s32 archiveName2;
    s32 i = 0;
    for (;;) {
        archiveName2 = (s8)archiveName[i];
        if (archiveName2 == 0 || archiveName2 == 0x3A) break;
        field<u8>(name, i) = archiveName2;
        i++;
        if (i < 8) continue;
        nndbgPanic();
        nameLow = 0;
        nameHigh = nameLow;
        v5 = nameLow;
        do {
            s8 character = data_006A6D34[v5];
            v7 = character;
            v8 = 0x3A;
            if (v7 == v8) goto L2E;
            s32 v9 = nameHigh << 8 | (u32)nameLow >> 0x18;
            v5++;
            v7 = v5;
            v8 = 8;
            nameLow = character | nameLow << 8;
            nameHigh = v9 | character >> 0x1F;
        } while (v7 < v8);
    L2C:;
        nameLow = 0;
        nameHigh = nameLow;
    L2E:;
        s32 j = 0;
        for (;;) {
            nn::fs::ArchiveEntry* mount = &sArchiveEntries[j];
            if ((mount->mName[1] ^ nameHigh | mount->mName[0] ^ nameLow) == 0) break;
            j++;
            v7 = j;
            v8 = 32;
            if ((u32)v7 < (u32)v8) continue;
            return (s32)(s32)0xC8804465;
        }
        nn::fs::ArchiveEntry* mount2 = &sArchiveEntries[j];
        void* archive = mount2->mArchive;
        bool isKept = mount2->unkD;
        mount2->mArchive = NULL;
        mount2->mName[0] = 0;
        mount2->mName[1] = 0;
        if (!archive) return (s32)(s32)0xC8804465;
        if (!isKept) {
            vcall<void>(archive, 0x30);
            if (archive == sSaveArchive) sSaveArchive = NULL;
        }
        return 0;
    }
    nameLow = 0;
    field<u8>(name, i) = 0x3A;
    nameHigh = nameLow;
    s32 v10 = nameLow;
    for (;;) {
        s8 character2 = field<s8>(name, v10);
        v7 = character2;
        v8 = 0x3A;
        if (v7 == v8) goto L2E;
        s32 v12 = nameHigh << 8 | (u32)nameLow >> 0x18;
        v10++;
        v7 = v10;
        v8 = 8;
        nameLow = character2 | nameLow << 8;
        nameHigh = v12 | character2 >> 0x1F;
        if (v7 >= v8) goto L2C;
    }
}

// Read from the kernel's configuration page.
s32 nn::os::getAppMemorySize()
{
    return (*(s32*)0x1FF80040);
}

s32 nn::os::getUsingMemorySize()
{
    s32 memorySize[2];
    s32 resourceLimit;
    s32 limitType[2];
    s32 v4;
    s32 v6;
    resourceLimit = 0;
    field<s32>(limitType, 0x0) = data_006A7E04;
    nn::svc::getResourceLimit(&resourceLimit, data_006A7DFC);
    s32 result = ::svc<0x3a, 0xf>(v4, (s32)memorySize, resourceLimit, (s32)limitType, 1);
    s32 v5 = ::svc<0x23, 0x1>(v6, resourceLimit);
    return field<s32>(memorySize, 0x0);
}

s32 nn::os::getDeviceMemorySize()
{
    return sDeviceMemorySize;
}

s32 nn::os::setDeviceMemorySize(s32 size)
{
    S_00101DC4 address2;
    S_00101DC4 address;
    s32 result;
    if (size << 0x14 == 0) {
        s32 sDeviceMemorySize2 = sDeviceMemorySize;
        s32 sDeviceMemoryAddress2 = sDeviceMemoryAddress;
        if ((u32)size <= (u32)sDeviceMemorySize2) {
            result = nn::svc::controlMemory(&address, sDeviceMemoryAddress2 + size, 0, sDeviceMemorySize2 - size, 1, 0);
            if ((result & (s32)0x80000000) < 0) return result;
            if (size == 0) sDeviceMemoryAddress = 0;
        } else {
            if (sDeviceMemorySize2 != 0 && (sDeviceMemorySize2 | size) << 0xC != 0) goto L11;
            if (sDeviceMemorySize2 != 0) sDeviceMemoryAddress2 += sDeviceMemorySize2;
            if (sDeviceMemorySize2 == 0) sDeviceMemoryAddress2 = 0;
            result = nn::svc::controlMemory(&address2, sDeviceMemoryAddress2, 0, size - sDeviceMemorySize2, 0x10003, 3);
            if ((result & (s32)0x80000000) < 0) return result;
            if (sDeviceMemorySize == 0) sDeviceMemoryAddress = address2.unk0;
        }
        sDeviceMemorySize = size;
        return result;
    }
L11:;
    result = (s32)(s32)0xE0E01BF2;
    return result;
}

void nn::os::invokeThreadFunction(s32 function)
{
    ((void (*)())function)();
}

void nn::os::setAutoStackManager(nn::os::AutoStackManager* manager)
{
    sAutoStackManager = manager;
}

// Always false on consoles sold to players.
bool nn::cfg::isDebugMode()
{
    s32 config[3];
    if (((*(u8*)0x1FF80014) & 1) != 0) return false;
    s32 initResult = nn::cfg::initializeService((u8*)((s32)config + 4));
    if ((initResult & (s32)0x80000000) < 0 && (s32)((u32)initResult >> 0x1F) != 0) nn::err::throwFatalErr(initResult, 0x10242C);
    s32 configResult = nn::cfg::getConfig(config, 4, 0x130000);
    const char* p = (const char*)0x102448;
    if ((s32)((u32)configResult >> 0x1F) != 0) nn::err::throwFatalErr(configResult, (s32)p);
    nn::cfg::finalizeService(field<u8>(config, 0x4), p, (u32)configResult >> 0x1F);
    s32 isDebug = field<u8>(config, 0x1) & 1;
    if (isDebug != 0) isDebug = 1;
    return isDebug;
}

s32 nn::cfg::getFsLatencyEmulationParam()
{
    s32 config[3];
    if (((*(u8*)0x1FF80014) & 1) != 0) return 0;
    s32 initResult = nn::cfg::initializeService((u8*)((s32)config + 4));
    if ((initResult & (s32)0x80000000) < 0 && (s32)((u32)initResult >> 0x1F) != 0) nn::err::throwFatalErr(initResult, 0x1024A4);
    s32 configResult = nn::cfg::getConfig(config, 4, 0x130000);
    const char* p = (const char*)0x1024C0;
    if ((s32)((u32)configResult >> 0x1F) != 0) nn::err::throwFatalErr(configResult, (s32)p);
    nn::cfg::finalizeService(field<u8>(config, 0x4), p, (u32)configResult >> 0x1F);
    return field<u8>(config, 0x2);
}

void nn::cfg::finalize(s32 a0)
{
    s32 v2;
    s32 sCfgUserCount2 = sCfgUserCount;
    if (sCfgUserCount2 > 0) {
        sCfgUserCount2--;
        sCfgUserCount = sCfgUserCount2;
    }
    if (sCfgUserCount2 != 0) return;
    if (!sIsCfgUserOpen) return;
    sIsCfgUserOpen = false;
    s32 sCfgSession2 = sCfgSession;
    if (sCfgSession2 != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, sCfgSession2);
        if ((s32)((u32)v >> 0x1F) != 0) nndbgPanic();
        sCfgSession = data_006B4778;
    }
}

void nn::err::throwFatalError(s32 result, u8 type, s32 address)
{
    sFatalErrorInfo.mRevisionHigh = 0;
    sFatalErrorInfo.mType = type;
    sFatalErrorInfo.mRevisionLow = 0xCACA;
    sFatalErrorInfo.mAddress = address;
    sFatalErrorInfo.mResult = result;
    nn::err::sendFatalError(&sFatalErrorInfo);
}

void nn::fnd::ExpHeap::initialize(s32 address, s32 size, s32 flags)
{
    if (!nn::fnd::createExpHeap(&mHead, address, size, (u16)flags)) nndbgPanic();
    mAllocationNum = 0;
}

s32 nn::hid::HidDevices::initialize(const char* serviceName)
{
    s32 sharedMemory;
    s32 padEvent;
    s32 touchEvent;
    s32 accelerometerEvent;
    s32 gyroscopeEvent;
    s32 debugPadEvent;
    s32 result;
    sharedMemory = 0;
    padEvent = 0;
    touchEvent = 0;
    accelerometerEvent = 0;
    gyroscopeEvent = 0;
    debugPadEvent = 0;
    if (sIsHidInitialized) {
        result = (s32)(s32)0xE0A04FF9;
    } else {
        s32 srvResult = nn::srv::initialize();
        if ((s32)(s32)0xFE400000 != srvResult << 0x16 && (s32)((u32)srvResult >> 0x1F) != 0) nndbgPanic();
        s32 serviceResult = nn::srv::getServiceHandle(&sHidSession, serviceName, getStringLength(serviceName), 0);
        if ((s32)((u32)serviceResult >> 0x1F) != 0) nndbgPanic();
        s32 ipcResult = nn::hid::cmdGetIpcHandles(&sharedMemory, &padEvent, &touchEvent, &accelerometerEvent, &gyroscopeEvent, &debugPadEvent);
        if ((s32)((u32)ipcResult >> 0x1F) != 0) nndbgPanic();
        mSharedMemory.attachAndMap(sharedMemory, 0x2B0, true);
        s32 address = mSharedMemory.mAddress;
        mPadMemory = address;
        mGyroscopeMemory = address + 0x158;
        mTouchMemory = address + 0xA8;
        mAccelerometerMemory = address + 0x108;
        mDebugPadMemory = address + 0x238;
        mPadEvent = padEvent;
        mTouchEvent = touchEvent;
        mAccelerometerEvent = accelerometerEvent;
        mGyroscopeEvent = gyroscopeEvent;
        mDebugPadEvent = debugPadEvent;
        sIsHidInitialized = true;
        result = 0;
    }
    return result;
}

const char* nn::hid::HidDevices::finalize(s32 a1, s32 a2)
{
    s32 v6;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v24;
    s32 v2;
    s32 sIsHidInitialized2 = sIsHidInitialized;
    if (sIsHidInitialized2 != 0) {
        s32 padEvent = mPadEvent;
        mPadEvent = 0;
        s32 v = ::svc<0x23, 0x1>(v2, padEvent);
        if ((s32)((u32)v >> 0x1F) != 0) nndbgPanic();
        s32 touchEvent = mTouchEvent;
        mTouchEvent = 0;
        s32 v5 = ::svc<0x23, 0x1>(v6, touchEvent);
        if ((s32)((u32)v5 >> 0x1F) != 0) nndbgPanic();
        s32 accelerometerEvent = mAccelerometerEvent;
        mAccelerometerEvent = 0;
        s32 v9 = ::svc<0x23, 0x1>(v10, accelerometerEvent);
        if ((s32)((u32)v9 >> 0x1F) != 0) nndbgPanic();
        s32 gyroscopeEvent = mGyroscopeEvent;
        mGyroscopeEvent = 0;
        s32 v13 = ::svc<0x23, 0x1>(v14, gyroscopeEvent);
        if ((s32)((u32)v13 >> 0x1F) != 0) nndbgPanic();
        s32 debugPadEvent = mDebugPadEvent;
        mDebugPadEvent = 0;
        s32 v17 = ::svc<0x23, 0x1>(v18, debugPadEvent);
        if ((s32)((u32)v17 >> 0x1F) != 0) nndbgPanic();
        mSharedMemory.close();
        s32 v23 = ::svc<0x23, 0x1>(v24, sHidSession);
        sIsHidInitialized2 = (u32)v23 >> 0x1F;
        sHidSession = data_006A6D48;
        if (sIsHidInitialized2 != 0) sIsHidInitialized2 = ((s32 (*)())&nndbgPanic)();
        sIsHidInitialized = false;
    }
    return (const char*)sIsHidInitialized2;
}

s32 nn::ndm::initialize()
{
    sNdmLock.enter();
    if (sNdmUserCount == 0) {
        nn::srv::initialize();
        s32 result = nn::srv::getServiceHandle(&sNdmSession, data_006B47B8, getStringLength(data_006B47B8), 0);
        if (result < 0) {
            sNdmLock.leave();
            return result;
        }
    }
    ++sNdmUserCount;
    sNdmLock.leave();
    return 0;
}

// Waits for the service manager's notifications and passes each to the handlers registered for its message.
void nn::srv::notificationThread()
{
    s32 message[2];
    s32 handler;
    s32 v2;
    s32 prev;
    for (;;) {
        s32 waitResult = ::svc<0x24, 0xd>(v2, sNotificationSemaphore, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailure(waitResult);
        s32 result = nn::srv::cmdReceiveNotification((s32*)message);
        if ((result & (s32)0x80000000) >= 0) {
            sSrvHandlerLock.enter();
            nn::fnd::IntrusiveLinkedListNode* sNotificationHandlers2 = sNotificationHandlers;
            s32 messageId = field<s32>(message, 0x0);
            if (!sNotificationHandlers2) {
                handler = 0;
            } else {
                handler = (s32)((u8*)sNotificationHandlers2 + -0x4);
                if ((u32)(s32)sNotificationHandlers2 == (u32)4) goto L3B;
                for (;;) {
                    if (field<s32>(handler, 0xC) == messageId) goto L30;
                    s32 v11 = handler != 0 ? handler + 4 : handler;
                    if (!sNotificationHandlers2) {
                        prev = 0;
                    } else {
                        prev = (s32)sNotificationHandlers2->mPrev;
                        if (prev != 0) prev -= 4;
                    }
                    if (prev == handler) break;
                    handler = field<s32>(v11, 0x4);
                    if (handler == 0) goto L30;
                    handler -= 4;
                    if (handler == 0) goto L3B;
                }
                handler = 0;
            }
        L30:;
            if (handler != 0) {
                vcall<void>(handler, 0x0, messageId);
                sSrvHandlerLock.leave();
                result = 0;
                goto L3F;
            }
        L3B:;
            sSrvHandlerLock.leave();
            result = 0;
        }
    L3F:;
        if ((s32)((u32)result >> 0x1F) != 0) nndbgPanic();
    }
}

s32 nn::srv::connect(s32 portName)
{
    s32 v4;
    for (;;) {
        s32 result = nn::svc::connectToPort(&sSrvSession, portName);
        s32 level = (result & (s32)0x80000000) != 0 ? (s32)((s32)((u32)result >> 0x1B) - 32) : (s32)((u32)result >> 0x1B);
        v4 = result;
        if (level != -5 || (s32)((u32)(result & 0x7E00000) >> 0x15) != 4 || (v4 & 0x3FF) != 0x3FA) break;
        nn::os::sleepThread(0x7A120, 0);
    }
    if ((v4 & (s32)0x80000000) >= 0) {
        v4 = nn::srv::cmdRegisterClient();
        sSrvUserCount++;
    }
    return v4;
}

s32 nn::srv::cmdEnableNotification(s32* semaphore)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20000;
    s32 result = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) {
        *semaphore = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

// Leaves the applet only half of the video memory.
void nn::gxlow::setSharedVram()
{
    sIsVramShared = true;
}

void nn::applet::enableSleep(bool isSleepChecked)
{
    sIsSleepEnabled = true;
    if (!isSleepChecked) return;
    nn::applet::sleepIfShellClosed();
}

s32 nn::applet::getAttribute()
{
    return sAppletAttribute;
}

bool nn::applet::isPosition6()
{
    return (sAppletAttribute & 7) == 6 ? 1 : 0;
}

void nn::applet::setAttribute(s32 attribute)
{
    sAppletAttribute = attribute;
}

bool nn::applet::isApplication()
{
    return (sAppletAttribute & 7) == 0 ? 1 : 0;
}

bool nn::applet::isInitialized()
{
    return sIsAppletInitialized;
}

void nn::applet::callCloseCallbacks()
{
    s32 firstCallback = data_007148C8;
    if (firstCallback != 0) ((void (*)(s32))firstCallback)(data_00714908);
    s32 secondCallback = data_007148CC;
    if (secondCallback == 0) return;
    ((void (*)(s32))secondCallback)(data_0071490C);
}

void nn::applet::clearCallbacks()
{
    nn::applet::setNotificationCallback((void*)&nn::applet::handleNotification, 0);
    sHomeButtonCallback = NULL;
    sHomeButtonCallbackArg = 0;
    sRequestCallback = NULL;
    sRequestCallbackArg = 0;
    sMessageCallback = NULL;
    sMessageCallbackArg = 0;
    sDspSleepCallback = NULL;
    sDspSleepCallbackArg = 0;
    sDspWakeUpCallback = NULL;
    sDspWakeUpCallbackArg = 0;
    sSleepQueryCallback = NULL;
    sSleepQueryCallbackArg = 0;
    sSleepCanceledCallback = NULL;
    sSleepCanceledCallbackArg = 0;
    sSleepAcceptedCallback = NULL;
    sSleepAcceptedCallbackArg = 0;
    sAwakeCallback = NULL;
    sAwakeCallbackArg = 0;
    sShutdownCallback = NULL;
    sShutdownCallbackArg = 0;
    sPowerButtonCallback = NULL;
    sPowerButtonCallbackArg = 0;
    sJumpHomeCallback = 0;
    sJumpHomeCallbackArg = 0;
    sOrderToCloseCallback = NULL;
    sOrderToCloseCallbackArg = 0;
    sReceiveFilterCallback = NULL;
    sReceiveFilterCallbackArg = 0;
}

void nn::applet::setState(u8 state)
{
    (u8&)sAppletState = state;
}

void nn::applet::setAppletId(s32 id)
{
    sAppletId = id;
}

s32 nn::applet::disconnect()
{
    s32 v;
    s32 v2;
    s32 sAptSession2 = sAptSession;
    if (sAptSession2 == 0) {
        v = (s32)(s32)0xE0A0CFF8;
    } else {
        v = ::svc<0x23, 0x1>(v2, sAptSession2);
        sAptSession = data_006B4764;
    }
    s32 v3 = v;
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwUnlessStatus(v, 0x102BD8);
    return v3;
}

void nn::applet::setLockHandle(s32 handle)
{
    sAppletLock = handle;
}

void nn::applet::setStartParamSize(s32 size)
{
    sAppletStartParamSize = size;
}

void nn::applet::markAsEnabled()
{
    data_00715858 = 1;
}

s32 nn::applet::getStartParamBuffer()
{
    return (s32)data_0079F2C4;
}

void nn::applet::setStartState(s32 state)
{
    data_00715859 = state;
}

void nn::applet::startEventThread(s32 priority, s32 parameterEvent, s32 notificationEvent)
{
    s32 event3;
    s32 event2;
    s32 event;
    s32 typeInfo[4];
    s32 stackBottom[2];
    s32 parameterResult;
    s32 v6;
    s32 notificationResult;
    s32 v12;
    s32 eventResult;
    if (sAppletEvents[1] != 0) {
        parameterResult = (s32)(s32)0xE0A0183B;
    } else {
        parameterResult = nn::svc::createEvent(&event, 0);
        if ((s32)((u32)parameterResult >> 0x1F) == 0) {
            parameterResult = 0;
            sAppletEvents[1] = event;
        }
    }
    if ((s32)((u32)parameterResult >> 0x1F) != 0) nn::err::handleFailure(parameterResult);
    s32 oldParameterEvent = sAppletEvents[1];
    if (oldParameterEvent != 0) {
        s32 v5 = ::svc<0x23, 0x1>(v6, oldParameterEvent);
        sAppletEvents[1] = 0;
    }
    sAppletEvents[1] = parameterEvent;
    if (sAppletEvents[0] != 0) {
        notificationResult = (s32)(s32)0xE0A0183B;
    } else {
        notificationResult = nn::svc::createEvent(&event2, 0);
        if ((s32)((u32)notificationResult >> 0x1F) == 0) {
            notificationResult = 0;
            sAppletEvents[0] = event2;
        }
    }
    if ((s32)((u32)notificationResult >> 0x1F) != 0) nn::err::handleFailure(notificationResult);
    s32 oldNotificationEvent = sAppletEvents[0];
    if (oldNotificationEvent != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, oldNotificationEvent);
        sAppletEvents[0] = 0;
    }
    sAppletEvents[0] = notificationEvent;
    if (sAppletEvents[2] != 0) {
        eventResult = (s32)(s32)0xE0A0183B;
    } else {
        eventResult = nn::svc::createEvent(&event3, 0);
        if ((s32)((u32)eventResult >> 0x1F) == 0) {
            eventResult = 0;
            sAppletEvents[2] = event3;
        }
    }
    if ((s32)((u32)eventResult >> 0x1F) != 0) nn::err::handleFailure(eventResult);
    sAppletParameterEvent.initialize(true);
    sIsNotificationThreadEnding = false;
    field<s32>(typeInfo, 0x0) = 4;
    field<s32>(typeInfo, 0x4) = (s32)&nn::os::copyThreadParameter_001062E0;
    field<s32>(typeInfo, 0x8) = (s32)&nn::os::destroyThreadParameter_001062FC;
    field<s32>(typeInfo, 0xC) = (s32)&nn::os::invokeThreadFunction_001062F0;
    field<s32>(stackBottom, 0x0) = 0;
    s32 v19 = nn::os::startThread((s32)&sAppletNotificationThread, (s32)typeInfo, (s32)&nn::applet::runNotificationThread, (s32)stackBottom, (s32)data_00700000, priority, -2, 0);
    if ((s32)((u32)v19 >> 0x1F) != 0) nn::err::handleFailure(v19);
}

void nn::applet::setStartSenderId(s32 id)
{
    sAppletStartSenderId = id;
}

void nn::applet::setApplicationCpuTimeLimit(s32 limit)
{
    nn::applet::setApplicationCpuTimeLimit(1, limit);
}

s32 nn::applet::setApplicationCpuTimeLimit(s32 fixed, s32 percent)
{
    nn::applet::openSession();
    s32 result = nn::applet::cmdSetApplicationCpuTimeLimit(fixed, percent);
    nn::applet::closeSession();
    return result;
}

s32 nn::applet::cancelLibraryApplet(bool isApplicationEnd, u8* wakeupState)
{
    u8 buffer;
    s32 v;
    s32 result = 0;
    s32* p = (s32*)result;
    if (wakeupState) *wakeupState = (s32)p;
    if (nn::applet::isApplication()) {
        nn::applet::openSession();
        s32 result2 = nn::applet::cmdIsRegistered(0x400, &buffer);
        if ((s32)((u32)result2 >> 0x1F) != 0) nn::err::throwUnlessStatus(result2, 0x102E84);
        nn::applet::closeSession();
        if (buffer == 0) return result;
    }
    if (nn::applet::isSystemApplet()) {
        nn::applet::openSession();
        s32 result3 = nn::applet::cmdIsRegistered(0x200, &buffer);
        if ((s32)((u32)result3 >> 0x1F) != 0) nn::err::throwUnlessStatus(result3, 0x102EC8);
        nn::applet::closeSession();
        if (buffer == 0) return result;
    }
    nn::applet::setState(3);
    for (;;) {
        nn::applet::openSession();
        result = nn::applet::cmdCancelLibraryApplet(isApplicationEnd);
        nn::applet::closeSession();
        s32 v25 = result;
        if (result != (s32)(s32)0xC8A0CFF0 && v25 != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    if (result == 0) {
        AppletWakeUpState state = nn::applet::waitForStarting(NULL, NULL, 0, NULL, p, v, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
        if (wakeupState) *wakeupState = state;
    }
    return result;
}

s32 nn::applet::cmdInitialize(s32 id, s32 attribute, s32* notificationEvent, s32* parameterEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20080;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = attribute;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *notificationEvent = field<s32>(tls(), 0x8C);
        *parameterEvent = field<s32>(tls(), 0x90);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::cmdGetLockHandle(s32* lock, s32 attribute, s32* newAttribute, s32* powerButtonState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10040;
    field<s32>(tls(), 0x84) = attribute;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *newAttribute = field<s32>(tls(), 0x88);
        *powerButtonState = field<s32>(tls(), 0x8C);
        *lock = field<s32>(tls(), 0x94);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::cmdCloseApplication(s32 parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x270044;
    field<s32>(tls(), 0x8C) = handle;
    field<s32>(tls(), 0x84) = parameterSize;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x94) = parameter;
    field<s32>(tls(), 0x90) = 0 | parameterSize << 0xE | 2;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::cmdPrepareToCloseApplication(bool isPreloadCanceled)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x220040;
    field<u8>(tls(), 0x84) = isPreloadCanceled;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::cmdEnable(s32 attribute)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30040;
    field<s32>(tls(), 0x84) = attribute;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::connect()
{
    s32 result;
    s32 v = data_00715828;
    if (data_0071582C == 0) data_0071582C = v;
    if (sAptSession != 0) {
        result = (s32)(s32)0xE0A0CFF9;
    } else {
        const char* serviceName = (const char*)data_0071582C;
        result = nn::srv::getServiceHandle(&sAptSession, serviceName, getStringLength(serviceName), 0);
    }
    s32 v4 = result;
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x103180);
    return v4;
}

void AppFramework::setStereoDisplay(bool isStereo)
{
    if (!isStereo) {
        nngxSetDisplayMode(0x700);
        return;
    }
    nngxSetDisplayMode(0x702);
}

sead::TaskCreateArg::TaskCreateArg(sead::TaskClassId* classId)
{
    mClassId = *classId;
    mPrimaryHeapIndex = 0;
    mParent = NULL;
    mParameter = 0;
    mFader = NULL;
    field<s32>(this, 0x68) = 0;
    mOutTask = NULL;
    mSlot = NULL;
    field<s32>(this, 0x74) = -1;
    mTag = 1;
    mConstructCallback = 0;
}

sead::SystemInitializeArg::SystemInitializeArg()
{
    mHeapSize = 0x3000000;
    mArena = NULL;
}

sead::FrameworkRunArg::FrameworkRunArg()
{
    mStackSize = 0;
    mPriority = -1;
}

void SoundMgr::createInstance(sead::Heap* heap)
{
    if (!sSoundMgr) {
        void* soundMgr_ = operator new[](0x84, heap, 4);
        void* p2 = soundMgr_;
        if (!p2) {
            sSoundMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (soundMgr_) SoundMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSoundMgrDisposer = (sead::IDisposer*)soundMgr_;
            new (p2) SoundMgr();
            soundMgr_ = p2;
        }
        sSoundMgr = (SoundMgr*)soundMgr_;
    }
}

void nngx::finalizeFramebuffers()
{
    nngx::FramebufferState* sFramebufferState2 = sFramebufferState;
    if (sFramebufferState2) {
        nngx::Renderbuffer* renderbuffers = sFramebufferState2->mRenderbuffers;
        if (renderbuffers) {
            do {
                nngx::Renderbuffer* next = renderbuffers->mNext;
                nngx::Renderbuffer* renderbuffer = renderbuffers;
                s32 v = 0;
                if ((u32)(s32)renderbuffer != (u32)v) {
                    nngx::FramebufferState* sFramebufferState3 = sFramebufferState;
                    nngx::Framebuffer* defaultFramebuffer = sFramebufferState3->mDefaultFramebuffer;
                    while (defaultFramebuffer) {
                        for (s32 i = 0; i < 2; i++) {
                            s32 attachment = (s32)((u8*)defaultFramebuffer + i * 16);
                            if ((u32)field<s32>(attachment, 0xC) == (u32)(s32)renderbuffers) {
                                if (sFramebufferState3->mFramebuffer == defaultFramebuffer) {
                                    nngx::GlState* sGlState2 = sGlState;
                                    sGlState2->mDirtyFlags |= 1;
                                }
                                field<s32>(attachment, 0xC) = 0;
                                field<s32>(attachment, 0x0) = 0;
                                field<s32>(attachment, 0x4) = 0;
                                field<s32>(attachment, 0x8) = 0;
                            }
                        }
                        defaultFramebuffer = defaultFramebuffer->mNext;
                    }
                    s32 address = renderbuffers->mAddress;
                    if (address != 0) {
                        void* sDeallocator2 = sDeallocator;
                        renderbuffer = (nngx::Renderbuffer*)sDeallocator2;
                        v = 0;
                        if ((u32)(s32)renderbuffer == (u32)v) goto L3B;
                        ((void (*)(s32, s32, s32, s32))sDeallocator2)(renderbuffers->mArea, 0x103, renderbuffers->mId, address);
                    }
                    void* sDeallocator3 = sDeallocator;
                    renderbuffer = (nngx::Renderbuffer*)sDeallocator3;
                    v = 0;
                    if ((u32)(s32)renderbuffer != (u32)v) ((void (*)(s32, s32, s32, s32))sDeallocator3)(0x10000, 0x100, 0, (s32)renderbuffers);
                }
            L3B:;
                renderbuffers = next;
            } while (renderbuffers);
        }
        nngx::Framebuffer* defaultFramebuffer2 = sFramebufferState->mDefaultFramebuffer;
        if (defaultFramebuffer2) {
            do {
                nngx::Framebuffer* framebuffer = defaultFramebuffer2;
                s32 v7 = 0;
                nngx::Framebuffer* next2 = defaultFramebuffer2->mNext;
                if ((u32)(s32)framebuffer != (u32)v7) {
                    void* sDeallocator4 = sDeallocator;
                    framebuffer = (nngx::Framebuffer*)sDeallocator4;
                    v7 = 0;
                    if ((u32)(s32)framebuffer != (u32)v7) ((void (*)(s32, s32, s32, s32))sDeallocator4)(0x10000, 0x100, 0, (s32)defaultFramebuffer2);
                }
                defaultFramebuffer2 = next2;
            } while (defaultFramebuffer2);
        }
        sFramebufferState = NULL;
    }
}

void nngx::finalizePrograms()
{
    void* p2;
    s32 v40;
    void* sDeallocator14;
    void* p;
    s32 v17;
    void* sDeallocator8;
    nngx::ProgramState* sProgramState2 = sProgramState;
    if (!sProgramState2) return;
    nngx::ShaderBinary* shaderBinaries = sProgramState2->mShaderBinaries;
    if (shaderBinaries) {
        do {
            s32 binary = shaderBinaries->unk0;
            nngx::ShaderBinary* next = shaderBinaries->mNext;
            if (binary != 0) {
                void* sDeallocator2 = sDeallocator;
                if (sDeallocator2) ((void (*)(s32, s32, s32, s32))sDeallocator2)(0x10000, 0x100, 0, binary);
            }
            s32 label = shaderBinaries->unk8;
            if (label != 0) {
                void* sDeallocator3 = sDeallocator;
                if (sDeallocator3) ((void (*)(s32, s32, s32, s32))sDeallocator3)(0x10000, 0x100, 0, label);
            }
            for (s32 i = 0; (u32)shaderBinaries->mShaderNum > (u32)i; i++) {
                s32 index = i * 0x1D;
                s32 v8 = field<s32>(shaderBinaries->unk10, index * 8 + 0x30);
                if (v8 != 0) {
                    void* sDeallocator4 = sDeallocator;
                    if (sDeallocator4) ((void (*)(s32, s32, s32, s32))sDeallocator4)(0x10000, 0x100, 0, v8);
                }
                s32 v11 = field<s32>(shaderBinaries->unk10, index * 8 + 0xE0);
                if (v11 != 0) {
                    void* sDeallocator5 = sDeallocator;
                    if (sDeallocator5) ((void (*)(s32, s32, s32, s32))sDeallocator5)(0x10000, 0x100, 0, v11);
                }
                s32 v14 = field<s32>(shaderBinaries->unk10, index * 8 + 0x58);
                if (v14 != 0) {
                    void* sDeallocator6 = sDeallocator;
                    if (sDeallocator6) ((void (*)(s32, s32, s32, s32))sDeallocator6)(0x10000, 0x100, 0, v14);
                }
            }
            S_00715498_1008_10* s_00715498_1008_10 = shaderBinaries->unk10;
            if (s_00715498_1008_10) {
                void* sDeallocator7 = sDeallocator;
                p = sDeallocator7;
                v17 = 0;
                if ((u32)(s32)p == (u32)v17) goto L5D;
                ((void (*)(s32, s32, s32, s32))sDeallocator7)(0x10000, 0x100, 0, (s32)s_00715498_1008_10);
            }
            sDeallocator8 = sDeallocator;
            p = sDeallocator8;
            v17 = 0;
            if ((u32)(s32)p != (u32)v17) ((void (*)(s32, s32, s32, s32))sDeallocator8)(0x10000, 0x100, 0, (s32)shaderBinaries);
        L5D:;
            shaderBinaries = next;
        } while (shaderBinaries);
    }
    for (s32 j = 0; (u32)j < 0x200; j++) {
        s32 shader = field<s32>(sProgramState, j * 4 + 0x808);
        if (shader != 0) {
            do {
                void* sDeallocator9 = sDeallocator;
                s32 nextShader = field<s32>(shader, 0x18);
                if (sDeallocator9) ((void (*)(s32, s32, s32, s32))sDeallocator9)(0x10000, 0x100, 0, shader);
                shader = nextShader;
            } while (shader != 0);
        }
    }
    for (s32 k = 0; (u32)k < 0x200; k++) {
        s32 program = field<s32>(sProgramState, k * 4 + 0x8);
        if (program != 0) {
            do {
                s32 v27 = field<s32>(program, 0x2C);
                s32 nextProgram = field<s32>(program, 0x0);
                if (v27 != 0) {
                    void* sDeallocator10 = sDeallocator;
                    if (sDeallocator10) ((void (*)(s32, s32, s32, s32))sDeallocator10)(0x10000, 0x100, 0, v27);
                }
                s32 v31 = field<s32>(program, 0x1C0);
                if (v31 != 0) {
                    void* sDeallocator11 = sDeallocator;
                    if (sDeallocator11) ((void (*)(s32, s32, s32, s32))sDeallocator11)(0x10000, 0x100, 0, v31);
                }
                s32 v34 = field<s32>(program, 0x1C);
                if (v34 != 0) {
                    void* sDeallocator12 = sDeallocator;
                    if (sDeallocator12) ((void (*)(s32, s32, s32, s32))sDeallocator12)(0x10000, 0x100, 0, v34);
                }
                s32 item = field<s32>(program, 0x18);
                if (item != 0) {
                    do {
                        s32 v38 = field<s32>(item, 0x0);
                        s32 nextItem = field<s32>(item, 0x8);
                        if (v38 != 0) {
                            void* sDeallocator13 = sDeallocator;
                            p2 = sDeallocator13;
                            v40 = 0;
                            if ((u32)(s32)p2 == (u32)v40) goto LAB;
                            ((void (*)(s32, s32, s32, s32))sDeallocator13)(0x10000, 0x100, 0, v38);
                        }
                        sDeallocator14 = sDeallocator;
                        p2 = sDeallocator14;
                        v40 = 0;
                        if ((u32)(s32)p2 != (u32)v40) ((void (*)(s32, s32, s32, s32))sDeallocator14)(0x10000, 0x100, 0, item);
                    LAB:;
                        item = nextItem;
                    } while (item != 0);
                }
                void* sDeallocator15 = sDeallocator;
                if (sDeallocator15) ((void (*)(s32, s32, s32, s32))sDeallocator15)(0x10000, 0x100, 0, program);
                program = nextProgram;
            } while (program != 0);
        }
    }
    sProgramState = NULL;
}

s32 nngx::finalizeState()
{
    if (sGlState) sGlState = NULL;
    return (s32)&sGlState;
}

// Frees all textures and the two default ones.
void nngx::finalizeTextures(s32 a0, s32 a1, s32 a2, s32 a3)
{
    void* sDeallocator2;
    s32 image;
    if (!sTextureState) return;
    s32 i = 0;
    s32 v = i;
    nngx::GlState* glState = sGlState;
    do {
        s32 texture = field<s32>(sTextureState, i * 4 + 0x10);
        if (texture != 0) {
            do {
                s32 data = field<s32>(texture, 0x0);
                s32 next = field<s32>(texture, 0xC);
                if (data != 0) {
                    s32 kind = field<s32>(texture, 0x4);
                    if (kind == 0) {
                        image = data;
                        nngx::detachImage((nngx::TextureImage*)(data + 0x34));
                        nngx::freeImage(field<s32>(image, 0x2C), (nngx::TextureImage*)(image + 0x34));
                        sDeallocator2 = sDeallocator;
                        if (!sDeallocator2) goto L7F;
                    } else if (kind == 1) {
                        image = data;
                        for (s32 j = 0; j < 6; j++) {
                            s32 face = image + j * 0x44;
                            nngx::detachImage((nngx::TextureImage*)(face + 0x34));
                            nngx::freeImage(field<s32>(image, 0x2C), (nngx::TextureImage*)(face + 0x34));
                        }
                        sDeallocator2 = sDeallocator;
                        if (!sDeallocator2) goto L7F;
                    } else {
                        if (kind == 2) {
                            sDeallocator2 = sDeallocator;
                            if (!sDeallocator2) goto L7F;
                            goto L3C;
                        }
                        if (kind != 3) goto L80;
                        image = data;
                        s32 v14 = field<s32>(data, 0x804);
                        if (v14 != 0) {
                            void* sDeallocator3 = sDeallocator;
                            if (sDeallocator3) ((void (*)(s32, s32, s32, s32))sDeallocator3)(0x10000, 0x100, 0, v14);
                        }
                        s32 v17 = field<s32>(image, 0x808);
                        if (v17 != 0) {
                            void* sDeallocator4 = sDeallocator;
                            if (sDeallocator4) ((void (*)(s32, s32, s32, s32))sDeallocator4)(0x10000, 0x100, 0, v17);
                        }
                        s32 v20 = field<s32>(image, 0x80C);
                        if (v20 != 0) {
                            void* sDeallocator5 = sDeallocator;
                            if (sDeallocator5) ((void (*)(s32, s32, s32, s32))sDeallocator5)(0x10000, 0x100, 0, v20);
                        }
                        s32 v23 = field<s32>(image, 0x810);
                        if (v23 != 0) {
                            void* sDeallocator6 = sDeallocator;
                            if (sDeallocator6) ((void (*)(s32, s32, s32, s32))sDeallocator6)(0x10000, 0x100, 0, v23);
                        }
                        s32 v26 = field<s32>(image, 0x814);
                        if (v26 != 0) {
                            void* sDeallocator7 = sDeallocator;
                            if (sDeallocator7) ((void (*)(s32, s32, s32, s32))sDeallocator7)(0x10000, 0x100, 0, v26);
                        }
                        s32 v29 = field<s32>(image, 0x818);
                        if (v29 != 0) {
                            void* sDeallocator8 = sDeallocator;
                            if (!sDeallocator8) goto L7F;
                            ((void (*)(s32, s32, s32, s32))sDeallocator8)(0x10000, 0x100, 0, v29);
                        }
                        sDeallocator2 = sDeallocator;
                        if (!sDeallocator2) goto L7F;
                    }
                    data = image;
                L3C:;
                    ((void (*)(s32, s32, s32, s32))sDeallocator2)(0x10000, 0x100, 0, data);
                L7F:;
                    field<s32>(texture, 0x0) = v;
                }
            L80:;
                void* sDeallocator9 = sDeallocator;
                if (sDeallocator9) ((void (*)(s32, s32, s32, s32))sDeallocator9)(0x10000, 0x100, 0, texture);
                texture = next;
            } while (texture != 0);
        }
        i++;
    } while (i < 0x200);
    glState->unk5C = (nngx::TextureState*)v;
    glState->unk68 = (nngx::TextureState*)v;
    glState->unk60 = (nngx::TextureState*)v;
    glState->unk6C = (nngx::TextureState*)v;
    glState->unk64 = (nngx::TextureState*)v;
    glState->unk70 = (nngx::TextureState*)v;
    __aeabi_memclr(&glState->unk74, 128);
    glState->unk74.mDirectoryEntries.mMemory = (u8*)v;
    nngx::Texture2D* defaultTexture2D = sTextureState->mDefaultTexture2D;
    nngx::detachImage(&defaultTexture2D->mImage);
    nngx::freeImage(defaultTexture2D->unk2C, &defaultTexture2D->mImage);
    void* sDeallocator10 = sDeallocator;
    if (sDeallocator10) ((void (*)(s32, s32, s32, s32))sDeallocator10)(0x10000, 0x100, 0, (s32)defaultTexture2D);
    nngx::TextureCubeMap* defaultTextureCubeMap = sTextureState->mDefaultTextureCubeMap;
    for (s32 k = 0; k < 6; k++) {
        s32 face2 = (s32)((u8*)defaultTextureCubeMap + k * 68);
        nngx::detachImage((nngx::TextureImage*)(face2 + 0x34));
        nngx::freeImage(defaultTextureCubeMap->unk2C, (nngx::TextureImage*)(face2 + 0x34));
    }
    void* sDeallocator11 = sDeallocator;
    if (sDeallocator11) ((void (*)(s32, s32, s32, s32))sDeallocator11)(0x10000, 0x100, 0, (s32)defaultTextureCubeMap);
    void* sDeallocator12 = sDeallocator;
    s32 defaultData = sTextureState->unk8;
    if (sDeallocator12) ((void (*)(s32, s32, s32, s32))sDeallocator12)(0x10000, 0x100, 0, defaultData);
    sTextureState = (nngx::TextureState*)v;
}

void nngx::finalizeBuffers()
{
    void* p;
    s32 v3;
    void* sDeallocator3;
    if (sVertexBufferState) {
        nngx::GlState* sGlState2 = sGlState;
        for (s32 i = 0; i < 0x200; i++) {
            nngx::Buffer* buffers = sVertexBufferState->mBuffers[i];
            if (buffers) {
                do {
                    nngx::Renderbuffer* renderbuffer = buffers->unk4;
                    nngx::Buffer* next = buffers->mNext;
                    if (!renderbuffer) {
                        if (buffers->mData != 0) {
                            nngx::freeBuffer(buffers);
                            void* sDeallocator2 = sDeallocator;
                            p = sDeallocator2;
                            v3 = 0;
                            if ((u32)(s32)p == (u32)v3) goto L37;
                            ((void (*)(s32, s32, s32, s32))sDeallocator2)(0x10000, 0x100, 0, buffers->mData);
                        }
                        sDeallocator3 = sDeallocator;
                        p = sDeallocator3;
                        v3 = 0;
                        if ((u32)(s32)p == (u32)v3) goto L37;
                    } else {
                        p = renderbuffer;
                        v3 = 1;
                        if ((u32)(s32)p != (u32)v3) goto L37;
                        s32 data = buffers->mData;
                        if (data != 0) {
                            void* sDeallocator4 = sDeallocator;
                            p = sDeallocator4;
                            v3 = 0;
                            if ((u32)(s32)p == (u32)v3) goto L37;
                            ((void (*)(s32, s32, s32, s32))sDeallocator4)(0x10000, 0x100, 0, data);
                        }
                        sDeallocator3 = sDeallocator;
                        p = sDeallocator3;
                        v3 = 0;
                        if ((u32)(s32)p == (u32)v3) goto L37;
                    }
                    ((void (*)(s32, s32, s32, s32))sDeallocator3)(0x10000, 0x100, 0, (s32)buffers);
                L37:;
                    buffers = next;
                } while (buffers);
            }
        }
        void* sDeallocator5 = sDeallocator;
        if (sDeallocator5) ((void (*)(s32, s32, s32, s32))sDeallocator5)(0x10000, 0x100, 0, sVertexBufferState->unk800);
        sGlState2->unk5DC = 0;
        sGlState2->mElementBufferId = 0;
        sVertexBufferState = NULL;
    }
}

void nngx::finalizeHardwareState()
{
    if (sDirtyState) sDirtyState = NULL;
}
