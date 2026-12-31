#include "Sound/AudioTaskParts.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Raw.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioResourceLoader.hpp"
#include "Sound/AudioStopper.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/AudioSystemArg.hpp"
#include "Sound/AudioSystemDisposer.hpp"
#include "Sound/AudioTask.hpp"
#include "Sound/AudioTaskInstance.hpp"
#include "Sound/TaskParameter.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern u8 data_006F761C[];
extern u8 data_006F762C[];

sead::AudioSystem* sead::AudioSystem::createInstance(sead::Heap* heap)
{
    if (!sAudioSystem) {
        void* p = operator new[](0x3C, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (iDisposer) new (iDisposer) sead::AudioSystemDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sAudioSystemDisposer = (sead::AudioSystemDisposer*)iDisposer;
        if (p) {
            field<s32>(p, 0x14) = 0;
            field<s32>(p, 0x0) = (s32)data_006F762C;
            field<s32>(p, 0x18) = 0;
            field<s32>(p, 0x1C) = 0;
            field<s32>(p, 0x20) = 0;
            field<s32>(p, 0x2C) = 0;
            field<s32>(p, 0x28) = (s32)((u8*)p + 0x24);
            field<s32>(p, 0x34) = 0;
            field<s32>(p, 0x24) = (s32)((u8*)p + 0x24);
            field<u8>(p, 0x38) = 0;
            field<u8>(p, 0x39) = 0;
            field<u8>(p, 0x3A) = 0;
            field<u8>(p, 0x3B) = 0;
            field<s32>(p, 0x30) = 4;
        }
        sAudioSystem = (sead::AudioSystem*)p;
    }
    return sAudioSystem;
}

void sead::AudioSystem::deleteInstance()
{
    sead::AudioSystemDisposer* sAudioSystemDisposer2 = sAudioSystemDisposer;
    if (sAudioSystemDisposer2) {
        sAudioSystemDisposer = NULL;
        (((sead::IDisposer*)sAudioSystemDisposer2))->~IDisposer();
        sead::AudioSystem* sAudioSystem2 = sAudioSystem;
        if (sAudioSystem2) vcall<void>(sAudioSystem2, 0x8);
        sAudioSystem = NULL;
    }
}

// The player first, then the task, then each module: effects and 3D sound.
void sead::AudioSystem::calc()
{
    if (mIsInitialized) {
        sead::AudioPlayer* player = mPlayer;
        if (player) player->calc();
        sead::AudioStopper* audioStopper = unk18;
        if (audioStopper) audioStopper->calc();
        if (mModules.mCount != 0) {
            sead::ListNode* next = mModules.mStartEnd.mNext;
            s32 modulesOffset = mModulesOffset;
            for (;;) {
                s32 v5 = (s32)((u8*)next + -modulesOffset);
                if (v5 == (s32)((u8*)this + -mModulesOffset + 0x24)) break;
                vcall<void>(v5, 0x1C);
                next = (sead::ListNode*)field<s32>(v5, modulesOffset + 0x4);
            }
        }
    }
}

void sead::AudioSystem::initialize(sead::AudioSystemArg* arg, sead::Heap* heap)
{
    s32 modulesOffset;
    if (heap) {
        mHeap = heap;
    } else {
        mHeap = sead::Heap::getCurrent();
    }
    if (arg) {
        mRenderer = arg->mRenderer;
        unk18 = (sead::AudioStopper*)arg->unk8;
        mPlayer = arg->mPlayer;
        mResourceLoader = arg->mResourceLoader;
        while (arg->mModules.mCount != 0) {
            sead::ListNode* listNode = arg->mModules.popFront();
            sead::ListNode* listNode2 = listNode;
            if (listNode2) modulesOffset = arg->mModulesOffset;
            if (listNode2) listNode = (sead::ListNode*)((u8*)listNode + -modulesOffset);
            mModules.mStartEnd.insertFront((sead::ListNode*)((u8*)listNode + mModulesOffset));
            mModules.mCount++;
        }
    }
    if (!mRenderer) {
        mRenderer = new (heap, 4) sead::AudioRenderer();
        mOwnsRenderer = true;
    }
    if (!mPlayer) {
        mPlayer = new (heap, 4) sead::AudioPlayer();
        mOwnsPlayer = true;
    }
    if (!unk18) {
        unk18 = new (heap, 4) sead::AudioStopperCtr();
        unk3A = 1;
    }
    sead::AudioRenderer* renderer = mRenderer;
    if (renderer) renderer->initialize();
    sead::AudioPlayer* player = mPlayer;
    if (player) player->vf10();
    sead::AudioStopper* audioStopper = unk18;
    if (audioStopper) audioStopper->initialize(this);
    sead::AudioResourceLoader* resourceLoader = mResourceLoader;
    if (resourceLoader) resourceLoader->load(this);
    if (mModules.mCount != 0) {
        sead::ListNode* next = mModules.mStartEnd.mNext;
        s32 modulesOffset2 = mModulesOffset;
        for (;;) {
            s32 module = (s32)((u8*)next + -modulesOffset2);
            if (module == (s32)((u8*)this + -mModulesOffset + 0x24)) break;
            vcall<void>(module, 0x14, (s32)this, (s32)heap);
            next = (sead::ListNode*)field<s32>(module, modulesOffset2 + 0x4);
        }
    }
    sead::AudioResourceLoader* resourceLoader2 = mResourceLoader;
    if (resourceLoader2) resourceLoader2->setUpPlayer();
    mIsInitialized = true;
}

void sead::AudioTask::calc()
{
    sead::AudioSystem* sAudioSystem2 = sAudioSystem;
    if (sAudioSystem2) sAudioSystem2->calc();
}

void sead::AudioTask::exit()
{
    sead::AudioSystem* sAudioSystem2 = sAudioSystem;
    if (!sAudioSystem2) return;
    sAudioSystem2->finalize();
}

void sead::AudioTask::enter()
{

}

void sead::AudioTask::prepare()
{
    sead::Heap* heap = sead::Heap::getCurrent();
    s32 parameter = mParameter;
    sead::AudioSystemArg* audioSystemArg = sead::DynamicCast<sead::AudioSystemArg>((sead::TaskParameter*)parameter);
    sead::AudioSystem::createInstance(heap)->initialize(audioSystemArg, heap);
}

sead::AudioTask::AudioTask(sead::TaskConstructArg* a1)
    : sead::CalculateTask(a1, "AudioTask")
{
    mIsInstance = false;
    mInstanceName = NULL;
    void* p = operator new(8);
    if (p) {
        field<s32>(p, 0x0) = (s32)data_006F5988;
        field<s32>(p, 0x4) = 0x4A0924;
    }
    mInstanceName = (sead::SafeString*)p;
}

sead::AudioTask::~AudioTask()
{
    sead::SafeString* instanceName = mInstanceName;
    if (instanceName) {
        deleteObject(instanceName);
        mInstanceName = NULL;
    }
    if (sAudioSystem) sead::AudioSystem::deleteInstance();
    if (mIsInstance) sAudioTask = NULL;
}
