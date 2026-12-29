#include "Library/Svc.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Library/Applet.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Gfx/Buffer.hpp"
#include "Library/Gfx/GlState.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/OsThreadEntry.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioFxMgr.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioResourceLoader.hpp"
#include "Sound/AudioSystemArg.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/GameAudioRenderer.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

SoundMgr::SoundMgr()
    : mRenderer(new GameAudioRenderer()),
      mPlayer(new GameAudioPlayer()),
      mSystemArg(new sead::AudioSystemArg()),
      mResourceLoader(new sead::AudioResourceLoader()),
      mFxMgr(new sead::AudioFxMgr()),
      m3DMgr(new GameAudio3DMgr()),
      mSourceMgr(new SoundSourceMgr()),
      mSndObjPool(new SndObjPool()),
      mSEPlayer(new SEPlayer()),
      mStartQueue(new SoundStartQueue()),
      mGroupMgr(new SoundGroupMgr()),
      mBgmMgr(new BgmMgr()),
      mEnvSoundMgr(new EnvSoundMgr()),
      mEventSoundCommands(new EventSoundCommands()),
      mPlayerActor(NULL),
      mShadowLink(NULL),
      mScreenBasedFlags(0),
      unk64(0),
      mFrame(0),
      unk6C(-1),
      mLastWallStepSound(-1),
      mTalkStartSound(-1),
      mTalkEndSound(-1),
      mIsInitialized(false),
      mIsPaused(false),
      mAreSndObjsPaused(false),
      mHasStageBgm(false),
      mIsTalkByAction(false),
      mWaitsForEventBgm(false),
      mIsDemoSkipped(false),
      mOnlyPreparesStageBgm(false),
      mPlaysSwordPutInSound(false),
      mIsGoingToFileSelect(false),
      mHasLeftStage(false),
      unk83(0)
{
    mSystemArg->mRenderer = mRenderer;
    mSystemArg->mPlayer = mPlayer;
    mResourceLoader->setPath("rom:/World/Sound/Jack.bcsar");
    mSystemArg->addModule(mFxMgr);
    mSystemArg->mResourceLoader = mResourceLoader;
    m3DMgr->attachEngine();
    mSystemArg->addModule(m3DMgr);
    for (s32 i = 0; i < 4; i++) mHeapLevels[i] = -1;
    sMaxVoiceNum = 14;
}

// A framebuffer that draws into this image loses it.
void nngx::detachImage(nngx::TextureImage* image)
{
    if (!image) return;
    nngx::FramebufferState* sFramebufferState2 = sFramebufferState;
    nngx::Framebuffer* defaultFramebuffer = sFramebufferState2->mDefaultFramebuffer;
    while (defaultFramebuffer) {
        for (s32 i = 0; i < 2; i++) {
            s32 attachment = (s32)((u8*)defaultFramebuffer + i * 16);
            if ((u32)field<s32>(attachment, 0xC) == (u32)(s32)image) {
                if (sFramebufferState2->mFramebuffer == defaultFramebuffer) {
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
}

void nngxSetDisplayMode(s32 mode)
{
    if (sDisplayMode != mode) {
        if (mode != 0x700) {
            if (mode - 0x700 == 1) {
                sNngxTopScreenWidth = 0x320;
                goto LF;
            }
            if (mode - 0x701 != 1) return;
        }
        sNngxTopScreenWidth = 0x190;
    LF:;
        sDisplayMode = mode;
    }
}

void nngx::freeImage(s32 usage, nngx::TextureImage* image)
{
    s32 address;
    s32 aim;
    s32 area;
    s32 id;
    void* sDeallocator2 = sDeallocator;
    if (usage != 0x2010000) {
        if (usage > 0x2010000) {
            if (usage + (s32)(s32)0xFDFF0000 != 0x10000 && usage + (s32)(s32)0xFDFF0000 != 0x20000) goto L24;
            address = image->mAddress;
            if (address == 0 || !sDeallocator2) goto L24;
            aim = 0x101;
            area = image->mArea;
            id = image->mId;
        } else {
            if (usage == 0x1010000) {
                address = image->mMainMemoryAddress;
                if (address == 0 || !sDeallocator2) goto L24;
            } else {
                if (usage + (s32)(s32)0xFEFF0000 != 0x10000 && usage + (s32)(s32)0xFEFF0000 != 0x20000) goto L24;
                s32 address2 = image->mAddress;
                if (address2 != 0 && sDeallocator2) ((void (*)(s32, s32, s32, s32))sDeallocator2)(image->mArea, 0x101, image->mId, address2);
                address = image->mMainMemoryAddress;
                if (address == 0) goto L24;
                sDeallocator2 = sDeallocator;
                if (!sDeallocator2) goto L24;
            }
            id = image->mId;
            aim = 0x101;
            area = 0x10000;
        }
        ((void (*)(s32, s32, s32, s32))sDeallocator2)(area, aim, id, address);
    }
L24:;
    image->mAddress = 0;
    image->mMainMemoryAddress = 0;
    image->unk8 = 0;
}

void nngx::freeBuffer(nngx::Buffer* buffer)
{
    s32 address;
    s32 id;
    s32 area;
    s32 aim;
    s32 data = buffer->mData;
    s32 usage = field<s32>(data, 0x18);
    void* sDeallocator2 = sDeallocator;
    if (usage != 0x2010000) {
        if (usage > 0x2010000) {
            if (usage + (s32)(s32)0xFDFF0000 != 0x10000 && usage + (s32)(s32)0xFDFF0000 != 0x20000) goto L27;
            address = field<s32>(data, 0x0);
            if (address == 0 || !sDeallocator2) goto L27;
            id = buffer->mId;
            area = field<s32>(data, 0x14);
            aim = 0x102;
        } else {
            if (usage + (s32)(s32)0xFF000000 == 0x10000) {
                address = field<s32>(data, 0x4);
                if (address == 0 || !sDeallocator2) goto L27;
            } else {
                if (usage + (s32)(s32)0xFEFF0000 != 0x10000 && usage + (s32)(s32)0xFEFF0000 != 0x20000) goto L27;
                s32 vramAddress = field<s32>(data, 0x0);
                if (vramAddress != 0 && sDeallocator2) ((void (*)(s32, s32, s32, s32))sDeallocator2)(field<s32>(data, 0x14), 0x102, buffer->mId, vramAddress);
                address = field<s32>(data, 0x4);
                if (address == 0) goto L27;
                sDeallocator2 = sDeallocator;
                if (!sDeallocator2) goto L27;
            }
            id = buffer->mId;
            aim = 0x102;
            area = 0x10000;
        }
        ((void (*)(s32, s32, s32, s32))sDeallocator2)(area, aim, id, address);
    }
L27:;
    field<s32>(data, 0x0) = 0;
    field<s32>(data, 0x4) = 0;
}

void nn::os::copyThreadParameter_001062E0(s32* in, s32* out)
{
    if (out) *out = *in;
}

void nn::os::invokeThreadFunction_001062F0(s32 function, s32* parameter)
{
    ((void (*)(s32, s32))function)(*parameter, (s32)parameter);
}

void nn::os::destroyThreadParameter_001062FC()
{

}

void nn::os::initializeThreadEnvironment()
{
    nn::os::clearThreadLocalStorage();
    nn::os::initializeThreadLibrary();
    nn::os::initializeFpu();
}

void nn::os::initializeFpu()
{
    set_fpscr(0x3000000);
}

// Frees the stack that it runs on: there is no way back.
s32 nn::os::destructAutoStack(s32 stackBottom)
{
    vcall<void>(sAutoStackManager, 0xC, stackBottom, false);
    for (;;) nn::svc::exitThread();
}

void nn::os::waitCycles(s32 count)
{
    do {
        count -= 2;
    } while (count + 2 > 2);
}

s32 nn::svc::connectToPort(s32* outSession, s32 portName)
{
    s32 v2;
    s32 result = ::svc<0x2d, 0x2>(v2, portName);
    *outSession = v2;
    return result;
}

s32 nn::svc::getProcessId(s32* outId, s32 process)
{
    s32 v2;
    s32 result = ::svc<0x35, 0x2>(v2, process);
    *outId = v2;
    return result;
}

void nn::os::yieldThread()
{
    nn::svc::sleepThread(0, 0);
}

s32 nn::svc::sleepThread(s32 nanosecondsLow, s32 nanosecondsHigh)
{
    s32 v2;
    s32 result = ::svc<0xa, 0x3>(v2, nanosecondsLow, nanosecondsHigh);
    return result;
}

s32 nn::svc::waitSynchronizationN(s32* outIndex, s32* handles, s32 count, s32 isWaitAll, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v2;
    s32 result = ::svc<0x25, 0x1f>(v2, timeoutLow, (s32)handles, count, isWaitAll, timeoutHigh);
    *outIndex = v2;
    return result;
}

// Takes everything that is still free in both banks and makes it the current heaps.
// How much is left of a heap from the next multiple of 128 on; where it stands now is marked.
static s32 markRest(VramHeap* heap)
{
    const s32 position = heap->mPosition;
    heap->mMark = position;
    const u32 start = (position < 0 ? position - 127 : position + 127) / 128 * 128;
    const u32 end = heap->mStart + heap->mSize;
    return start < end ? end - start : 0;
}

VramHeapSet::VramHeapSet()
    : mIndex(0)
{
    VramHeap* heapA = sGfxMemoryMgr->mHeapA;
    createHeapA(heapA, markRest(heapA));
    VramHeap* heapB = sGfxMemoryMgr->mHeapB;
    createHeapB(heapB, markRest(heapB));

    mIndex = 0;
    sGfxMemoryMgr->mCurrentHeapA = mPairs[safeIndex(mIndex, 7)].mHeapA;
    sGfxMemoryMgr->mCurrentHeapB = mPairs[safeIndex(mIndex, 7)].mHeapB;
}

void GameAudio3DMgr::attachEngine()
{
    mManager->mEngine = mEngine;
    setSonicVelocity(5.6666665f);
}
