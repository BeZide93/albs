#include "System/FramebufferState.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/FrameBuffer.hpp"
#include "Gfx/FreeGraphicsMemory.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/GraphicsContext.hpp"
#include "Gfx/GraphicsCtr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Gfx/TaskRender.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Layout/HomeButtonIcon.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/Applet.hpp"
#include "Library/AppletCommand.hpp"
#include "Library/AppletInquiry.hpp"
#include "Library/AppletNotifications.hpp"
#include "Library/AppletPosition.hpp"
#include "Library/AppletSession.hpp"
#include "Library/AppletSleep.hpp"
#include "Library/AppletSleepState.hpp"
#include "Library/AppletWakeUpState.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/CameraSleep.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/FrameBufferCtr.hpp"
#include "Library/Gfx/Buffer.hpp"
#include "Library/Gfx/Command.hpp"
#include "Library/Gfx/Displaybuffer.hpp"
#include "Library/Gfx/GlState.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/Gfx/ProgramState.hpp"
#include "Library/Gfx/Texture2D.hpp"
#include "Library/Gfx/TextureCubeMap.hpp"
#include "Library/Gfx/TextureState.hpp"
#include "Library/Gfx/VertexBufferState.hpp"
#include "Library/GxCommands.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/GxLow.hpp"
#include "Library/GxLowCache.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/GxLowCommandsInFlight.hpp"
#include "Library/GxLowEnableInterrupts.hpp"
#include "Library/GxLowInitialize.hpp"
#include "Library/GxLowInterrupts.hpp"
#include "Library/GxLowReadHwRegs.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/GxLowWriteHwRegs.hpp"
#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "Library/GxRequestKind.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/NngxRequests.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/Svc.hpp"
#include "Library/ThreadParam.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/Vector2fConstruct.hpp"
#include "Library/VramArea.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Net/BoxName.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkRegisterState.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveRequest.hpp"
#include "Save/SaveThread.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundLink.hpp"
#include "System/AppFramework.hpp"
#include "System/CmdlistDoneCallback.hpp"
#include "System/Container.hpp"
#include "System/DefaultGfxMemoryMgrCtr.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/GameFrameworkCtrStereo.hpp"
#include "System/Heap.hpp"
#include "System/HeapFunctions.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeMgrCtr.hpp"
#include "System/MethodTreeMgrCtrStereo.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "System/ThreadMgr.hpp"
#include "System/TripleBufferFramework.hpp"
#include "Types.hpp"

void func_00103D1C();
void func_002C0044();
void func_003E395C();
void func_0040001C();
void func_00400540();
extern s32 sTopDisplayBufferAreas[3];
extern s32 sTopRightDisplayBufferAreas[3];
extern s32 sBottomDisplayBufferAreas[3];
extern u8 data_006B2DD4[];
extern u8 data_006B4074[];
extern s32 data_006B46E4[];
extern s32 data_006B47A8;
extern s32 sNextCmdlistId;
extern s32 sNextDisplaybufferId;
extern s32 sInitialCommandsSize;
extern bool sIsVramSysAreaSaved;
extern bool sIsPowerButtonClicked;
extern bool sIsOrderedToClose;
extern bool sIsAppletCanceled;
extern bool sIsOrderedToJumpHome;
extern s32 sTextCheckCallback;
extern s32 sGlError;
extern s32 data_00715490;
extern s32 data_00715494;
extern s32 data_0071549C;
extern s32 data_007154A0[];
extern s32 data_00715500[];
extern s32 data_00715518[];
extern s32 data_00715530[];
extern s32 sBlendRegister;
extern s32 sDepthColorMaskRegister;
extern s32 sStencilTestRegister;
extern s32 data_007157B4;
extern s32 data_007157B8;
extern s32 data_007157BC;
extern s32 data_007157C0;
extern s32 sEarlyDepthDataRegister;
extern s32 data_007157C8;
extern s32 data_007157D4;
extern s32 data_007157DC;
extern void* sAppletNotificationCallback;
extern s32 sAppletNotificationCallbackArg;
extern bool sIsCameraUsed;
extern s32 sActiveCameras;
extern s32 data_0079CABC;
extern s32 data_0079CAC4;
extern nngx::Displaybuffer* data_0079CBE8;
extern s32 data_0079CBF4;
extern s32 data_0079CC00;
extern void* sGxTimeoutCallback;
extern s32 sGxTimeoutTicksLow;
extern s32 sGxTimeoutTicksHigh;
extern nn::applet::CaptureBufferInfo sCaptureBufferInfo;
extern s32 data_0079E190[];
extern s32 sRegisterNumbers[189];
extern s32 data_0079F270[];
extern s32 data_0079F274;
extern s32 data_0079F278;
extern s32 data_0079F27C;
extern s32 data_0079F280;
extern s32 data_0079F284;
extern s32 data_0079F288[];
extern s32 data_0079F28C;
extern s32 data_0079F290;
extern s32 data_0079F294;
extern s32 data_0079F298;
extern s32 data_0079F29C;
extern s32 data_0079F2A0[];
extern s32 data_0079F2A4;
extern s32 data_0079F2A8;
extern s32 data_0079F2AC;
extern s32 data_0079F2B0;
extern s32 data_0079F2B4;

AppFramework::AppFramework(s32 createArg)
    : sead::GameFrameworkCtrStereo(createArg)
{
    mClearMask = 7;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mFrameBufferCommands, (void*)&func_00103D1C, 0xC, 2);
    mIsOnTime = false;
    mIsBottomSkipped = false;
    mWasBottomSkipped = false;
    mCanSkipBottom = false;
    mCmdlistDoneCallback = NULL;
    mIsInHomeMenu = false;
}

void nn::os::sleepThread(s32 nanosecondsLow, s32 nanosecondsHigh)
{
    if (nanosecondsHigh - (((u32)nanosecondsLow >= 0x3477) ^ 1) < 0) {
        nn::os::waitCycles((s32)(((s64)((u64)(u32)nanosecondsLow * (u32)0x44A2FA85)) >> 32) + (s32)((s64)((u64)(u32)nanosecondsHigh * (u32)0x44A2FA85)));
        return;
    }
    nn::svc::sleepThread(nanosecondsLow, nanosecondsHigh);
}

void nn::dsp::callCancelCallbacks()
{
    if (sIsDspSleeping) {
        for (s32 i = 0; i < 8; i++) {
            s32 v = ((s32*)&sDspFinalizeCallbacks)[i];
            if (v != 0) ((void (*)())v)();
        }
        sIsDspSleeping = false;
    }
}

void nngxStartLcdDisplay()
{
    nn::gxlow::showLcd();
}

AppletPosition nn::applet::getPosition()
{
    return (AppletPosition)(sAppletAttribute & 7);
}

bool nn::applet::isSystemApplet()
{
    return (sAppletAttribute & 7) == 2 ? 1 : 0;
}

void SleepMgr::onAwake()
{
    if (mState == cSleepState_Awake) {
        if (nn::applet::isSleepReplyPending()) nn::applet::replySleepQuery(0);
    } else {
        mAwakeEvent.signal();
        mState = cSleepState_Awake;
        mIsAwake = true;
    }
}

// 0 refuses to sleep, 1 agrees, 2 puts the answer off.
void nn::applet::replySleepQuery(u8 reply)
{
    s32 v;
    if (reply == 0) {
        v = 3;
    } else {
        if (reply != 1) {
            if (reply != 2) return;
            nn::applet::setSleepState(cAppletSleepState_AskedForReply);
            return;
        }
        v = 2;
    }
    nn::applet::setSleepState((AppletSleepState)v);
    nn::applet::sendSleepReply(reply);
}

s32 nn::applet::getState()
{
    return (u8&)sAppletState;
}

bool nn::applet::isCanceled()
{
    return sIsAppletCanceled;
}

void nn::applet::setSleepState(AppletSleepState state)
{
    (u8&)sAppletSleepState = state;
}

bool nn::applet::handleNotification()
{
    s32 response[3];
    s32 handleBuffer;
    s32 senderBuffer;
    s32 sizeBuffer;
    s32 commandBuffer[2];
    s32 sleepState;
    s32 nextSleepState;
    s32 v43;
    s32 v44;
    s32 isActive;
    bool isCanceled;
    s32 isUnhandled = 1;
    s32 homeButton = nn::applet::getHomeButtonNotification();
    bool isShutdownNotified = nn::applet::getShutdownNotification();
    if (isShutdownNotified) {
        void* shutdownCallback = sShutdownCallback;
        if (shutdownCallback) ((void (*)(s32))shutdownCallback)(sShutdownCallbackArg);
        nn::applet::clearShutdownNotification();
    }
    bool isOrderedToClose = nn::applet::isOrderedToClose();
    if (!isOrderedToClose) {
        if (homeButton == 1 || homeButton == 2) {
            isActive = nn::applet::isActive();
            s32 notification = nn::applet::getHomeButtonNotification();
            nn::applet::clearHomeButtonNotification();
            void* homeButtonCallback = sHomeButtonCallback;
            if ((!homeButtonCallback || ((s32 (*)(s32, s32, s32))homeButtonCallback)(sHomeButtonCallbackArg, isActive, notification) != 0) && isActive != 0 && nn::applet::getHomeButtonState() == 0) {
                nn::applet::setHomeButtonState(notification);
                s32 homeButtonState = nn::applet::getHomeButtonState();
                if (homeButtonState != 1) nn::applet::getHomeButtonState();
            }
            isUnhandled = 0;
        } else {
            s32 v16 = nn::applet::getSleepNotification();
            if (v16 == 0) {
                bool isPowerButtonNotified = nn::applet::getPowerButtonNotification();
                if (!isPowerButtonNotified) {
                    field<s32>(response, 0x0) = (s32)&handleBuffer;
                    isUnhandled = 1;
                    handleBuffer = 0;
                    s32 result = nn::applet::glanceParameter(&senderBuffer, (AppletCommand*)commandBuffer, (void*)data_00700000, 0x1000, &sizeBuffer, (s32*)field<s32>(response, 0x0));
                    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x104DF8);
                    s32 command = field<s32>(commandBuffer, 0x0);
                    if (command == 2) {
                        s32 requestSize = sizeBuffer;
                        field<s32>(response, 0x0) = 0;
                        void* requestCallback = sRequestCallback;
                        s32 requestSender = senderBuffer;
                        s32 request = (u32)requestSize >= 32 ? (s32&)data_00700000 : 0;
                        if (requestCallback) ((void (*)(s32, s32, s32))requestCallback)(sRequestCallbackArg, request, (s32)response);
                        nn::applet::cancelParameter(true, requestSender, false, 0);
                        s32 handle = field<s32>(response, 0x0);
                        copy<2>((void*)((s32)response + 4), (void*)&sRequestTimeoutLow);
                        nn::applet::sendParameter(requestSender, cAppletCommand_Response, NULL, 0, handle, field<s32>(response, 0x0), field<s32>(response, 0x4), field<s32>(response, 0x8));
                        isUnhandled = 0;
                    } else if (command == 5) {
                        s32 messageSender = senderBuffer;
                        s32 messageSize = sizeBuffer;
                        s32 messageHandle = handleBuffer;
                        nn::applet::cancelParameter(true, messageSender, false, 0);
                        void* messageCallback = sMessageCallback;
                        if (messageCallback) ((void (*)(s32, s32, s32, s32, s32))messageCallback)(sMessageCallbackArg, messageSender, (s32)data_00700000, messageSize, messageHandle);
                        isUnhandled = 0;
                    } else if (command == 8) {
                        void* dspSleepCallback = sDspSleepCallback;
                        if (dspSleepCallback) ((void (*)(s32))dspSleepCallback)(sDspSleepCallbackArg);
                        nn::applet::setDspAwake(false);
                        isUnhandled = 0;
                    } else if (command == 9) {
                        nn::applet::setDspAwake(true);
                        void* dspWakeUpCallback = sDspWakeUpCallback;
                        if (dspWakeUpCallback) ((void (*)(s32))dspWakeUpCallback)(sDspWakeUpCallbackArg);
                        isUnhandled = 0;
                    }
                    s32 receivedHandle = handleBuffer;
                    if (receivedHandle != 0) v43 = ::svc<0x23, 0x1>(v44, receivedHandle);
                } else {
                    void* powerButtonCallback = sPowerButtonCallback;
                    if (powerButtonCallback) ((void (*)(s32))powerButtonCallback)(sPowerButtonCallbackArg);
                    nn::applet::clearPowerButtonNotification();
                }
            } else {
                s32 sleepNotification = nn::applet::getSleepNotification();
                if (sleepNotification == 1) {
                    s32 reply = 0;
                    bool v51 = nn::applet::isOrderedToClose();
                    if (!v51) {
                        isCanceled = nn::applet::isCanceled();
                        if (isCanceled) goto L6C;
                        void* sleepQueryCallback = sSleepQueryCallback;
                        if (sleepQueryCallback) reply = ((s32 (*)(s32))sleepQueryCallback)(sSleepQueryCallbackArg);
                        if (!sIsSleepEnabled && nn::applet::isActive()) {
                            reply = 0;
                            goto L6C;
                        }
                    }
                    if (reply != 0) {
                        if (reply == 1) {
                            sleepState = 2;
                            goto L6D;
                        }
                        if (reply != 2) goto LB7;
                        nextSleepState = 1;
                        goto LB6;
                    }
                L6C:;
                    sleepState = 3;
                L6D:;
                    nn::applet::setSleepState((AppletSleepState)sleepState);
                    nn::applet::sendSleepReply(reply);
                    goto LB7;
                }
                if (sleepNotification == 2) {
                    nn::applet::setSleepState(cAppletSleepState_Asleep);
                    if (sSleepAcceptedCallback && !nn::applet::isOrderedToClose() && !nn::applet::isCanceled()) ((void (*)(s32))sSleepAcceptedCallback)(sSleepAcceptedCallbackArg);
                    sSleepAcceptedCallbackLock.enter();
                    nn::applet::SleepAcceptedCallback* firstSleepAcceptedCallback = sFirstSleepAcceptedCallback;
                    while (firstSleepAcceptedCallback) {
                        void* function = firstSleepAcceptedCallback->mFunction;
                        if (function) ((void (*)(s32))function)(firstSleepAcceptedCallback->mArg);
                        firstSleepAcceptedCallback = firstSleepAcceptedCallback->mNext;
                    }
                    sSleepAcceptedCallbackLock.leave();
                    nn::applet::sendSleepNotificationComplete();
                    goto LB7;
                }
                if (sleepNotification != 3) {
                    if (sleepNotification != 4 || !sSleepCanceledCallback || nn::applet::isOrderedToClose() || nn::applet::isCanceled()) goto LB7;
                    ((void (*)(s32))sSleepCanceledCallback)(sSleepCanceledCallbackArg);
                    goto LB7;
                }
                nn::dsp::wakeUpIfPending();
                if (sAwakeCallback && !nn::applet::isOrderedToClose() && !nn::applet::isCanceled()) ((void (*)(s32))sAwakeCallback)(sAwakeCallbackArg);
                nextSleepState = 5;
            LB6:;
                nn::applet::setSleepState((AppletSleepState)nextSleepState);
            LB7:;
                nn::applet::clearSleepNotification();
                isUnhandled = 0;
            }
        }
    } else {
        void* orderToCloseCallback = sOrderToCloseCallback;
        if (orderToCloseCallback) ((void (*)(s32))orderToCloseCallback)(sOrderToCloseCallbackArg);
    }
    return isUnhandled;
}

void nn::applet::setOrderedToJumpHome(bool isOrdered)
{
    sIsOrderedToJumpHome = isOrdered;
}

bool nn::applet::isSleepReplyPending()
{
    AppletSleepState v = nn::applet::getSleepState();
    if (v != cAppletSleepState_AskedForReply) v = (AppletSleepState)0;
    return v;
}

void nn::applet::setCanceled()
{
    sIsAppletCanceled = true;
}

void nn::applet::runNotificationThread()
{
    s32 buffer[2];
    s32 index;
    s32 events[3];
    s32 homeButton;
    void* appletNotificationCallback;
    s32 wakeUpCommand;
    s32 sleepNotification;
    void* appletNotificationCallback2;
    s32 sleepResult;
    s32 v54;
    s32 v9;
    __aeabi_vec_ctor_nocookie_nodtor(events, (void*)&nn::os::initializeHandle, 4, 3);
    field<s32>(events, 0x0) = sAppletEvents[0];
    field<s32>(events, 0x4) = sAppletEvents[1];
    field<s32>(events, 0x8) = sAppletEvents[2];
    while (!sIsNotificationThreadEnding) {
        field<s32>(buffer, 0x0) = -1;
        field<s32>(buffer, 0x4) = -1;
        s32 waitResult = nn::svc::waitSynchronizationN(&index, (s32*)events, 3, 0, field<s32>(buffer, 0x0), field<s32>(buffer, 0x4));
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::throwUnlessStatus(waitResult, 0x105000);
        if (sIsNotificationThreadEnding) break;
        bool hasParameter = sAppletParameterEvent.tryWait();
        if (!hasParameter) {
            s32 clearResult = ::svc<0x19, 0x1>(v9, sAppletEvents[index]);
            if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailure(clearResult);
            s32 event = index;
            if (event != 2) {
                if (event == 1) {
                    void* appletNotificationCallback3 = sAppletNotificationCallback;
                    if (appletNotificationCallback3 && ((s32 (*)(s32))appletNotificationCallback3)(sAppletNotificationCallbackArg) == 0) goto LCC;
                    sAppletParameterEvent.signal();
                    goto LCC;
                }
                if (event != 0) goto LCC;
                nn::applet::openSession();
                s32 result = nn::applet::cmdInquireNotification(nn::applet::getAppletId(), (u8*)buffer);
                nn::applet::closeSession();
                if ((result & (s32)0x80000000) < 0) goto LCC;
                u8 notification = field<u8>(buffer, 0x0);
                switch (notification) {
                case 1: case 2:
                    homeButton = nn::applet::getHomeButtonNotification();
                    if (homeButton == 0) {
                        s32 newHomeButton = field<u8>(buffer, 0x0);
                        if (newHomeButton != 1) newHomeButton = 2;
                        nn::applet::setHomeButtonNotification(newHomeButton);
                    }
                    appletNotificationCallback = sAppletNotificationCallback;
                    if (appletNotificationCallback && ((s32 (*)(s32))appletNotificationCallback)(sAppletNotificationCallbackArg) == 0) goto LCC;
                    wakeUpCommand = field<u8>(buffer, 0x0) == 1 ? 6 : 7;
                    goto L83;
                case 3: case 4: case 5: case 6:
                    sleepNotification = (u8)notification;
                    if (sleepNotification == 3) {
                        sleepNotification = 1;
                    } else if (sleepNotification != 4) {
                        if (sleepNotification == 5) {
                            sleepNotification = 2;
                        } else {
                            if (sleepNotification != 6) goto L97;
                            sleepNotification = 3;
                        }
                    }
                    nn::applet::setSleepNotification(sleepNotification);
                L97:;
                    appletNotificationCallback2 = sAppletNotificationCallback;
                    if (!appletNotificationCallback2) goto LCC;
                    break;
                case 7:
                    nn::applet::setShutdownNotification();
                    nn::applet::setShutdownStarted(true);
                    nn::applet::setOrderedToClose(true);
                    appletNotificationCallback2 = sAppletNotificationCallback;
                    if (!appletNotificationCallback2) goto LCC;
                    break;
                case 8:
                    nn::applet::setPowerButtonNotification();
                    nn::applet::setPowerButtonClicked(true);
                    appletNotificationCallback2 = sAppletNotificationCallback;
                    if (!appletNotificationCallback2) goto LCC;
                    break;
                case 9:
                    nn::applet::setPowerButtonClicked(false);
                    goto LCC;
                case 10:
                    nn::applet::openSession();
                    sleepResult = nn::applet::cmdSleepSystem(0, 64);
                    if ((s32)((u32)sleepResult >> 0x1F) != 0) nn::err::throwUnlessStatus(sleepResult, 0x105288);
                    nn::applet::closeSession();
                    goto LCC;
                case 11:
                    nn::applet::setOrderedToClose(true);
                    goto LCC;
                case 0: default:
                    nndbgPanic();
                    goto LCC;
                }
                ((void (*)(s32))appletNotificationCallback2)(sAppletNotificationCallbackArg);
                goto LCC;
            }
            wakeUpCommand = 0xC;
        L83:;
            nn::applet::setWakeUpCommand(wakeUpCommand);
            sAppletParameterEvent.signal();
        } else {
            nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
            s32 signalResult = ::svc<0x18, 0x1>(v54, sAppletEvents[index]);
            if ((s32)((u32)signalResult >> 0x1F) != 0) nn::err::handleFailure(signalResult);
        }
    LCC:;
    }
}

void nn::applet::setInactive()
{
    sIsAppletActive = false;
}

void nn::applet::assignGpuRight(bool isAssigned)
{
    s32 result;
    s32 caller;
    if (!isAssigned) {
        if (!sIsGpuRightAssigned) return;
        sIsGpuRightAssigned = false;
        result = nn::gxlow::releaseRight();
        if (result == (s32)(s32)0xD8A02A05 || result == (s32)(s32)0xD9001BF7) return;
        caller = 0x10535C;
        if ((s32)((u32)result >> 0x1F) == 0) return;
    } else {
        sIsGpuRightAssigned = true;
        result = nn::gxlow::acquireRight();
        caller = 0x105320;
        if ((s32)((u32)result >> 0x1F) == 0) return;
    }
    nn::err::throwUnlessStatus(result, caller);
    return;
}

void nn::applet::lockTransition(s32 transition, bool a1)
{
    s32 arg[3];
    field<s32>(arg, 0x0) = transition;
    field<u8>(arg, 0x4) = a1;
    nn::applet::callUtility(5, arg, 8, NULL, 0, NULL);
}

// Waits, after another applet was started, until this one is woken up again, and says by what.
AppletWakeUpState nn::applet::waitForStarting(s32* outSender, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 args[3];
    s32 readSizeBuffer;
    s32 senderBuffer;
    AppletCommand commandBuffer[8];
    s32 wakeUpState;
    s32 result;
    s32 transition;
    AppletPosition position;
    s64 q1;
    s32 command = 0;
    commandBuffer[5] = (AppletCommand)command;
    s32 state = nn::applet::getState();
    nn::applet::setState(0);
    if (state == 0x63) {
        if (outSender) *outSender = command;
        if (outReadSize) *outReadSize = command;
        if (outHandle) *outHandle = sNoHandle;
        wakeUpState = 0;
    } else {
        nn::applet::notifyToWait();
        nn::applet::setInactive();
        if (state == 0x62) {
            nn::applet::setState(0);
        } else {
            nn::applet::sleepIfShellClosed();
        }
        for (;;) {
            args[1] = (s32)buffer;
            args[0] = 0;
            args[2] = bufferSize;
            s32 isAccepted = 1;
            s32 filterResult = isAccepted;
            s32 readSizeBuffer2 = (s32)(s32)0xFBC00000;
            result = nn::applet::receiveParameter(&senderBuffer, (AppletCommand*)commandBuffer, (void*)args[1], args[2], &readSizeBuffer, (s32*)args, timeoutLow, timeoutHigh);
            if (readSizeBuffer2 != result << 0x16) {
                if ((result & (s32)0x80000000) >= 0) {
                    void* receiveFilterCallback = sReceiveFilterCallback;
                    if (receiveFilterCallback) {
                        q1 = ((s64 (*)(s32, s32, s32, s32, s32, s32, s32, s32))receiveFilterCallback)(sReceiveFilterCallbackArg, senderBuffer, commandBuffer[0], args[1], args[2], readSizeBuffer, args[0], timeoutHigh);
                        s32 v15 = (s32)q1;
                        readSizeBuffer2 = (s32)(q1 >> 32);
                        filterResult = v15;
                    }
                }
                s32 sender = senderBuffer;
                if (outReadSize) readSizeBuffer2 = readSizeBuffer;
                command = commandBuffer[0];
                commandBuffer[5] = (AppletCommand)sender;
                if (outReadSize) *outReadSize = readSizeBuffer2;
                isAccepted = filterResult;
                if (outHandle) *outHandle = args[0];
            }
            if ((s8)isAccepted != 0) {
                if (outSender) *outSender = commandBuffer[5];
                if ((result & (s32)0x80000000) < 0) break;
                if (command == 1 || command == 0xB || command == 0xA || command == 0xC || command == 0xD || command == 0xF || command == 0xE || command == 0x11 || command == 64 || command == 0x41) {
                    nn::applet::setActive();
                    break;
                }
            }
        }
        if ((s32)(s32)0xFBC00000 != result << 0x16) {
            if (nn::applet::getPosition() == cAppletPosition_Application && state != 3 && command != 0xC && command != 1) {
                nn::applet::assignGpuRight(true);
                s32 restoreResult = nn::applet::restoreVramSysArea();
                if ((s32)((u32)restoreResult >> 0x1F) != 0) nn::err::throwUnlessStatus(restoreResult, 0x1055B0);
            }
            s32 v24 = command;
            if (v24 == 0xE) {
                command = 6;
            } else {
                if (v24 >= 0xE) {
                    if (command == 0xF) {
                        command = 7;
                        nn::applet::setHomeButtonState(1);
                        nn::applet::setOrderedToJumpHome(true);
                        goto L96;
                    }
                    if (command == 0x11) {
                        command = 9;
                        goto LBD;
                    }
                    if (command == 64 || command == 0x41) goto L96;
                } else {
                    s32 v27 = command;
                    if (v27 == 0xB) {
                        command = 3;
                        goto L96;
                    }
                    if (v27 >= 0xB) {
                        if (command == 0xC) {
                            command = 4;
                            nn::dsp::callCancelCallbacks();
                            nn::applet::setCanceled();
                            goto LBD;
                        }
                        if (command == 0xD) {
                            command = 5;
                            nn::dsp::callCancelCallbacks();
                            goto LBD;
                        }
                    } else {
                        if (command == 1) goto L96;
                        if (command == 0xA) {
                            command = 2;
                            goto L96;
                        }
                    }
                }
                command = 1;
            }
        L96:;
            nn::applet::setDspAwake(true);
            if (state == 0xE || state == 5) nn::applet::restoreCameras(true);
            if (command != 1 && command != 2 && command != 3 && command != 4 && command != 5 && command != 6 && command != 9 && command != 64 && command != 0x41) goto LCF;
        LBD:;
            transition = 0;
            position = nn::applet::getPosition();
            if (position == cAppletPosition_Application) {
                transition = 16;
            } else if (position == cAppletPosition_LibraryApplet) {
                transition = 32;
            } else if (position == cAppletPosition_SystemApplet) {
                transition = 64;
            } else if (position == cAppletPosition_SystemLibraryApplet) {
                transition = 128;
            }
            nn::applet::unlockTransition(transition);
            nn::applet::sleepIfShellClosed();
        LCF:;
            if (command == 7) nn::applet::lockTransition(1, true);
            if (state == 0xE || state == 4 || state == 5 || state == 0x12) {
                if (command != 4 && command != 5) nn::applet::assignGpuRight(true);
                if (nn::applet::getPosition() == cAppletPosition_Application && command != 7) {
                    nn::applet::setHomeButtonState(0);
                    nn::applet::unlockTransition(1);
                    nn::applet::sleepIfShellClosed();
                }
            }
            return (AppletWakeUpState)command;
        }
        wakeUpState = -1;
    }
    return (AppletWakeUpState)wakeUpState;
}

s32 nn::applet::unlockTransition(s32 transition)
{
    s32 arg[1];
    field<s32>(arg, 0x0) = transition;
    return nn::applet::callUtility(7, arg, 4, NULL, 0, NULL);
}

s32 nn::applet::restoreVramSysArea()
{
    if (!sIsVramSysAreaSaved) return 0;
    sIsVramSysAreaSaved = false;
    return nn::gxlow::restoreVramSysArea();
}

void nn::applet::setNotificationCallback(void* callback, s32 arg)
{
    sAppletNotificationCallback = callback;
    sAppletNotificationCallbackArg = arg;
}

void nn::applet::clearHomeButtonState()
{
    nn::applet::setHomeButtonState(0);
    nn::applet::unlockTransition(1);
    nn::applet::sleepIfShellClosed();
}

void nn::applet::sleepIfShellClosed()
{
    nn::applet::callUtility(4, NULL, 0, NULL, 0, NULL);
}

void nn::applet::setPowerButtonClicked(bool isClicked)
{
    sIsPowerButtonClicked = isClicked;
}

bool nn::applet::isOrderedToClose()
{
    return sIsOrderedToClose;
}

void nn::applet::setOrderedToClose(bool isOrdered)
{
    sIsOrderedToClose = isOrdered;
}

void nn::applet::sendSleepReply(u8 reply)
{
    nn::applet::openSession();
    s32 result = nn::applet::cmdReplySleepQuery(nn::applet::getAppletId(), reply);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x10589C);
    nn::applet::closeSession();
}

s32 nn::applet::cmdIsRegistered(s32 id, u8* outIsRegistered)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x90040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outIsRegistered = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::receiveParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, s32 timeoutLow, s32 timeoutHigh)
{
    s32 handleBuffer;
    s32 senderBuffer[1];
    s32 commandBuffer[1];
    s32 emptyBuffer[1];
    s32 readSizeBuffer[2];
    s32 v20;
    s32 v21;
    s32 lastResult;
    s32 tickHigh;
    s32 startTickHigh;
    s32 v3;
    s32 v4;
    s32 result;
    void* p8;
    s32 v13;
    s32* p9;
    s32 infiniteTimeoutLow = sInfiniteTimeoutLow;
    s32 infiniteTimeoutHigh = sInfiniteTimeoutHigh;
    s32 v = timeoutLow ^ infiniteTimeoutLow | timeoutHigh ^ infiniteTimeoutHigh;
    if (v == 0) return nn::applet::tryReceiveParameter(outSender, outCommand, buffer, bufferSize, outReadSize, outHandle, false);
    s32* p = (s32*)(sZeroTimeoutHigh ^ timeoutHigh);
    s32 v2 = sZeroTimeoutLow ^ timeoutLow | (s32)p;
    if (v2 == 0 || (timeoutLow ^ infiniteTimeoutLow | timeoutHigh ^ infiniteTimeoutHigh) == 0) {
        v3 = 0;
        v4 = 0;
    } else {
        s32 startTickLow = ::svc<0x28, 0x0>(startTickHigh);
        v3 = startTickLow;
        v4 = startTickHigh;
    }
    for (;;) {
        s32 size = bufferSize;
        bool hasParameter = nn::applet::tryWaitForParameterEvent();
        if (!hasParameter) {
            result = (s32)(s32)0xC8A0CFEF;
        } else {
            s32 wakeUpCommand = nn::applet::getWakeUpCommand();
            if (wakeUpCommand == 0) {
                s32* p2 = outSender;
                s32* p3 = p2;
                if (!p3) p2 = (s32*)senderBuffer;
                s32* p4 = p2;
                AppletCommand* p5 = outCommand;
                s32 v12 = (((u32)wakeUpCommand >= 0) != 0);
                AppletCommand* p6 = p5;
                if (!p6) p5 = (AppletCommand*)commandBuffer;
                AppletCommand* p7 = p5;
                if (!buffer) {
                    size = 0;
                    p8 = emptyBuffer;
                    v13 = ((v12 != 0) != 0);
                    p9 = outReadSize;
                    if (!p9) goto L54;
                } else {
                    s32 v14 = size;
                    if (v14 == 0) {
                        p8 = emptyBuffer;
                        v13 = ((u32)v14 >= 0);
                        p9 = outReadSize;
                        if (!p9) goto L54;
                    } else {
                        p8 = buffer;
                        v13 = ((u32)v14 >= 0);
                        p9 = outReadSize;
                        if (!p9) goto L54;
                    }
                }
                p = outReadSize;
            L54:;
                if (!p9) p = (s32*)readSizeBuffer;
                handleBuffer = 0;
                nn::applet::openSession();
                result = nn::applet::cmdReceiveParameter(p4, nn::applet::getAppletId(), (s32*)p7, p8, size, p, !outHandle ? &handleBuffer : outHandle);
                nn::applet::closeSession();
                s32 handleBuffer2 = handleBuffer;
                if (handleBuffer2 != 0) v20 = ::svc<0x23, 0x1>(v21, handleBuffer2);
            } else {
                *outCommand = (AppletCommand)nn::applet::getWakeUpCommand();
                nn::applet::setWakeUpCommand(0);
                nn::applet::clearParameterEvent();
                if (outSender) *outSender = 0;
                if (outReadSize) *outReadSize = 0;
                result = 0;
                if (outHandle) *outHandle = sNoHandle;
            }
            nn::applet::clearParameterEvent();
        }
        lastResult = result;
        if ((result & (s32)0x80000000) >= 0) break;
        s32 v28 = result;
        if (v28 == (s32)(s32)0xC8A0CFEF) {
            s32 v29 = timeoutHigh ^ sZeroTimeoutHigh | timeoutLow ^ sZeroTimeoutLow;
            if (v29 == 0) break;
            if ((timeoutHigh ^ sInfiniteTimeoutHigh | timeoutLow ^ sInfiniteTimeoutLow) != 0) {
                s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
                s32 v32 = tickHigh - v4 - (((u32)tickLow >= (u32)v3) ^ 1);
                s32 v33 = (s32)(((s64)((u64)(u32)(tickLow - v3) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
                s32 v34 = (s32)((s64)((u64)(u32)v32 * (u32)(s32)(s32)0xBAD34AEE));
                p = NULL;
                s32 v35 = v32 * (s32)p + ((v32 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v32 * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
                s32 v36 = (s32)(join(v34, v35) + (s64)((u64)(u32)3 * (u32)(tickLow - v3)));
                s32 v37 = (s32)((join(v34, v35) + (s64)((u64)(u32)3 * (u32)(tickLow - v3))) >> 32) + ((s32)((s64)((u64)(u32)v32 * (u32)3)) + ((u32)(v33) < (u32)0)) + ((u32)(v36 + v33) < (u32)v33);
                if (timeoutHigh - v37 - (((u32)timeoutLow >= (u32)(v36 + v33)) ^ 1) < 0) break;
            }
        }
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    return lastResult;
}

void nn::applet::setActive()
{
    sIsAppletActive = true;
}

s32 nn::gxlow::acquireRight()
{
    const char* p;
    if (!nn::gxlow::isInitialized()) {
        p = "ff&?";
    } else {
        s32 v = data_006B47A8;
        s32 v2 = nn::gxlow::cmdAcquireRight(nn::gxlow::getSession(), v, false);
        if ((s32)((u32)v2 >> 0x1F) == 0 && nn::gxlow::isVramShared()) nn::gxlow::getInterruptMgr()->mQueue.setVBlankSkipped(false);
        p = (const char*)v2;
    }
    return (s32)p;
}

s32 nn::gxlow::releaseRight()
{
    const char* p;
    if (!nn::gxlow::isInitialized()) {
        p = "ff&?";
    } else {
        s32 v = nn::gxlow::cmdReleaseRight(nn::gxlow::getSession());
        if ((s32)((u32)v >> 0x1F) == 0 && nn::gxlow::isVramShared()) nn::gxlow::getInterruptMgr()->mQueue.setVBlankSkipped(true);
        p = (const char*)v;
    }
    return (s32)p;
}

s32 nn::gxlow::restoreVramSysArea()
{
    if (!nn::gxlow::isInitialized()) return (s32)"ff&?";
    return nn::gxlow::cmdRestoreVramSysArea(nn::gxlow::getSession());
}

s32 nn::applet::callUtility(s32 id, void* in, s32 inSize, void* out, s32 outSize, s32* outResult)
{
    s32 emptyIn;
    s32 emptyOut;
    s32 utilityResult[2];
    s32 v4;
    s32 outBufferSize;
    void* outBuffer;
    s32 inBufferSize;
    void* inBuffer;
    s32 v = inSize;
    emptyIn = 0;
    emptyOut = 0;
    nn::applet::openSession();
    if (!out) {
        v4 = (s32)utilityResult;
        outBufferSize = 1;
    } else {
        v4 = (s32)utilityResult;
        outBufferSize = outSize != 0 ? outSize : 1;
        if (outSize != 0) {
            outBuffer = out;
            goto L16;
        }
    }
    outBuffer = &emptyOut;
L16:;
    if (!in) {
        inBufferSize = 1;
    } else {
        s32 v7 = v;
        if (v7 == 0) v = 1;
        inBufferSize = v;
        if (v7 != 0) {
            inBuffer = in;
            goto L1F;
        }
    }
    inBuffer = &emptyIn;
L1F:;
    s32 result = nn::applet::cmdAppletUtility(id, (s32)inBuffer, inBufferSize, (s32)outBuffer, outBufferSize, v4);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x108D6C);
    if (!out || outSize == 0) field<s32>(utilityResult, 0x0) = 0;
    if (outResult) *outResult = field<s32>(utilityResult, 0x0);
    nn::applet::closeSession();
    return result;
}

void nn::applet::notifyToWait()
{
    nn::applet::openSession();
    s32 result = nn::applet::cmdNotifyToWait(nn::applet::getAppletId());
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x108F40);
    nn::applet::closeSession();
}

void nn::applet::closeSession()
{
    s32 v6;
    s32 v;
    s32 v2;
    s32 aptSession = sAptSession;
    if (aptSession == 0) {
        v = (s32)(s32)0xE0A0CFF8;
    } else {
        v = ::svc<0x23, 0x1>(v2, aptSession);
        sAptSession = data_006B4764;
    }
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwUnlessStatus(v, 0x108F7C);
    s32 appletLock = sAppletLock;
    if (appletLock != 0) {
        s32 v5 = ::svc<0x14, 0x1>(v6, appletLock);
        if ((s32)((u32)v5 >> 0x1F) != 0) nn::err::handleFailure(v5);
    }
}

s32 nn::applet::cmdNotifyToWait(s32 id)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x430040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdReplySleepQuery(s32 id, u8 reply)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x3E0080;
    field<s32>(tls(), 0x84) = id;
    field<u8>(tls(), 0x88) = reply;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void nn::applet::restoreCameras(bool isRestored)
{
    if (!isRestored) {
        nn::applet::stopCameras();
        return;
    }
    nn::applet::restartCameras();
}

void nn::applet::stopCameras()
{
    s32 cameras[2];
    if (sIsCameraUsed && (nn::camera::cmdGetActivatedCamera((u8*)cameras) & (s32)0x80000000) >= 0 && (nn::camera::cmdGetSleepCamera((u8*)((s32)cameras + 4)) & (s32)0x80000000) >= 0) {
        (u8&)sActiveCameras = field<u8>(cameras, 0x0) | field<u8>(cameras, 0x4);
        if (nn::camera::cmdActivate(0) == (s32)(s32)0xC9405001) nn::camera::cmdSetSleepCamera(0);
    }
}

void nn::applet::restartCameras()
{
    if (!sIsCameraUsed || nn::camera::cmdActivate((u8&)sActiveCameras) != (s32)(s32)0xC9405001) return;
    nn::camera::cmdSetSleepCamera((u8&)sActiveCameras);
}

s32 nn::camera::cmdGetSleepCamera(u8* outCameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x3C0000;
    s32 v = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outCameras = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::camera::cmdGetActivatedCamera(u8* outCameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x3B0000;
    s32 v = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outCameras = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::svc::createMemoryBlock(S_00115EDC* outHandle, s32 address, s32 size, s32 permission, s32 otherPermission)
{
    s32 v2;
    s32 v = ::svc<0x1e, 0xf>(v2, otherPermission, address, size, permission);
    outHandle->unk0 = v2;
    return v;
}

s64 nn::svc::getSystemTick()
{
    s32 high;
    s32 low = ::svc<0x28, 0x0>(high);
    return join(low, high);
}

// The icon that says that HOME can't be used now.
void LayoutMgr::showHomeButtonIcon()
{
    HomeButtonIcon* homeButtonIcon = mHomeButtonIcon;
    if (homeButtonIcon) {
        s32 v = (u8)homeButtonIcon->mState != 0 || (u8)homeButtonIcon->mNextState != 0 ? 0 : 1;
        if ((v ^ 1) == 0) homeButtonIcon->mNextState = 1;
    }
}

void FaderMgr::startFrame()
{
    for (s32 i = 0; (u32)i < 0xF; i++) {
        if (mFaders[i]->mFadeState != 0) {
            sead::FaderTaskBase* faders = mFaders[i];
            vcall<void>(faders, 0x70);
        }
    }
}

void closeGame()
{
    sSaveMgr->unmount();
    nngxFinalize();
    nn::ptm::finalize();
    nn::cfg::finalize(nn::hid::finalize());
    nn::applet::prepareToCloseApplication(false);
    nn::applet::closeApplication(0, 0, sNoHandle);
}

void TaskRender::startFrame()
{
    OffscreenMgr* offscreenMgr = sOffscreenMgr;
    if (offscreenMgr) offscreenMgr->clear();
    LightMgr* lightMgr = sLightMgr;
    if (lightMgr && !mIsCovered) lightMgr->swapBuffers();
    FaderMgr* faderMgr = mFaderMgr;
    if (faderMgr) faderMgr->startFrame();
    LayoutMgr* layoutMgr = sLayoutMgr;
    if (!layoutMgr) return;
    layoutMgr->startFrame();
}

// The lights are written to one buffer while the graphics chip reads the other.
void LightMgr::swapBuffers()
{
    LightCommands* lightCommands = mEnvironment.mLightCommands;
    s32 bufferIndex = lightCommands->mBufferIndex + 1;
    lightCommands->mBufferIndex = bufferIndex;
    if ((u32)bufferIndex >= 2) lightCommands->mBufferIndex = 0;
    lightCommands->mBuffers[lightCommands->mBufferIndex].mIsRecorded = false;
    lightCommands->mBuffers[lightCommands->mBufferIndex].mCommandSize = 0;
    lightCommands->mBuffers[lightCommands->mBufferIndex].unk14 = 0;
}

s32 PadMgr::showKeyboard(u8* outWakeUpState)
{
    mIsKeyboardShown = true;
    nn::swkbd::start(outWakeUpState, &mKeyboardConfig, mKeyboardBuffer, mKeyboardBufferSize, mKeyboardInitialText, 0, 0, 0, 0);
    mIsKeyboardShown = false;
    mIsKeyboardRequested = false;
    mIsKeyboardDone = true;
    return mKeyboardConfig.mResult;
}

void BackgroundThreadMgr::signalFrame()
{
    mCriticalSection.lock();
    for (;;) {
        sead::ListNode* listNode = mWaitingThreads.popFront();
        if (!listNode) break;
        s32 waitingOffset = mWaitingOffset;
        if ((u32)(s32)listNode == (u32)waitingOffset) break;
        ((nn::os::LightEvent*)((u8*)listNode + -waitingOffset + 0xA0))->signal();
    }
    mCriticalSection.unlock();
}

bool Bgm::pauseForHomeMenu()
{
    s32 v;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3) {
        v = 0;
    } else {
        mHandle.pause(0);
        mIsPausedForSync = true;
        mSyncWaitFrames = 0;
        v = 1;
    }
    return v;
}

void SoundMgr::resumeAfterHomeMenu()
{
    mBgmMgr->resumeAfterHomeMenu();
}

bool BgmMgr::pauseForHomeMenu()
{
    s32 v = 0;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 v2 = (s32)((u8*)this + -offset + 0x14);
        while ((u32)(s32)bgm != (u32)v2) {
            v |= bgm->pauseForHomeMenu();
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
    return v;
}

void OffscreenMgr::clear()
{
    sead::ListNode* next = mRenderers.mStartEnd.mNext;
    while ((s32)next != (s32)&mRenderers) {
        s32 v = field<s32>(next, 0x8);
        vcall<void>(v, 0x10, 1);
        next = next->mNext;
    }
}

void SndObjPool::extendHolds(s32 frames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = (s32)((u8*)this + -mUsed.mOffset + 0x24);
        while ((u32)(s32)sndObj != (u32)v) {
            sndObj->extendHold(frames);
            sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
        }
    }
}

void SleepMgr::update()
{
    SleepState state = mState;
    if (state != cSleepState_None) {
        if (state == cSleepState_Requested) {
            if (nn::applet::isSleepReplyPending()) {
                if (!mIsAnyThreadBusy && !mIsScenePreparing) {
                    SaveThread* saveThread = sSceneMgr->mSaveThread;
                    if (!saveThread || saveThread->mRequest == cSaveRequest_None) {
                        s32 waitFrames = mWaitFrames;
                        if (waitFrames > 0) {
                            mWaitFrames = waitFrames - 1;
                            return;
                        }
                        if (!mIsAwake && mIsEnabled) {
                            nn::applet::replySleepQuery(1);
                            mAwakeEvent.wait();
                            mState = cSleepState_Asleep;
                            return;
                        }
                        nngxStartLcdDisplay();
                        mState = cSleepState_None;
                        if (!nn::applet::isSleepReplyPending()) return;
                        nn::applet::replySleepQuery(0);
                        return;
                    }
                }
                mWaitFrames = 0xF;
                return;
            }
        } else if (state != cSleepState_Asleep) {
            if (state != cSleepState_Awake) return;
            nngxStartLcdDisplay();
            mState = cSleepState_None;
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if (!sShadowLinkMgr2) return;
            sShadowLinkMgr2->startReceiveTimer();
            return;
        }
        mState = cSleepState_Awake;
    }
}

void AppFramework::procFrame()
{
    sGraphics->lockDrawContext();
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    procCalc();
    procDraw();
    swapDisplayBuffers();
    sGraphics->unlockDrawContext();
    if (unk158 != 0) unk158 = 0;
    waitForVSync();
    sGraphics->lockDrawContext();
    if (unk158 == 0) unk158 = 1;
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    s32 memorySize = nn::os::getDeviceMemorySize();
    flushDataCache(nn::os::getDeviceMemoryAddress(), memorySize);
    nngxRunCmdlist();
    s32 nextCmdlist = 1 - mCmdlistIndex;
    mCmdlistIndex = nextCmdlist;
    nngxBindCmdlist(mCmdlists[nextCmdlist]);
    s32 nextDisplayBuffer = mDisplayBufferIndex + 1;
    s32 v28 = (s32)(((s64)0x55555556 * nextDisplayBuffer) >> 32);
    s32 v29 = v28 - (v28 >> 0x1F);
    mDisplayBufferIndex = nextDisplayBuffer + (v29 - (v29 << 2));
    sGraphics->unlockDrawContext();
    if (mDisplayState == 1 && mFrameNum == 2) {
        nngxStartLcdDisplay();
        mDisplayState = 2;
    }
    s32 frameNum = mFrameNum;
    if (frameNum <= 2) mFrameNum = frameNum + 1;
}

void AppFramework::swapDisplayBuffers()
{
    s32 args[5];
    s32 displays;
    if (mFrameNum <= 0) return;
    nngxBindCmdlist(mCmdlists[mCmdlistIndex * -1 + 1]);
    nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, (s32*)args);
    if (args[0] != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    s32 shownDisplayBuffer = mDisplayBufferIndex + 2;
    s32 v12 = (s32)(((s64)0x55555556 * shownDisplayBuffer) >> 32);
    s32 v13 = v12 - (v12 >> 0x1F);
    nngxActiveDisplay(cGxDisplay_Upper);
    s32 v16 = (s32)((u8*)this + -v13 * 12 + shownDisplayBuffer * 4);
    nngxBindDisplaybuffer(field<s32>(v16, 0x130));
    nngxActiveDisplay(cGxDisplay_UpperRight);
    nngxBindDisplaybuffer(field<s32>(v16, 0x15C));
    if (mWasBottomSkipped) {
        displays = 0x400;
    } else {
        nngxActiveDisplay(cGxDisplay_Lower);
        nngxBindDisplaybuffer(field<s32>(v16, 0x13C));
        displays = 0x402;
    }
    nngxSwapBuffers((GxDisplay)displays);
    processHomeButton();
    showKeyboard();
    sSleepMgr->update();
    if (nn::applet::isPowerButtonClicked()) {
        nn::applet::disableSleep(true);
        nn::applet::processPowerButton();
        s32 wakeUpTimeoutLow = sWakeUpTimeoutLow;
        s32 wakeUpTimeoutHigh = sWakeUpTimeoutHigh;
        args[0] = 0;
        args[2] = wakeUpTimeoutLow;
        args[3] = wakeUpTimeoutHigh;
        nn::applet::waitForStarting(NULL, NULL, 0, NULL, (s32*)args[0], args[1], args[2], args[3]);
        if (nn::applet::isOrderedToClose() || nn::applet::isCanceled()) closeGame();
        nn::applet::enableSleep(true);
    }
    TaskRender* taskRender = sTaskRender;
    if (taskRender) taskRender->startFrame();
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
}

// If the game has asked for it. Afterwards the bottom frame buffer is bound anew.
void AppFramework::showKeyboard()
{
    s32 wakeUpState[1];
    s32 cmdlist;
    if (sPadMgr->mIsKeyboardRequested && sSleepMgr->mState == cSleepState_None) {
        nn::applet::disableSleep(true);
        finishDrawing();
        field<u8>(wakeUpState, 0x0) = 0;
        sPadMgr->showKeyboard((u8*)wakeUpState);
        if (!nn::applet::isOrderedToClose() && !nn::applet::isCanceled()) {
            s8 state = field<s8>(wakeUpState, 0x0);
            if (state != 6 && state != 4) {
                sGraphics->lockDrawContext();
                nngxGetCmdlistParameteri(cCmdlistParameter_Binding, &cmdlist);
                nngxBindCmdlist(mResumeCmdlist);
                nngxClearCmdlist();
                sCurrentRenderBuffer.mColorAddress = 0;
                getMethodFrameBuffer(3)->bind();
                nngxFlush3DCommand();
                s32 memorySize = nn::os::getDeviceMemorySize();
                flushDataCache(nn::os::getDeviceMemoryAddress(), memorySize);
                nngxRunCmdlist();
                sGraphics->unlockDrawContext();
                nngxWaitCmdlistDone();
                nngxBindCmdlist(cmdlist);
                nngxClearCmdlist();
                goto L3F;
            }
        }
        closeGame();
    L3F:;
        nn::applet::enableSleep(true);
    }
}

// With skipping allowed, the bottom screen is only drawn in every other frame while the game keeps up.
void AppFramework::waitForVSync()
{
    mWasBottomSkipped = mIsBottomSkipped;
    mIsOnTime = true;
    s32 vSyncCount = nngxCheckVSync(0x402);
    s32 lastVSyncCount = mLastVSyncCount;
    s32 passedVSyncs = lastVSyncCount <= vSyncCount ? vSyncCount - lastVSyncCount : 0x7FFFFFFE - lastVSyncCount + vSyncCount;
    while ((u32)mVSyncsPerFrame > (u32)passedVSyncs) {
        sead::Graphics* graphics = sGraphics;
        graphics->waitForVBlankImpl();
        mIsOnTime = false;
        passedVSyncs++;
    }
    if (!mIsOnTime || !mCanSkipBottom) {
        mIsBottomSkipped = false;
    } else {
        mIsBottomSkipped = !mIsBottomSkipped ? 1 : 0;
    }
    mLastVSyncCount = nngxCheckVSync(0x402);
}

void AppFramework::vf44()
{

}

void AppFramework::processHomeButton()
{
    s32 args[4];
    s32 isIconShown;
    s32 isSaving;
    if (nn::applet::isExpectedToProcessHomeButton()) {
        LayoutMgr* layoutMgr = sLayoutMgr;
        if (layoutMgr && layoutMgr->isHomeButtonIconShown()) {
            isIconShown = 1;
        } else {
            isIconShown = 0;
        }
        SleepState state = sSleepMgr->mState;
        if (state != cSleepState_None) state = cSleepState_Requested;
        SaveMgr* saveMgr = (SaveMgr*)sSceneMgr->mSaveThread->mRequest;
        s32 v3 = 0;
        if ((u32)(s32)saveMgr == (u32)v3) {
            SaveMgr* saveMgr2 = sSaveMgr;
            saveMgr = saveMgr2;
            v3 = 0;
            if ((u32)(s32)saveMgr != (u32)v3) {
                saveMgr = (SaveMgr*)saveMgr2->mState;
                v3 = 1;
                if ((u32)(s32)saveMgr != (u32)v3) goto L22;
            }
            isSaving = 0;
            goto L25;
        }
    L22:;
        isSaving = 1;
    L25:;
        if ((state | isSaving | isIconShown) == 0) {
            nn::applet::disableSleep(true);
            finishDrawing();
            nn::applet::processHomeButton();
            mIsInHomeMenu = true;
            SoundMgr* soundMgr = sSoundMgr;
            if (soundMgr) soundMgr->pauseForHomeMenu();
            s32 wakeUpTimeoutLow = sWakeUpTimeoutLow;
            s32 wakeUpTimeoutHigh = sWakeUpTimeoutHigh;
            args[0] = 0;
            args[2] = wakeUpTimeoutLow;
            args[3] = wakeUpTimeoutHigh;
            nn::applet::waitForStarting(NULL, NULL, 0, NULL, (s32*)args[0], args[1], args[2], args[3]);
            if (!nn::applet::isOrderedToClose() && !nn::applet::isCanceled()) {
                sGraphics->lockDrawContext();
                nngxGetCmdlistParameteri(cCmdlistParameter_Binding, (s32*)args);
                nngxBindCmdlist(mResumeCmdlist);
                nngxClearCmdlist();
                sCurrentRenderBuffer.mColorAddress = 0;
                getMethodFrameBuffer(3)->bind();
                nngxFlush3DCommand();
                s32 memorySize = nn::os::getDeviceMemorySize();
                flushDataCache(nn::os::getDeviceMemoryAddress(), memorySize);
                nngxRunCmdlist();
                sGraphics->unlockDrawContext();
                nngxWaitCmdlistDone();
                nngxBindCmdlist(args[0]);
                nngxClearCmdlist();
            } else {
                closeGame();
            }
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if (sShadowLinkMgr2) sShadowLinkMgr2->startReceiveTimer();
            SoundMgr* soundMgr2 = sSoundMgr;
            if (soundMgr2) soundMgr2->resumeAfterHomeMenu();
            nn::applet::enableSleep(true);
            mIsInHomeMenu = false;
        } else {
            nn::applet::clearHomeButtonState();
            LayoutMgr* layoutMgr2 = sLayoutMgr;
            if (layoutMgr2 && isIconShown == 0) layoutMgr2->showHomeButtonIcon();
        }
    }
}

// Called when the command list of a frame is done.
void AppFramework::onCmdlistDone(s32 a0)
{
    sead::GameFrameworkCtrTriple::onCmdlistDone(a0);
    CmdlistDoneCallback* cmdlistDoneCallback = mCmdlistDoneCallback;
    if (!cmdlistDoneCallback) return;
    vcall<void>(cmdlistDoneCallback, 0x0, a0);
}

// Another applet is about to draw: shows the frame that is ready and waits until nothing runs.
void AppFramework::finishDrawing()
{
    s32 isRunning;
    s32 displays;
    waitForVSync();
    sGraphics->lockDrawContext();
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    s32 memorySize = nn::os::getDeviceMemorySize();
    flushDataCache(nn::os::getDeviceMemoryAddress(), memorySize);
    nngxRunCmdlist();
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &isRunning);
    if (isRunning != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    s32 displayBufferIndex = mDisplayBufferIndex;
    nngxActiveDisplay(cGxDisplay_Upper);
    s32 v24 = (s32)((u8*)this + displayBufferIndex * 4);
    nngxBindDisplaybuffer(field<s32>(v24, 0x130));
    nngxActiveDisplay(cGxDisplay_UpperRight);
    nngxBindDisplaybuffer(field<s32>(v24, 0x15C));
    if (mWasBottomSkipped) {
        displays = 0x400;
    } else {
        nngxActiveDisplay(cGxDisplay_Lower);
        nngxBindDisplaybuffer(field<s32>(v24, 0x13C));
        displays = 0x402;
    }
    nngxSwapBuffers((GxDisplay)displays);
    sGraphics->unlockDrawContext();
    waitForVSync();
}

// The sizes are those of the top and the bottom screen for what is drawn.
void AppFramework::initializeGraphics(sead::Heap* heap, const sead::Vector2f& topSize, const sead::Vector2f& bottomSize)
{
    sead::Vector2f vector2;
    sead::Vector2f vector;
    f32 y;
    f32 x;
    sead::DefaultGfxMemoryMgrCtr* gfxMemoryMgr = mGfxMemoryMgr;
    if (!gfxMemoryMgr) {
        sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(mGfxMemoryMgrHeapSize, sead::SafeString("sead::DefaultGfxMemoryMgrCtr"), heap, 1, false);
        sead::DefaultGfxMemoryMgrCtr* memoryMgr = new (expHeap, 4) sead::DefaultGfxMemoryMgrCtr(expHeap);
        field<u8>(memoryMgr, 0x4) = 1;
        setGraphicsMemoryMgr(memoryMgr);
        field<u8>(memoryMgr, 0x4) = 0;
    } else {
        gfxMemoryMgr->mIsInitializing = true;
        setGraphicsMemoryMgr(mGfxMemoryMgr);
        mGfxMemoryMgr->mIsInitializing = false;
    }
    s32 i = 0;
    mResumeCmdlist = createCmdlist(128, 8);
    do {
        s32 v9 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v9, 0x128) = createCmdlist(mCmdlistBufferSize, mMaxCmdlistRequests);
    } while (i < 2);
    for (s32 j = 0; j < 2; j++) {
        nngxBindCmdlist(mCmdlists[j]);
        nngxSetCmdlistCallback((void*)&::onCmdlistDone);
        nngxEnableCmdlistCallback(-1);
    }
    nngxBindCmdlist(mCmdlists[0]);
    s32 v17 = mDisplayBufferFormat;
    s32 v18 = mTopBufferWidth;
    s32 v19 = mTopBufferHeight;
    nngxGenDisplaybuffers(3, &mTopTripleBuffers[0]);
    nngxActiveDisplay(cGxDisplay_Upper);
    for (s32 k = 0; (u32)k < 3; k++) {
        nngxBindDisplaybuffer(mTopTripleBuffers[k]);
        nngxDisplaybufferStorage(v17, v18, v19, (GxMemoryArea)sTopDisplayBufferAreas[k]);
    }
    s32 v28 = mDisplayBufferFormat;
    s32 v29 = mTopBufferWidth;
    s32 v30 = mTopBufferHeight;
    nngxGenDisplaybuffers(3, &mTopRightDisplayBuffers[0]);
    nngxActiveDisplay(cGxDisplay_UpperRight);
    for (s32 m = 0; (u32)m < 3; m++) {
        nngxBindDisplaybuffer(mTopRightDisplayBuffers[m]);
        nngxDisplaybufferStorage(v28, v29, v30, (GxMemoryArea)sTopRightDisplayBufferAreas[m]);
    }
    s32 v39 = mDisplayBufferFormat;
    s32 v40 = mBottomBufferWidth;
    s32 v41 = mBottomBufferHeight;
    nngxGenDisplaybuffers(3, &mBottomTripleBuffers[0]);
    nngxActiveDisplay(cGxDisplay_Lower);
    for (s32 n = 0; (u32)n < 3; n++) {
        nngxBindDisplaybuffer(mBottomTripleBuffers[n]);
        nngxDisplaybufferStorage(v39, v40, v41, (GxMemoryArea)sBottomDisplayBufferAreas[n]);
    }
    s32 topBufferWidth = mTopBufferWidth;
    s32 width = mBottomBufferWidth;
    s32 height = mTopBufferHeight;
    if (topBufferWidth > width) width = topBufferWidth;
    s32 bottomHeight = mBottomBufferHeight;
    if (height <= bottomHeight) height = bottomHeight;
    mRenderBuffer.allocate(width, height, cGxMemoryArea_VramA, 3, cGxMemoryArea_VramB, 3);
    void* p3 = operator new(0x64, heap, 4);
    void* p4 = p3;
    if (p4) {
        y = topSize.y;
        vector.y = topSize.x;
        vector.x = y;
        new (p4) sead::FrameBufferCtr(&mRenderBuffer, &vector, p4, (f32)mTopX, (f32)mTopY, 240.0f, 400.0f);
        p3 = p4;
    }
    mTopFrameBuffer = (sead::FrameBuffer*)p3;
    void* p6 = operator new(0x64, heap, 4);
    void* p7 = p6;
    if (p7) {
        f32 y2 = bottomSize.y;
        vector2.y = bottomSize.x;
        vector2.x = y2;
        new (p7) sead::FrameBufferCtr(&mRenderBuffer, &vector2, p7, (f32)mBottomX, (f32)mBottomY, 240.0f, 320.0f);
        p6 = p7;
    }
    mBottomFrameBuffer = (sead::FrameBuffer*)p6;
    mTopFrameBuffer->bind();
    sead::GraphicsCtr* graphics = new (heap, 4) sead::GraphicsCtr();
    sGraphics = (sead::Graphics*)graphics;
    ((sead::Graphics*)graphics)->initialize();
    s32 screen = 0;
    s32 v63 = screen;
    do {
        CommandBuffer* commandBuffer = &mFrameBufferCommands[safeIndex(screen, 2)];
        void* buffer = operator new[](128, heap, 4);
        if (buffer) {
            commandBuffer->mCommands = (s32*)buffer;
            commandBuffer->mMax = 32;
            commandBuffer->mNum = v63;
        }
        screen++;
    } while (screen < 2);
    s32* commands = mFrameBufferCommands[0].mCommands;
    s32 topCommandNum = mTopFrameBuffer->unk1C.makeBindCommands((s32)commands, 7, true) - (s32)commands >> 2;
    if ((u32)mFrameBufferCommands[0].mMax >= (u32)topCommandNum) mFrameBufferCommands[0].mNum = topCommandNum;
    s32* commands2 = mFrameBufferCommands[1].mCommands;
    s32 bottomCommandNum = mBottomFrameBuffer->unk1C.makeBindCommands((s32)commands2, 7, true) - (s32)commands2 >> 2;
    if ((u32)mFrameBufferCommands[1].mMax >= (u32)bottomCommandNum) mFrameBufferCommands[1].mNum = bottomCommandNum;
}

void clearFrameBuffer(AppFramework* framework, s32 flags, s32 a2)
{
    sCurrentRenderBuffer.clear(flags, a2);
}

void AppFramework::procCalc()
{
    sead::GameFrameworkCtr::procCalc();
    sBackgroundThreadMgr->signalFrame();
}

void AppFramework::procDraw()
{
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtrStereo* methodTreeMgrCtrStereo = sead::DynamicCast<sead::MethodTreeMgrCtrStereo>(methodTreeMgr);
    mTopFrameBuffer->bind();
    clearFrameBuffer(0xC);
    sead::MethodTreeMgrCtr::callDrawTop(methodTreeMgrCtrStereo);
    copyLeftToDisplay();
    mTopFrameBuffer->bind();
    clearFrameBuffer(0xF);
    methodTreeMgrCtrStereo->drawRight();
    copyRightToDisplay();
    if (!mIsBottomSkipped) {
        mBottomFrameBuffer->bind();
        clearFrameBuffer(9);
        methodTreeMgrCtrStereo->drawBottom();
        copyBottomToDisplay();
    }
    mTopFrameBuffer->bind();
}

void nn::os::SharedMemoryBlock::create(s32 address, s32 size, s32 permission, s32 otherPermission)
{
    S_00115EDC handle;
    s32 result;
    if (mAddress != 0) {
        result = 0x8A01BF9;
    } else if (address << 0x14 != 0) {
        result = (s32)(s32)0xE0E01BF1;
    } else if (size << 0x14 != 0) {
        result = (s32)(s32)0xE0E01BF2;
    } else {
        handle.unk0 = 0;
        result = nn::svc::createMemoryBlock(&handle, address, size, permission, otherPermission);
        if ((s32)((u32)result >> 0x1F) == 0) {
            mHandle = handle.unk0;
            mAddress = address;
            mSize = size;
        }
    }
    if ((s32)((u32)result >> 0x1F) == 0) return;
    nn::err::handleFailure(result);
}

s32 nn::os::SharedMemoryBlock::attachAndMap(s32 handle, s32 size, s32 permission, s32 otherPermission)
{
    s32 result;
    s32 v5;
    if (size << 0x14 != 0) {
        result = (s32)(s32)0xE0E01BF2;
    } else {
        mHandle = handle;
        if (mAddress != 0) {
            result = 0x8A01BF9;
        } else {
            s32 address = allocateAddress(size);
            if (address == 0) {
                result = (s32)(s32)0xD8601837;
            } else {
                mIsReadOnly = 1 & ~((u32)otherPermission >> 1);
                s32 mapResult = ::svc<0x1f, 0xf>(v5, mHandle, address, otherPermission, permission);
                if ((mapResult & (s32)0x80000000) >= 0) {
                    result = mapResult;
                    mIsMapped = true;
                } else {
                    freeAddress();
                    result = mapResult;
                }
            }
        }
    }
    return result;
}

s32 nn::os::SharedMemoryBlock::finalize()
{
    s32 v2;
    s32 v5;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 address = mAddress;
        if (address != 0) {
            if (!mIsMapped) {
                mAddress = 0;
                mSize = 0;
            } else {
                s32 v = ::svc<0x20, 0x3>(v2, handle, address);
                freeAddress();
            }
        }
        handle = mHandle;
        if (handle != 0) {
            handle = ::svc<0x23, 0x1>(v5, handle);
            mHandle = 0;
        }
    }
    return handle;
}

void nn::gxlow::initialize(s32 a0)
{
    nn::gxlow::CTR::initialize();
}

void nn::gxlow::waitForInterrupt()
{
    nn::gxlow::CTR::waitForInterrupt();
}

void nn::gxlow::CTR::setFrameBufferInfo(s32 screen, s32 buffer, s32 leftAddress, s32 rightAddress, s32 stride, s32 format, s32 select)
{
    s32 isFailed;
    s32* p = &nn::gxlow::getInterruptMgr()->mFrameBufferInfos[0];
    if ((u32)screen < 2) {
        s32 info = p[screen];
        s32 nextEntry = (u8)(1 - field<u8>(info, 0x0));
        s32 v2 = (nextEntry * 7 << 2) + 4;
        field<s32>(info, v2) = buffer;
        s32 entry = info + v2 + 4;
        field<s32>(info, v2 + 0x18) = 0;
        field<s32>(entry, 0x0) = leftAddress;
        field<s32>(entry, 0x4) = rightAddress;
        field<s32>(entry, 0x8) = stride;
        field<s32>(entry, 0xC) = format;
        field<s32>(entry, 0x10) = select;
        set_cp15<7, 10, 0, 4>(0);
        do {
            s32 header = p[screen];
            s32 oldHeader = ldrex(header);
            isFailed = strex((oldHeader & ~0xFF | nextEntry) & ~0xFF00 | 0x100 & 0xFF00, header);
        } while (isFailed != 0);
    }
}

s32 nn::gxlow::saveVramSysArea()
{
    if (!nn::gxlow::isInitialized()) return (s32)"ff&?";
    return nn::gxlow::cmdSaveVramSysArea(nn::gxlow::getSession());
}

void nn::gxlow::InterruptMgr::initialize()
{
    s32 b40;
    s32 threadIndex;
    s32 memoryHandle;
    s32 b28[4];
    nn::gxlow::InterruptMgr* b18;
    s32 eventResult;
    s32 flags;
    memoryHandle = 0;
    ((nn::os::CriticalSection*)this)->initialize();
    ((nn::os::CriticalSection*)this)->enter();
    mHandlers[0] = NULL;
    mHandlers[1] = NULL;
    mHandlers[2] = NULL;
    mHandlers[3] = NULL;
    mHandlers[4] = NULL;
    mHandlers[5] = NULL;
    mHandlers[6] = NULL;
    if (mEvent != 0) {
        eventResult = (s32)(s32)0xE0A0183B;
    } else {
        eventResult = nn::svc::createEvent(&b40, 0);
        if ((s32)((u32)eventResult >> 0x1F) == 0) {
            eventResult = 0;
            mEvent = b40;
        }
    }
    if ((s32)((u32)eventResult >> 0x1F) != 0) nn::err::handleFailure(eventResult);
    mIsEnding = false;
    mWaitState = 0;
    mInterruptEvent.initialize(false);
    s32* session = nn::gxlow::getSession();
    if (nn::gxlow::isVramShared()) {
        flags = 2;
    } else {
        flags = 1;
    }
    if (nn::gxlow::getAcquireRightFlag() != 0) flags |= 4;
    s32 result = nn::gxlow::cmdRegisterInterruptRelayQueue(session, mEvent, flags, &memoryHandle, &threadIndex);
    mThreadIndex = threadIndex;
    mSharedMemory.attachAndMap(memoryHandle, 0x1000, false);
    s32 index = threadIndex;
    s32 v16 = mSharedMemory.mAddress + (index << 6);
    mQueue.mEvent = mEvent;
    mQueue.mAddress = v16;
    mCommandQueue.initialize(mSharedMemory.mAddress + (index << 9) + 0x800);
    s32 frameBufferInfo = (threadIndex << 7) + mSharedMemory.mAddress + 0x200;
    mFrameBufferInfos[0] = frameBufferInfo;
    mFrameBufferInfos[1] = frameBufferInfo + 64;
    if (result - 0x2A00 == 7) {
        mIsFirstInitialization = true;
    } else {
        mIsFirstInitialization = false;
    }
    field<s32>(b28, 0x0) = 4;
    field<s32>(b28, 0x4) = (s32)&nn::os::copyThreadParamPointer;
    b18 = this;
    field<s32>(b28, 0x8) = (s32)&nn::os::destroyThreadParam;
    field<s32>(b28, 0xC) = (s32)&nn::os::callThreadFunction;
    s32 v19 = nn::os::startThread((s32)&mThread, (s32)b28, (s32)&func_003E395C, (s32)&b18, (s32)((u8*)this + 0x1078), 0x5109D502, -2, 0);
    if ((s32)((u32)v19 >> 0x1F) != 0) nn::err::handleFailure(v19);
    ((nn::os::CriticalSection*)this)->leave();
}

enum {
    cResult_NoQueue = 0xD8A02BF8,
    cResult_NoInterrupt = 0x2BEF,
    cResult_InterruptsLost = 0xD8A02A02,
};

static void checkResult(s32 result)
{
    if (result < 0) nn::err::handleFailure(result);
}

// The memory that the system shares holds the first interrupt's place, their number, whether some were lost, and behind twelve bytes
// a ring of 52 interrupts.
static s32 popInterrupt(nn::gxlow::InterruptQueue* queue, u8* outInterrupt)
{
    const u8* shared = (const u8*)queue->mAddress;
    if (shared == NULL) return cResult_NoQueue;
    if (shared[1] == 0) return cResult_NoInterrupt;
    *outInterrupt = shared[12 + shared[0]];

    s32 header, address;
    do {
        address = queue->mAddress;
        header = ldrex(address);
        u8 first = ((u8)header + 1u) % 52;
        u8 num = (u8)(header >> 8) - 1;
        header = (header & ~0xFFFF) | num << 8 | first;
    } while (strex(header, address) != 0);
    return ((const u8*)queue->mAddress)[2] == 1 ? cResult_InterruptsLost : 0;
}

void nn::gxlow::InterruptMgr::run()
{
    enum { cWaitState_Waiting = 1, cWaitState_Signaled = 2 };

    for (;;) {
        s32 unused;
        checkResult(::svc<0x24, 0xD>(unused, mEvent, -1, -1)); // WaitSynchronization, without an end
        checkResult(::svc<0x19, 0x1>(unused, mEvent));         // ClearEvent
        if (mIsEnding) return;

        u8 interrupt;
        while (popInterrupt(&mQueue, &interrupt) != cResult_NoInterrupt) {
            mLock.enter();
            void (*handler)() = (void (*)())mHandlers[interrupt];
            if (handler != NULL) handler();
            u8 waitState = mWaitState;
            mWaitState = cWaitState_Signaled;
            if (waitState == cWaitState_Waiting) mInterruptEvent.signal();
            mLock.leave();
        }
    }
}

void nn::gxlow::InterruptMgr::waitForInterrupt()
{
    ((nn::os::CriticalSection*)this)->enter();
    if (mWaitState == 2) {
        mWaitState = 0;
        ((nn::os::CriticalSection*)this)->leave();
        return;
    }
    mWaitState = 1;
    ((nn::os::CriticalSection*)this)->leave();
    mInterruptEvent.wait();
}

void nn::gxlow::CTR::requestDisplayTransfer(s32 in, s32 inWidth, s32 inHeight, s32 out, s32 outWidth, s32 outHeight, s32 flags)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* sEmptyCommand2 = sEmptyCommand;
    s32 args = sEmptyCommand2->mArgs[5];
    s32 args2 = sEmptyCommand2->mArgs[6];
    command.mHeader = sEmptyCommand2->mHeader;
    command.mArgs[5] = args;
    command.mArgs[6] = args2;
    field<u8>(&command, 0x0) = 3;
    field<u8>(&command, 0x3) = data_00722A38;
    command.mArgs[0] = in;
    command.mArgs[1] = out;
    command.mArgs[2] = inWidth | inHeight << 16;
    command.mArgs[3] = outWidth | outHeight << 16;
    command.mArgs[4] = flags;
    nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command);
}

void nn::gxlow::writeHwRegsWithMask(s32 address, void* data, void* mask, s32 size)
{
    nn::gxlow::CTR::writeHwRegsWithMask(address, data, mask, size);
}

void nn::gxlow::CTR::writeHwRegsWithMask(s32 address, void* data, void* mask, s32 size)
{
    nn::gxlow::cmdWriteHwRegsWithMask(nn::gxlow::getSession(), address, data, mask, size);
}

bool nn::gxlow::isFirstInitialization(s32 a0)
{
    return nn::gxlow::CTR::isFirstInitialization();
}

bool nn::gxlow::CTR::isFirstInitialization()
{
    return sInterruptMgr->mIsFirstInitialization;
}

s32 nn::gxlow::getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* out)
{
    nn::gxlow::cmdImportDisplayCaptureInfo(nn::gxlow::getSession(), out);
    s32 upperFormat = out->mUpperFormat;
    if ((upperFormat & 0x70) == 0) {
        out->mUpperFormat = -1;
    } else {
        if ((upperFormat & 32) == 0) out->mUpperRightAddress = out->mUpperLeftAddress;
        out->mUpperFormat = upperFormat & 7;
    }
    s32 v3 = out->mUpperLeftAddress;
    out->mLowerFormat &= 7;
    if (v3 == 0) out->mUpperFormat = -1;
    if (out->mUpperRightAddress == 0) out->mUpperFormat = -1;
    s32 lowerLeftAddress = out->mLowerLeftAddress;
    if (lowerLeftAddress == 0) out->mLowerFormat = -1;
    out->mLowerRightAddress = lowerLeftAddress;
    return -1;
}

void nn::gxlow::setInterruptHandler(void* handler, s32 interrupt)
{
    nn::gxlow::CTR::setInterruptHandler(handler, interrupt);
}

// Interrupts: 0 and 1 the two memory fills, 2 and 3 the vertical blanks of the upper and lower screen, 4 transfers, 5 drawing, 6 DMA.
void* nn::gxlow::CTR::setInterruptHandler(void* handler, s32 interrupt)
{
    nn::gxlow::InterruptMgr* interruptMgr = sInterruptMgr;
    s32 previousHandler = 0;
    if ((u32)interrupt < 7) {
        interruptMgr->mLock.enter();
        s32 v4 = (s32)((u8*)interruptMgr + interrupt * 4);
        s32 v5 = field<s32>(v4, 0x10);
        field<s32>(v4, 0x10) = (s32)handler;
        interruptMgr->mLock.leave();
        previousHandler = v5;
    }
    return (void*)previousHandler;
}

s32 nn::gxlow::getMaxCommandsInFlight(s32 a0)
{
    return nn::gxlow::CTR::getMaxCommandsInFlight();
}

s32 nn::gxlow::CTR::readHwRegs(s32 address, void* out, s32 size)
{
    return nn::gxlow::cmdReadHwRegs(nn::gxlow::getSession(), address, out, size);
}

void nn::gxlow::CTR::writeHwRegs(s32 address, void* data, s32 size)
{
    nn::gxlow::cmdWriteHwRegs(nn::gxlow::getSession(), address, data, size);
}

s32 nn::gxlow::cmdSaveVramSysArea(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x190000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void nn::gxlow::enableInterrupts()
{
    nn::gxlow::CTR::enableInterrupts();
}

// Puts the optional data into the shared buffer. False if the buffer is too small.
bool nn::swkbd::setUpConfig(nn::swkbd::Config* config, s32 buffer, s32 bufferSize, s32 initialText, s32 dictionary, s32 initialStatus, s32 initialLearningData)
{
    s32 offset;
    s32 noOffset;
    s32 isParentalScreen = config->mIsParentalScreen;
    if (buffer != 0) {
        noOffset = -1;
        offset = 0;
        if (bufferSize != 0) goto LC;
    } else {
        noOffset = -1;
        offset = 0;
        if (buffer != 0) goto LC;
    }
    if (isParentalScreen == 0) return isParentalScreen;
    goto L11;
LC:;
    if (isParentalScreen != 0) goto L11;
    if (initialText == 0) {
        config->mInitialTextOffset = noOffset;
    } else {
        s32 v3 = config->mMaxTextLength << 1;
        s32 textSize = v3 + 2;
        s32 textEnd = v3 + 5 & ~3;
        if ((u32)textEnd > (u32)bufferSize) goto L55;
        if ((u32)initialText < (u32)buffer && (u32)buffer < (u32)(initialText + textSize)) textSize = buffer - initialText;
        memcpy((void*)buffer, (void*)initialText, textSize);
        config->mInitialTextOffset = offset;
        offset = textEnd;
    }
    if (dictionary == 0) {
        config->mDictionaryOffset = noOffset;
    } else {
        s32 dictionarySize = config->mNumDictionaryWords * 0xA6;
        s32 dictionaryEnd = offset + (dictionarySize + 3 & ~3);
        if ((u32)dictionaryEnd > (u32)bufferSize) goto L55;
        memcpy((void*)(buffer + offset), (void*)dictionary, dictionarySize);
        config->mDictionaryOffset = offset;
        offset = dictionaryEnd;
    }
    if (initialStatus == 0) {
        config->mInitialStatusOffset = noOffset;
    } else {
        s32 statusSize = 0x44;
        if ((u32)(offset + 0x44) > (u32)bufferSize) goto L55;
        nn::fnd::DateTimeParameters* dateTimeParameters = (nn::fnd::DateTimeParameters*)(buffer + offset);
        if ((u32)initialStatus < (u32)(s32)dateTimeParameters && (u32)(s32)dateTimeParameters < (u32)(initialStatus + 0x44)) statusSize = (s32)((u8*)dateTimeParameters + -initialStatus);
        memcpy(dateTimeParameters, (void*)initialStatus, statusSize);
        config->mInitialStatusOffset = offset;
        offset += 0x44;
    }
    if (initialLearningData == 0) {
        config->mInitialLearningDataOffset = noOffset;
    } else {
        s32 learningDataSize = 0xA46C;
        if ((u32)(offset + learningDataSize) > (u32)bufferSize) goto L55;
        nn::fnd::DateTimeParameters* dateTimeParameters2 = (nn::fnd::DateTimeParameters*)(buffer + offset);
        if ((u32)initialLearningData < (u32)(s32)dateTimeParameters2 && (u32)(s32)dateTimeParameters2 < (u32)(initialLearningData + 0xA46C)) learningDataSize = (s32)((u8*)dateTimeParameters2 + -initialLearningData);
        memcpy(dateTimeParameters2, (void*)initialLearningData, learningDataSize);
        config->mInitialLearningDataOffset = offset;
    }
    config->unk11E = 0;
    config->unk136 = 0;
    config->unk14A = 0;
    config->unk352 = 0;
    __aeabi_memclr((u8*)config + 0x355, 0xAB);
    config->mBufferSize = bufferSize;
    config->mVersion = 5;
    return true;
L55:;
    isParentalScreen = 0;
    return isParentalScreen;
L11:;
    config->mInitialTextOffset = noOffset;
    config->mDictionaryOffset = noOffset;
    config->mInitialStatusOffset = noOffset;
    config->mInitialLearningDataOffset = noOffset;
    config->mBufferSize = 0;
    config->mVersion = 5;
    return true;
}

bool nn::swkbd::start(u8* outWakeUpState, nn::swkbd::Config* config, s32 buffer, s32 bufferSize, s32 initialText, s32 dictionary, s32 initialStatus, s32 initialLearningData, s32 textCheckCallback)
{
    s32 readSize;
    s32 sender[2];
    readSize = 0;
    field<s32>(sender, 0x0) = 0;
    s32 memoryHandle = sNoHandle;
    bool isReady = nn::swkbd::setUpConfig(config, buffer, bufferSize, initialText, dictionary, initialStatus, initialLearningData);
    if (isReady) {
        s32 result = nn::applet::prepareToStartLibraryApplet(0x401);
        if ((s32)((u32)result >> 0x1F) != 0 && result != (s32)(s32)0xC8A0CFFC) nndbgPanic();
        s32 v7 = buffer;
        s32 v8 = 0;
        if (v7 != v8) {
            v7 = bufferSize;
            v8 = 0;
        }
        if (v7 != v8 && config->mBufferSize != 0) {
            sKeyboardMemory.create(buffer, bufferSize, 3, 3);
            memoryHandle = sKeyboardMemory.mHandle;
        }
        if ((config->mFilterFlags & 32) != 0) {
            sTextCheckCallback = textCheckCallback;
            if (textCheckCallback != 0) nn::applet::setMessageCallback((void*)&nn::swkbd::onMessage, 0);
        }
        nn::applet::startLibraryApplet(0x400 | 0x400 >> 0xA, config, 0x400, memoryHandle);
        *outWakeUpState = nn::applet::waitForStarting((s32*)sender, config, 0x400, &readSize, NULL, initialStatus, sKeyboardTimeoutLow, sKeyboardTimeoutHigh);
        if (sKeyboardMemory.mHandle != 0) sKeyboardMemory.finalize();
        isReady = true;
    }
    return isReady;
}

// The keyboard shows the text to the game before it accepts it; the game answers whether it may stay, or with a message.
void nn::swkbd::onMessage(s32 a0, s32 sender, nn::swkbd::Config* config, s32 size)
{
    s32 message[2];
    s32 checkResult = 0;
    if (sKeyboardMemory.mHandle != 0) {
        field<s32>(message, 0x0) = 0;
        s32 textCheckCallback = sTextCheckCallback;
        s32 text = config->mTextOffset + sKeyboardMemory.mAddress;
        if (textCheckCallback != 0) {
            checkResult = ((s32 (*)(s32, s32, s32))textCheckCallback)((s32)message, text, config->mTextLength);
            if (checkResult != 0) {
                const char16* messageText = (const char16*)field<s32>(message, 0x0);
                if (messageText) {
                    wcsncpy((char16*)config->mCheckMessage, messageText, 0x100);
                    config->mCheckMessage[256] = 0;
                    goto L21;
                }
            }
            config->mCheckMessage[0] = 0;
        }
    }
L21:;
    config->mCheckResult = checkResult;
    s32 noHandle = sNoHandle;
    s32 keyboardTimeoutHigh = sKeyboardTimeoutHigh;
    field<s32>(message, 0x0) = sKeyboardTimeoutLow;
    field<s32>(message, 0x4) = keyboardTimeoutHigh;
    nn::applet::sendMessage(sender, config, size, noHandle, field<s32>(message, 0x0), field<s32>(message, 0x4));
}

bool nn::applet::isSleepEnabled()
{
    return sIsSleepEnabled;
}

void func_003E4480()
{

}

void func_003E4484()
{

}

bool nn::applet::processPowerButton()
{
    s32 homeMenuId;
    s32 requestedId[2];
    nn::applet::cancelLibraryApplet(false, NULL);
    s32 jumpHomeCallback = sJumpHomeCallback;
    if (jumpHomeCallback != 0) ((void (*)(s32))jumpHomeCallback)(sJumpHomeCallbackArg);
    nn::applet::getAppletManInfo(2, NULL, (s32*)requestedId, &homeMenuId, NULL);
    s32 id = field<s32>(requestedId, 0x0);
    if (id != 0 && id != homeMenuId) {
        nn::applet::prepareToStartSystemApplet(id);
        nn::applet::startSystemApplet(field<s32>(requestedId, 0x0), 0, 0, sNoHandle);
    } else {
        nn::applet::prepareToJumpToHomeMenu();
        nn::applet::jumpToHomeMenu(0, 0, sNoHandle);
    }
    return true;
}

void nn::applet::setMessageCallback(void* callback, s32 arg)
{
    sMessageCallback = callback;
    sMessageCallbackArg = arg;
}

bool nn::applet::isOrderedToJumpHome()
{
    return sIsOrderedToJumpHome;
}

void nn::applet::removeSleepAcceptedCallback(nn::applet::SleepAcceptedCallback* callback)
{
    sSleepAcceptedCallbackLock.enter();
    nn::applet::SleepAcceptedCallback* firstSleepAcceptedCallback = sFirstSleepAcceptedCallback;
    if (firstSleepAcceptedCallback) {
        while (firstSleepAcceptedCallback != callback) {
            firstSleepAcceptedCallback = firstSleepAcceptedCallback->mNext;
            if (!firstSleepAcceptedCallback) goto L1B;
        }
        nn::applet::SleepAcceptedCallback* prev = firstSleepAcceptedCallback->mPrev;
        nn::applet::SleepAcceptedCallback* next = firstSleepAcceptedCallback->mNext;
        if (!prev) {
            sFirstSleepAcceptedCallback = next;
        } else {
            prev->mNext = next;
        }
        if (!next) {
            sLastSleepAcceptedCallback = prev;
        } else {
            next->mPrev = prev;
        }
        firstSleepAcceptedCallback->mPrev = NULL;
        firstSleepAcceptedCallback->mNext = NULL;
        sSleepAcceptedCallbackLock.leave();
        return;
    }
L1B:;
    sSleepAcceptedCallbackLock.leave();
}

bool nn::applet::isExpectedToProcessHomeButton()
{
    s32 isExpected;
    if (!nn::applet::isOrderedToJumpHome()) {
        isExpected = nn::applet::getHomeButtonState();
        if (isExpected == 0) return isExpected;
    }
    isExpected = 1;
    return isExpected;
}

void nn::applet::sendMessage(s32 receiver, void* message, s32 messageSize, s32 handle, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v14;
    nn::applet::sendParameter(receiver, cAppletCommand_Message, message, messageSize, handle, v14, timeoutLow, timeoutHigh);
}

s32 nn::applet::sendScreensToLibraryApplet(s32 id)
{
    s32 memoryHandle[20];
    s32 v3;
    s32 v25;
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)memoryHandle + 0x2C), (void*)&func_003E4480, 16, 2);
    nn::applet::getDisplayCaptureInfo((nn::applet::DisplayCaptureInfo*)((s32)memoryHandle + 0x2C));
    nn::applet::waitForRegistration(id, v3, sRequestTimeoutLow, sRequestTimeoutHigh);
    sCaptureBufferInfo.mUpperFormat = field<s32>(memoryHandle, 0x34);
    sCaptureBufferInfo.mLowerFormat = field<s32>(memoryHandle, 0x44);
    s32 upperLeftAddress = field<s32>(memoryHandle, 0x2C);
    s32 upperRightAddress = field<s32>(memoryHandle, 0x30);
    if (upperLeftAddress != upperRightAddress) sCaptureBufferInfo.mIs3D = true;
    if (upperLeftAddress == upperRightAddress) sCaptureBufferInfo.mIs3D = false;
    sCaptureBufferInfo.calculateOffsets();
    field<s32>(memoryHandle, 0xC) = 0;
    field<s32>(memoryHandle, 0x10) = 0;
    field<s32>(memoryHandle, 0x14) = 0;
    field<s32>(memoryHandle, 0x18) = 0;
    field<u8>(memoryHandle, 0x1C) = 0;
    field<s32>(memoryHandle, 0x20) = 0;
    field<u8>(memoryHandle, 0x24) = 0;
    copy<2>((void*)((s32)memoryHandle + 4), (void*)&sRequestTimeoutLow);
    nn::applet::sendParameter(id, cAppletCommand_Request, (void*)&sCaptureBufferInfo, 32, sNoHandle, field<s32>(memoryHandle, 0x0), field<s32>(memoryHandle, 0x4), field<s32>(memoryHandle, 0x8));
    field<s32>(memoryHandle, 0x0) = 0;
    nn::applet::waitForResponse(id, (s32*)memoryHandle);
    nn::applet::attachSharedMemory((nn::os::SharedMemoryBlock*)((s32)memoryHandle + 0xC), field<s32>(memoryHandle, 0x0), sCaptureBufferInfo.mSize, 3);
    nn::applet::copyScreens(field<s32>(memoryHandle, 0x14), (nn::applet::DisplayCaptureInfo*)((s32)memoryHandle + 0x2C), &sCaptureBufferInfo);
    ((nn::os::SharedMemoryBlock*)((s32)memoryHandle + 0xC))->finalize();
    nn::applet::sendCaptureBufferInfo(&sCaptureBufferInfo, 32);
    ((nn::os::SharedMemoryBlock*)((s32)memoryHandle + 0xC))->finalize();
    s32 v23 = field<s32>(memoryHandle, 0x20);
    if (v23 != 0) {
        s32 v24 = ::svc<0x23, 0x1>(v25, v23);
        field<s32>(memoryHandle, 0x20) = 0;
    }
    return 0;
}

void nn::applet::getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* out)
{
    nn::applet::DisplayCaptureInfo info;
    if (!out) return;
    nn::gxlow::getDisplayCaptureInfo(&info);
    out->mUpperLeftAddress = info.mUpperLeftAddress;
    out->mUpperRightAddress = info.mUpperRightAddress;
    out->mLowerLeftAddress = info.mLowerLeftAddress;
    out->mLowerRightAddress = info.mLowerRightAddress;
    out->mUpperFormat = info.mUpperFormat;
    out->mLowerFormat = info.mLowerFormat;
    out->mUpperStride = info.mUpperStride;
    out->mLowerStride = info.mLowerStride;
}

s32 nn::applet::jumpToHomeMenu(s32 parameter, s32 parameterSize, s32 handle)
{
    s32 isRegistered[1];
    s32 homeMenuIdBuffer;
    u8 position;
    s32 requestedId;
    s32 activeId[1];
    nn::applet::openSession();
    field<s32>(isRegistered, 0x0) = (s32)activeId;
    s32 infoResult = nn::applet::cmdGetAppletManInfo(-1, &position, &requestedId, &homeMenuIdBuffer, (s32*)field<s32>(isRegistered, 0x0));
    if ((s32)((u32)infoResult >> 0x1F) != 0) nn::err::throwUnlessStatus(infoResult, 0x3E48D8);
    nn::applet::closeSession();
    s32 homeMenuId = homeMenuIdBuffer;
    if (nn::applet::isApplication()) {
        for (;;) {
            nn::applet::openSession();
            s32 registeredResult = nn::applet::cmdIsRegistered(homeMenuId, (u8*)isRegistered);
            if ((s32)((u32)registeredResult >> 0x1F) != 0) nn::err::throwUnlessStatus(registeredResult, 0x3E4914);
            nn::applet::closeSession();
            if (field<u8>(isRegistered, 0x0) != 0) break;
            nn::os::sleepThread(0x989680, 0);
        }
        sIsVramSysAreaSaved = true;
        nn::gxlow::saveVramSysArea();
        nn::applet::sendScreensToSystemApplet(homeMenuId);
    }
    if (nn::dsp::isComponentLoaded()) {
        nn::dsp::sleep();
        sIsDspStoppedForApplet = true;
    }
    nn::applet::assignGpuRight(false);
    nn::applet::stopCameras();
    nn::applet::openSession();
    s32 result = nn::applet::cmdJumpToHomeMenu(parameter, parameterSize, handle);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x3E499C);
    nn::applet::closeSession();
    nn::applet::setInactive();
    return result;
}

S_003E49E4* nn::applet::copyBlock16Bit(s32 out, s32 in, s32 stride, S_003E49E4_* pixelOffsets)
{
    s32 i = 4;
    do {
        s32 pixelOffset = pixelOffsets[i].unk0;
        i--;
        s32 pixels = in + (pixelOffset << 2);
        field<s32>(out, 0x0) = field<s32>(pixels, 0x0);
        field<s32>(out, 0x4) = field<s32>(pixels, stride * 4);
        s32 lowerPixels = pixels + (stride << 3);
        field<s32>(out, 0x8) = field<s32>(pixels, 0x4);
        field<s32>(out, 0xC) = field<s32>(pixels, stride * 4 + 0x4);
        field<s32>(out, 0x10) = field<s32>(lowerPixels, 0x0);
        field<s32>(out, 0x14) = field<s32>(lowerPixels, stride * 4);
        field<s32>(out, 0x18) = field<s32>(lowerPixels, 0x4);
        field<s32>(out, 0x1C) = field<s32>(lowerPixels, stride * 4 + 0x4);
        out += 32;
    } while (i > 0);
    return (S_003E49E4*)out;
}

S_003E4A54* nn::applet::copyBlock24Bit(s32 out, s32 in, s32 stride, S_003E4A54_* pixelOffsets)
{
    s32 i = 4;
    do {
        s32 pixelOffset = pixelOffsets[i].unk0;
        i--;
        s32 pixels = in + (pixelOffset << 2);
        s32 pixels1 = pixels + (stride << 2);
        field<s32>(out, 0x0) = field<s32>(pixels, 0x0);
        field<s32>(out, 0x4) = (u16)field<s32>(pixels, 0x4) | field<s32>(pixels1, 0x0) << 16;
        field<s32>(out, 0x8) = (u32)field<s32>(pixels1, 0x0) >> 16 | field<s32>(pixels1, 0x4) << 16;
        field<s32>(out, 0xC) = (u32)field<s32>(pixels, 0x4) >> 16 | field<s32>(pixels, 0x8) << 16;
        s32 pixels2 = pixels + (stride << 3);
        field<s32>(out, 0x10) = (u16)((u32)field<s32>(pixels, 0x8) >> 16) | field<s32>(pixels1, 0x4) & (-0x10000);
        s32 pixels3 = pixels2 + (stride << 2);
        field<s32>(out, 0x14) = field<s32>(pixels1, 0x8);
        field<s32>(out, 0x18) = field<s32>(pixels2, 0x0);
        field<s32>(out, 0x1C) = (u16)field<s32>(pixels2, 0x4) | field<s32>(pixels3, 0x0) << 16;
        field<s32>(out, 0x20) = (u32)field<s32>(pixels3, 0x0) >> 16 | field<s32>(pixels3, 0x4) << 16;
        field<s32>(out, 0x24) = (u32)field<s32>(pixels2, 0x4) >> 16 | field<s32>(pixels2, 0x8) << 16;
        field<s32>(out, 0x28) = (u16)((u32)field<s32>(pixels2, 0x8) >> 16) | field<s32>(pixels3, 0x4) & (-0x10000);
        field<s32>(out, 0x2C) = field<s32>(pixels3, 0x8);
        out += 0x30;
    } while (i > 0);
    return (S_003E4A54*)out;
}

bool nn::applet::waitForRegistration(s32 id, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 isRegistered[3];
    s32 v5;
    s32 startTickHigh;
    s32 startTickLow;
    s32 tickHigh;
    s32 v = sZeroTimeoutHigh ^ timeoutHigh | sZeroTimeoutLow ^ timeoutLow;
    if (v == 0 || (sInfiniteTimeoutHigh ^ timeoutHigh | sInfiniteTimeoutLow ^ timeoutLow) == 0) {
        startTickLow = 0;
        startTickHigh = startTickLow;
    } else {
        s32 v4 = ::svc<0x28, 0x0>(v5);
        startTickHigh = v5;
        startTickLow = v4;
    }
    for (;;) {
        nn::applet::openSession();
        s32 result = nn::applet::cmdIsRegistered(id, (u8*)isRegistered);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x3E4BB8);
        nn::applet::closeSession();
        u8 v14 = field<u8>(isRegistered, 0x0);
        if (v14 != 0) return true;
        s32 v15 = timeoutLow ^ sZeroTimeoutLow | sZeroTimeoutHigh ^ timeoutHigh;
        if (v15 == 0) break;
        if ((timeoutLow ^ sInfiniteTimeoutLow | timeoutHigh ^ sInfiniteTimeoutHigh) != 0) {
            s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
            s32 v18 = tickHigh - startTickHigh - (((u32)tickLow >= (u32)startTickLow) ^ 1);
            field<s32>(isRegistered, 0x0) = 0;
            s32 v19 = (s32)(((s64)((u64)(u32)(tickLow - startTickLow) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            field<s32>(isRegistered, 0x4) = 0;
            s32 v20 = (s32)((s64)((u64)(u32)v18 * (u32)(s32)(s32)0xBAD34AEE));
            s32 v21 = v18 * field<s32>(isRegistered, 0x0) + ((v18 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v18 * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
            s32 v22 = (s32)(join(v20, v21) + (s64)((u64)(u32)3 * (u32)(tickLow - startTickLow)));
            s32 v23 = (s32)((join(v20, v21) + (s64)((u64)(u32)3 * (u32)(tickLow - startTickLow))) >> 32) + ((s32)((s64)((u64)(u32)v18 * (u32)3)) + field<s32>(isRegistered, 0x4) + ((u32)(v19) < (u32)0)) + ((u32)(v22 + v19) < (u32)v19);
            if (timeoutHigh - v23 - (((u32)timeoutLow >= (u32)(v22 + v19)) ^ 1) < 0) break;
        }
        nn::os::sleepThread(0x989680, 0);
    }
    return false;
}

void nn::applet::getAppletManInfo(u8 position, u8* outPosition, s32* outRequestedId, s32* outHomeMenuId, s32* outActiveId)
{
    u8 positionBuffer;
    s32 requestedId;
    s32 homeMenuId;
    s32 activeId[2];
    nn::applet::openSession();
    s32 result = nn::applet::cmdGetAppletManInfo(position, &positionBuffer, &requestedId, &homeMenuId, (s32*)activeId);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwUnlessStatus(result, 0x3E4CFC);
    nn::applet::closeSession();
    if (outPosition) *outPosition = positionBuffer;
    if (outRequestedId) *outRequestedId = requestedId;
    if (outHomeMenuId) *outHomeMenuId = homeMenuId;
    if (outActiveId) *outActiveId = field<s32>(activeId, 0x0);
}

bool nn::applet::processHomeButton()
{
    s32 isProcessed = 0;
    if (nn::applet::isOrderedToJumpHome() || nn::applet::getHomeButtonState() != 0) {
        nn::applet::setOrderedToJumpHome(false);
        if (nn::applet::getPosition() == cAppletPosition_Application || nn::applet::getPosition() == cAppletPosition_SystemApplet) {
            nn::applet::cancelLibraryApplet(false, NULL);
            s32 jumpHomeCallback = sJumpHomeCallback;
            if (jumpHomeCallback != 0) ((void (*)(s32))jumpHomeCallback)(sJumpHomeCallbackArg);
        }
        nn::applet::prepareToJumpToHomeMenu();
        nn::applet::jumpToHomeMenu(0, 0, sNoHandle);
        isProcessed = 1;
    }
    return isProcessed;
}

s32 nn::applet::startSystemApplet(s32 id, s32 parameter, s32 parameterSize, s32 handle)
{
    s32 startResult;
    s32 v32;
    s32 v33;
    s32 result;
    if (!nn::applet::isApplication() && !nn::applet::isSystemApplet()) {
        result = (s32)(s32)0xC8A0CC04;
    } else {
        if (!nn::applet::isSystemApplet()) {
            if (nn::applet::isApplication()) {
                sIsVramSysAreaSaved = true;
                nn::gxlow::saveVramSysArea();
                if (nn::dsp::isComponentLoaded()) {
                    nn::dsp::sleep();
                    sIsDspStoppedForApplet = true;
                }
                nn::applet::assignGpuRight(false);
                nn::applet::stopCameras();
            }
        } else {
            nn::applet::assignGpuRight(false);
        }
        s32 wasSleepEnabled = nn::applet::isSleepEnabled();
        if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
        for (;;) {
            nn::applet::openSession();
            startResult = nn::applet::cmdStartSystemApplet(id, parameter, parameterSize, handle);
            nn::applet::closeSession();
            s32 v21 = startResult;
            if (startResult != (s32)(s32)0xC8A0CFF0 && v21 != (s32)(s32)0xE0A0CC08 && startResult != (s32)(s32)0xC8A0CC02) break;
            nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
        }
        if (wasSleepEnabled == 0) {
            if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
        } else if (!nn::applet::isSleepEnabled()) {
            nn::applet::enableSleep(true);
        }
        s32 v26 = startResult;
        if ((s32)((u32)startResult >> 0x1F) != 0) nn::err::throwFatalErr(v26, 0x3E4F50);
        nn::applet::setInactive();
        if (nn::applet::isApplication()) startResult = nn::applet::sendScreensToSystemApplet(id);
        if (nn::applet::isSystemApplet()) v32 = ::svc<0x3, 0x0>(v33);
        result = startResult;
    }
    return result;
}

s32 nn::applet::startLibraryApplet(s32 id, void* parameter, s32 parameterSize, s32 handle)
{
    s32 startResult;
    s32 result;
    if (!nn::applet::isApplication() && !nn::applet::isSystemApplet()) {
        result = (s32)(s32)0xC8A0CC04;
    } else {
        if (nn::applet::isApplication()) {
            sIsVramSysAreaSaved = true;
            nn::gxlow::saveVramSysArea();
        }
        nn::applet::sendScreensToLibraryApplet(id);
        nn::applet::assignGpuRight(false);
        s32 wasSleepEnabled = nn::applet::isSleepEnabled();
        if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
        for (;;) {
            nn::applet::openSession();
            startResult = nn::applet::cmdStartLibraryApplet(id, parameter, parameterSize, handle);
            nn::applet::closeSession();
            if (startResult != (s32)(s32)0xC8A0CFF0 && startResult != (s32)(s32)0xE0A0CC08 && startResult != (s32)(s32)0xC8A0CC02) break;
            nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
        }
        if (wasSleepEnabled == 0) {
            if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
        } else if (!nn::applet::isSleepEnabled()) {
            nn::applet::enableSleep(true);
        }
        if ((s32)((u32)startResult >> 0x1F) != 0) nn::err::throwFatalErr(startResult, 0x3E50EC);
        nn::applet::setInactive();
        result = startResult;
    }
    return result;
}

bool nn::applet::isPowerButtonClicked()
{
    return sIsPowerButtonClicked;
}

s32 nn::applet::waitForResponse(s32 sender, s32* outHandle)
{
    s32 handle;
    s32 senderBuffer;
    AppletCommand commandBuffer[4];
    s32 readSize[5];
    s32 r10;
    s32 responseSender;
    s32 result;
    s32 command = 0;
    do {
        s32 requestTimeoutLow = sRequestTimeoutLow;
        commandBuffer[2] = (AppletCommand)0;
        s32 v = sRequestTimeoutHigh;
        handle = 0;
        responseSender = 0;
        s32 filterResult = 1;
        result = nn::applet::receiveParameter(&senderBuffer, (AppletCommand*)commandBuffer, NULL, 0, (s32*)readSize, &handle, requestTimeoutLow, v);
        if ((s32)(s32)0xFBC00000 != result << 0x16) {
            if ((result & (s32)0x80000000) >= 0) {
                void* receiveFilterCallback = sReceiveFilterCallback;
                if (receiveFilterCallback) filterResult = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32, s32))receiveFilterCallback)(sReceiveFilterCallbackArg, senderBuffer, commandBuffer[0], commandBuffer[2], 0, field<s32>(readSize, 0x0), handle, v);
            }
            responseSender = senderBuffer;
            command = commandBuffer[0];
            r10 = filterResult;
            if (outHandle) *outHandle = handle;
        }
    } while ((s8)r10 == 0 || ((result & (s32)0x80000000) >= 0 && (command != 3 || sender != responseSender)));
    return result;
}

void nn::applet::CaptureBufferInfo::calculateOffsets()
{
    s32 lowerPixelSize = 0;
    switch (mLowerFormat) {
    case 0:
        lowerPixelSize = 4;
        break;
    case 1:
        lowerPixelSize = 3;
        break;
    case 2: case 3: case 4:
        lowerPixelSize = 2;
        break;
    default:
        break;
    }
    if ((u32)lowerPixelSize > 3) lowerPixelSize = 3;
    mLowerRightOffset = 0;
    mLowerLeftOffset = 0;
    s32 upperFormat = mUpperFormat;
    s32 upperOffset = lowerPixelSize * 0x14000;
    s32 upperPixelSize = 0;
    switch (upperFormat) {
    case 0:
        upperPixelSize = 4;
        break;
    case 1:
        upperPixelSize = 3;
        break;
    case 2: case 3: case 4:
        upperPixelSize = 2;
        break;
    default:
        break;
    }
    s32 v4 = (u32)upperPixelSize > 3 ? 3 : upperPixelSize;
    mUpperRightOffset = upperOffset;
    mUpperLeftOffset = upperOffset;
    s32 endOffset = upperOffset + v4 * 0x19000;
    if (mIs3D) {
        upperPixelSize = 0;
        switch (upperFormat) {
        case 0:
            upperPixelSize = 4;
            break;
        case 1:
            upperPixelSize = 3;
            break;
        case 2: case 3: case 4:
            upperPixelSize = 2;
            break;
        default:
            break;
        }
        s32 v6 = (u32)upperPixelSize > 3 ? 3 : upperPixelSize;
        mUpperRightOffset = endOffset;
        endOffset = endOffset + v6 * 0x19000;
    }
    if ((u32)upperPixelSize > 3) upperPixelSize = 3;
    mSize = endOffset + (upperPixelSize * 7 << 0xC);
}

s32 nn::applet::sendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size)
{
    nn::applet::openSession();
    s32 result = nn::applet::cmdSendCaptureBufferInfo(info, size);
    nn::applet::closeSession();
    return result;
}

void nn::applet::prepareToJumpToHomeMenu()
{
    nn::applet::setState(0xE);
    for (;;) {
        nn::applet::openSession();
        s32 result = nn::applet::cmdPrepareToJumpToHomeMenu();
        nn::applet::closeSession();
        if (result != (s32)(s32)0xC8A0CFF0 && result != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
}

void nn::applet::copyScreens(s32 out, nn::applet::DisplayCaptureInfo* capture, nn::applet::CaptureBufferInfo* info)
{
    if (!capture || !info) return;
    s32 lowerOut = info->mLowerLeftOffset + out;
    if (!info->mIs3D) {
        nn::applet::copyScreen(lowerOut, (s32)capture, 1, false);
        nn::applet::copyScreen(info->mUpperLeftOffset + out, (s32)capture, 0, false);
        return;
    }
    nn::applet::copyScreen(lowerOut, (s32)capture, 1, false);
    nn::applet::copyScreen(info->mUpperLeftOffset + out, (s32)capture, 0, false);
    nn::applet::copyScreen(info->mUpperRightOffset + out, (s32)capture, 0, true);
}

void nn::applet::copyScreen(s32 out, s32 capture, s32 screen, bool isRightEye)
{
    s32 pixelOffsets[18];
    s32 bitsPerPixel;
    s32 v8;
    s32 v16;
    s32 v17;
    s32 screenInfo = capture + (screen << 4);
    field<s32>(pixelOffsets, 0x20) = screen != 0 ? 0x140 : 0x190;
    s32 pixels = isRightEye ? field<s32>(screenInfo, 0x4) : field<s32>(screenInfo, 0x0);
    s32 format = field<s32>(screenInfo, 0x8);
    s32 stride = field<s32>(screenInfo, 0xC);
    if (format == 0) {
        bitsPerPixel = 0x18;
    } else {
        s32 pixelSize = 0;
        switch (format) {
        case 0:
            pixelSize = 4;
            break;
        case 1:
            pixelSize = 3;
            break;
        case 2: case 3: case 4:
            pixelSize = 2;
            break;
        default:
            break;
        }
        bitsPerPixel = pixelSize << 3;
    }
    s32 v7 = bitsPerPixel << 3;
    field<s32>(pixelOffsets, 0x18) = (u32)stride >> 2;
    field<s32>(pixelOffsets, 0x28) = (u32)(bitsPerPixel << 4) >> 2;
    switch (format) {
    case 0: case 1:
        field<s32>(pixelOffsets, 0x8) = (u32)stride >> 2 << 2;
        field<s32>(pixelOffsets, 0x4) = (s32)((u32)stride >> 2 << 2) + 3;
        field<s32>(pixelOffsets, 0x0) = 0;
        v8 = (s32)&nn::applet::copyBlock24Bit;
        field<s32>(pixelOffsets, 0xC) = 3;
        field<s32>(pixelOffsets, 0x10) = 0;
        break;
    case 2: case 3: case 4:
        v8 = (s32)&nn::applet::copyBlock16Bit;
        field<s32>(pixelOffsets, 0x8) = (u32)stride >> 2 << 2;
        field<s32>(pixelOffsets, 0x4) = (s32)((u32)stride >> 2 << 2) + 2;
        field<s32>(pixelOffsets, 0x0) = 0;
        field<s32>(pixelOffsets, 0xC) = 2;
        field<s32>(pixelOffsets, 0x10) = 0;
        break;
    default:
        return;
    }
    if (out != 0) {
        s32 outBlock = out;
        s32 v10 = field<s32>(pixelOffsets, 0x20);
        field<s32>(pixelOffsets, 0x30) = 0;
        if (v10 != 0) {
            s32 blockStride = bitsPerPixel & ~3;
            field<s32>(pixelOffsets, 0x40) = field<s32>(pixelOffsets, 0x18) * 8;
            do {
                s32 inBlock = pixels;
                s32 y = 0;
                do {
                    ((void (*)(s32, s32, s32, s32))v8)(outBlock, inBlock, field<s32>(pixelOffsets, 0x18), (s32)pixelOffsets);
                    y += 8;
                    inBlock += blockStride;
                    outBlock = outBlock + (v7 & ~3);
                } while ((u32)y < 0xF0);
                pixels = pixels + (field<s32>(pixelOffsets, 0x40) << 2);
                outBlock = outBlock + (field<s32>(pixelOffsets, 0x28) << 2);
                v16 = field<s32>(pixelOffsets, 0x30) + 8;
                v17 = field<s32>(pixelOffsets, 0x20);
                field<s32>(pixelOffsets, 0x30) = v16;
            } while ((u32)v16 < (u32)v17);
        }
    }
}

void nn::applet::attachSharedMemory(nn::os::SharedMemoryBlock* block, s32 handle, s32 size, s32 otherPermission)
{
    block->attachAndMap(handle, size, otherPermission, 3);
}

s32 nn::applet::prepareToStartSystemApplet(s32 id)
{
    s32 result;
    nn::applet::cancelLibraryApplet(false, NULL);
    nn::applet::setState(5);
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    for (;;) {
        nn::applet::openSession();
        result = nn::applet::cmdPrepareToStartSystemApplet(id);
        nn::applet::closeSession();
        s32 v13 = result;
        if (result != (s32)(s32)0xC8A0CFF0 && v13 != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if (nn::applet::isApplication() && result == (s32)(s32)0xC8A0CFFC) result = 0;
    return result;
}

s32 nn::applet::prepareToStartLibraryApplet(s32 id)
{
    s32 result;
    nn::applet::setState(4);
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    for (;;) {
        nn::applet::openSession();
        result = nn::applet::cmdPrepareToStartLibraryApplet(id);
        nn::applet::closeSession();
        s32 v11 = result;
        if (result != (s32)(s32)0xC8A0CFF0 && v11 != (s32)(s32)0xE0A0CC08 && result != (s32)(s32)0xC8A0CC02) break;
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if (result == (s32)(s32)0xC8A0CFFC) result = 0;
    return result;
}

s32 nn::applet::sendScreensToSystemApplet(s32 id)
{
    nn::applet::DisplayCaptureInfo capture;
    s32 v3c;
    s32 v3;
    __aeabi_vec_ctor_nocookie_nodtor(&capture, (void*)&func_003E4480, 16, 2);
    nn::applet::getDisplayCaptureInfo(&capture);
    nn::applet::waitForRegistration(id, v3, sRequestTimeoutLow, sRequestTimeoutHigh);
    sCaptureBufferInfo.mUpperFormat = capture.mUpperFormat;
    sCaptureBufferInfo.mLowerFormat = capture.mLowerFormat;
    sCaptureBufferInfo.mIs3D = capture.mUpperLeftAddress != capture.mUpperRightAddress ? 1 : 0;
    sCaptureBufferInfo.calculateOffsets();
    nn::applet::sendParameter(id, cAppletCommand_RequestForSystemApplet, (void*)&sCaptureBufferInfo, 32, sNoHandle, v3c, sRequestTimeoutLow, sRequestTimeoutHigh);
    nn::applet::waitForResponse(id, NULL);
    nn::applet::sendCaptureBufferInfo(&sCaptureBufferInfo, 32);
    return 0;
}

s32 nn::applet::cmdJumpToHomeMenu(s32 parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)&func_002C0044;
    field<s32>(tls(), 0x8C) = handle;
    field<s32>(tls(), 0x84) = parameterSize;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x94) = parameter;
    field<s32>(tls(), 0x90) = 0 | parameterSize << 0xE | 2;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdGetAppletManInfo(s32 position, u8* outPosition, s32* outRequestedId, s32* outHomeMenuId, s32* outActiveId)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50040;
    field<u8>(tls(), 0x84) = position;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outPosition = field<u8>(tls(), 0x88);
        *outRequestedId = field<s32>(tls(), 0x8C);
        *outHomeMenuId = field<s32>(tls(), 0x90);
        *outActiveId = field<s32>(tls(), 0x94);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::cmdStartSystemApplet(s32 id, s32 parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1F0084;
    field<s32>(tls(), 0x90) = handle;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x94) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x98) = parameter;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdStartLibraryApplet(s32 id, void* parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1E0084;
    field<s32>(tls(), 0x90) = handle;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x94) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)parameter;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdSendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x400042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x8C) = (s32)info;
    field<s32>(tls(), 0x88) = 0 | size << 0xE | 2;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdPrepareToJumpToHomeMenu()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x2B0000;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdPrepareToStartSystemApplet(s32 id)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x190040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdPrepareToStartLibraryApplet(s32 id)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x180040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 createCmdlist(s32 bufferSize, s32 maxRequests)
{
    s32 cmdlist;
    nngxGenCmdlists(1, &cmdlist);
    nngxBindCmdlist(cmdlist);
    nngxCmdlistStorage(bufferSize, maxRequests);
    return cmdlist;
}

void AppFramework::clearFrameBuffer(s32 methodType)
{
    if (methodType == 9) {
        if ((mClearMask & 4) != 0) goto Lend;
    } else {
        if (methodType != 0xC) {
            if (methodType != 0xF || (mClearMask & 2) != 0) goto Lend;
            return;
        }
        if ((mClearMask & 1) != 0) goto Lend;
    }
    return;
Lend:;
    sead::GameFrameworkCtr::clearFrameBuffer(methodType);
}

void sead::RenderBuffer::allocate(s32 width, s32 height, GxMemoryArea colorArea, u8 colorFormat, GxMemoryArea depthArea, u8 depthFormat)
{
    sead::DefaultGfxMemoryMgrCtr* graphicsMemoryMgr = sGraphicsMemoryMgr;
    mColorAddress = graphicsMemoryMgr->allocate(colorArea, cGxMemoryUse_RenderBuffer, 0, (colorFormat != 0 && (colorFormat == 2 || colorFormat == 3 || colorFormat == 4) ? 2 : 4) * width * height);
    mColorFormat = colorFormat;
    mIsBlock32 = false;
    mColorWidth = width;
    mColorHeight = height;
    sead::DefaultGfxMemoryMgrCtr* graphicsMemoryMgr2 = sGraphicsMemoryMgr;
    s32 depthBytes = 4;
    if (depthFormat == 0) {
        depthBytes = 2;
    } else if (depthFormat == 2) {
        depthBytes = 3;
    }
    mDepthAddress = graphicsMemoryMgr2->allocate(depthArea, cGxMemoryUse_RenderBuffer, 0, depthBytes * width * height);
    mDepthFormat = depthFormat;
    mDepthWidth = width;
    mDepthHeight = height;
    mWidth = width;
    mHeight = height;
}

// The manager gets all requests of the graphics library for memory from now on, and the library is initialized with it.
bool setGraphicsMemoryMgr(sead::DefaultGfxMemoryMgrCtr* mgr)
{
    sGraphicsMemoryMgr = mgr;
    bool isInitialized = nngxInitialize((void*)&allocateGraphicsMemory, (void*)&freeGraphicsMemory);
    if (isInitialized) isInitialized = true;
    return isInitialized;
}

void sead::Graphics::initialize()
{
    s32 newLockCount;
    void* lockCallback = mLockCallback;
    if (!lockCallback) {
        s32 thread = sThreadMgr->mCurrentThread.getValue();
        if ((u32)(s32)mLockThread == (u32)thread) {
            s32 lockCount = mLockCount;
            if (lockCount > 0) {
                newLockCount = lockCount + 1;
                goto L1D;
            }
        }
        mCriticalSection.lock();
        vf44();
        newLockCount = 1;
        mLockThread = (sead::Thread*)thread;
    L1D:;
        mLockCount = newLockCount;
    } else {
        ((void (*)(s32))lockCallback)(1);
    }
    initializeImpl();
    sead::GraphicsContext graphicsContext;
    graphicsContext.apply();
    void* lockCallback2 = mLockCallback;
    if (!lockCallback2) {
        sThreadMgr->mCurrentThread.getValue();
        s32 remainingLocks = mLockCount - 1;
        mLockCount = remainingLocks;
        if (remainingLocks == 0) {
            mLockThread = NULL;
            vf48();
            mCriticalSection.unlock();
        }
    } else {
        ((void (*)(s32))lockCallback2)(0);
    }
}

void ShadowLinkMgr::startReceiveTimer()
{
    if (!mIsLoading && !mNeedsLoad && !mIsReceiving && !mNeedsReceive && !mNeedsSave && mRegisterState == cShadowLinkRegisterState_Ready) {
        SaveMgr* saveMgr = sSaveMgr;
        if ((!saveMgr || (u32)saveMgr->mState <= 1) && mCrossMgr->isIdle()) {
            EventMgr* eventMgr = sEventMgr;
            if (eventMgr) {
                Event* current = eventMgr->mCurrent;
                if (current) {
                    if (sead::IsDerivedFrom<FlowEvent>(current)) return;
                }
            }
            mReceiveTimer = 0x3C;
        }
    }
}

void SoundMgr::pauseForHomeMenu()
{
    if (!mBgmMgr->pauseForHomeMenu()) return;
    mSndObjPool->extendHolds(2);
    mPlayer->update();
}

s32 nngx::initializeFramebuffers(nngx::FramebufferState* state)
{
    s32 result;
    sFramebufferState = state;
    nngx::Framebuffer* framebuffer = nngx::createFramebuffer();
    if (!framebuffer) {
        result = -1;
    } else {
        framebuffer->unk20 = 0;
        framebuffer->mNext = NULL;
        nngx::FramebufferState* framebufferState = sFramebufferState;
        result = 0;
        framebufferState->mDefaultFramebuffer = framebuffer;
        framebufferState->mRenderbuffers = NULL;
        framebufferState->mFramebuffer = framebuffer;
        framebufferState->unkC = 0;
    }
    return result;
}

void nngx::markFramebufferDirty(s32* dirtyFlags)
{
    *dirtyFlags = 1;
}

s32 nngx::initializePrograms(nngx::ProgramState* state)
{
    s32 value;
    s32 listIndex;
    nngx::ProgramState* programState;
    s32 list2Index;
    s32 list3Index;
    s32 list4Index;
    sProgramState = state;
    __aeabi_memclr(state, 0x1774);
    data_00715494 = 1;
    data_0071549C = -1;
    data_00715490 = 1;
    s32 i = 0;
    if ((s32&)data_006B2DD4 != -1) {
        do {
            s32 entry = (i << 4) + (s32)data_006B2DD4;
            i++;
            s32 v4 = field<s32>(entry, 0x0);
            s32 v5 = v4 * 3;
            data_0079E190[v5] = field<s32>(entry, 0x4);
            s32 v6 = (v5 << 2) + (s32)data_0079E190;
            field<s32>(v6, 0x4) = field<s32>(entry, 0x8);
            field<s32>(v6, 0x8) = field<s32>(entry, 0xC);
        } while (((s32*)&data_006B2DD4)[i * 4] != -1);
    }
    s32 j = 0;
    if ((s32&)data_006B4074 != -1) {
        do {
            s32 v7 = (j << 3) + (s32)data_006B4074;
            j++;
            sRegisterNumbers[field<s32>(v7, 0x0)] = field<s32>(v7, 0x4);
        } while (((s32*)&data_006B4074)[j * 2] != -1);
    }
    nngx::ProgramState* programState2 = sProgramState;
    programState2->mRegisters[41] = 0x1000;
    s32 v8 = 0x16DA | 0xF >> 2;
    programState2->mRegisterMasks[41] = 2;
    s32 v9 = v8 ^ 0xF >> 1;
    programState2->mRegisters[42] = 0;
    field<u8>(programState2, v8) = 0xF;
    s32 v10 = 0x16DA ^ 0xF >> 1;
    programState2->mRegisters[43] = 0;
    field<u8>(programState2, v9) = 0xF;
    programState2->mRegisters[44] = 9;
    s32 v11 = v10 ^ 0xF >> 2;
    field<u8>(programState2, v10) = 0xF;
    programState2->mRegisters[45] = 0;
    field<u8>(programState2, v11) = 0xF;
    s32 v12 = v10 + (0xF >> 2);
    programState2->mRegisters[46] = 0;
    field<u8>(programState2, (v9 | 0xF)) = 0xF;
    programState2->mRegisters[47] = 0;
    field<u8>(programState2, v12) = 0xF;
    programState2->mRegisters[48] = 0x1C00301;
    field<u8>(programState2, v11 + (0xF >> 2)) = 0xF;
    programState2->mRegisters[49] = (s32)(s32)0xE0C08000;
    field<u8>(programState2, (v9 | 0xF) + (0xF >> 2)) = 0xF;
    field<s32>(programState2, v12 - 0x274) = 0x3C00;
    s32 v13 = (v9 | 0xF) - 0x15;
    field<u8>(programState2, (v9 | 0xF) + 0x2D) = 0xF;
    programState2->mRegisters[25] = 0;
    s32 v14 = v13 | 0xF >> 2;
    field<u8>(programState2, v13) = 0xF;
    programState2->mRegisters[26] = 0x1F1F1F1F;
    field<u8>(programState2, v14) = 0xF;
    programState2->mRegisters[27] = 0x1F1F1F1F;
    field<u8>(programState2, (v14 ^ 0xF >> 1)) = 0xF;
    programState2->mRegisters[28] = 0x1F1F1F1F;
    programState2->mRegisterMasks[28] = 0xF;
    programState2->mRegisters[29] = 0x1F1F1F1F;
    programState2->mRegisterMasks[29] = 0xF;
    programState2->mRegisters[30] = 0x1F1F1F1F;
    programState2->mRegisterMasks[30] = 0xF;
    s32 k = 0x5C;
    s32 v15 = v14 + 5 | v14 + 5 >> 0xB;
    programState2->mRegisters[31] = 0x1F1F1F1F;
    field<u8>(programState2, v14 + 0x5) = 0xF;
    programState2->mRegisters[32] = 0x1F1F1F1F;
    programState2->mRegisterMasks[32] = 0xF;
    programState2->mRegisters[39] = 1;
    programState2->mRegisterMasks[39] = 0xF;
    programState2->mRegisters[23] = 0xBF0000;
    programState2->mRegisterMasks[23] = 0xF;
    programState2->mRegisters[24] = 0;
    programState2->mRegisterMasks[24] = 0xF;
    programState2->mRegisters[33] = 0;
    s32 v16 = v15 | 0xF >> 2;
    field<u8>(programState2, v15) = 0xF;
    programState2->mRegisters[34] = 0;
    field<u8>(programState2, v16) = 0xF;
    programState2->mRegisters[35] = 0;
    s32 v17 = v15 ^ 0xF >> 1;
    field<u8>(programState2, (v16 ^ 0xF >> 1)) = 0xF;
    programState2->mRegisters[36] = 0;
    field<u8>(programState2, v17) = 0xF;
    programState2->mRegisters[37] = 0;
    field<u8>(programState2, (v17 ^ 0xF >> 2)) = 0xF;
    do {
        s32 v18 = k;
        if (v18 != 0x8D) {
            if (v18 > 0x8D) {
                s32 v19 = k;
                if (v19 == 0xA3) goto L168;
                if (v19 > 0xA3) {
                    s32 v20 = k;
                    if (v20 == 0xAE) goto L168;
                    if (v20 > 0xAE) {
                        if (k != 0xB0) {
                            if (k == 0xB1) goto L173;
                            if (k == 0xB3) goto L15F;
                            goto LDD;
                        }
                    } else if (k != 0xA5) {
                        if (k == 0xA6) goto L173;
                        if (k != 0xA8) goto LDD;
                        goto L15F;
                    }
                } else {
                    s32 v21 = k;
                    if (v21 == 0x98) goto L168;
                    if (v21 > 0x98) {
                        if (k != 0x9A) {
                            if (k == 0x9B) goto L173;
                            if (k != 0x9D) goto LDD;
                            goto L15F;
                        }
                    } else if (k != 0x8F) {
                        if (k == 0x90) goto L173;
                        if (k != 0x92) goto LDD;
                        goto L15F;
                    }
                }
            } else {
                s32 v22 = k;
                if (v22 == 0x77) goto L168;
                if (v22 > 0x77) {
                    s32 v23 = k;
                    if (v23 == 0x82) goto L168;
                    if (v23 > 0x82) {
                        if (k != 0x84) {
                            if (k == 0x85) goto L173;
                            if (k != 0x87) goto LDD;
                            goto L15F;
                        }
                    } else if (k != 0x79) {
                        if (k == 0x7A) goto L173;
                        if (k != 0x7C) goto LDD;
                        goto L15F;
                    }
                } else {
                    s32 v24 = k;
                    if (v24 == 0x6C) goto L168;
                    if (v24 > 0x6C) {
                        if (k != 0x6E) {
                            if (k == 0x6F) goto L173;
                            if (k != 0x71) goto LDD;
                            goto L15F;
                        }
                    } else {
                        if (k == 0x61) goto L168;
                        if (k != 0x63) {
                            if (k == 0x64) goto L173;
                            if (k != 0x66) goto LDD;
                            goto L15F;
                        }
                    }
                }
            }
            value = 0x800;
            goto L160;
        L173:;
            programState2->mRegisters[k] = 1;
            programState2->mRegisterMasks[k] = 0xF;
            goto LE5;
        LDD:;
            programState2->mRegisters[k] = 0;
            programState2->mRegisterMasks[k] = 0xF;
            goto LE5;
        L15F:;
            value = 0x3F000;
        L160:;
            programState2->mRegisters[k] = value;
            programState2->mRegisterMasks[k] = 0xF;
            goto LE5;
        }
    L168:;
        programState2->mRegisters[k] = 0x3C00;
        programState2->mRegisterMasks[k] = 0xF;
    LE5:;
        k++;
    } while ((u32)k <= 0xB3);
    programState2->mRegisters[94] = 0xCC330CC;
    programState2->mRegisterMasks[94] = 0xF;
    programState2->mRegisters[180] = 0xA0280A;
    programState2->mRegisterMasks[180] = 0xF;
    programState2->mRegisters[181] = 0;
    programState2->mRegisterMasks[181] = 0xF;
    programState2->mRegisters[184] = 1;
    programState2->mRegisterMasks[184] = 0xF;
    programState2->mRegisters[182] = (s32)(s32)0x88000400;
    programState2->mRegisterMasks[182] = 0xF;
    programState2->mRegisters[183] = -1;
    programState2->mRegisterMasks[183] = 0xF;
    programState2->mRegisters[186] = 0;
    programState2->mRegisterMasks[186] = 0xF;
    programState2->mRegisters[187] = 0;
    programState2->mRegisterMasks[187] = 0xF;
    programState2->mRegisters[185] = 0x2222222;
    programState2->mRegisterMasks[185] = 0xF;
    programState2->mRegisters[188] = 0;
    programState2->mRegisterMasks[188] = 0xF;
    programState2->mRegisters[80] = 0;
    programState2->mRegisterMasks[80] = 0xF;
    programState2->mRegisters[81] = 0;
    programState2->mRegisterMasks[81] = 0xF;
    programState2->mRegisters[82] = 0x3C00;
    programState2->mRegisterMasks[82] = 0xF;
    s32 v26 = 0x1703 ^ 0x1454 >> 0xA;
    programState2->mRegisters[85] = 0;
    field<u8>(programState2, v26) = 0xF;
    programState2->mRegisters[86] = 0;
    field<u8>(programState2, (v26 | 0x1454 >> 0xA)) = 0xF;
    programState2->mRegisters[87] = 0x100;
    programState2->mRegisterMasks[87] = 0xF;
    programState2->mRegisters[88] = 0xA00;
    programState2->mRegisterMasks[88] = 7;
    programState2->mRegisters[83] = 0x3C00;
    programState2->mRegisterMasks[83] = 0xF;
    programState2->mRegisters[89] = 0xE40100;
    field<u8>(programState2, (0x1704 ^ 0xE40100 >> 0x14)) = 0xD;
    programState2->mRegisters[90] = 16;
    field<u8>(programState2, (0x1704 ^ 0x3C00 >> 0xA)) = 0xF;
    s32 m = 0;
    s32 n = 0x1E;
    s32* register5 = &programState2->mRegisters[50];
    u8* registerMask = &programState2->mRegisterMasks[50];
L1F1:;
    for (;;) {
        *register5 = 0xEEE0EEE;
    L1F4:;
        for (;;) {
            *registerMask = 0xF;
            for (;;) {
                n--;
                register5 = &register5[1];
                registerMask = &registerMask[1];
                m++;
                if (n == 0) break;
                if (m == 0) goto L1F1;
                if (m == 5 || m == 0xA || m == 0xF || m == 0x14 || m == 0x19) {
                    *register5 = 0xEEE0EEE | 0xEEE0EEE >> 1;
                    goto L1F4;
                }
                *register5 = 0;
                *registerMask = 0xF;
            }
            programState2->mRegisters[84] = 0;
            programState2->mRegisterMasks[84] = 0xF;
            memcpy((void*)programState2->mSavedRegisters, (void*)programState2->mRegisters, 0x2F4);
            programState = sProgramState;
            memcpy((void*)programState->mSavedRegisterMasks, (void*)programState->mRegisterMasks, 0xBD);
            listIndex = 0;
            data_0079F270[0] = 0;
            data_0079F274 = 0;
            data_0079F278 = 0;
            data_0079F27C = 0;
            data_0079F280 = 0;
            data_0079F284 = 0;
            if (data_007154A0[0] != 0xBD) {
            L1A8_1:;
                do {
                    s32 registerIndex = data_007154A0[listIndex];
                    listIndex++;
                    data_0079F270[(registerIndex >> 5)] = data_0079F270[(registerIndex >> 5)] | lsl(1, registerIndex & 0x1F);
                } while (data_007154A0[listIndex] != 0xBD);
            }
            data_0079F288[0] = 0;
            data_0079F28C = 0;
            data_0079F290 = 0;
            data_0079F294 = 0;
            data_0079F298 = 0;
            data_0079F29C = 0;
            list2Index = 0;
            if (data_00715500[0] != 0xBD) {
            L1C0:;
                do {
                    s32 register2 = data_00715500[list2Index];
                    list2Index++;
                    data_0079F288[(register2 >> 5)] = data_0079F288[(register2 >> 5)] | lsl(1, register2 & 0x1F);
                } while (data_00715500[list2Index] != 0xBD);
            }
            list3Index = 0;
            if (data_00715518[0] != 0xBD) {
            L1CF:;
                do {
                    s32 register3 = data_00715518[list3Index];
                    list3Index++;
                    data_0079F288[(register3 >> 5)] = data_0079F288[(register3 >> 5)] | lsl(1, register3 & 0x1F);
                } while (data_00715518[list3Index] != 0xBD);
            }
            data_0079F2A0[0] = 0;
            data_0079F2A4 = 0;
            data_0079F2A8 = 0;
            data_0079F2AC = 0;
            data_0079F2B0 = 0;
            data_0079F2B4 = 0;
            list4Index = 0;
            if (data_00715530[0] != 0xBD) {
            L1E3_1:;
                do {
                    s32 register4 = data_00715530[list4Index];
                    list4Index++;
                    data_0079F2A0[(register4 >> 5)] = data_0079F2A0[(register4 >> 5)] | lsl(1, register4 & 0x1F);
                } while (data_00715530[list4Index] != 0xBD);
            }
            return 0;
        }
        programState2->mRegisters[84] = 0;
        programState2->mRegisterMasks[84] = 0xF;
        memcpy((void*)programState2->mSavedRegisters, (void*)programState2->mRegisters, 0x2F4);
        programState = sProgramState;
        memcpy((void*)programState->mSavedRegisterMasks, (void*)programState->mRegisterMasks, 0xBD);
        listIndex = 0;
        data_0079F270[0] = 0;
        data_0079F274 = 0;
        data_0079F278 = 0;
        data_0079F27C = 0;
        data_0079F280 = 0;
        data_0079F284 = 0;
        if (data_007154A0[0] != 0xBD) goto L1A8_1;
        data_0079F288[0] = 0;
        data_0079F28C = 0;
        data_0079F290 = 0;
        data_0079F294 = 0;
        data_0079F298 = 0;
        data_0079F29C = 0;
        list2Index = 0;
        if (data_00715500[0] != 0xBD) goto L1C0;
        list3Index = 0;
        if (data_00715518[0] != 0xBD) goto L1CF;
        data_0079F2A0[0] = 0;
        data_0079F2A4 = 0;
        data_0079F2A8 = 0;
        data_0079F2AC = 0;
        data_0079F2B0 = 0;
        data_0079F2B4 = 0;
        list4Index = 0;
        if (data_00715530[0] != 0xBD) goto L1E3_1;
        return 0;
    }
    programState2->mRegisters[84] = 0;
    programState2->mRegisterMasks[84] = 0xF;
    memcpy((void*)programState2->mSavedRegisters, (void*)programState2->mRegisters, 0x2F4);
    programState = sProgramState;
    memcpy((void*)programState->mSavedRegisterMasks, (void*)programState->mRegisterMasks, 0xBD);
    listIndex = 0;
    data_0079F270[0] = 0;
    data_0079F274 = 0;
    data_0079F278 = 0;
    data_0079F27C = 0;
    data_0079F280 = 0;
    data_0079F284 = 0;
    if (data_007154A0[0] != 0xBD) goto L1A8_1;
    data_0079F288[0] = 0;
    data_0079F28C = 0;
    data_0079F290 = 0;
    data_0079F294 = 0;
    data_0079F298 = 0;
    data_0079F29C = 0;
    list2Index = 0;
    if (data_00715500[0] != 0xBD) goto L1C0;
    list3Index = 0;
    if (data_00715518[0] != 0xBD) goto L1CF;
    data_0079F2A0[0] = 0;
    data_0079F2A4 = 0;
    data_0079F2A8 = 0;
    data_0079F2AC = 0;
    data_0079F2B0 = 0;
    data_0079F2B4 = 0;
    list4Index = 0;
    if (data_00715530[0] != 0xBD) goto L1E3_1;
    return 0;
}

void nngx::initializeRegisters(s32* dirtyFlags)
{
    *dirtyFlags = 0x40000;
    s32 dirtyFlags2 = *dirtyFlags;
    s32 index = 1;
    do {
        s32 flags = data_006B46E4[index];
        s32 flagList = (index << 2) + (s32)data_006B46E4;
        index += 2;
        *dirtyFlags = dirtyFlags2 | flags;
        dirtyFlags2 = dirtyFlags2 | flags | field<s32>(flagList, 0x4);
        *dirtyFlags = dirtyFlags2;
    } while (index < 0x13);
    sBlendRegister = 0x1010000;
    sDepthColorMaskRegister = 0x1F40;
    sStencilTestRegister = (s32)(s32)0xFF00FF10;
    data_007157C0 = 3;
    sEarlyDepthDataRegister = 0xFFFFFF;
    data_007157B4 = 0;
    data_007157B8 = 3;
    data_007157BC = 0;
    data_007157C8 = 0x3000000;
    nngx::writeInitialRegisters();
}

void nngx::writeInitialRegisters()
{
    void* zeros;
    nngx::Command* command;
    nngx::Command* command2 = sCurrentCommand;
    if (command2 < sCommandBufferEnd) {
        command2->mHeader = 0x10245;
        command2->mValue = 1;
        sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
    }
    nngx::Command* command3 = sCurrentCommand;
    if (command3 < sCommandBufferEnd) {
        command3->mHeader = 0x10244;
        command3->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
    }
    nngx::Command* command4 = sCurrentCommand;
    if (command4 < sCommandBufferEnd) {
        command4->mHeader = 0x80289;
        command4->mValue = (s32)(s32)0x80000000;
        sCurrentCommand = (nngx::Command*)((u8*)command4 + 0x8);
    }
    nngx::Command* command5 = sCurrentCommand;
    if (command5 < sCommandBufferEnd) {
        command5->mHeader = 0xB0229;
        command5->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command5 + 0x8);
    }
    nngx::Command* command6 = sCurrentCommand;
    if (command6 >= sCommandBufferEnd) {
        command = command6;
    } else {
        command = (nngx::Command*)((u8*)command6 + 0x8);
        command6->mHeader = 0xF0252;
        command6->mValue = 0;
        sCurrentCommand = command;
    }
    if (command < sCommandBufferEnd) {
        command->mHeader = 0xF0251;
        command->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
    }
    nngx::Command* command7 = sCurrentCommand;
    if (command7 < sCommandBufferEnd) {
        command7->mHeader = 0xF0254;
        command7->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command7 + 0x8);
    }
    nngx::Command* command8 = sCurrentCommand;
    if (command8 < sCommandBufferEnd) {
        command8->mHeader = 0x10253;
        command8->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command8 + 0x8);
    }
    nngx::Command* command9 = sCurrentCommand;
    if (command9 < sCommandBufferEnd) {
        command9->mHeader = 0xF0242;
        command9->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command9 + 0x8);
    }
    nngx::Command* command10 = sCurrentCommand;
    if (command10 < sCommandBufferEnd) {
        command10->mHeader = 0xF024A;
        command10->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command10 + 0x8);
    }
    nngx::Command* command11 = sCurrentCommand;
    if (command11 < sCommandBufferEnd) {
        command11->mHeader = 0x5025E;
        command11->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command11 + 0x8);
    }
    nngx::fillRegisters(0x101, 7, 0);
    nngx::Command* command12 = sCurrentCommand;
    if (command12 < sCommandBufferEnd) {
        command12->mHeader = 0xF011F;
        command12->mValue = 0x10140;
        sCurrentCommand = (nngx::Command*)((u8*)command12 + 0x8);
    }
    nngx::Command* command13 = sCurrentCommand;
    if (command13 < sCommandBufferEnd) {
        command13->mHeader = 0xF0100;
        command13->mValue = 0xE40100;
        sCurrentCommand = (nngx::Command*)((u8*)command13 + 0x8);
    }
    nngx::Command* command14 = sCurrentCommand;
    if (command14 < sCommandBufferEnd) {
        command14->mHeader = 0xF0101;
        command14->mValue = 0x1010000;
        sCurrentCommand = (nngx::Command*)((u8*)command14 + 0x8);
    }
    nngx::Command* command15 = sCurrentCommand;
    if (command15 < sCommandBufferEnd) {
        command15->mHeader = 0xF0107;
        command15->mValue = 0x1F40;
        sCurrentCommand = (nngx::Command*)((u8*)command15 + 0x8);
    }
    nngx::Command* command16 = sCurrentCommand;
    if (command16 < sCommandBufferEnd) {
        command16->mHeader = 0xF0105;
        command16->mValue = (s32)(s32)0xFF00FF10;
        sCurrentCommand = (nngx::Command*)((u8*)command16 + 0x8);
    }
    nngx::Command* command17 = sCurrentCommand;
    if (command17 < sCommandBufferEnd) {
        command17->mHeader = 0x10061;
        command17->mValue = 3;
        sCurrentCommand = (nngx::Command*)((u8*)command17 + 0x8);
    }
    nngx::Command* command18 = sCurrentCommand;
    if (command18 < sCommandBufferEnd) {
        command18->mHeader = 0x10062;
        command18->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command18 + 0x8);
    }
    nngx::Command* command19 = sCurrentCommand;
    if (command19 < sCommandBufferEnd) {
        command19->mHeader = 0xF0065;
        command19->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command19 + 0x8);
    }
    nngx::Command* command20 = sCurrentCommand;
    if (command20 < sCommandBufferEnd) {
        command20->mHeader = 0xF0066;
        command20->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command20 + 0x8);
    }
    nngx::Command* command21 = sCurrentCommand;
    if (command21 < sCommandBufferEnd) {
        command21->mHeader = 0xF0067;
        command21->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command21 + 0x8);
    }
    nngx::Command* command22 = sCurrentCommand;
    if (command22 < sCommandBufferEnd) {
        command22->mHeader = 0x10118;
        command22->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command22 + 0x8);
    }
    nngx::Command* command23 = sCurrentCommand;
    if (command23 < sCommandBufferEnd) {
        command23->mHeader = 0xF011B;
        command23->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command23 + 0x8);
    }
    nngx::Command* command24 = sCurrentCommand;
    if (command24 < sCommandBufferEnd) {
        command24->mHeader = 0x7006A;
        command24->mValue = 0xFFFFFF;
        sCurrentCommand = (nngx::Command*)((u8*)command24 + 0x8);
    }
    nngx::Command* command25 = sCurrentCommand;
    if (command25 < sCommandBufferEnd) {
        command25->mHeader = 0xF0102;
        command25->mValue = 3;
        sCurrentCommand = (nngx::Command*)((u8*)command25 + 0x8);
    }
    nngx::Command* command26 = sCurrentCommand;
    if (command26 < sCommandBufferEnd) {
        command26->mHeader = 0x80126;
        command26->mValue = 0x3000000;
        sCurrentCommand = (nngx::Command*)((u8*)command26 + 0x8);
    }
    nngx::fillRegisters(64, 16, 0);
    nngx::fillRegisters(0x50, 7, 0x1F1F1F1F);
    nngx::Command* command27 = sCurrentCommand;
    if (command27 < sCommandBufferEnd) {
        command27->mHeader = 0xF0058;
        command27->mValue = 0x100;
        sCurrentCommand = (nngx::Command*)((u8*)command27 + 0x8);
    }
    nngx::Command* command28 = sCurrentCommand;
    if (command28 < sCommandBufferEnd) {
        command28->mHeader = 0xF004C;
        command28->mValue = 1;
        sCurrentCommand = (nngx::Command*)((u8*)command28 + 0x8);
    }
    nngx::Command* command29 = sCurrentCommand;
    if (command29 < sCommandBufferEnd) {
        command29->mHeader = 0xF006F;
        command29->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command29 + 0x8);
    }
    nngx::Command* command30 = sCurrentCommand;
    if (command30 < sCommandBufferEnd) {
        command30->mHeader = 0x20060;
        command30->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command30 + 0x8);
    }
    nngx::Command* command31 = sCurrentCommand;
    if (command31 < sCommandBufferEnd) {
        command31->mHeader = 0xC0069;
        command31->mValue = 0x20000;
        sCurrentCommand = (nngx::Command*)((u8*)command31 + 0x8);
    }
    nngx::Command* command32 = sCurrentCommand;
    if (command32 < sCommandBufferEnd) {
        command32->mValue = 0xF;
        command32->mHeader = 0xF0113;
        sCurrentCommand = (nngx::Command*)((u8*)command32 + 0x8);
    }
    nngx::Command* command33 = sCurrentCommand;
    if (command33 < sCommandBufferEnd) {
        command33->mValue = 0xF;
        command33->mHeader = 0xF0112;
        sCurrentCommand = (nngx::Command*)((u8*)command33 + 0x8);
    }
    nngx::Command* command34 = sCurrentCommand;
    if (command34 < sCommandBufferEnd) {
        command34->mHeader = 0xF0114;
        command34->mValue = 3;
        sCurrentCommand = (nngx::Command*)((u8*)command34 + 0x8);
    }
    nngx::Command* command35 = sCurrentCommand;
    if (command35 < sCommandBufferEnd) {
        command35->mHeader = 0xF0115;
        command35->mValue = 3;
        sCurrentCommand = (nngx::Command*)((u8*)command35 + 0x8);
    }
    for (s32 i = 0; i < 7; i++) {
        nngx::Command* command36 = sCurrentCommand;
        if (command36 < sCommandBufferEnd) {
            command36->mValue = i << 8;
            command36->mHeader = 0xF01C5;
            sCurrentCommand = (nngx::Command*)((u8*)command36 + 0x8);
        }
        for (s32 v = 0; v < 0x100; v += 8) {
            nngx::fillRegisters(0x1C8, 8, 0);
        }
    }
    nngx::Command* command37 = sCurrentCommand;
    if (command37 < sCommandBufferEnd) {
        command37->mHeader = 0xF0290;
        command37->mValue = (s32)(s32)0x80000000;
        sCurrentCommand = (nngx::Command*)((u8*)command37 + 0x8);
    }
    for (s32 v2 = 0; v2 < 0x60; v2 += 2) {
        nngx::fillRegisters(0x291, 8, 0);
    }
    void* allocator = sAllocator;
    if (!allocator) {
        zeros = NULL;
    } else {
        zeros = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x4000);
    }
    __aeabi_memclr(zeros, 0x4000);
    nngx::Command* command38 = sCurrentCommand;
    if (command38 < sCommandBufferEnd) {
        command38->mHeader = 0xF02CB;
        command38->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command38 + 0x8);
    }
    nngx::writeRegisters(0x2CC, 0x200, zeros);
    nngx::Command* command39 = sCurrentCommand;
    if (command39 < sCommandBufferEnd) {
        command39->mHeader = 0xF029B;
        command39->mValue = 0x200;
        sCurrentCommand = (nngx::Command*)((u8*)command39 + 0x8);
    }
    nngx::writeRegisters(0x29C, 0xE00, zeros);
    nngx::Command* command40 = sCurrentCommand;
    if (command40 < sCommandBufferEnd) {
        command40->mHeader = 0xF02BF;
        command40->mValue = 0;
        sCurrentCommand = (nngx::Command*)((u8*)command40 + 0x8);
    }
    void* deallocator = sDeallocator;
    if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x100, 0, (s32)zeros);
    for (s32 j = 0; j < 4; j++) {
        nngx::Command* command41 = sCurrentCommand;
        if (command41 < sCommandBufferEnd) {
            command41->mHeader = j + 0x2B1 | 0xF0000;
            command41->mValue = 0;
            sCurrentCommand = (nngx::Command*)((u8*)command41 + 0x8);
        }
    }
    nngx::fillRegisters(0x28B, 2, -1);
    nngx::fillRegisters(0x205, 0x24, 0);
    nngx::Command* command42 = sCurrentCommand;
    if (command42 < sCommandBufferEnd) {
        command42->mHeader = 0xF01D4;
        command42->mValue = 1;
        sCurrentCommand = (nngx::Command*)((u8*)command42 + 0x8);
    }
    nngx::Command* command43 = sCurrentCommand;
    if (command43 < sCommandBufferEnd) {
        command43->mHeader = 0xF00AE;
        command43->mValue = (s32)(s32)0xFEFCF8F0;
        sCurrentCommand = (nngx::Command*)((u8*)command43 + 0x8);
    }
    nngx::ProgramState* programState = sProgramState;
    for (s32 k = 0; k < 0xBD; k++) {
        u8* p2 = &programState->mRegisterMasks[k];
        if (*p2 != 0) {
            nngx::Command* command44 = sCurrentCommand;
            if (sCommandBufferEnd > command44) {
                command44->mValue = programState->mRegisters[k];
                sCurrentCommand = (nngx::Command*)&command44->mHeader;
                command44->mHeader = sRegisterNumbers[k] | *p2 << 16;
                sCurrentCommand = (nngx::Command*)((u8*)command44 + 0x8);
            }
        }
    }
}

s32 nngx::initializeState(nngx::GlState* state)
{
    sGlState = state;
    __aeabi_memclr(state, 0x868);
    nngx::GlState* glState = sGlState;
    glState->unk18 = 0;
    glState->unk19 = 0;
    glState->unk10 = 4;
    glState->unk14 = 4;
    glState->unk1A = 1;
    glState->unk1B = 0;
    glState->unk1C = 0;
    glState->unk30 = 0;
    glState->unk20 = 0;
    glState->unk24 = 0;
    glState->unk28 = 0;
    glState->unk2C = 0;
    glState->unk3C = 0;
    glState->mFrontFace = 0x901;
    glState->mCullFaceMode = 0x405;
    glState->unk40 = 0.0f;
    glState->unk44 = 0.0f;
    glState->unk54 = 0;
    glState->unk4C = 0.0f;
    glState->unk50 = 1.0f;
    glState->unk48 = 0.0f;
    glState->unk58 = 0;
    glState->unk5C = NULL;
    glState->unk68 = NULL;
    field<u8>(glState, 0x104) = 0;
    field<u8>(glState, 0x107) = 0;
    glState->unk74.mDirectoryEntries.mSize = 0;
    glState->unk60 = NULL;
    glState->unk6C = NULL;
    field<u8>(glState, 0x105) = 0;
    field<u8>(glState, 0x108) = 0;
    glState->unk74.mDirectoryEntries.mArchive = NULL;
    glState->unk64 = NULL;
    glState->unk70 = NULL;
    field<u8>(glState, 0x106) = 0;
    field<u8>(glState, 0x109) = 0;
    glState->unk74.mDirectoryEntries.mOffset = 0;
    __aeabi_memclr(&glState->unk74, 128);
    nngx::GlState* glState2 = sGlState;
    s32 i = 0;
    s32 j = 16;
    glState2->unk74.mDirectoryEntries.mMemory = NULL;
    do {
        s32 v5 = (s32)((u8*)glState2 + i * 16);
        j--;
        field<f32>(v5, 0x2A0) = 0.0f;
        field<f32>(v5, 0x2A4) = 1.0f;
        i++;
        field<f32>(v5, 0x29C) = 0.0f;
        field<f32>(v5, 0x298) = 0.0f;
    } while (j != 0);
    do {
        s32 v6 = (s32)((u8*)glState2 + j * 16);
        s32 v7 = field<s32>(v6, 0x298);
        s32 v8 = v7 & 0x7FFFFFFF;
        if (v8 != 0) v8 = (s32)((u32)(v7 << 1) >> 0x18) - 64;
        s32 v9 = field<s32>(v6, 0x29C);
        s32 v10 = v8 >= 0 ? (s32)((u32)(v7 << 9) >> 16 | v8 << 16 | (u32)v7 >> 0x1F << 0x17) : (s32)((u32)v7 >> 0x1F << 0x17);
        s32 v11 = v9 & 0x7FFFFFFF;
        if (v11 != 0) v11 = (s32)((u32)(v9 << 1) >> 0x18) - 64;
        s32 v12 = field<s32>(v6, 0x2A0);
        s32 v13 = v11 >= 0 ? (s32)((u32)(v9 << 9) >> 16 | v11 << 16 | (u32)v9 >> 0x1F << 0x17) : (s32)((u32)v9 >> 0x1F << 0x17);
        s32 v14 = v12 & 0x7FFFFFFF;
        if (v14 != 0) v14 = (s32)((u32)(v12 << 1) >> 0x18) - 64;
        s32 v15 = field<s32>(v6, 0x2A4);
        s32 v16 = v14 >= 0 ? (s32)((u32)(v12 << 9) >> 16 | v14 << 16 | (u32)v12 >> 0x1F << 0x17) : (s32)((u32)v12 >> 0x1F << 0x17);
        s32 v17 = v15 & 0x7FFFFFFF;
        if (v17 != 0) v17 = (s32)((u32)(v15 << 1) >> 0x18) - 64;
        s32 v18 = v17;
        if (v18 >= 0) v17 = (u32)(v15 << 9) >> 16 | v17 << 16;
        s32 v19 = (s32)((u8*)glState2 + j * 12 + 0x398);
        j++;
        field<s32>(v19, 0x0) = (u32)v16 >> 16 | (v18 >= 0 ? (s32)(v17 | (u32)v15 >> 0x1F << 0x17) : (s32)((u32)v15 >> 0x1F << 0x17)) << 8;
        field<s32>(v19, 0x4) = (u32)(v13 << 8) >> 16 | v16 << 16;
        field<s32>(v19, 0x8) = v10 | v13 << 0x18;
    } while (j < 16);
    s32 k = 0;
    s32 m = 16;
    do {
        m--;
        s32 v20 = (s32)((u8*)glState2 + k * 24);
        k++;
        field<u8>(v20, 0x46D) = 0;
        field<s32>(v20, 0x468) = 0;
        field<s32>(v20, 0x45C) = 4;
        field<s32>(v20, 0x460) = 0x1406;
    } while (m != 0);
    glState2->mElementBufferId = 0;
    glState2->unk5DC = 0;
    field<s32>(glState2, 0x5E0) = 0;
    field<u8>(glState2, 0x648) = 0;
    field<s32>(glState2, 0x5E4) = 0;
    field<s32>(glState2, 0x5E8) = 0;
    field<s32>(glState2, 0x5EC) = 0;
    field<s32>(glState2, 0x5F0) = 0;
    field<u8>(glState2, 0x649) = 0;
    field<s32>(glState2, 0x5F4) = 0x207;
    field<f32>(glState2, 0x5F8) = 0.0f;
    field<u8>(glState2, 0x64A) = 0;
    field<s32>(glState2, 0x5FC) = 0x207;
    field<s32>(glState2, 0x600) = 0;
    field<s32>(glState2, 0x608) = 0x1E00;
    field<s32>(glState2, 0x604) = -1;
    field<s32>(glState2, 0x60C) = 0x1E00;
    s32 v21 = 0x207 & ~(0x1E00 >> 8);
    field<s32>(glState2, 0x610) = 0x1E00;
    field<u8>(glState2, 0x64B) = 0;
    field<s32>(glState2, 0x614) = v21;
    field<u8>(glState2, 0x64F) = 0;
    field<s32>(glState2, 0x650) = v21;
    field<u8>(glState2, 0x64C) = 0;
    field<s32>(glState2, 0x618) = 1;
    field<s32>(glState2, 0x61C) = 1;
    field<s32>(glState2, 0x620) = 0;
    field<s32>(glState2, 0x624) = 0;
    field<u8>(glState2, 0x64D) = 0;
    field<s32>(glState2, 0x628) = 0x8006;
    field<s32>(glState2, 0x62C) = 0x8006;
    field<s32>(glState2, 0x640) = 0x1503;
    field<s32>(glState2, 0x644) = 0x6030;
    field<f32>(glState2, 0x63C) = 0.0f;
    field<f32>(glState2, 0x638) = 0.0f;
    field<f32>(glState2, 0x634) = 0.0f;
    field<f32>(glState2, 0x630) = 0.0f;
    field<u8>(glState2, 0x658) = 1;
    field<s32>(glState2, 0x65C) = -1;
    field<s32>(glState2, 0x678) = 0;
    field<f32>(glState2, 0x670) = 1.0f;
    field<s32>(glState2, 0x67C) = 0xFFFFFF;
    field<s32>(glState2, 0x680) = 0xFFFFFF >> 8;
    field<s32>(glState2, 0x674) = 0xFFFFFF;
    field<u8>(glState2, 0x657) = 1;
    field<u8>(glState2, 0x656) = 1;
    field<u8>(glState2, 0x655) = 1;
    field<u8>(glState2, 0x654) = 1;
    field<f32>(glState2, 0x66C) = 0.0f;
    field<f32>(glState2, 0x668) = 0.0f;
    field<f32>(glState2, 0x664) = 0.0f;
    field<f32>(glState2, 0x660) = 0.0f;
    field<s32>(glState2, 0x684) = 0;
    field<u8>(glState2, 0x690) = 0;
    field<u8>(glState2, 0x691) = 0;
    field<u8>(glState2, 0x692) = 0;
    field<u8>(glState2, 0x693) = 0;
    field<s32>(glState2, 0x698) = 0;
    field<s32>(glState2, 0x69C) = 0;
    field<s32>(glState2, 0x68C) = 3;
    field<s32>(glState2, 0x688) = 0;
    glState2->mElementSource = 0;
    glState2->mElementAddress = 0;
    field<s32>(glState2, 0x6E4) = 0;
    glState2->mVertexStrides[0] = 0;
    glState2->mVertexStrides[1] = 0;
    glState2->mVertexStrides[2] = 0;
    glState2->mVertexStrides[3] = 0;
    glState2->mVertexStrides[4] = 0;
    glState2->mVertexStrides[5] = 0;
    glState2->mVertexStrides[6] = 0;
    glState2->mVertexStrides[7] = 0;
    glState2->mVertexStrides[8] = 0;
    glState2->mVertexStrides[9] = 0;
    glState2->mVertexStrides[10] = 0;
    glState2->mVertexStrides[11] = 0;
    glState2->mVertexStrides[12] = 0;
    glState2->mVertexStrides[13] = 0;
    glState2->mVertexStrides[14] = 0;
    glState2->mVertexStrides[15] = 0;
    glState2->mVertexSources[0] = 0;
    glState2->mVertexSources[1] = 0;
    glState2->mVertexSources[2] = 0;
    glState2->mVertexSources[3] = 0;
    glState2->mVertexSources[4] = 0;
    glState2->mVertexSources[5] = 0;
    glState2->mVertexSources[6] = 0;
    glState2->mVertexSources[7] = 0;
    glState2->mVertexSources[8] = 0;
    glState2->mVertexSources[9] = 0;
    glState2->mVertexSources[10] = 0;
    glState2->mVertexSources[11] = 0;
    glState2->mVertexSources[12] = 0;
    glState2->mVertexSources[13] = 0;
    glState2->mVertexSources[14] = 0;
    glState2->mVertexSources[15] = 0;
    glState2->mVertexAddresses[0] = 0;
    glState2->mVertexAddresses[1] = 0;
    glState2->mVertexAddresses[2] = 0;
    glState2->mVertexAddresses[3] = 0;
    glState2->mVertexAddresses[4] = 0;
    glState2->mVertexAddresses[5] = 0;
    glState2->mVertexAddresses[6] = 0;
    glState2->mVertexAddresses[7] = 0;
    glState2->mVertexAddresses[8] = 0;
    glState2->mVertexAddresses[9] = 0;
    glState2->mVertexAddresses[10] = 0;
    glState2->mVertexAddresses[11] = 0;
    glState2->mVertexAddresses[12] = 0;
    glState2->mVertexAddresses[13] = 0;
    glState2->mVertexAddresses[14] = 0;
    glState2->mVertexAddresses[15] = 0;
    glState2->mTextureUnitConfig = 0;
    glState2->unk81C = 0;
    field<s32>(glState2, 0x820) = 0;
    field<s32>(glState2, 0x824) = 0;
    __aeabi_memset((u8*)glState2 + 0x828, 64, 0xFF);
    return 0;
}

// The defaults are what is bound when a program binds texture 0.
s32 nngx::initializeTextures(nngx::TextureState* state)
{
    void* p;
    nngx::TextureCubeMap* defaultTextureCubeMap;
    s32 v20;
    void* deallocator;
    s32 result = -1;
    sTextureState = state;
    __aeabi_memclr(state, 0x8AC);
    sTextureState->mDefaultTexture2D = nngx::createTexture2D(0);
    sTextureState->mDefaultTextureCubeMap = nngx::createTextureCubeMap(0);
    void* allocator = sAllocator;
    if (!allocator) {
        p = NULL;
    } else {
        void* p2 = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x9C);
        p = p2;
        if (p) {
            __aeabi_memclr(p2, 0x9C);
            field<s32>(p, 0x0) = 0;
        }
    }
    nngx::TextureState* textureState = sTextureState;
    textureState->unk8 = (s32)p;
    nngx::Texture2D* defaultTexture2D = textureState->mDefaultTexture2D;
    if (defaultTexture2D) {
        if (textureState->mDefaultTextureCubeMap && p) {
            result = 0;
            goto L29;
        }
        nngx::detachImage(&defaultTexture2D->mImage);
        nngx::freeImage(defaultTexture2D->unk2C, &defaultTexture2D->mImage);
        void* deallocator2 = sDeallocator;
        if (deallocator2) ((void (*)(s32, s32, s32, s32))deallocator2)(0x10000, 0x100, 0, (s32)defaultTexture2D);
    }
    defaultTextureCubeMap = sTextureState->mDefaultTextureCubeMap;
    if (defaultTextureCubeMap) {
        for (s32 i = 0; i < 6; i++) {
            s32 face = (s32)((u8*)defaultTextureCubeMap + i * 68);
            nngx::detachImage((nngx::TextureImage*)(face + 0x34));
            nngx::freeImage(defaultTextureCubeMap->unk2C, (nngx::TextureImage*)(face + 0x34));
        }
        void* deallocator3 = sDeallocator;
        if (deallocator3) ((void (*)(s32, s32, s32, s32))deallocator3)(0x10000, 0x100, 0, (s32)defaultTextureCubeMap);
    }
    v20 = sTextureState->unk8;
    if (v20 != 0) {
        void* deallocator4 = sDeallocator;
        if (!deallocator4) goto L29;
        ((void (*)(s32, s32, s32, s32))deallocator4)(0x10000, 0x100, 0, v20);
    }
    deallocator = sDeallocator;
    if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x100, 0, (s32)sTextureState);
L29:;
    data_007157D4 = 1;
    __aeabi_memclr((void*)sTextureState->unk8, 0x9C);
    return result;
}

void nngx::initializeTextureRegisters(s32* dirtyFlags)
{
    nngx::GlState* glState = sGlState;
    *dirtyFlags = 0x1C00;
    glState->mTextureUnitConfig = glState->mTextureUnitConfig & ~0x2000 | 0x11000;
    s32 index = 0;
    s32 zero_ = index;
    for (;;) {
        if (index == 0) {
            nngx::Command* command = sCurrentCommand;
            if (command < sCommandBufferEnd) {
                command->mValue = 0x11000;
                command->mHeader = 0xD0080;
                sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
            }
            index = 1;
        } else {
            if (index == 0xC) {
                nngx::Command* command2 = sCurrentCommand;
                if (command2 < sCommandBufferEnd) {
                    command2->mValue = 0xFF0000;
                    command2->mHeader = 0xF008C;
                    sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
                }
            } else if (index != 0xF) {
                nngx::Command* command3 = sCurrentCommand;
                if (sCommandBufferEnd > command3) {
                    command3->mValue = zero_;
                    command3->mHeader = index + 128 | 0xF0000;
                    sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
                }
            }
            index++;
            if (index > 0x1E) break;
        }
    }
}

s32 nngx::initializeBuffers(nngx::VertexBufferState* state)
{
    sVertexBufferState = state;
    __aeabi_memclr(state, 0x854);
    void* p = nngx::createVertexState();
    nngx::VertexBufferState* vertexBufferState = sVertexBufferState;
    vertexBufferState->unk800 = (s32)p;
    if (p) {
        data_007157DC = 1;
        return 0;
    }
    void* deallocator = sDeallocator;
    if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x100, 0, (s32)vertexBufferState);
    sVertexBufferState = NULL;
    return -1;
}

void nngx::initializeVertexSources(s32* dirtyFlags)
{
    *dirtyFlags = 0x42;
    nngx::updateVertexSources();
}

// Finds out where each vertex attribute and the indices are read from: a buffer object, or memory of the caller's.
s32 nngx::updateVertexSources()
{
    s32 dataSize;
    nngx::GlState* glState = sGlState;
    if ((glState->unk8 & 0x200) != 0) glState->unk81C = glState->unk5DC != 0 ? 1 : 0;
    glState->mIsBufferMissing = false;
    if (glState->mElementBufferId == 0) {
        nngx::updateClientVertexSource(16);
    } else {
        nngx::Buffer* elementBuffer = sVertexBufferState->mElementBuffer;
        if (elementBuffer) {
            s32 data = elementBuffer->mData;
            glState->mElementSource = nn::gxlow::convertToPhysicalAddress(field<s32>(data, 0x0));
            glState->mElementAddress = field<s32>(data, 0x8);
        } else {
            glState->mIsBufferMissing = true;
            nngx::updateClientVertexSource(16);
        }
    }
    s32 i = 0;
    s32 zero_ = i;
    do {
        s32 v7 = i * 3;
        s32 attribute = (s32)((u8*)glState + v7 * 8 + 0x458);
        if (field<u8>(attribute, 0x15) == 0) {
            s32 source = (s32)((u8*)glState + i * 4 + 0x6A0);
            field<s32>(source, 0x4C) = (s32)&glState->mVertexAttributeValues[i * 4];
            dataSize = source + 0x4C;
            field<s32>(dataSize, 0x40) = zero_;
        } else if (field<s32>(attribute, 0x10) == 0) {
            dataSize = nngx::updateClientVertexSource(i);
        } else {
            nngx::Buffer* attributeBuffers = sVertexBufferState->mAttributeBuffers[i];
            if (!attributeBuffers) {
                glState->mIsBufferMissing = true;
                dataSize = nngx::updateClientVertexSource(i);
            } else {
                s32 data2 = attributeBuffers->mData;
                nngx::GlState* glState2 = sGlState;
                if (i == 16) {
                    glState2->mElementSource = nn::gxlow::convertToPhysicalAddress(field<s32>(data2, 0x0));
                    s32 v14 = field<s32>(data2, 0x8);
                    glState2->mElementAddress = v14;
                    return v14;
                }
                s32 attribute2 = (s32)((u8*)glState2 + v7 * 8 + 0x458);
                s32 source2 = (s32)((u8*)glState2 + i * 4 + 0x6A0);
                field<s32>(source2, 0x4) = nn::gxlow::convertToPhysicalAddress(field<s32>(data2, 0x0) + field<s32>(attribute2, 0x0));
                field<s32>(source2, 0x4C) = field<s32>(attribute2, 0x0) + field<s32>(data2, 0x8);
                s32 dataType = field<s32>(attribute2, 0x8);
                dataSize = dataType == 0x1400 || dataType - 0x1400 == 1 ? 1 : (dataType - 0x1401 == 1 ? 2 : (dataType - 0x1401 != 5 ? 0 : 4));
                s32 stride = field<s32>(attribute2, 0xC);
                if (stride == 0) stride = field<s32>(attribute2, 0x4) * dataSize;
                field<s32>(source2, 0x8C) = stride;
            }
        }
        i++;
    } while (i < 16);
    return dataSize;
}

s32 nngx::initializeHardwareState(nngx::DirtyState* dirtyState)
{
    sDirtyState = dirtyState;
    nngx::initializeTextureRegisters(&dirtyState->mTexture);
    nngx::markFramebufferDirty(&sDirtyState->mFramebuffer);
    nngx::initializeVertexSources(&sDirtyState->mVertexBuffer);
    nngx::initializeRegisters(&sDirtyState->mProgram);
    return 0;
}

nngx::Framebuffer* nngx::createFramebuffer()
{
    s32 framebuffer;
    void* allocator = sAllocator;
    if (!allocator) {
        framebuffer = 0;
    } else {
        framebuffer = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x28);
        if (framebuffer != 0) {
            field<s32>(framebuffer, 0x0) = 0;
            field<s32>(framebuffer, 0x4) = 0;
            field<s32>(framebuffer, 0x8) = 0;
            field<s32>(framebuffer, 0xC) = 0;
            field<s32>(framebuffer, 0x10) = 0;
            field<s32>(framebuffer, 0x14) = 0;
            field<s32>(framebuffer, 0x18) = 0;
            field<s32>(framebuffer, 0x1C) = 0;
            field<s32>(framebuffer, 0x20) = 0;
            field<s32>(framebuffer, 0x24) = 0;
        }
    }
    return (nngx::Framebuffer*)framebuffer;
}

s32 glGetError()
{
    s32 glError = sGlError;
    sGlError = 0;
    return glError;
}

void nngxActiveDisplay(GxDisplay display)
{
    s32 index;
    if (display == cGxDisplay_Upper || display - 0x400 == 1) {
        index = display - 0x400;
    } else {
        if (display - 0x401 != 0xF) return;
        index = 2;
    }
    sActiveDisplay = index;
}

void nngxCmdlistStorage(s32 bufferSize, s32 maxRequests)
{
    s32 buffer_;
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    if (cmdlist) {
        s32 buffer = cmdlist->mBuffer;
        if (buffer != 0) {
            void* deallocator = sDeallocator;
            if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x105, cmdlist->mId, buffer);
        }
        void* allocator = sAllocator;
        if (!allocator) {
            buffer_ = 0;
        } else {
            buffer_ = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x105, cmdlist->mId, bufferSize + (maxRequests * 7 << 2));
        }
        cmdlist->mBufferSize = bufferSize;
        cmdlist->mUsedSize = 0;
        cmdlist->mNumRequests = 0;
        cmdlist->mSavedOffset = 0;
        cmdlist->mNumFinishedRequests = 0;
        cmdlist->mNumStartedRequests = 0;
        cmdlist->mLastJump = 0;
        cmdlist->mBuffer = buffer_;
        cmdlist->mSizeBeforeJump = 0;
        cmdlist->mRequests = (nngx::Request*)(buffer_ + bufferSize);
        cmdlist->mMaxRequests = maxRequests;
        __aeabi_memclr((void*)(buffer_ + bufferSize), maxRequests * 7 << 2);
        s32 buffer2 = cmdlist->mBuffer;
        sCurrentCommand = (nngx::Command*)buffer2;
        sCommandBufferEnd = (nngx::Command*)(buffer2 + cmdlist->mBufferSize);
    }
}

void nngx::initializeCmdlist(nngx::Cmdlist* cmdlist, s32 bufferSize, s32 buffer, s32 maxRequests, nngx::Request* requests)
{
    if (!cmdlist) return;
    __aeabi_memclr(cmdlist, 0x44);
    cmdlist->mRunMode = 0x300;
    cmdlist->mUsedSize = 0;
    cmdlist->mBufferSize = bufferSize;
    cmdlist->mBuffer = buffer;
    cmdlist->mNumRequests = 0;
    cmdlist->mSavedOffset = 0;
    cmdlist->mNumFinishedRequests = 0;
    cmdlist->mNumStartedRequests = 0;
    cmdlist->mLastJump = 0;
    cmdlist->mRequests = requests;
    cmdlist->mMaxRequests = maxRequests;
    cmdlist->mSizeBeforeJump = 0;
    __aeabi_memclr(requests, maxRequests * 7 << 2);
}

void nngxDeleteCmdlists(s32 count, s32* ids)
{
    s32 id;
    for (s32 i = 0; i < count; i++) {
        s32 searchedId = ids[i];
        if (searchedId != 0) {
            nngx::Cmdlist* previous = NULL;
            nngx::Cmdlist* cmdlist = sCmdlists[(searchedId & 0x1F)];
            if (cmdlist) {
                for (;;) {
                    id = cmdlist->mId;
                    if ((u32)searchedId <= (u32)id) break;
                    previous = cmdlist;
                    cmdlist = cmdlist->mNext;
                    if (!cmdlist) goto L42;
                }
                if (cmdlist && id == searchedId) {
                    if (sRunningCmdlist == cmdlist) {
                        sRunningCmdlist = NULL;
                        sIsRunRequested = false;
                    }
                    if (sBoundCmdlist == cmdlist) {
                        sCommandBufferEnd = NULL;
                        sCurrentCommand = NULL;
                        sBoundCmdlist = NULL;
                    }
                    s32 buffer = cmdlist->mBuffer;
                    if (buffer != 0) {
                        void* deallocator = sDeallocator;
                        if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x105, cmdlist->mId, buffer);
                    }
                    s32 ids3 = ids[i];
                    if ((u32)ids3 < (u32)sNextCmdlistId) sNextCmdlistId = ids3;
                    if (previous) {
                        previous->mNext = cmdlist->mNext;
                    } else {
                        s32 bucket = ((ids3 & 0x1F) << 2) + (s32)data_0079CAB8;
                        field<s32>(bucket, 0x1C) = field<s32>(field<s32>(bucket, 0x1C), 0x40);
                    }
                    void* deallocator2 = sDeallocator;
                    if (deallocator2) ((void (*)(s32, s32, s32, s32))deallocator2)(0x10000, 0x100, 0, (s32)cmdlist);
                }
            }
        }
    L42:;
    }
}

void nngxDisplaybufferStorage(s32 format, s32 width, s32 height, GxMemoryArea area)
{
    s32 pixelSize;
    s32 address_;
    nngx::Displaybuffer* displaybuffer = sBoundDisplaybuffers[sActiveDisplay];
    if (format != 0x8057) {
        if (format > 0x8057) {
            if (format - 0x8057 == 1) {
                pixelSize = 4;
                goto L1C;
            }
            if (format - 0x8D57 != 0xB) return;
        } else {
            if (format - 0x8000 == 0x51) {
                pixelSize = 3;
                goto L1C;
            }
            if (format - 0x8051 != 5) return;
        }
    }
    pixelSize = 2;
L1C:;
    if (area == cGxMemoryArea_Main || area == cGxMemoryArea_VramA || area == cGxMemoryArea_VramB) {
        s32 address = displaybuffer->mAddress;
        if (address != 0) {
            void* deallocator = sDeallocator;
            if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(displaybuffer->mMemoryArea, 0x104, displaybuffer->mId, address);
        }
        void* allocator = sAllocator;
        if (!allocator) {
            address_ = 0;
        } else {
            address_ = ((s32 (*)(s32, s32, s32, s32))allocator)(area, 0x104, displaybuffer->mId, pixelSize * width * height);
        }
        displaybuffer->mMemoryArea = area;
        displaybuffer->mAddress = address_;
        displaybuffer->mFormat = format;
        displaybuffer->mWidth = width;
        displaybuffer->mHeight = height;
    }
}

// -1 is all requests.
void nngxEnableCmdlistCallback(s32 request)
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    if (cmdlist) {
        if (request == -1) {
            cmdlist->mIsCallbackForAll = true;
        } else {
            request = (request * 7 << 2) - 0x1B;
            field<u8>(cmdlist->mRequests, request) = 1;
        }
    }
}

void nngxFlush3DCommand()
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    nngx::Command* command = sCurrentCommand;
    s32 usedSize = (s32)((u8*)command + -cmdlist->mBuffer);
    cmdlist->mUsedSize = usedSize;
    if (cmdlist->mSplitOffset == usedSize) return;
    if ((usedSize & 8) != 0) {
        cmdlist->mUsedSize = usedSize + 0x18;
    } else {
        cmdlist->mUsedSize = usedSize + 32;
        if (command < sCommandBufferEnd) {
            command->mHeader = 0x8025E;
            command->mValue = 0;
            sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
        }
    }
    nngx::Command* command2 = sCurrentCommand;
    if (command2 < sCommandBufferEnd) {
        command2->mValue = 1;
        command2->mHeader = 0xF0111;
        sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
    }
    nngx::Command* command3 = sCurrentCommand;
    if (command3 < sCommandBufferEnd) {
        command3->mValue = 1;
        command3->mHeader = 0xF0110;
        sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
    }
    nngx::Command* command4 = sCurrentCommand;
    if (command4 < sCommandBufferEnd) {
        command4->mValue = 0x12345678;
        command4->mHeader = 0xF0010;
        sCurrentCommand = (nngx::Command*)((u8*)command4 + 0x8);
    }
    nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
    request->mKind = cGxRequestKind_3D;
    request->mParameters[0] = cmdlist->mBuffer + cmdlist->mSplitOffset;
    request->mParameters[1] = cmdlist->mUsedSize - cmdlist->mSplitOffset;
    if (cmdlist->mLastJump != 0) nngx::finishJump(cmdlist, request);
    s32 flags = request->mParameters[2] & ~2;
    request->mParameters[2] = flags;
    if (cmdlist->mIsCacheFlushSkipped) request->mParameters[2] = flags | 1;
    cmdlist->mSplitOffset = cmdlist->mUsedSize;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxFlush3DCommandNoCacheFlush()
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    nngx::Command* command = sCurrentCommand;
    s32 usedSize = (s32)((u8*)command + -cmdlist->mBuffer);
    cmdlist->mUsedSize = usedSize;
    if (cmdlist->mSplitOffset == usedSize) return;
    if ((usedSize & 8) != 0) {
        cmdlist->mUsedSize = usedSize + 0x18;
    } else {
        cmdlist->mUsedSize = usedSize + 32;
        if (command < sCommandBufferEnd) {
            command->mValue = 0;
            command->mHeader = 0x8025E;
            sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
        }
    }
    nngx::Command* command2 = sCurrentCommand;
    if (command2 < sCommandBufferEnd) {
        command2->mValue = 1;
        command2->mHeader = 0xF0111;
        sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
    }
    nngx::Command* command3 = sCurrentCommand;
    if (command3 < sCommandBufferEnd) {
        command3->mValue = 1;
        command3->mHeader = 0xF0110;
        sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
    }
    nngx::Command* command4 = sCurrentCommand;
    if (command4 < sCommandBufferEnd) {
        command4->mValue = 0x12345678;
        command4->mHeader = 0xF0010;
        sCurrentCommand = (nngx::Command*)((u8*)command4 + 0x8);
    }
    nngx::Request* requests = cmdlist->mRequests;
    s32 v2 = cmdlist->mNumRequests * 7;
    field<u8>(requests, v2 * 4) = 1;
    s32 request = (s32)((u8*)requests + v2 * 4);
    s32 start = cmdlist->mSplitOffset + cmdlist->mBuffer;
    field<s32>(request, 0x4) = start;
    s32 size = cmdlist->mUsedSize - cmdlist->mSplitOffset;
    field<s32>(request, 0x8) = size;
    s32 lastJump = cmdlist->mLastJump;
    if (lastJump != 0) {
        field<s32>(lastJump, 0x8) = (u32)(start + size - lastJump - 0x18) >> 3;
        field<s32>(request, 0x8) = cmdlist->mSizeBeforeJump;
        cmdlist->mLastJump = 0;
        cmdlist->mSizeBeforeJump = 0;
    }
    s32 flags = field<s32>(request, 0xC) & ~2 | 4;
    field<s32>(request, 0xC) = flags;
    if (cmdlist->mIsCacheFlushSkipped) field<s32>(request, 0xC) = flags | 1;
    cmdlist->mSplitOffset = cmdlist->mUsedSize;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxFlush3DCommandPartially(s32 size)
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    nngx::Command* command = sCurrentCommand;
    s32 usedSize = (s32)((u8*)command + -cmdlist->mBuffer);
    cmdlist->mUsedSize = usedSize;
    if (cmdlist->mSplitOffset == usedSize) return;
    if ((usedSize & 8) != 0) {
        cmdlist->mUsedSize = usedSize + 0x18;
    } else {
        cmdlist->mUsedSize = usedSize + 32;
        if (command < sCommandBufferEnd) {
            command->mHeader = 0x8025E;
            command->mValue = 0;
            sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
        }
    }
    nngx::Command* command2 = sCurrentCommand;
    if (command2 < sCommandBufferEnd) {
        command2->mValue = 1;
        command2->mHeader = 0xF0111;
        sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
    }
    nngx::Command* command3 = sCurrentCommand;
    if (command3 < sCommandBufferEnd) {
        command3->mValue = 1;
        command3->mHeader = 0xF0110;
        sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
    }
    nngx::Command* command4 = sCurrentCommand;
    if (command4 < sCommandBufferEnd) {
        command4->mHeader = 0xF0010;
        command4->mValue = 0x12345678;
        sCurrentCommand = (nngx::Command*)((u8*)command4 + 0x8);
    }
    nngx::Request* requests = cmdlist->mRequests;
    s32 v2 = cmdlist->mNumRequests * 7;
    field<u8>(requests, v2 * 4) = 1;
    s32 request = (s32)((u8*)requests + v2 * 4);
    s32 start = cmdlist->mBuffer + cmdlist->mSplitOffset;
    field<s32>(request, 0x4) = start;
    if (cmdlist->mLastJump != 0) {
        s32 fullSize = cmdlist->mUsedSize - cmdlist->mSplitOffset;
        field<s32>(request, 0x8) = fullSize;
        s32 lastJump = cmdlist->mLastJump;
        field<s32>(lastJump, 0x8) = (u32)(fullSize + start - lastJump - 0x18) >> 3;
        field<s32>(request, 0x8) = cmdlist->mSizeBeforeJump;
        cmdlist->mLastJump = 0;
        cmdlist->mSizeBeforeJump = 0;
    }
    field<s32>(request, 0x8) = size;
    s32 flags = field<s32>(request, 0xC) & ~2 | 4;
    field<s32>(request, 0xC) = flags;
    if (cmdlist->mIsCacheFlushSkipped) field<s32>(request, 0xC) = flags | 1;
    cmdlist->mSplitOffset = cmdlist->mUsedSize;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxGenCmdlists(s32 count, s32* ids)
{
    void* cmdlist;
    s32 bucket;
    s32 previous;
    s32 i = 0;
    if (count > 0) {
    L9:;
        for (;;) {
            void* allocator = sAllocator;
            if (!allocator) {
                cmdlist = NULL;
            } else {
                cmdlist = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x44);
            }
            __aeabi_memclr(cmdlist, 0x44);
            field<s32>(cmdlist, 0x2C) = 0x300;
            s32 nextCmdlistId = sNextCmdlistId;
            for (;;) {
                bucket = ((nextCmdlistId & 0x1F) << 2) + (s32)data_0079CAB8;
                previous = field<s32>(bucket, 0x1C);
                if (previous != 0) {
                    s32 v6 = field<s32>(previous, 0x0);
                    s32 v7 = nextCmdlistId;
                    if (v6 != v7) {
                        if ((u32)v6 > (u32)v7) {
                            ids[i] = nextCmdlistId;
                            field<s32>(cmdlist, 0x0) = nextCmdlistId;
                            field<s32>(cmdlist, 0x40) = (s32)sCmdlists[(nextCmdlistId & 0x1F)];
                            goto L27;
                        }
                        s32 next = field<s32>(previous, 0x40);
                        if (next == 0) break;
                        for (;;) {
                            s32 v9 = field<s32>(next, 0x0);
                            s32 v10 = nextCmdlistId;
                            if (v9 == v10) goto L49;
                            if ((u32)v9 > (u32)v10) break;
                            previous = next;
                            next = field<s32>(next, 0x40);
                            if (next == 0) goto L3F;
                        }
                        ids[i] = nextCmdlistId;
                        field<s32>(cmdlist, 0x0) = nextCmdlistId;
                        field<s32>(previous, 0x40) = (s32)cmdlist;
                        field<s32>(cmdlist, 0x40) = next;
                        goto L43;
                    }
                L49:;
                    nextCmdlistId++;
                    continue;
                }
                ids[i] = nextCmdlistId;
                field<s32>(cmdlist, 0x0) = nextCmdlistId;
                bucket = ((nextCmdlistId & 0x1F) << 2) + (s32)data_0079CAB8;
                field<s32>(cmdlist, 0x40) = 0;
            L27:;
                field<s32>(bucket, 0x1C) = (s32)cmdlist;
            L43:;
                i++;
                sNextCmdlistId = nextCmdlistId + 1;
                if (i < count) goto L9;
                return;
            }
        L3F:;
            field<s32>(previous, 0x40) = (s32)cmdlist;
            field<s32>(cmdlist, 0x0) = nextCmdlistId;
            field<s32>(cmdlist, 0x40) = 0;
            ids[i] = nextCmdlistId;
            goto L43;
        }
    }
}

void nngxGenDisplaybuffers(s32 count, s32* ids)
{
    s32 bucket;
    s32 previous;
    s32 i = 0;
    if (count > 0) {
    L8:;
        for (;;) {
            void* displaybuffer = sAllocator;
            if (displaybuffer) displaybuffer = (void*)((s32 (*)(s32, s32, s32, s32))displaybuffer)(0x10000, 0x100, 0, 0x1C);
            field<s32>(displaybuffer, 0x0) = 0;
            field<s32>(displaybuffer, 0x4) = 0;
            field<s32>(displaybuffer, 0x8) = 0;
            field<s32>(displaybuffer, 0xC) = 0;
            field<s32>(displaybuffer, 0x10) = 0;
            field<s32>(displaybuffer, 0x14) = 0;
            field<s32>(displaybuffer, 0x18) = 0;
            s32 nextDisplaybufferId = sNextDisplaybufferId;
            for (;;) {
                bucket = ((nextDisplaybufferId & 0x1F) << 2) + (s32)data_0079CAB8;
                previous = field<s32>(bucket, 0xA4);
                if (previous != 0) {
                    s32 v4 = field<s32>(previous, 0x0);
                    s32 v5 = nextDisplaybufferId;
                    if (v4 != v5) {
                        if ((u32)v4 > (u32)v5) {
                            ids[i] = nextDisplaybufferId;
                            field<s32>(displaybuffer, 0x0) = nextDisplaybufferId;
                            field<s32>(displaybuffer, 0x18) = (s32)sDisplaybuffers[(nextDisplaybufferId & 0x1F)];
                            goto L28;
                        }
                        s32 next = field<s32>(previous, 0x18);
                        if (next == 0) break;
                        for (;;) {
                            s32 v7 = field<s32>(next, 0x0);
                            s32 v8 = nextDisplaybufferId;
                            if (v7 == v8) goto L4A;
                            if ((u32)v7 > (u32)v8) break;
                            previous = next;
                            next = field<s32>(next, 0x18);
                            if (next == 0) goto L40;
                        }
                        ids[i] = nextDisplaybufferId;
                        field<s32>(displaybuffer, 0x0) = nextDisplaybufferId;
                        field<s32>(previous, 0x18) = (s32)displaybuffer;
                        field<s32>(displaybuffer, 0x18) = next;
                        goto L44;
                    }
                L4A:;
                    nextDisplaybufferId++;
                    continue;
                }
                ids[i] = nextDisplaybufferId;
                field<s32>(displaybuffer, 0x0) = nextDisplaybufferId;
                bucket = ((nextDisplaybufferId & 0x1F) << 2) + (s32)data_0079CAB8;
                field<s32>(displaybuffer, 0x18) = 0;
            L28:;
                field<s32>(bucket, 0xA4) = (s32)displaybuffer;
            L44:;
                i++;
                sNextDisplaybufferId = nextDisplaybufferId + 1;
                if (i < count) goto L8;
                return;
            }
        L40:;
            field<s32>(previous, 0x18) = (s32)displaybuffer;
            field<s32>(displaybuffer, 0x0) = nextDisplaybufferId;
            field<s32>(displaybuffer, 0x18) = 0;
            ids[i] = nextDisplaybufferId;
            goto L44;
        }
    }
}

void nngxGetAllocator(void** allocator, void** deallocator)
{
    if (allocator) *allocator = sAllocator;
    if (deallocator) *deallocator = sDeallocator;
}

void nngxGetCmdlistParameteri(CmdlistParameter parameter, s32* out)
{
    s32 usedSize;
    s32 requestIndex;
    s32 requestIndex2;
    s32 requests;
    s32 value = (s32)sBoundCmdlist;
    switch (parameter - 0x200) {
    case 0:
        value = field<s32>(value, 0x2C);
        break;
    case 1:
        value = (u32)(s32)sRunningCmdlist == (u32)value && sIsCmdlistRunning ? 1 : 0;
        break;
    case 2:
        usedSize = (s32)((u8*)sCurrentCommand + -field<s32>(value, 0x4));
        field<s32>(value, 0xC) = usedSize;
        *out = usedSize;
        return;
    case 3:
        value = field<s32>(value, 0x20);
        break;
    case 4:
        value = field<s32>(value, 0x8);
        break;
    case 5:
        value = field<s32>(value, 0x1C);
        break;
    case 6:
        value = field<s32>(value, 0x4);
        break;
    case 7:
        if (value != 0) value = field<s32>(value, 0x0);
        break;
    case 8:
        value = (s32)sCurrentCommand;
        break;
    case 9:
        value = field<s32>(value, 0x10);
        break;
    case 10:
        value = field<s32>(value, 0x28);
        break;
    case 11:
        value = field<s32>(value, 0x18);
        break;
    case 12:
        requestIndex = field<s32>(value, 0x28);
        if (field<s32>(value, 0x20) <= requestIndex) return;
        switch (field<u8>(field<s32>(value, 0x18), requestIndex * 28)) {
        case 0:
            value = 0x310;
            break;
        case 1:
            value = 0x311;
            break;
        case 2:
            value = 0x312;
            break;
        case 3:
            value = 0x313;
            break;
        case 4:
            value = 0x314;
            break;
        default:
            return;
        }
        break;
    case 13:
        requestIndex2 = field<s32>(value, 0x28);
        if (field<s32>(value, 0x20) <= requestIndex2) return;
        requests = field<s32>(value, 0x18);
        if (field<u8>(requests, requestIndex2 * 28) != 1) return;
        *out = field<s32>(requests, requestIndex2 * 28 + 0x4);
        out[1] = field<s32>(field<s32>(value, 0x18), field<s32>(value, 0x28) * 28 + 0x8);
        return;
    case 14:
        nn::gxlow::readHwRegs(0x400058, out, 4);
        return;
    default:
        return;
    }
    *out = value;
    return;
}

bool nngxInitialize(void* allocator, void* deallocator)
{
    s32 value[1];
    s32 mask[1];
    s32 id;
    s32 buffer_;
    s64 q1;
    s64 q2;
    if (allocator) {
        id = 1;
        if (!deallocator) return false;
    } else {
        id = 1;
        if (!allocator) return false;
    }
    if (!sIsGxInitialized) {
        __aeabi_memclr((void*)data_0079CAB8, 0x180);
        (s32&)data_0079CAB8 = 0xF0;
        data_0079CABC = 0xF0;
        sNngxTopScreenWidth = 0x190;
        data_0079CAC4 = 0x140;
        sNextDisplaybufferId = 1;
        sNextCmdlistId = 1;
        sAllocator = allocator;
        sDeallocator = deallocator;
        sDisplayMode = 0x700;
        nngx::GlState* glState = (nngx::GlState*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x30FC);
        sGlContext = glState;
        if (glState) {
            field<s32>(value, 0x0) = (s32)((u8*)glState + 0x30EC);
            if (nngx::initializeState(glState) >= 0 && nngx::initializeFramebuffers((nngx::FramebufferState*)((u8*)glState + 0x868)) >= 0 && nngx::initializeBuffers((nngx::VertexBufferState*)((u8*)glState + 0x878)) >= 0 && nngx::initializePrograms((nngx::ProgramState*)((u8*)glState + 0x10CC)) >= 0 && nngx::initializeTextures((nngx::TextureState*)((u8*)glState + 0x2840)) >= 0) {
                glGetError();
                nngxBindCmdlist(id);
                nngx::Cmdlist* cmdlist2 = sBoundCmdlist;
                if (cmdlist2) {
                    s32 buffer = cmdlist2->mBuffer;
                    if (buffer != 0) {
                        void* deallocator2 = sDeallocator;
                        if (deallocator2) ((void (*)(s32, s32, s32, s32))deallocator2)(0x10000, 0x105, cmdlist2->mId, buffer);
                    }
                    void* allocator2 = sAllocator;
                    if (!allocator2) {
                        buffer_ = 0;
                    } else {
                        buffer_ = ((s32 (*)(s32, s32, s32, s32))allocator2)(0x10000, 0x105, cmdlist2->mId, 0x101C0);
                    }
                    cmdlist2->mUsedSize = 0;
                    cmdlist2->mNumRequests = 0;
                    cmdlist2->mSavedOffset = 0;
                    cmdlist2->mNumFinishedRequests = 0;
                    cmdlist2->mNumStartedRequests = 0;
                    cmdlist2->mLastJump = 0;
                    cmdlist2->mSizeBeforeJump = 0;
                    cmdlist2->mBuffer = buffer_;
                    cmdlist2->mBufferSize = 0x10000;
                    cmdlist2->mRequests = (nngx::Request*)(buffer_ + 0x10000);
                    cmdlist2->mMaxRequests = 16;
                    __aeabi_memclr((void*)(buffer_ + 0x10000), 0x1C0);
                    s32 buffer2 = cmdlist2->mBuffer;
                    sCurrentCommand = (nngx::Command*)buffer2;
                    sCommandBufferEnd = (nngx::Command*)(cmdlist2->mBufferSize + buffer2);
                }
                nngx::Cmdlist* cmdlist3 = sBoundCmdlist;
                if (cmdlist3) cmdlist3->mRunMode = 0x300;
                if (glGetError() == 0 && nngx::initializeHardwareState((nngx::DirtyState*)field<s32>(value, 0x0)) >= 0) {
                    nngx::Cmdlist* cmdlist4 = sBoundCmdlist;
                    s32 v21 = 2;
                    s32 usedSize = (s32)((u8*)sCurrentCommand + -cmdlist4->mBuffer);
                    cmdlist4->mUsedSize = usedSize;
                    sInitialCommandsSize = usedSize;
                    bool isFirst = nn::gxlow::isFirstInitialization(((s32 (*)(s32))&nn::gxlow::initialize)((s32)cmdlist4));
                    sMaxRequestsInFlight = nn::gxlow::getMaxCommandsInFlight(isFirst);
                    nn::gxlow::setInterruptHandler((void*)&nngx::onMemoryFill0Done, 0);
                    nn::gxlow::setInterruptHandler((void*)&nngx::onMemoryFill1Done, 1);
                    nn::gxlow::setInterruptHandler((void*)&nngx::onUpperVBlank, 2);
                    nn::gxlow::setInterruptHandler((void*)&nngx::onLowerVBlank, 3);
                    nn::gxlow::setInterruptHandler((void*)&nngx::onDisplayTransferDone, 4);
                    nn::gxlow::setInterruptHandler((void*)&nngx::on3DCommandsDone, 5);
                    nn::gxlow::setInterruptHandler((void*)0x602144, 6);
                    if (!isFirst) {
                        nngxSplitDrawCmdlist();
                    } else {
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x401000, value, 4);
                        field<s32>(value, 0x0) = 0x12345678;
                        nn::gxlow::writeHwRegs(0x401080, value, 4);
                        field<s32>(value, 0x0) = -0x10;
                        nn::gxlow::writeHwRegs(0x4010C0, value, 4);
                        field<s32>(value, 0x0) = 1;
                        nn::gxlow::writeHwRegs(0x4010D0, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x1C0;
                        nn::gxlow::writeHwRegs(0x400400, value, 4);
                        field<s32>(value, 0x0) = 0xD1;
                        nn::gxlow::writeHwRegs(0x400404, value, 4);
                        field<s32>(value, 0x0) = 0x1C1;
                        nn::gxlow::writeHwRegs(0x400408, value, 4);
                        field<s32>(value, 0x0) = 0x1C1;
                        nn::gxlow::writeHwRegs(0x40040C, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x400410, value, 4);
                        field<s32>(value, 0x0) = 0xCF;
                        nn::gxlow::writeHwRegs(0x400414, value, 4);
                        field<s32>(value, 0x0) = 0xD1;
                        nn::gxlow::writeHwRegs(0x400418, value, 4);
                        field<s32>(value, 0x0) = 0x1C501C1;
                        nn::gxlow::writeHwRegs(0x40041C, value, 4);
                        field<s32>(value, 0x0) = 0x10000;
                        nn::gxlow::writeHwRegs(0x400420, value, 4);
                        field<s32>(value, 0x0) = 0x19D;
                        nn::gxlow::writeHwRegs(0x400424, value, 4);
                        field<s32>(value, 0x0) = 2;
                        nn::gxlow::writeHwRegs(0x400428, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x190;
                        nn::gxlow::writeHwRegs(0x40042C, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x190;
                        nn::gxlow::writeHwRegs(0x400430, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x190;
                        nn::gxlow::writeHwRegs(0x400434, value, 4);
                        field<s32>(value, 0x0) = 1;
                        nn::gxlow::writeHwRegs(0x400438, value, 4);
                        field<s32>(value, 0x0) = 2;
                        nn::gxlow::writeHwRegs(0x40043C, value, 4);
                        field<s32>(value, 0x0) = 0x1960192;
                        nn::gxlow::writeHwRegs(0x400440, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x400444, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x400448, value, 4);
                        field<s32>(value, 0x0) = 0x19000F0;
                        nn::gxlow::writeHwRegs(0x40045C, value, 4);
                        field<s32>(value, 0x0) = 0x1C100D1;
                        nn::gxlow::writeHwRegs(0x400460, value, 4);
                        field<s32>(value, 0x0) = 0x1920002;
                        nn::gxlow::writeHwRegs(0x400464, value, 4);
                        field<s32>(value, 0x0) = 0x80340;
                        nn::gxlow::writeHwRegs(0x400470, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x40049C, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x1C0;
                        nn::gxlow::writeHwRegs(0x400500, value, 4);
                        field<s32>(value, 0x0) = 0xD1;
                        nn::gxlow::writeHwRegs(0x400504, value, 4);
                        field<s32>(value, 0x0) = 0x1C1;
                        nn::gxlow::writeHwRegs(0x400508, value, 4);
                        field<s32>(value, 0x0) = 0x1C1;
                        nn::gxlow::writeHwRegs(0x40050C, value, 4);
                        field<s32>(value, 0x0) = 0xCD;
                        nn::gxlow::writeHwRegs(0x400510, value, 4);
                        field<s32>(value, 0x0) = 0xCF;
                        nn::gxlow::writeHwRegs(0x400514, value, 4);
                        field<s32>(value, 0x0) = 0xD1;
                        nn::gxlow::writeHwRegs(0x400518, value, 4);
                        field<s32>(value, 0x0) = 0x1C501C1;
                        nn::gxlow::writeHwRegs(0x40051C, value, 4);
                        field<s32>(value, 0x0) = 0x10000;
                        nn::gxlow::writeHwRegs(0x400520, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x19B;
                        nn::gxlow::writeHwRegs(0x400524, value, 4);
                        field<s32>(value, 0x0) = 0x52;
                        nn::gxlow::writeHwRegs(0x400528, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x190;
                        nn::gxlow::writeHwRegs((s32)&constructVector2f, value, 4);
                        field<s32>(value, 0x0) = v21 + 0x190;
                        nn::gxlow::writeHwRegs(0x400530, value, 4);
                        field<s32>(value, 0x0) = 0x4F;
                        nn::gxlow::writeHwRegs(0x400534, value, 4);
                        field<s32>(value, 0x0) = 0x50;
                        nn::gxlow::writeHwRegs(0x400538, value, 4);
                        field<s32>(value, 0x0) = 0x52;
                        nn::gxlow::writeHwRegs(0x40053C, value, 4);
                        field<s32>(value, 0x0) = 0x1980194;
                        nn::gxlow::writeHwRegs((s32)&func_00400540, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x400544, value, 4);
                        field<s32>(value, 0x0) = 0x11;
                        nn::gxlow::writeHwRegs(0x400548, value, 4);
                        field<s32>(value, 0x0) = 0x14000F0;
                        nn::gxlow::writeHwRegs(0x40055C, value, 4);
                        field<s32>(value, 0x0) = 0x1C100D1;
                        nn::gxlow::writeHwRegs(0x400560, value, 4);
                        field<s32>(value, 0x0) = 0x52 | (v21 + 0x190) * 0x10000;
                        nn::gxlow::writeHwRegs(0x400564, value, 4);
                        field<s32>(value, 0x0) = 0x80300;
                        nn::gxlow::writeHwRegs(0x400570, value, 4);
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegs(0x40059C, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x400468, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x40046C, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x400568, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x40056C, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x400494, value, 4);
                        field<s32>(value, 0x0) = 0x18300000;
                        nn::gxlow::writeHwRegs(0x400498, value, 4);
                        field<s32>(value, 0x0) = 1;
                        nn::gxlow::writeHwRegs(0x400478, value, 4);
                        field<s32>(value, 0x0) = 1;
                        nn::gxlow::writeHwRegs(0x400578, value, 4);
                        field<s32>(mask, 0x0) = 0xFF00;
                        field<s32>(value, 0x0) = 0;
                        nn::gxlow::writeHwRegsWithMask(0x400C18, value, mask, 4);
                        field<s32>(value, 0x0) = 0x70100;
                        nn::gxlow::writeHwRegs(0x400004, value, 4);
                        field<s32>(value, 0x0) = 0;
                        field<s32>(mask, 0x0) = 0xFF;
                        nn::gxlow::writeHwRegsWithMask((s32)&func_0040001C, value, mask, 4);
                        field<s32>(value, 0x0) = 0;
                        field<s32>(mask, 0x0) = 0xFF;
                        nn::gxlow::writeHwRegsWithMask(0x40002C, value, mask, 4);
                        field<s32>(value, 0x0) = 0x22221200;
                        nn::gxlow::writeHwRegs(0x400050, value, 4);
                        field<s32>(value, 0x0) = 0xFF2;
                        field<s32>(mask, 0x0) = 0xFFFF;
                        nn::gxlow::writeHwRegsWithMask(0x400054, value, mask, 4);
                        field<s32>(value, 0x0) = 0x10501;
                        nn::gxlow::writeHwRegs(0x400474, value, 4);
                        field<s32>(value, 0x0) = 0x10501;
                        nn::gxlow::writeHwRegs(0x400574, value, 4);
                        nngxSplitDrawCmdlist();
                        nngx::Cmdlist* cmdlist5 = sBoundCmdlist;
                        nngx::Request* request = &cmdlist5->mRequests[cmdlist5->mNumRequests];
                        request->mKind = cGxRequestKind_DisplayTransfer;
                        request->mParameters[4] = request->mParameters[4] & ~7 | 4;
                        request->mParameters[0] = nn::gxlow::getVramEndAddress(0x30000) - 0x7FFF;
                        void* allocator3 = sAllocator;
                        if (!allocator3) goto L323;
                        v21 = ((s32 (*)(s32, s32, s32, s32))allocator3)(0x10000, 0x100, 0, 0x8010);
                        if (v21 == 0) goto L323;
                        request->mParameters[1] = v21;
                        if ((v21 & 0xF) != 0) request->mParameters[1] = v21 + (16 - (v21 & 0xF));
                        s32 parameters = request->mParameters[4];
                        field<u16>(request, 0xC) = 128;
                        field<u16>(request, 0xE) = 128;
                        field<u16>(request, 0x10) = 128;
                        field<u16>(request, 0x12) = 128;
                        request->mParameters[4] = parameters & (-0xFF9) | 32;
                        cmdlist5->mNumRequests++;
                    }
                    nngx::Cmdlist* cmdlist6 = sBoundCmdlist;
                    nngx::Cmdlist* cmdlist = cmdlist6;
                    s32 v182 = 0;
                    if ((u32)(s32)cmdlist != (u32)v182) {
                        cmdlist = (nngx::Cmdlist*)sIsCmdlistRunning;
                        v182 = 0;
                        if ((u32)(s32)cmdlist == (u32)v182) {
                            sRunningCmdlist = cmdlist6;
                            sIsRunRequested = true;
                            cmdlist = (nngx::Cmdlist*)cmdlist6->mNumFinishedRequests;
                            v182 = cmdlist6->mNumRequests;
                            if ((s32)cmdlist < v182) {
                                sIsCmdlistRunning = true;
                                cmdlist = (nngx::Cmdlist*)cmdlist6->mRunMode;
                                v182 = 0x300;
                                if ((u32)(s32)cmdlist == (u32)v182) {
                                    nn::gxlow::disableInterrupts();
                                    nngx::startNextRequests();
                                    nn::gxlow::enableInterrupts();
                                }
                            }
                        }
                    }
                    s64 startTickLow = 0;
                    s64 startTickHigh = startTickLow;
                    s32 v191 = sGxTimeoutTicksHigh | sGxTimeoutTicksLow;
                    if (v191 != 0) {
                        q1 = nn::svc::getSystemTick();
                        s64 v192 = (s32)q1;
                        s32 v193 = (s32)(q1 >> 32);
                        startTickLow = v192;
                        startTickHigh = v193;
                    }
                    for (;;) {
                        bool v194 = sIsCmdlistRunning;
                        if (!v194) break;
                        s32 timeLeft = sGxTimeoutTicksLow | sGxTimeoutTicksHigh;
                        if (timeLeft != 0) {
                            q2 = nn::svc::getSystemTick();
                            s64 tickLow = (s32)q2;
                            s32 tickHigh = (s32)(q2 >> 32);
                            s32 gxTimeoutTicksHigh = sGxTimeoutTicksHigh;
                            s32 passedTicksHigh = tickHigh - startTickHigh - (((u32)tickLow >= (u32)startTickLow) ^ 1);
                            s32 v199 = sGxTimeoutTicksLow;
                            timeLeft = gxTimeoutTicksHigh - passedTicksHigh - (((u32)v199 >= (u32)(tickLow - startTickLow)) ^ 1);
                            if (timeLeft < 0) {
                                void* sGxTimeoutCallback2 = sGxTimeoutCallback;
                                if (!sGxTimeoutCallback2) break;
                                ((void (*)())sGxTimeoutCallback2)();
                                break;
                            }
                        }
                        nn::gxlow::waitForInterrupt();
                    }
                    if (isFirst) {
                        void* deallocator3 = sDeallocator;
                        if (deallocator3) ((void (*)(s32, s32, s32, s32))deallocator3)(0x10000, 0x100, 0, v21);
                    }
                    nngx::Cmdlist* running = sRunningCmdlist;
                    if (running) {
                        nn::gxlow::disableInterrupts();
                        if (!sIsCmdlistRunning) {
                            sIsRunRequested = false;
                        } else {
                            field<u8>(running->mRequests, running->mNumStartedRequests * 28 - 0x1A) = 1;
                            sIsStopRequested = true;
                        }
                        nn::gxlow::enableInterrupts();
                    }
                    nngxBindCmdlist(0);
                    nngxDeleteCmdlists(1, &id);
                    sIsGxInitialized = true;
                    return true;
                }
            }
        }
    L323:;
        nngxDeleteCmdlists(1, &id);
        return false;
    }
    return false;
}

void nngxRunCmdlist()
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    if (!cmdlist) return;
    if (sIsCmdlistRunning) return;
    sRunningCmdlist = cmdlist;
    sIsRunRequested = true;
    if (cmdlist->mNumFinishedRequests >= cmdlist->mNumRequests) return;
    sIsCmdlistRunning = true;
    if (cmdlist->mRunMode != 0x300) return;
    nn::gxlow::disableInterrupts();
    nngx::startNextRequests();
    nn::gxlow::enableInterrupts();
}

void nngx::runCmdlist(nngx::Cmdlist* cmdlist)
{
    if (!cmdlist) return;
    if (sIsCmdlistRunning) return;
    sRunningCmdlist = cmdlist;
    sIsRunRequested = true;
    if (cmdlist->mNumFinishedRequests >= cmdlist->mNumRequests) return;
    sIsCmdlistRunning = true;
    if (cmdlist->mRunMode != 0x300) return;
    nn::gxlow::disableInterrupts();
    nngx::startNextRequests();
    nn::gxlow::enableInterrupts();
}

void nngxSetCmdlistCallback(void* callback)
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    if (cmdlist) cmdlist->mCallback = callback;
}

void nngxSplitDrawCmdlist()
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    nngx::Command* command = sCurrentCommand;
    s32 usedSize = (s32)((u8*)command + -cmdlist->mBuffer);
    cmdlist->mUsedSize = usedSize;
    if ((usedSize & 8) != 0) {
        cmdlist->mUsedSize = usedSize + 0x18;
    } else {
        cmdlist->mUsedSize = usedSize + 32;
        if (command < sCommandBufferEnd) {
            command->mHeader = 0x8025E;
            command->mValue = 0;
            sCurrentCommand = (nngx::Command*)((u8*)command + 0x8);
        }
    }
    nngx::Command* command2 = sCurrentCommand;
    if (command2 < sCommandBufferEnd) {
        command2->mValue = 1;
        command2->mHeader = 0xF0111;
        sCurrentCommand = (nngx::Command*)((u8*)command2 + 0x8);
    }
    nngx::Command* command3 = sCurrentCommand;
    if (command3 < sCommandBufferEnd) {
        command3->mValue = 1;
        command3->mHeader = 0xF0110;
        sCurrentCommand = (nngx::Command*)((u8*)command3 + 0x8);
    }
    nngx::Command* command4 = sCurrentCommand;
    if (command4 < sCommandBufferEnd) {
        command4->mValue = 0x12345678;
        command4->mHeader = 0xF0010;
        sCurrentCommand = (nngx::Command*)((u8*)command4 + 0x8);
    }
    nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
    request->mKind = cGxRequestKind_3D;
    request->mParameters[0] = cmdlist->mBuffer + cmdlist->mSplitOffset;
    request->mParameters[1] = cmdlist->mUsedSize - cmdlist->mSplitOffset;
    if (cmdlist->mLastJump != 0) nngx::finishJump(cmdlist, request);
    s32 flags = request->mParameters[2] & ~2;
    request->mParameters[2] = flags;
    if (cmdlist->mIsCacheFlushSkipped) request->mParameters[2] = flags | 1;
    cmdlist->mSplitOffset = cmdlist->mUsedSize;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxStopCmdlist()
{
    nngx::Cmdlist* running = sRunningCmdlist;
    if (!running) return;
    nn::gxlow::disableInterrupts();
    bool sIsCmdlistRunning2 = sIsCmdlistRunning;
    if (!sIsCmdlistRunning2) {
        sIsRunRequested = sIsCmdlistRunning2;
    } else {
        field<u8>(running->mRequests, running->mNumStartedRequests * 28 - 0x1A) = 1;
        sIsStopRequested = true;
    }
    nn::gxlow::enableInterrupts();
}

void nngxSwapBuffers(GxDisplay display)
{
    s32 pixelSize;
    s32 v8;
    s32 v13;
    for (s32 i = 0; i < 2; i++) {
        GxDisplay v = display;
        s32 v2 = i + 0x400;
        if (v != v2) {
            v = (GxDisplay)(display - 0x400);
            v2 = 2;
        }
        s32 v3 = 0;
        if (v == v2) {
            s32 screenState = (i << 2) + (s32)data_0079CAB8;
            s32 buffer = field<s32>(screenState, 0x128);
            s32 format = field<s32>(buffer, 0x8);
            if (format == 0x8057) {
                pixelSize = 2;
                v8 = 3;
            } else {
                if (format > 0x8057) {
                    if (format - 0x8057 == 1) {
                        pixelSize = 4;
                        v8 = 0;
                        goto L2A;
                    }
                    if (format - 0x8D57 == 0xB) {
                        pixelSize = 2;
                        v8 = pixelSize;
                        goto L2A;
                    }
                } else {
                    if (format - 0x8000 == 0x51) {
                        pixelSize = 3;
                        v8 = 1;
                        goto L2A;
                    }
                    if (format - 0x8051 == 5) {
                        pixelSize = 2;
                        v8 = 4;
                        goto L2A;
                    }
                }
                v8 = 0;
                pixelSize = v8;
            }
        L2A:;
            s32 width = field<s32>(buffer, 0xC);
            s32 stride = width * pixelSize;
            s32 leftAddress = pixelSize * (width * (field<s32>(buffer, 0x10) - field<s32>(screenState, 0x8) - field<s32>(screenState, 0x140)) + field<s32>(screenState, 0x134)) + field<s32>(buffer, 0x4);
            s32 v12 = v8 | (field<s32>(buffer, 0x14) == 0x10000 ? 0x100 : 0x300);
            if (i == 0) {
                s32 displayMode = sDisplayMode;
                v13 = v12 | 64;
                if (displayMode == 0x700) goto L55;
                if (displayMode - 0x700 != 1) {
                    if (displayMode - 0x701 != 1) goto L55;
                    v13 = v12 | 32;
                    nngx::Displaybuffer* displaybuffer = data_0079CBE8;
                    v3 = pixelSize * (displaybuffer->mWidth * (displaybuffer->mHeight - sNngxTopScreenWidth - data_0079CC00) + data_0079CBF4) + displaybuffer->mAddress;
                    goto L55;
                }
            }
            v13 = v12;
        L55:;
            s32 v14 = field<s32>(screenState, 0x14C);
            nn::gxlow::setFrameBufferInfo(i, v14, leftAddress, v3, stride, v13, v14);
            field<s32>(screenState, 0x14C) = field<s32>(screenState, 0x14C) == 0 ? 1 : 0;
        }
    }
}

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

s32 nn::gxlow::readHwRegs(s32 address, void* out, s32 size)
{
    return nn::gxlow::CTR::readHwRegs(address, out, size);
}

void nn::gxlow::requestDma(s32 in, s32 out, s32 size, bool isCacheFlushed)
{
    nn::gxlow::CTR::requestDma(in, out, size, isCacheFlushed, true);
}

void nn::gxlow::setFrameBufferInfo(s32 screen, s32 buffer, s32 leftAddress, s32 rightAddress, s32 stride, s32 format, s32 select)
{
    nn::gxlow::CTR::setFrameBufferInfo(screen, buffer, leftAddress, rightAddress, stride, format, select);
}

void nn::gxlow::requestDisplayTransfer(s32 in, s32 inWidth, s32 inHeight, s32 out, s32 outWidth, s32 outHeight, s32 flags)
{
    nn::gxlow::CTR::requestDisplayTransfer(in, inWidth, inHeight, out, outWidth, outHeight, flags);
}

void nn::gxlow::requestMemoryFill(s32 start0, s32 end0, s32 value0, u16 control0, s32 start1, s32 end1, s32 value1, u16 control1)
{
    nn::gxlow::CTR::requestMemoryFill(start0, end0, value0, control0, start1, end1, value1, control1);
}

void nn::gxlow::requestTextureCopy(s32 in, s32 out, s32 size, s32 inWidth, s32 inGap, s32 outWidth, s32 outGap, s32 flags)
{
    nn::gxlow::CTR::requestTextureCopy(in, out, size, inWidth, inGap, outWidth, outGap, flags);
}

void nn::gxlow::writeHwRegs(s32 address, void* data, s32 size)
{
    nn::gxlow::CTR::writeHwRegs(address, data, size);
}

nngx::TextureCubeMap* nngx::createTextureCubeMap(s32 id)
{
    void* texture;
    void* allocator = sAllocator;
    if (!allocator) {
        texture = NULL;
    } else {
        void* memory = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x1CC);
        texture = memory;
        if (texture) {
            __aeabi_memclr(memory, 0x1CC);
            field<s32>(texture, 0x4) = 0x2600;
            field<s32>(texture, 0x8) = 0x2901;
            field<s32>(texture, 0x0) = 0x2600;
            field<s32>(texture, 0xC) = 0x2901;
            field<f32>(texture, 0x28) = 0.0f;
            field<f32>(texture, 0x24) = 0.0f;
            field<s32>(texture, 0x2C) = 0;
            field<s32>(texture, 0x14) = -0x3E8;
            field<f32>(texture, 0x20) = 0.0f;
            field<f32>(texture, 0x1C) = 0.0f;
            s32 v4 = 0;
            s32 v5 = 0;
            field<f32>(texture, 0x18) = 0.0f;
            do {
                field<s32>(texture, v4 * 68 + 0x74) = id;
                s32 nextFace = (s32)((u8*)texture + v4 * 68 + 0x44);
                v5 += 2;
                v4 += 2;
                field<s32>(nextFace, 0x74) = id;
            } while (v5 < 6);
        }
    }
    return (nngx::TextureCubeMap*)texture;
}

nngx::Texture2D* nngx::createTexture2D(s32 id)
{
    void* texture;
    void* allocator = sAllocator;
    if (!allocator) {
        texture = NULL;
    } else {
        void* memory = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x78);
        texture = memory;
        if (texture) {
            __aeabi_memclr(memory, 0x78);
            field<s32>(texture, 0x4) = 0x2600;
            field<s32>(texture, 0x0) = 0x2600;
            field<s32>(texture, 0x8) = 0x2901;
            field<s32>(texture, 0xC) = 0x2901;
            field<f32>(texture, 0x24) = 0.0f;
            field<f32>(texture, 0x28) = 0.0f;
            field<s32>(texture, 0x2C) = 0;
            field<s32>(texture, 0x14) = -0x3E8;
            field<f32>(texture, 0x20) = 0.0f;
            field<f32>(texture, 0x1C) = 0.0f;
            field<f32>(texture, 0x18) = 0.0f;
            field<s32>(texture, 0x74) = id;
        }
    }
    return (nngx::Texture2D*)texture;
}

void* nngx::createVertexState()
{
    void* state;
    void* allocator = sAllocator;
    if (!allocator) {
        state = NULL;
    } else {
        void* memory = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x348);
        state = memory;
        if (state) {
            __aeabi_memclr(memory, 0x348);
            s32 i = 0;
            s32 zero_ = i;
            do {
                s32 v5 = i * 3;
                s32 value = (s32)((u8*)state + i * 16);
                s32 attribute = (s32)((u8*)state + v5 * 8 + 0x4);
                i++;
                field<s32>(attribute, 0x0) = 4;
                field<s32>(attribute, 0x4) = 0x1406;
                field<f32>(value, 0x190) = 0.0f;
                field<f32>(value, 0x18C) = 0.0f;
                field<f32>(value, 0x188) = 0.0f;
                field<f32>(value, 0x194) = 1.0f;
                s32 v8 = (s32)((u8*)state + v5 * 4);
                field<s32>(v8, 0x28C) = zero_;
                field<s32>(v8, 0x288) = 0x3F000000;
                field<s32>(v8, 0x290) = zero_;
            } while (i < 16);
        }
    }
    return state;
}
