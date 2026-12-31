#pragma once

#include "Field/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ByamlIter;
class DungeonMapClip;
class StageInfo;
class StageLocation;

// What MapMgr knows of one course: its stages, floors, Maiamai, map icons and flags.
// 0x16c bytes, as far as is known
class CourseInfo
{
public:
    CourseInfo(); // 001BC1BC
    void exitCourse(s32 course); // 001BAAF4
    void createStageInfos(s32 num); // 001BAC90
    void setKinStaFound(s32 kinSta); // 001BAD00
    void prepareCourse(s32 course, s32 stageNum); // 001BAD4C
    void loadKinSta(ByamlIter* root); // 001BB788
    void loadIcons(MapIconBuffer* icons, ByamlIter* root, bool isDarkWorld); // 001BB924
    void setStage(s32 stage); // 001BBF24
    void loadFlags(s32 course); // 001BBF3C
    void saveFlags(s32 course); // 001BC07C
    void getStageOffset(sead::Vector3f* out, const sead::SafeString& name); // 0052A0A0
    bool isSavedFlagOn(s32 num); // 0052A05C
    bool isStageFlagOn(s32 num); // 0052A07C
    bool isCourseFlagOn(s32 num); // 0052A1B4
    void setSavedFlag(s32 num, bool isOn); // 001BB724
    void setStageFlag(s32 num, bool isOn); // 001BB754
    void setCourseFlag(s32 num, bool isOn); // 001BB8F4
    bool isKinStaFound(s32 kinSta); // 0052A024
    s32 getOtherWorldIcons(sead::PtrArrayImpl* outIcons, StageLocation* location); // 0052A438
    s32 getIcons(sead::PtrArrayImpl* outIcons, StageLocation* location, s32 floor); // 0052A1D4
    s32 getShownClips(sead::PtrArrayImpl* outClips, StageLocation* location, s32 floor); // 0052A378

    s32 mStageNum; // 0
    s16 mBottomFloor; // 4
    s16 mTopFloor; // 6
    s16 mMarkedFloor; // 8
    s16 mHiddenFloor; // A
    s16 mHiddenFloorFlag; // C
    u8 unkE[0x2];
    StageInfo* mStageInfo; // 10
    s32 mAreaNum; // 14
    s32* mKinStaNums; // 18
    u16 mKinStaAreas[100]; // 1C
    u8 unkE4[0x4];
    s32 mStageInfoNum; // E8
    StageInfo* mStageInfos; // EC
    sead::StrTreeMap mStageOffsets; // F0
    MapIconBuffer mIcons; // 104
    MapIconBuffer mOtherWorldIcons; // 10C
    s32 mClipNum; // 114
    DungeonMapClip* mClips; // 118
    u32 mSavedFlags[8]; // 11C
    u32 mCourseFlags[8]; // 13C
    u32 mKinStaFlags[4]; // 15C
};
