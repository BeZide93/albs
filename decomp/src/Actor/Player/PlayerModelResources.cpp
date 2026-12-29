#include "Actor/Player/EventPlayerArg.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerAnimName.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveFileDevice.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Resource/H3dHeader.hpp"
#include "Resource/ModelResource.hpp"
#include "Resource/Path.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Byaml.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

void func_003A55E8();
extern f32 data_006A3284[];
extern u8 data_006F6E6C[];

sead::Heap* GameResourceMgr::resetPlayerItemHeap()
{
    sead::Heap* heap = mPlayerItemLevel.mHeap;
    heap->freeAll();
    return mPlayerItemLevel.mHeap;
}

sead::Heap* GameResourceMgr::getPlayerItemHeap()
{
    return mPlayerItemLevel.mHeap;
}

GameResource* GameResourceMgr::load(GameLoadArg* arg)
{
    s32 loadContext[104];
    sead::ArchiveFileDevice* archiveDevice;
    s32 previousHeap;
    GameResource* gameResource;
    field<s32>(loadContext, 0x4) = (s32)data_006F5988;
    const char* stringTop = arg->mPath.mStringTop;
    field<s32>(loadContext, 0xC) = (s32)arg->mInstanceHeap;
    field<s32>(loadContext, 0x10) = (s32)arg->mLoadDataHeap;
    field<s32>(loadContext, 0x14) = arg->mInstanceAlignment;
    field<s32>(loadContext, 0x18) = arg->mLoadDataAlignment;
    field<s32>(loadContext, 0x1C) = (s32)arg->mLoadDataBuffer;
    field<s32>(loadContext, 0x20) = arg->mLoadDataBufferSize;
    field<s32>(loadContext, 0x24) = (s32)arg->mFactory;
    field<s32>(loadContext, 0x28) = (s32)arg->mDevice;
    u32 divSize = arg->mDivSize;
    field<s32>(loadContext, 0x30) = (s32)data_006F5988;
    field<s32>(loadContext, 0x2C) = divSize;
    field<s32>(loadContext, 0x34) = (s32)arg->mFolder.mStringTop;
    field<u8>(loadContext, 0x38) = (u8)arg->mLevel;
    field<u8>(loadContext, 0x39) = (u8)arg->mArchive;
    field<u8>(loadContext, 0x3A) = arg->unk36;
    bool copiesData = arg->mCopiesData;
    field<u8>(loadContext, 0x3B) = copiesData;
    bool isUnlisted = arg->mIsUnlisted;
    s32 isAlwaysNew = copiesData;
    s32 v2 = 0;
    if (isAlwaysNew == v2) {
        isAlwaysNew = isUnlisted;
        v2 = 0;
    }
    field<u8>(loadContext, 0x3C) = isUnlisted;
    if (isAlwaysNew == v2) {
        gameResource = find(stringTop, (s8)mLevel);
        if (gameResource) return gameResource;
    }
    const char* path = arg->mPath.cstr();
    new ((void*)((s32)loadContext + 0x8C)) sead::FormatFixedSafeString<256>("%s/%s", arg->mFolder.cstr(), path);
    s32 v5 = field<s32>(loadContext, 0x90);
    field<s32>(loadContext, 0x8) = v5;
    s32 archiveIndex = arg->mArchive;
    field<u8>(loadContext, 0x0) = archiveIndex;
    if (field<s32>(loadContext, 0x28) != 0) {
        s32 archiveSlot = 0;
        while (!mArchives[archiveSlot] || (u32)field<s32>(loadContext, 0x28) != (u32)(s32)&mArchives[archiveSlot]->mFileDevice) {
            archiveSlot++;
            if (archiveSlot >= 7) goto L88;
        }
        field<u8>(loadContext, 0x0) = archiveSlot;
    } else {
        if (archiveIndex >= 0) {
            for (;;) {
                if (mArchives[archiveIndex]) {
                    archiveDevice = &mArchives[archiveIndex]->mFileDevice;
                    field<u8>(loadContext, 0x198) = 0;
                    bool v6 = archiveDevice->tryIsExistFile((bool*)((s32)loadContext + 0x198), (const char*)v5);
                    if (v6 && field<u8>(loadContext, 0x198) != 0) break;
                }
                archiveIndex--;
                if (archiveIndex >= 0) continue;
                archiveDevice = NULL;
            L7D:;
                field<s32>(loadContext, 0x28) = (s32)archiveDevice;
                if (archiveDevice) goto L88;
                field<s32>(loadContext, 0x28) = (s32)mFileDevice;
                field<u8>(loadContext, 0x0) = 0xFF;
                goto L88;
            }
            if ((s32)loadContext == 0) goto L7D;
            field<u8>(loadContext, 0x0) = archiveIndex;
            goto L7D;
        }
        field<s32>(loadContext, 0x28) = (s32)mFileDevice;
    }
L88:;
    s32 usedLevel = 7;
    s32 needsLock = 1;
    s8 argLevel = field<s8>(loadContext, 0x38);
    if ((u32)field<s32>(loadContext, 0x28) == (u32)(s32)mFileDevice) field<u8>(loadContext, 0x0) = 0xFF;
    if (argLevel < 7) {
        usedLevel = argLevel;
        field<s32>(loadContext, 0x10) = (s32)mLevels[((u32)argLevel < 7 ? usedLevel : 0)].mHeap;
        field<s32>(loadContext, 0xC) = (s32)mLevels[((u32)argLevel < 7 ? usedLevel : 0)].mHeap;
    } else {
        if (field<s32>(loadContext, 0x10) == 0) {
            field<s32>(loadContext, 0x10) = (s32)mCurrentHeap;
            usedLevel = (s8)mLevel;
        }
        if (field<s32>(loadContext, 0xC) == 0) {
            field<s32>(loadContext, 0xC) = (s32)mCurrentHeap;
            usedLevel = (s8)mLevel;
        }
    }
    if ((u32)field<s32>(loadContext, 0x28) != (u32)(s32)mFileDevice && field<u8>(loadContext, 0x3B) == 0) {
        needsLock = 0;
        field<s32>(loadContext, 0x10) = 0;
        field<s32>(loadContext, 0x1C) = 0;
    }
    field<s32>(loadContext, 0x50) = 0;
    field<s32>(loadContext, 0x54) = 0;
    field<s32>(loadContext, 0x58) = (s32)loadContext + 64;
    field<s32>(loadContext, 0x5C) = 0;
    new ((void*)((s32)loadContext + 64)) sead::IDisposer();
    field<s32>(loadContext, 0x40) = (s32)data_006F5CE4;
    field<s32>(loadContext, 0x64) = (s32)loadContext + 0x6C;
    field<s32>(loadContext, 0x68) = 32;
    sead::CriticalSection* criticalSection = NULL;
    field<u8>(field<s32>(loadContext, 0x64), 0x1F) = 0;
    field<u8>(field<s32>(loadContext, 0x64), 0x0) = 0;
    field<s32>(loadContext, 0x60) = (s32)data_006F5BF8;
    field<s32>(loadContext, 0x40) = (s32)data_006F6E6C;
    if (field<s32>(loadContext, 0x24) == 0) field<s32>(loadContext, 0x24) = (s32)loadContext + 64;
    if (needsLock != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    sead::Heap* instanceHeap = (sead::Heap*)field<s32>(loadContext, 0xC);
    if (!instanceHeap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(instanceHeap);
    }
    sead::Resource* resource = sResourceMgr->tryCreate((GameLoadArg*)((s32)loadContext + 4));
    GameResource* loadedResource = sead::DynamicCast<GameResource>(resource);
    sead::Heap* oldHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(oldHeap);
    if (criticalSection) criticalSection->unlock();
    if (loadedResource) {
        loadedResource->mName.copy(arg->mPath);
        loadedResource->mLevel = usedLevel;
        s8 usedArchive = field<s8>(loadContext, 0x0);
        loadedResource->mArchive = usedArchive;
        if (field<u8>(loadContext, 0x3C) == 0 && usedArchive >= -1) {
            s32 v21 = usedLevel;
            if (v21 < 7) {
                ResourceLevel* resourceLevel = &mLevels[((u32)v21 < 7 ? usedLevel : 0)];
                s32 ptrNum = resourceLevel->mResources.mPtrNum;
                if (ptrNum < resourceLevel->mResources.mPtrNumMax) {
                    resourceLevel->mResources.mPtrs[ptrNum] = loadedResource;
                    resourceLevel->mResources.mPtrNum++;
                }
            }
        }
    }
    (((sead::ResourceFactory*)(sead::ResourceFactory*)((s32)loadContext + 64)))->sead::ResourceFactory::~ResourceFactory();
    gameResource = loadedResource;
    return gameResource;
}

// The device that has World/name: the archive's own one or the common one; NULL if there is no such file.
sead::FileDevice* GameResourceMgr::findWorldFileDevice(const sead::SafeString& name, s32 archive)
{
    s32 exists[1];
    sead::FileDevice* fileDevice;
    sead::FormatFixedSafeString<256> path("World/%s", name.cstr());
    s32 needsLock = 1;
    if (archive >= 0) {
        ArchiveResource* archiveResource = mArchives[archive];
        if (archiveResource) {
            ArchiveResource* archiveResource2 = mArchives[archive];
            needsLock = 0;
            fileDevice = &archiveResource2->mFileDevice;
            goto L1F;
        }
    }
    fileDevice = mFileDevice;
L1F:;
    sead::CriticalSection* criticalSection = NULL;
    if (needsLock != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    field<u8>(exists, 0x0) = 0;
    if (fileDevice->tryIsExistFile((bool*)exists, path)) {
        u8 doesExist = field<u8>(exists, 0x0);
        if (doesExist != 0) goto L30;
    }
    fileDevice = NULL;
L30:;
    if (criticalSection) criticalSection->unlock();
    return fileDevice;
}

// Some animations are only loaded in certain stages; without a location it says whether this is one of them.
bool PlayerModelResources::isStageAnim(s32 anim, StageLocation* location)
{
    s32 v;
    s32 v4;
    s32 v2;
    s32 v3;
    switch (anim - 0x97) {
    case 0: case 1: case 2: case 3:
        if (!location || (location->mCourse == cCourse_FieldDark && location->mStage == 0x25)) return true;
        return false;
    case 4: case 5:
        if (!location || (location->mCourse == cCourse_FieldLight && location->mStage == 0x21)) return true;
        return false;
    case 6:
        if (location) {
            Course course = location->mCourse;
            v = course != cCourse_FieldLight || location->mStage != 6 ? 0 : 1;
            if (course != cCourse_FieldLight || location->mStage != 0x1A) goto L37;
            goto L35;
        }
        break;
    case 7: case 8: case 9: case 10: case 11:
        if (location) {
            Course course2 = location->mCourse;
            v = course2 != cCourse_IndoorLight || location->mStage != 0 ? 0 : 1;
            if (course2 != cCourse_IndoorDark || location->mStage != 3) goto L37;
            goto L35;
        }
        break;
    case 12: case 13:
        if (!location || (location->mCourse == cCourse_CaveDark && location->mStage == 9)) return true;
        return false;
    case 14: case 15:
        if (!location) {
            v2 = 1;
        } else {
            Course course3 = location->mCourse;
            v2 = course3 != cCourse_DungeonEast || location->mStage != 2 ? 0 : 1;
            if (course3 != cCourse_FieldLight || location->mStage != 0x13) {
                v3 = 0;
                goto L5E;
            }
        }
        v3 = 1;
    L5E:;
        v = v2 | v3;
        if (location && (location->mCourse != cCourse_FieldDark || location->mStage != 0xF)) goto L37;
        goto L35;
    case 16:
        if (location) {
            Course course4 = location->mCourse;
            v = course4 != cCourse_IndoorLight || location->mStage != 0x12 ? 0 : 1;
            if (course4 != cCourse_FieldLight || location->mStage != 0xA) goto L37;
            goto L35;
        }
        break;
    case 17: case 18:
        if (!location || (location->mCourse == cCourse_IndoorLight && location->mStage == 0)) return true;
        return false;
    case 19:
        if (location) {
            Course course5 = location->mCourse;
            v = course5 != cCourse_FieldLight || location->mStage != 0x28 ? 0 : 1;
            if (course5 != cCourse_FieldLight || location->mStage != 0x2B) goto L37;
            goto L35;
        }
        break;
    case 20:
        if (!location || (location->mCourse == cCourse_CaveLight && location->mStage == 0xE)) return true;
        return false;
    case 21:
        if (!location || (location->mCourse == cCourse_FieldLight && location->mStage == 0x1A)) return true;
        return false;
    case 22: case 23:
        if (!location || (location->mCourse == cCourse_IndoorLight && location->mStage == 0xB)) return true;
        return false;
    case 24:
        if (!location || (location->mCourse == cCourse_CaveDark && location->mStage == 9)) return true;
        return false;
    default:
        return false;
    }
    v = 1;
    goto L35;
L37:;
    v4 = 0;
    return v | v4;
L35:;
    v4 = 1;
    return v | v4;
}

bool PlayerModelResources::loadItemModels()
{
    s32 loadArg[20];
    s32 b48[3];
    s32 result;
    s32 item3;
    s32 item;
    s32 item2;
    s32 isChanged = 0;
    s32 itemIndex = isChanged;
    do {
        switch ((u8)itemIndex) {
        case 0: case 2:
            item = 4;
            break;
        case 1:
            item = 3;
            break;
        case 3:
            item = 6;
            break;
        case 4:
            item = 0xB;
            break;
        case 5:
            item = 8;
            break;
        case 6:
            item = 7;
            break;
        case 7:
            item = 9;
            break;
        case 8:
            item = 0xA;
            break;
        case 9:
            item = 0xC;
            break;
        case 10:
            item = 0xD;
            break;
        default:
            item = 0x2D;
            break;
        }
        s32 itemLevel = sPlayerMgr->getItemLevel(item);
        if (itemLevel != mItemLevels[itemIndex]) isChanged = 1;
        switch ((u8)itemIndex) {
        case 0: case 2:
            item2 = 4;
            break;
        case 1:
            item2 = 3;
            break;
        case 3:
            item2 = 6;
            break;
        case 4:
            item2 = 0xB;
            break;
        case 5:
            item2 = 8;
            break;
        case 6:
            item2 = 7;
            break;
        case 7:
            item2 = 9;
            break;
        case 8:
            item2 = 0xA;
            break;
        case 9:
            item2 = 0xC;
            break;
        case 10:
            item2 = 0xD;
            break;
        default:
            item2 = 0x2D;
            break;
        }
        s32 v5 = (s32)((u8*)this + itemIndex * 4);
        itemIndex++;
        field<s32>(v5, 0x3D8) = sPlayerMgr->getItemLevel(item2);
    } while (itemIndex < 0xB);
    s32 clothes2 = sPlayerMgr->getItemLevel(0x1F) - 2;
    s8 clothes = mClothes;
    if (clothes2 < 0) clothes2 = 0;
    s32 v7 = (s8)clothes2;
    if (clothes != v7) {
        mClothes = v7;
    } else if (isChanged == 0) {
        result = 0;
        return result;
    }
    field<s32>(b48, 0x8) = (s32)sGameResourceMgr->resetPlayerItemHeap();
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    s32 i = 0;
    sTextureResource = actorProfile->mModelResources[19];
    do {
        switch ((u8)i) {
        case 0: case 2:
            item3 = 4;
            break;
        case 1:
            item3 = 3;
            break;
        case 3:
            item3 = 6;
            break;
        case 4:
            item3 = 0xB;
            break;
        case 5:
            item3 = 8;
            break;
        case 6:
            item3 = 7;
            break;
        case 7:
            item3 = 9;
            break;
        case 8:
            item3 = 0xA;
            break;
        case 9:
            item3 = 0xC;
            break;
        case 10:
            item3 = 0xD;
            break;
        default:
            item3 = 0x2D;
            break;
        }
        s32 itemLevel2 = sPlayerMgr->getItemLevel(item3);
        if (itemLevel2 == 0) itemLevel2 = 2;
        f32 modelName = data_006A3284[i * 4 + itemLevel2];
        new (loadArg) sead::SafeString((const char*)data_006C57E0);
        field<s32>(loadArg, 0x8) = 0;
        field<s32>(loadArg, 0xC) = 0;
        field<s32>(loadArg, 0x10) = 32;
        field<s32>(loadArg, 0x1C) = 0;
        field<s32>(loadArg, 0x14) = 0;
        field<s32>(loadArg, 0x18) = 0;
        field<s32>(loadArg, 0x20) = 0;
        field<s32>(loadArg, 0x24) = 0;
        field<s32>(loadArg, 0x28) = 0;
        new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
        field<u8>(loadArg, 0x34) = 7;
        field<u8>(loadArg, 0x35) = 4;
        field<s32>(loadArg, 0x40) = 0x3464A8;
        field<u8>(loadArg, 0x36) = 0;
        field<u8>(loadArg, 0x38) = 0;
        field<u8>(loadArg, 0x37) = 0;
        field<u8>(loadArg, 0x4C) = 1;
        field<s32>(loadArg, 0x44) = 0;
        field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
        field<s32>(loadArg, 0x48) = 0;
        sead::FixedSafeString<256> path;
        path.copy("PlayerItem/");
        field<s32>(b48, 0x0) = (s32)data_006F5988;
        field<f32>(b48, 0x4) = modelName;
        path.append(*(sead::SafeString*)b48, -1);
        path.append(".bch", -1);
        field<u8>(loadArg, 0x35) = -1;
        field<u8>(loadArg, 0x37) = 0;
        field<s32>(loadArg, 0x44) = field<s32>(b48, 0x8);
        const char* stringTop = path.mStringTop;
        field<u8>(loadArg, 0x4C) = 0;
        field<s32>(loadArg, 0x40) = (s32)stringTop;
        field<s32>(loadArg, 0x48) = (s32)sGameResourceMgr->findWorldFileDevice(path, -1);
        ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
        switch (i) {
        case 0:
            mModels[11] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 1:
            mModels[17] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 2:
            mModels[10] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 3:
            mModels[12] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 4:
            mModels[16] = (H3dModel*)modelResource->findModel("Shooter");
            break;
        case 5:
            mModels[7] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 6:
            mModels[8] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 7:
            mModels[9] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 8:
            mModels[15] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 9:
            mModels[18] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        case 10:
            mModels[19] = modelResource->mModels.mPtrNum != 0 ? (H3dModel*)*modelResource->mModels.ptrs() : NULL;
            break;
        default:
            break;
        }
        s32 v19 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v19, 0x404) = (s32)modelResource;
    } while (i < 0xB);
    sTextureResource = NULL;
    result = 1;
    return result;
}

PlayerModelResources::PlayerModelResources()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    GameLoadArg loadArg5;
    ModelResource* modelResources2;
    ModelResource* modelResources3;
    ModelResource* modelResources4;
    ModelResource* modelResources5;
    ModelResource* modelResources6;
    ModelResource* modelResources7;
    ModelResource* modelResources8;
    ModelResource* modelResources9;
    ModelResource* modelResources10;
    ModelResource* modelResources11;
    ModelResource* modelResources12;
    ModelResource* modelResources13;
    ModelResource* modelResources14;
    ModelResource* modelResources15;
    ModelResource* modelResources16;
    ModelResource* modelResources17;
    ModelResource* modelResources18;
    ModelResource* modelResources19;
    ModelResource* modelResources;
    mClothes = 0xFF;
    mGetItemByaml = NULL;
    s32 itemIndex = 0;
    s32 itemsLeft = 0xB;
    do {
        s32 v3 = (s32)((u8*)this + itemIndex * 4);
        itemsLeft--;
        field<s32>(v3, 0x3D8) = 6;
        itemIndex++;
        field<s32>(v3, 0x404) = 0;
    } while (itemsLeft != 0);
    s32 v4 = 0;
    s32 v5 = 0;
    do {
        mModels[v4] = NULL;
        v5 += 2;
        mModels[v4 + 1] = NULL;
        v4 += 2;
    } while (v5 < 32);
    s32 v6 = 0;
    s32 v7 = 0;
    do {
        mSilhouetteModels[v6] = NULL;
        v7 += 2;
        mSilhouetteModels[v6 + 1] = NULL;
        v6 += 2;
    } while (v7 < 32);
    s32 v8 = 0;
    s32 v9 = 0;
    do {
        mAnims[v8] = NULL;
        v9 += 2;
        mAnims[v8 + 1] = NULL;
        v8 += 2;
    } while (v9 < 0xB0);
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    for (s32 modelIndex = 0; modelIndex < 32; modelIndex++) {
        switch (modelIndex) {
        case 0:
            modelResources = actorProfile->mModelResources[0];
            mModels[0] = (H3dModel*)modelResources->findModel("Link_model");
            mSilhouetteModels[0] = (H3dModel*)modelResources->findModel("Link_model_sl");
            break;
        case 1:
            modelResources2 = actorProfile->mModelResources[1];
            for (s32 animIndex = 0; animIndex < 0xB0; animIndex++) {
                s32 v13 = (s16)animIndex;
                bool isInStage = isStageAnim((s16)animIndex, NULL);
                if (!isInStage) {
                    AnimData* animData = modelResources2->findAnim(*getPlayerAnimName(v13), 0);
                    AnimData** animSlot = &mAnims[animIndex];
                    *animSlot = animData;
                    animData->bind((ModelData*)mModels[0]);
                    (*animSlot)->bind((ModelData*)mSilhouetteModels[0]);
                }
            }
            break;
        case 2:
            modelResources3 = actorProfile->mModelResources[8];
            mModels[2] = modelResources3->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources3->mModels.ptrs() : NULL;
            break;
        case 3:
            modelResources4 = actorProfile->mModelResources[2];
            mModels[3] = modelResources4->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources4->mModels.ptrs() : NULL;
            break;
        case 4:
            modelResources5 = actorProfile->mModelResources[3];
            mModels[4] = modelResources5->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources5->mModels.ptrs() : NULL;
            break;
        case 5:
            modelResources6 = actorProfile->mModelResources[4];
            mModels[5] = modelResources6->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources6->mModels.ptrs() : NULL;
            break;
        case 6:
            modelResources7 = actorProfile->mModelResources[5];
            mModels[6] = modelResources7->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources7->mModels.ptrs() : NULL;
            break;
        case 13:
            modelResources8 = actorProfile->mModelResources[6];
            mModels[13] = modelResources8->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources8->mModels.ptrs() : NULL;
            break;
        case 14:
            modelResources9 = actorProfile->mModelResources[7];
            mModels[14] = modelResources9->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources9->mModels.ptrs() : NULL;
            break;
        case 20:
            modelResources10 = actorProfile->mModelResources[9];
            mModels[20] = modelResources10->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources10->mModels.ptrs() : NULL;
            break;
        case 21:
            modelResources11 = actorProfile->mModelResources[10];
            mModels[21] = modelResources11->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources11->mModels.ptrs() : NULL;
            break;
        case 22:
            modelResources12 = actorProfile->mModelResources[11];
            mModels[22] = modelResources12->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources12->mModels.ptrs() : NULL;
            break;
        case 23:
            modelResources13 = actorProfile->mModelResources[12];
            mModels[23] = modelResources13->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources13->mModels.ptrs() : NULL;
            break;
        case 24:
            modelResources14 = actorProfile->mModelResources[13];
            mModels[24] = modelResources14->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources14->mModels.ptrs() : NULL;
            break;
        case 25:
            mModels[25] = (H3dModel*)actorProfile->mModelResources[14]->findModel("FinR");
            break;
        case 26:
            mModels[26] = (H3dModel*)actorProfile->mModelResources[14]->findModel("FinL");
            break;
        case 27:
            modelResources15 = actorProfile->mModelResources[15];
            mModels[27] = modelResources15->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources15->mModels.ptrs() : NULL;
            break;
        case 28:
            modelResources16 = actorProfile->mModelResources[16];
            mModels[28] = modelResources16->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources16->mModels.ptrs() : NULL;
            break;
        case 29:
            modelResources17 = actorProfile->mModelResources[17];
            mModels[29] = modelResources17->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources17->mModels.ptrs() : NULL;
            break;
        case 30:
            modelResources18 = actorProfile->mModelResources[18];
            mModels[30] = modelResources18->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources18->mModels.ptrs() : NULL;
            break;
        case 31:
            modelResources19 = actorProfile->mModelResources[20];
            mModels[31] = modelResources19->mModels.mPtrNum != 0 ? (H3dModel*)*modelResources19->mModels.ptrs() : NULL;
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: case 15: case 16: case 17: case 18: case 19: default:
            break;
        }
    }
    new (&loadArg5) sead::SafeString((const char*)data_006C57E0);
    loadArg5.mInstanceHeap = NULL;
    loadArg5.mLoadDataHeap = NULL;
    loadArg5.mInstanceAlignment = 32;
    loadArg5.mLoadDataAlignment = 0;
    loadArg5.mLoadDataBuffer = NULL;
    loadArg5.mLoadDataBufferSize = 0;
    loadArg5.mFactory = NULL;
    new (&loadArg5.mFolder) sead::SafeString("World");
    loadArg5.mLevel = 7;
    loadArg5.mArchive = 4;
    loadArg5.mPath.mStringTop = "Byaml/GetItem.byaml";
    loadArg5.mDevice = NULL;
    loadArg5.mIsUnlisted = true;
    loadArg5.mCopiesData = true;
    loadArg5.unk36 = 0xA;
    loadArg5.mDivSize = 0;
    GameResource* byamlResource = sGameResourceMgr->load(&loadArg5);
    mGetItemByaml = byamlResource->mRawData;
    void* params = operator new(0x596C);
    if (params) createGetItemParams((GetItemParam*)params, this, mGetItemByaml);
    mGetItemParams = (GetItemParam*)params;
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->unload(byamlResource);
}

PlayerModelResources::~PlayerModelResources()
{

}

GetItemParam* createGetItemParams(GetItemParam* params, PlayerModelResources* resources, u8* byaml)
{
    s32 demoKind;
    const char* modelName;
    const char* materialAnimName1;
    const char* materialAnimName0;
    const char* skeletalAnimName;
    const char* itemName;
    f32 x;
    __aeabi_vec_ctor_nocookie_nodtor(params, (void*)&func_003A55E8, 0xEC, 0x61);
    ByamlIter root(byaml);
    s32 size = root.getSize();
    if (size == 0x61) {
        s32 i = 0;
        s32 zero_ = i;
        do {
            ByamlIter entry;
            if (root.tryGetIterByIndex(&entry, i)) {
                itemName = (const char*)zero_;
                if (entry.tryGetStringByIndex(&itemName, 0)) {
                    GetItemParam* param = &params[i];
                    entry.tryGetFloatByIndex(&param->mScale, 2);
                    entry.tryGetFloatByIndex(&param->mOffset.x, 3);
                    entry.tryGetFloatByIndex(&param->mOffset.y, 4);
                    entry.tryGetFloatByIndex(&param->mOffset.z, 5);
                    entry.tryGetFloatByIndex(&param->mModelOffset.x, 6);
                    entry.tryGetFloatByIndex(&param->mModelOffset.y, 7);
                    entry.tryGetFloatByIndex(&param->mModelOffset.z, 8);
                    entry.tryGetFloatByIndex(&param->mRotation.x, 9);
                    entry.tryGetFloatByIndex(&param->mRotation.y, 0xA);
                    entry.tryGetFloatByIndex(&param->mRotation.z, 0xB);
                    entry.tryGetIntByIndex(&param->mSkeletalAnimFrame, 0xF);
                    entry.tryGetIntByIndex(&param->mMaterialAnimFrames[0], 16);
                    entry.tryGetIntByIndex(&param->mMaterialAnimFrames[1], 0x11);
                    skeletalAnimName = (const char*)zero_;
                    materialAnimName0 = (const char*)zero_;
                    materialAnimName1 = (const char*)zero_;
                    modelName = (const char*)zero_;
                    entry.tryGetStringByIndex(&skeletalAnimName, 0xC);
                    entry.tryGetStringByIndex(&materialAnimName0, 0xD);
                    entry.tryGetStringByIndex(&materialAnimName1, 0xE);
                    entry.tryGetStringByIndex(&modelName, 1);
                    *((char*)param->mSkeletalAnimName.mStringTop) = zero_;
                    *((char*)param->mMaterialAnimNames[0].mStringTop) = zero_;
                    *((char*)param->mMaterialAnimNames[1].mStringTop) = zero_;
                    *((char*)param->mModelName.mStringTop) = zero_;
                    s32 skeletalAnimName2 = (s32)skeletalAnimName;
                    if (skeletalAnimName2 != 0) param->mSkeletalAnimName.append((const char*)skeletalAnimName2, -1);
                    s32 materialAnimName02 = (s32)materialAnimName0;
                    if (materialAnimName02 != 0) ((sead::BufferedSafeString*)param->mMaterialAnimNames)->append((const char*)materialAnimName02, -1);
                    s32 materialAnimName12 = (s32)materialAnimName1;
                    if (materialAnimName12 != 0) param->mMaterialAnimNames[1].append((const char*)materialAnimName12, -1);
                    s32 modelName2 = (s32)modelName;
                    if (modelName2 != 0) param->mModelName.append((const char*)modelName2, -1);
                    entry.tryGetIntByIndex((s32*)((u8*)param + 0xE4), 0x12);
                    demoKind = zero_;
                    entry.tryGetIntByIndex(&demoKind, 0x13);
                    s32 demoKind2 = demoKind;
                    if (demoKind2 == 0) {
                        param->mDemoKind = zero_;
                    } else if (demoKind2 == 1) {
                        param->mDemoKind = 1;
                    } else if (demoKind2 == 2) {
                        param->mDemoKind = 2;
                    } else if (demoKind2 == 3) {
                        param->mDemoKind = demoKind2;
                    }
                }
            }
            i++;
        } while (i < size);
    }
    return params;
}

sead::Resource* sead::ResourceMgr::tryCreate(GameLoadArg* arg)
{
    sead::ResourceFactory* factory = arg->mFactory;
    if (!factory) {
        sead::FixedSafeString<32> string;
        if (!sead::Path::getExt(&string, arg->mPath)) {
            factory = mNullResourceFactory;
        } else {
            factory = findFactory(string);
        }
    }
    return factory->tryLoad((sead::ResourceLoadArg*)arg);
}

void sead::ResourceMgr::unload(sead::Resource* resource)
{
    if (!resource) return;
    vcall<void>(resource, 0xC);
}
