#pragma once

#include "Field/Course.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A place that the staff roll shows, with its picture and its camera animation.
// 0x24 bytes, as far as is known
class StaffrollStage
{
public:
    ~StaffrollStage(); // 004371D0

    f32 mPictureFrame; // 0
    Course mCourse; // 4
    u8 unk5[0x3];
    s32 mStage; // 8
    f32 mLevelDistance; // C
    bool mIsPlayerVisible; // 10
    u8 unk11[0x3];
    sead::SafeString mCameraAnimName; // 14
    u8 unk1C[0x8];
};
