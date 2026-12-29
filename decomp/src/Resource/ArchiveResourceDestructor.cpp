#include "Resource/ArchiveResourceDestructor.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/SharcArchiveRes.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006D68CC[];
extern u8 data_006D68E4[];

void func_0058E5A8(S_0058E5A8* a0)
{
    s8 v = a0->unkD1;
    a0->unk0 = (s32)data_006D68E4;
    field<s32>(a0, -0x10) = (s32)data_006D68CC;
    if (v >= 0) {
        GameResourceMgr* sGameResourceMgr2 = sGameResourceMgr;
        if ((u32)(s32)sGameResourceMgr2->mArchives[v] == (u32)(s32)((u8*)a0 + -0x10)) sGameResourceMgr2->mArchives[v] = NULL;
    }
    (((sead::FileDevice*)&a0->unkD4))->sead::FileDevice::~FileDevice();
    (((sead::SharcArchiveRes*)(sead::SharcArchiveRes*)a0))->sead::SharcArchiveRes::~SharcArchiveRes();
    (((sead::IDisposer*)(sead::IDisposer*)((u8*)a0 + -0x10)))->sead::IDisposer::~IDisposer();
    deleteObject((u8*)a0 + -0x10);
}
