#include "Scene/FileSelectBackgroundStates.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/FileSelectBackgroundSet.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

extern FileSelectBackgroundSet sFileSelectBackgroundSets[6];
extern u16 data_006A4A90[];

void FileSelectBackground::executeFadeOut()
{
    if ((s32)mStateMachine.mTimer == 3) {
        setFlags(&mTask->mLocation);
        mStateMachine.change(4);
    }
}

void FileSelectBackground::executeFadeOut2()
{
    if ((s32)mStateMachine.mTimer != 3) return;
    mStateMachine.change(4);
}

void FileSelectBackground::enterWait()
{
    sead::Vector3f position;
    f32 x;
    field<u8>(this, 0xE9) = 0;
    position.x = 1000.0f;
    position.y = 1000.0f;
    position.z = 1000.0f;
    sPlayerMgr->setPositionWithoutUpdate(&position, 0);
}

void FileSelectBackground::executeFileChange()
{
    if ((s32)mStateMachine.mTimer > 2 && !sStageMgr->mIsStageLoading) {
        mFade.mIsPaused = false;
        mLocationNum = 0;
        mFirstLocation = 0;
        StageLocation* stageLocation = &mTask->mLocation;
        if (mLocationNumMax > 0) {
            mLocationNum = 1;
            StageLocation* locations = mLocations;
            s32 v = field<s32>(stageLocation, 0x0);
            s32 stage = stageLocation->mStage;
            field<s32>(locations, 0x8) = field<s32>(stageLocation, 0x8);
            field<s32>(locations, 0x0) = v;
            locations->mStage = stage;
        }
        mTask->mCameraAnim->stop();
        mTask->startCameraAnimation();
        mTask->mCameraAnim->mIsPaused = false;
        mStateMachine.change(1);
    }
}

void FileSelectBackground::enterChange()
{
    mTask->mIsStageRequested = true;
}

// The places depend on how far the chosen file has come; none is shown twice before all have been shown.
void FileSelectBackground::enterFadeOut()
{
    s32 indices[21];
    StageLocation* stageLocation;
    s32 course;
    s32 k;
    TaskFileSelect* task3;
    s32 newLocation;
    TaskFileSelect* task;
    u32 shift;
    s32 v9;
    u32 picked;
    s32 v14;
    s32 v15;
    s32 location;
    s32 locationStage;
    f32 x;
    s32 setIndex = 0;
    SaveFile* saveFile = &sSaveMgr->mSaveData.mFiles[mTask->mFile];
    for (s32 i = 5; i > 0; i--) {
        s32 eventFlagIndex = getEventFlagIndex(data_006A4A90[i * 6]);
        if ((s32)(saveFile->mEventFlags[((u32)eventFlagIndex >> 5)] & lsl(1, eventFlagIndex & 0x1F)) != 0) {
            setIndex = i;
            break;
        }
    }
    s32 j = 0;
    s32 v2 = setIndex * 3;
    sead::Random* sGlobalRandom2 = sGlobalRandom;
    s32 setEntry = (v2 << 2) + (s32)sFileSelectBackgroundSets;
    s32 v4 = j;
    s32 left = j;
    if (field<s32>(setEntry, 0x4) > 0) {
        do {
            s32 v6 = left;
            if (v6 < 0x14) {
                left = v6 + 1;
                s32 v7 = v6 + v4;
                if (v7 >= 0x14) v7 -= 0x14;
                indices[v7] = j;
            }
            j++;
        } while (field<s32>(setEntry, 0x4) > j);
    }
    for (;;) {
        shift = sGlobalRandom2->getU32(left);
        v9 = left;
        picked = shift;
        if (v9 > 0 && (s32)shift >= 0 && (s32)shift < v9) {
            if (v9 - 1 > (s32)shift) {
                do {
                    s32 v11 = (s32)shift + 1;
                    s32 v12 = v4 + shift;
                    if (0x14 <= v12) v12 -= 0x14;
                    s32 v13 = v4 + v11;
                    if (0x14 <= v13) v13 -= 0x14;
                    shift = (s32)shift + 1;
                    indices[v12] = indices[v13];
                } while (left - 1 > (s32)shift);
            }
            left--;
        }
        v14 = picked * 3;
        v15 = ((s32*)&sFileSelectBackgroundSets)[v2];
        course = field<s32>(v15, v14 * 4);
        location = v15 + (v14 << 2);
        locationStage = field<s32>(location, 0x4);
        x = field<f32>(location, 0x8);
        k = 0;
        if (mLocationNum > 0) {
            s8 pickedCourse = field<s8>(location, 0x0);
            StageLocation* locations = mLocations;
            s32 locationNum = mLocationNum;
            for (;;) {
                if ((u32)locationNum <= (u32)k) {
                    stageLocation = locations;
                } else {
                    s32 locationNumMax = mLocationNumMax;
                    s32 usedIndex = mFirstLocation + k;
                    if (locationNumMax <= usedIndex) usedIndex -= locationNumMax;
                    stageLocation = &locations[usedIndex];
                }
                if (stageLocation->mCourse == pickedCourse && stageLocation->mStage == locationStage) break;
                k++;
                if (locationNum <= k) goto L81;
            }
            course |= 0xFF;
        }
    L81:;
        if ((s8)course == -1) {
            if (left != 0) continue;
            break;
        }
        task3 = mTask;
        task3->mLocation.mStage = locationStage;
        field<s32>(task3, 0xE0) = course;
        field<f32>(task3, 0xE8) = x;
    L88:;
        s32 locationNumMax2 = mLocationNumMax;
        StageLocation* stageLocation2 = &mTask->mLocation;
        s32 locationNum2 = mLocationNum;
        if (locationNum2 < locationNumMax2) {
            mLocationNum = locationNum2 + 1;
            s32 freeIndex = locationNum2 + mFirstLocation;
            if (freeIndex >= locationNumMax2) freeIndex -= locationNumMax2;
            s32 v26 = field<s32>(stageLocation2, 0x0);
            s32 stage = stageLocation2->mStage;
            StageLocation* stageLocation3 = &mLocations[freeIndex];
            field<s32>(stageLocation3, 0x8) = field<s32>(stageLocation2, 0x8);
            field<s32>(stageLocation3, 0x0) = v26;
            stageLocation3->mStage = stage;
        }
        sLayoutMgr->showCapture(true);
        return;
    }
    mLocationNum = 0;
    mFirstLocation = 0;
    do {
        u32 random = sGlobalRandom2->getU32(field<s32>(setEntry, 0x4));
        newLocation = ((s32*)&sFileSelectBackgroundSets)[v2] + random * 0xC;
        task = mTask;
    } while (task->mLocation.mCourse == field<s8>(newLocation, 0x0) && task->mLocation.mStage == field<s32>(newLocation, 0x4));
    TaskFileSelect* task2 = mTask;
    s32 newCourse = field<s32>(newLocation, 0x0);
    s32 newStage = field<s32>(newLocation, 0x4);
    field<s32>(task2, 0xE8) = field<s32>(newLocation, 0x8);
    field<s32>(task2, 0xE0) = newCourse;
    task2->mLocation.mStage = newStage;
    goto L88;
}

void FileSelectBackground::enterFadeOut2()
{
    sLayoutMgr->showCapture(true);
}

void FileSelectBackground::executePreFileChange()
{
    if (mFade.mInFrames == 0 && mFade.mHoldFrames != 0) {
        mFade.mIsPaused = true;
        setFlags(&mTask->mLocation);
        mStateMachine.change(6);
    }
}

void FileSelectBackground::enterFileChange()
{
    mTask->mIsStageRequested = true;
}
