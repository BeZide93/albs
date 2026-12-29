#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Player/PlayerAnimName.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerModelResources::loadStageAnims()
{
    s32 path[67];
    s32 loadArg[20];
    s32 b50[11];
    field<s32>(b50, 0x1C) = (s32)sGameResourceMgr->resetLinkAnimHeap();
    s32 isLoaded = 0;
    s32 v3 = isLoaded;
    field<s32>(b50, 0x8) = (s32)&sStageMgr->mLocation;
    field<s32>(b50, 0x20) = (s32)path + 0xB;
    for (s32 i = 0x97; i < 0xB0; i++) {
        s32 animId = (s16)i;
        if (isStageAnim((s16)i, (StageLocation*)field<s32>(b50, 0x8))) {
            new (loadArg) sead::SafeString((const char*)data_006C57E0);
            field<s32>(loadArg, 0x8) = v3;
            field<s32>(loadArg, 0xC) = v3;
            field<s32>(loadArg, 0x10) = 32;
            field<s32>(loadArg, 0x14) = v3;
            field<s32>(loadArg, 0x1C) = v3;
            field<s32>(loadArg, 0x18) = v3;
            new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
            field<s32>(loadArg, 0x20) = v3;
            field<s32>(loadArg, 0x24) = v3;
            field<s32>(loadArg, 0x40) = 0x345C30;
            field<u8>(loadArg, 0x34) = 7;
            field<u8>(loadArg, 0x38) = v3;
            field<s32>(loadArg, 0x28) = v3;
            field<u8>(loadArg, 0x4C) = 1;
            field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
            field<s32>(path, 0x4) = (s32)path + 0xC;
            field<s32>(path, 0x8) = 0x100;
            s32 folderName = field<s32>(b50, 0x20);
            field<u8>(loadArg, 0x35) = 4;
            field<u8>(loadArg, 0x36) = v3;
            field<u8>(loadArg, 0x37) = v3;
            field<s32>(loadArg, 0x44) = v3;
            field<s32>(loadArg, 0x48) = v3;
            field<u8>(folderName, 0x100) = v3;
            field<u8>(path, 0xC) = v3;
            field<s32>(path, 0x0) = (s32)data_006F5BD0;
            void* p = (void*)field<s32>(path, 0x4);
            const char* p2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LinkAnm2/"))->cstr();
            s32 j = 0;
            for (;;) {
                if (p2[j] != 0) {
                    j++;
                    if (j <= 0x40000) continue;
                    break;
                }
                if (j > 0x40000) break;
            L55:;
                s32 bufferSize = field<s32>(path, 0x8);
                if (bufferSize <= j) j = bufferSize - 1;
                memcpy(p, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LinkAnm2/"))->cstr(), j);
                field<u8>(p, j) = v3;
                ((sead::BufferedSafeString*)path)->append(*getPlayerAnimName(animId), -1);
                ((sead::BufferedSafeString*)path)->append(".bch", -1);
                field<u8>(loadArg, 0x35) = 0xFF;
                s32 v14 = field<s32>(b50, 0x1C);
                field<u8>(loadArg, 0x37) = v3;
                field<s32>(loadArg, 0x44) = v14;
                s32 v15 = field<s32>(path, 0x4);
                field<u8>(loadArg, 0x4C) = v3;
                field<s32>(loadArg, 0x40) = v15;
                ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
                AnimData* animData = modelResource->findAnim(*getPlayerAnimName(animId), 0);
                AnimData** p3 = &mAnims[i];
                *p3 = animData;
                animData->bind((ModelData*)mModels[0]);
                (*p3)->bind((ModelData*)mSilhouetteModels[0]);
                isLoaded = 1;
                goto L90;
            }
            j = v3;
            goto L55;
        }
        mAnims[i] = (AnimData*)v3;
    L90:;
    }
    return isLoaded;
}
