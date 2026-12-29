#include "Save/SaveFileLocation.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

CourseFlagsSaveData::CourseFlagsSaveData()
{
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
}

// A place that doesn't exist becomes Link's house.
void SaveFile::fixLocation()
{
    s32 stage;
    s32 course = mCourse;
    switch (course) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
        stage = mStage;
        if (stage < sMapMgr->mCourseInfos[course].mStageNum && stage >= 0) return;
        break;
    case 6: default:
        break;
    }
    mCourse = 2;
    mStage = 0;
    mEntrance = 0;
    const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LocationName/loc_name_linkhouse"))->cstr();
    s32 i = 0;
    while (p[i] != 0) {
        i++;
        if (i <= 0x40000) continue;
    L54:;
        mLocationName[0] = 0;
        return;
    }
    if (i > 0x40000 || (u32)(i - 1) >= 0x33) goto L54;
    memcpy((void*)mLocationName, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LocationName/loc_name_linkhouse"))->cstr(), i);
    mLocationName[i] = 0;
}

void MenuSaveData::resetItemOrder()
{
    s32 item = 0;
    s32 itemNum = item;
    do {
        mItemOrder[item] = item;
        itemNum += 2;
        mItemOrder[item + 1] = item + 1;
        item += 2;
    } while (itemNum < 0x14);
}
