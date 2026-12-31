#include "Sound/ExternalSoundPlayer.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CompareText.hpp"
#include "Library/Sound/ExternalSoundPlayer.hpp"
#include "Math/GlobalRandomDisposer.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F50F8[];
extern u8 data_006F6F5C[];

nw::snd::internal::ExternalSoundPlayer::ExternalSoundPlayer()
{
    mSoundList.mNode.mNext = &mSoundList.mNode;
    mSoundList.mCount = 0;
    mSoundList.mNode.mPrev = &mSoundList.mNode;
    mPlayableSoundCount = 1;
}

// GameFramework's callback around drawing: locks the draw context or gives it free again.
void lockGraphics(bool isLocking)
{
    sead::Graphics* sGraphics2 = sGraphics;
    if (!isLocking) {
        sGraphics2->unlockDrawContext();
        return;
    }
    sGraphics2->lockDrawContext();
}

// Also makes the factory for resources that no other factory takes and puts it into the list.
sead::ResourceMgr::ResourceMgr()
{
    void* factory;
    mFactories.mStartEnd.mNext = &mFactories.mStartEnd;
    mFactories.mCount = 0;
    mFactories.mStartEnd.mPrev = &mFactories.mStartEnd;
    mPostCreateResources.mStartEnd.mNext = &mPostCreateResources.mStartEnd;
    mPostCreateResources.mCount = 0;
    mPostCreateResources.mStartEnd.mPrev = &mPostCreateResources.mStartEnd;
    mDecompressors.mStartEnd.mNext = &mDecompressors.mStartEnd;
    mDecompressors.mCount = 0;
    mDecompressors.mStartEnd.mPrev = &mDecompressors.mStartEnd;
    mNullResourceFactory = NULL;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    if (sHeapMgr2) {
        void* p = operator new(0x4C, sHeapMgr2->findContainHeap(this), 4);
        if (!p) {
            factory = NULL;
        } else {
            field<s32>(p, 0x10) = 0;
            field<s32>(p, 0x14) = 0;
            field<s32>(p, 0x18) = (s32)p;
            field<s32>(p, 0x1C) = 0;
            new (p) sead::IDisposer();
            factory = p;
            field<s32>(p, 0x0) = (s32)data_006F5CE4;
            field<s32>(p, 0x24) = (s32)((u8*)p + 0x2C);
            field<s32>(p, 0x28) = 32;
            field<u8>(field<s32>(p, 0x24), 0x1F) = 0;
            field<u8>(field<s32>(p, 0x24), 0x0) = 0;
            field<s32>(p, 0x20) = (s32)data_006F5BF8;
            field<s32>(factory, 0x0) = (s32)data_006F6F5C;
        }
        mNullResourceFactory = (sead::ResourceFactory*)factory;
        void* nameBuffer = (void*)field<s32>(factory, 0x24);
        s32 nameLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(""))->calcLength();
        s32 nameBufferSize = field<s32>(factory, 0x28);
        if (nameBufferSize <= nameLength) nameLength = nameBufferSize - 1;
        memcpy(nameBuffer, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(""))->cstr(), nameLength);
        sead::ListNode* listNode = factory ? (sead::ListNode*)((u8*)factory + 0x10) : NULL;
        field<u8>(nameBuffer, nameLength) = 0;
        s32 lastList = field<s32>(listNode, 0xC);
        if (lastList != 0) {
            field<s32>(listNode, 0xC) = 0;
            listNode->erase();
            field<s32>(lastList, 0x8)--;
        }
        field<s32>(listNode, 0xC) = (s32)&mFactories;
        mFactories.mStartEnd.insertFront(listNode);
        mFactories.mCount++;
    }
}

void sead::createGlobalRandom(sead::Heap* heap)
{
    if (!sGlobalRandom) {
        void* p = operator new[](32, heap, 4);
        void* p2 = p;
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x10);
        if (iDisposer) new (iDisposer) sead::GlobalRandomDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sGlobalRandomDisposer = iDisposer;
        if (p2) {
            ((sead::Random*)p2)->init();
        } else {
            p2 = NULL;
        }
        sGlobalRandom = (sead::Random*)p2;
    }
}

void sead::FileDeviceMgr::mount(sead::FileDevice* device, const sead::SafeString& driveName)
{
    bool isEmpty = driveName.isEqual(sEmptyString);
    if (!isEmpty) device->mDriveName.copy(driveName);
    sead::ListNode* listNode = device ? &device->mListNode : NULL;
    s32 lastList = field<s32>(listNode, 0xC);
    if (lastList != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(lastList, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mDevices;
    mDevices.mStartEnd.insertFront(listNode);
    mDevices.mCount++;
}
