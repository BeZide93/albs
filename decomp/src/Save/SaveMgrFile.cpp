#include "Save/SaveMgrFile.hpp"

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

bool SaveMgr::applyFile()
{
    s32 sStageMgr2 = (s32)sStageMgr;
    if (sStageMgr2 != 0) {
        mLastSaveFrame = 0;
        mFile->fixLocation();
        if (!mFile->isNew()) mFile->mPlayerInfo.fillEmptyName();
        memcpy((void*)sEventMgr->mFlags, (void*)mFile->mEventFlags, 128);
        sPlayerObjectMgr->load(&mFile->mPlayer);
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) sShadowLinkMgr2->loadProgress(&mFile->mShadowLinkProgress);
        MenuMgr* sMenuMgr2 = sMenuMgr;
        if (sMenuMgr2) sMenuMgr2->loadSaveData(&mFile->mMenu);
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        if (sMiniGameMgr2) sMiniGameMgr2->loadSaveData((u8*)mFile + 0xD80);
        if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
            __aeabi_memclr((void*)mMapFlags, 0x800);
        } else {
            memcpy((void*)mMapFlags, (void*)mFile->mMapFlags, 0x800);
        }
        sMapMgr->loadCourseFlags();
        mSavedLifeMax = mFile->mPlayer.mLifeMax;
        sStageMgr2 = 1;
    }
    return sStageMgr2;
}

// Puts the state of the game into the file in memory; answers whether anything has changed.
bool SaveMgr::storeFile(s32 entrance)
{
    s32 hasChanged;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2 && sStageMgr2->mLocation.mCourse < cCourse_E3Field) {
            memcpy((void*)mFile->mEventFlags, (void*)sEventMgr->mFlags, 128);
            sPlayerObjectMgr->save(&mFile->mPlayer);
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if (sShadowLinkMgr2) sShadowLinkMgr2->saveProgress(&mFile->mShadowLinkProgress);
            MenuMgr* sMenuMgr2 = sMenuMgr;
            if (sMenuMgr2) sMenuMgr2->storeSaveData(&mFile->mMenu);
            MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
            if (sMiniGameMgr2) sMiniGameMgr2->writeSaveData((u8*)mFile + 0xD80);
            sMapMgr->saveCourseFlags();
            memcpy((void*)mFile->mMapFlags, (void*)mMapFlags, 0x800);
            mFile->mCourse = sStageMgr2->mLocation.mCourse;
            mFile->mStage = sStageMgr2->mLocation.mStage;
            mFile->mEntrance = entrance;
            sead::SafeString* name = sMapMgr->mRooms->mEntrances[entrance].mName;
            if (name) {
                SaveFile* file = mFile;
                name->assureTermination();
                const char* stringTop = name->mStringTop;
                s32 i = 0;
                s32 v17 = i;
                while (stringTop[i] != 0) {
                    i++;
                    if (i <= 0x40000) continue;
                L68:;
                    file->mLocationName[0] = v17;
                    goto L69;
                }
                if (i > 0x40000 || (u32)(i - 1) >= 0x33) goto L68;
                name->assureTermination();
                memcpy((void*)file->mLocationName, (void*)name->mStringTop, i);
                file->mLocationName[i] = v17;
            }
        L69:;
            mFile->fixLocation();
            mFile->mPlayerInfo.fillEmptyName();
            SaveFile* file2 = mFile;
            s32 checksum = file2->mChecksum;
            s32 newChecksum = calcCrc32(file2, 0xDFC);
            file2->mChecksum = newChecksum;
            if (newChecksum != checksum) {
                hasChanged = 1;
                return hasChanged;
            }
        }
    }
    hasChanged = 0;
    return hasChanged;
}
