#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Menu/LinkChecker.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

bool LinkChecker::isPlayerOnMap()
{
    s32 v;
    StageMgr* sStageMgr2 = sStageMgr;
    s32 stage = sStageMgr2->mLocation.mStage;
    Course course = sStageMgr2->mLocation.mCourse;
    if ((u32)(course - 2) > 3 && (u32)(course - 0x16) > 1 && (u32)(course - 0x18) > 2) {
        if (course == cCourse_FieldLight) {
            if (stage == 0x21 || stage == 0x25 || stage == 0x26 || stage == 0x28 || stage == 0x29 || stage == 0x2A || stage == 0x2B || stage == 0x2C) goto L23;
        } else if (course == cCourse_FieldDark && stage == 0x26) {
            goto L23;
        }
        if (!mIsWarping) {
            v = 1;
            return v;
        }
    }
L23:;
    v = 0;
    return v;
}
