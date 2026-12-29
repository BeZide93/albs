#include "Field/CourseInfoKinStaFound.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseInfo::loadFlags(s32 course)
{
    s32 courseId;
    s32 index = course;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (sSaveMgr2->mFile->mIsInactive || index >= 32 || index == -1) return;
    memcpy((void*)mSavedFlags, &sSaveMgr2->mMapFlags[index], 32);
    if ((u32)index <= 5 || (u32)(index - 0x16) <= 4) {
        switch (index) {
        case 1: case 3: case 5: case 13: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23: case 24: case 25: case 26:
            index = 1;
            break;
        case 0: case 2: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 18: case 22: default:
            courseId = index;
            if (courseId != 0xA) {
                if (courseId > 0xA) {
                    if (index != 0xB && index != 0xC && index != 0x12 && index != 0x16) break;
                } else if (index != 0 && index != 2 && index != 4 && index != 9) {
                    break;
                }
            }
            index = 0;
            break;
        }
    }
    memcpy((void*)mKinStaFlags, &sSaveMgr2->mMapFlags[index].unk20, 16);
}

void CourseInfo::saveFlags(s32 course)
{
    s32 courseId;
    s32 index = course;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (sSaveMgr2->mFile->mIsInactive || index >= 32 || index == -1) return;
    memcpy(&sSaveMgr2->mMapFlags[index], (void*)mSavedFlags, 32);
    if ((u32)index <= 5 || (u32)(index - 0x16) <= 4) {
        switch (index) {
        case 1: case 3: case 5: case 13: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23: case 24: case 25: case 26:
            index = 1;
            break;
        case 0: case 2: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 18: case 22: default:
            courseId = index;
            if (courseId != 0xA) {
                if (courseId > 0xA) {
                    if (index != 0xB && index != 0xC && index != 0x12 && index != 0x16) break;
                } else if (index != 0 && index != 2 && index != 4 && index != 9) {
                    break;
                }
            }
            index = 0;
            break;
        }
    }
    memcpy(&sSaveMgr2->mMapFlags[index].unk20, (void*)mKinStaFlags, 16);
}

CourseInfo::CourseInfo()
{
    mStageNum = -1;
    mBottomFloor = 1;
    mTopFloor = 1;
    mMarkedFloor = 1;
    mHiddenFloor = 0;
    mHiddenFloorFlag = 0;
    mStageInfo = NULL;
    mAreaNum = 0;
    mKinStaNums = NULL;
    mStageInfoNum = 0;
    mStageInfos = NULL;
    mStageOffsets.mRoot = NULL;
    mStageOffsets.mFreeNodes = NULL;
    mStageOffsets.mWork = NULL;
    mStageOffsets.mSize = 0;
    mStageOffsets.mCapacity = 0;
    mIcons.mNum = 0;
    mIcons.mIcons = NULL;
    mOtherWorldIcons.mNum = 0;
    mOtherWorldIcons.mIcons = NULL;
    mClipNum = 0;
    mClips = NULL;
    mSavedFlags[0] = 0;
    mSavedFlags[1] = 0;
    mSavedFlags[2] = 0;
    mSavedFlags[3] = 0;
    mSavedFlags[4] = 0;
    mSavedFlags[5] = 0;
    mSavedFlags[6] = 0;
    mSavedFlags[7] = 0;
    mCourseFlags[0] = 0;
    mCourseFlags[1] = 0;
    mCourseFlags[2] = 0;
    mCourseFlags[3] = 0;
    mCourseFlags[4] = 0;
    mCourseFlags[5] = 0;
    mCourseFlags[6] = 0;
    mCourseFlags[7] = 0;
    mKinStaFlags[0] = 0;
    mKinStaFlags[1] = 0;
    mKinStaFlags[2] = 0;
    mKinStaFlags[3] = 0;
}
