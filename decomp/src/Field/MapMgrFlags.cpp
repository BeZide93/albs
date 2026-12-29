#include "Field/MapMgrFlags.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StageInfo.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::PtrArrayImpl* MapMgr::getRails()
{
    return &mRooms->mRails;
}

StageInfo* MapMgr::getStageInfo(s32 course, s32 stage)
{
    if ((u32)course >= 64) course = 2;
    s32 stageNum = mCourseInfos[course].mStageNum;
    CourseInfo* courseInfo = &mCourseInfos[course];
    if (stage < 0 || stage >= stageNum) stage = 0;
    StageInfo* stageInfos = courseInfo->mStageInfos;
    if ((u32)courseInfo->mStageInfoNum > (u32)stage) stageInfos = &stageInfos[stage];
    return stageInfos;
}

bool MapMgr::isFlagOn(s32 num, s32 kind)
{
    s32 sEventMgr2;
    if (num != 0) {
        switch (kind) {
        case 0:
            sEventMgr2 = mMapFlags[((u32)num >> 5)] & lsl(1, num & 0x1F);
            if (sEventMgr2 != 0) sEventMgr2 = 1;
            break;
        case 1:
            return mCourseInfo->isStageFlagOn(num);
        case 2:
            return mCourseInfo->isCourseFlagOn(num);
        case 3:
            return mCourseInfo->isSavedFlagOn(num);
        case 4:
            sEventMgr2 = (s32)sEventMgr;
            if (sEventMgr2 != 0) return ((EventMgr*)sEventMgr2)->isFlagOn((u16)num);
            break;
        default:
            return false;
        }
        return sEventMgr2;
    }
    return false;
}

MessageFile* MessageMgr::getMessageFile(const sead::SafeString& name)
{
    S_00687F18__18* s_00687F18__18;
    if (mCourseMessageFiles.mWork) {
        sead::StrTreeMapNode* strTreeMapNode = mCourseMessageFiles.find(mCourseMessageFiles.mRoot, name);
        if (strTreeMapNode) {
            s_00687F18__18 = &strTreeMapNode->unk18;
            if (s_00687F18__18) return (MessageFile*)s_00687F18__18->unk0;
        }
    }
    sead::StrTreeMapNode* strTreeMapNode2 = mMessageFiles.find(mMessageFiles.mRoot, name);
    if (strTreeMapNode2) {
        s_00687F18__18 = &strTreeMapNode2->unk18;
        if (s_00687F18__18) return (MessageFile*)s_00687F18__18->unk0;
    }
    return NULL;
}
