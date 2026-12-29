#include "Actor/EventPlayerHost.hpp"
#include "Event/EventSoundCommands.hpp"
#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/RomArchive.hpp"
#include "Library/RomArchiveMount.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileDeviceMgrDisposer.hpp"
#include "Resource/MainFileDevice.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F55B8[];

sead::FileDeviceMgr* sead::FileDeviceMgr::createInstance(sead::Heap* heap)
{
    if (!sFileDeviceMgr) {
        void* p = operator new[](0x28, heap, 4);
        void* fileDeviceMgr = p;
        if (!fileDeviceMgr) {
            sFileDeviceMgrDisposer = (sead::IDisposer*)fileDeviceMgr;
            fileDeviceMgr = NULL;
        } else {
            new (p) sead::FileDeviceMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sFileDeviceMgrDisposer = (sead::IDisposer*)p;
            field<s32>(fileDeviceMgr, 0x14) = (s32)((u8*)fileDeviceMgr + 0x10);
            field<s32>(fileDeviceMgr, 0x18) = 0;
            field<s32>(fileDeviceMgr, 0x10) = (s32)((u8*)fileDeviceMgr + 0x10);
            field<s32>(fileDeviceMgr, 0x1C) = 0;
            field<s32>(fileDeviceMgr, 0x20) = 0;
            sead::HeapMgr* sHeapMgr2 = sHeapMgr;
            if (sHeapMgr2) {
                sead::Heap* heap2 = sHeapMgr2->findContainHeap(fileDeviceMgr);
                nn::fs::initialize();
                s32 romMemorySize = nn::fs::getRomRequiredMemorySize(16, 16, true);
                void* romMemory = operator new[](romMemorySize, heap2, 4);
                field<s32>(fileDeviceMgr, 0x24) = (s32)romMemory;
                nn::fs::mountRom(16, 16, romMemory, romMemorySize, true);
                sead::MainFileDevice* mainFileDevice = new (heap2, 4) sead::MainFileDevice(heap2);
                field<s32>(fileDeviceMgr, 0x20) = (s32)mainFileDevice;
                ((sead::FileDeviceMgr*)fileDeviceMgr)->mount((sead::FileDevice*)mainFileDevice, sEmptyString);
                field<s32>(fileDeviceMgr, 0x1C) = field<s32>(fileDeviceMgr, 0x20);
            }
        }
        sFileDeviceMgr = (sead::FileDeviceMgr*)fileDeviceMgr;
    }
    return sFileDeviceMgr;
}
