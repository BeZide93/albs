#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0010D3F0_18;
struct S_0010D3F0_34;
struct S_0010D3F0_34_24;
struct S_0010D638_14;
struct S_0010D638_18;
struct S_0010D638__0;
namespace sead { class FileDevice; }
namespace sead { class FileDeviceMgr; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }
namespace sead { class Heap; }

// 0x28 bytes, as far as is known
class sead::FileDeviceMgr
{
public:
    void unmount(sead::FileDevice* device); // 0048E620
    sead::FileDevice* tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, u32 divSize); // 0048E59C
    void mount(sead::FileDevice* device, const sead::SafeString& driveName); // 0010D638
    static sead::FileDeviceMgr* createInstance(sead::Heap* heap); // 0010C930
    u8* tryLoad(sead::FileLoadArg* arg); // 0048E4B4
    sead::FileDevice* findDeviceFromPath(const sead::SafeString& path, sead::BufferedSafeString* outPathNoDrive); // 0057E2F8
    sead::FileDevice* findDevice(const sead::SafeString& driveName); // 0057E254

    s32 unk0; // 0
    u8 unk4[0xc];
    sead::ListImpl mDevices; // 10
    sead::FileDevice* mDefaultDevice; // 1C
    sead::FileDevice* mMainDevice; // 20
    void* mRomArchiveBuffer; // 24
};

// 0x20 bytes, as far as is known
struct S_0010D3F0_34_24
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x4c bytes, as far as is known
struct S_0010D3F0_34
{
    s32 unk0; // 0
    u8 unk4[0xc];
    sead::ListNode unk10; // 10
    S_0010D3F0_34* unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    S_0010D3F0_34_24* unk24; // 24
    s32 unk28; // 28
    S_0010D3F0_34_24 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0010D3F0_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0010D638_18
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0010D638__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0010D638_14
{
    u8 unk0[0x4];
    S_0010D638_14* unk4; // 4
    sead::FileDevice* unk8; // 8
};

void lockGraphics(bool isLocking); // 0010D3D0
namespace sead { void createGlobalRandom(sead::Heap* heap); } // 0010D5C8

extern u8 data_006F5CE4[];
extern sead::IDisposer* sGlobalRandomDisposer;
