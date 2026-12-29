#include "Gfx/LightMgrLoadResource.hpp"

#include "Collision/CollisionMgrAddCollider.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ModelResource* LightMgr::loadResource(const sead::SafeString& name)
{
    s32 loadArg[20];
    field<s32>(loadArg, 0x8) = 0;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    new ((u8*)loadArg + 0x2C) sead::SafeString("World/Environment/LightSet");
    new ((u8*)loadArg + 0x3C) sead::SafeString(name.mStringTop);
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    field<u8>(loadArg, 0x34) = 7;
    field<u8>(loadArg, 0x35) = 4;
    field<u8>(loadArg, 0x36) = 0;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x38) = 0;
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x4C) = 1;
    field<u8>(loadArg, 0x4C) = 0;
    const char* p = ((sead::SafeString*)((u8*)loadArg + 0x3C))->cstr();
    sead::FormatFixedSafeString<128> path("%s/%s", ((sead::SafeString*)((u8*)loadArg + 0x2C))->cstr(), p);
    sead::FileDevice* fileDevice = sGameResourceMgr->findDevice(path, -1);
    field<s32>(loadArg, 0x48) = (s32)fileDevice;
    if (fileDevice) {
        field<u8>(loadArg, 0x37) = 1;
        field<u8>(loadArg, 0x36) = 0xF;
        field<u8>(loadArg, 0x38) = 1;
        fileDevice = (sead::FileDevice*)sModelResourceMgr->load((ModelLoadArg*)loadArg);
    }
    return (ModelResource*)fileDevice;
}
