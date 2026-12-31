#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinRecord.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

void FieldMap::storePins()
{
    PinRecord record;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
            s32 isLight = 1;
            if (course != cCourse_DungeonWind) {
                if (course >= cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L17;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    goto L17;
                }
                isLight = 0;
            }
        L17:;
            s32 i = 0;
            if (mIsOtherWorldShown) isLight ^= 1;
            s32 noColor = i;
            do {
                void* pin = (u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
                s32 y = toInt(field<f32>(pin, 0x94));
                record.mX = toInt(field<f32>(pin, 0x90));
                record.mY = y;
                s32 ptrNum = mStuckPins.mPtrNum;
                void* shownPin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
                if (field<u8>(shownPin, 0x6C) != 0) {
                    u8 color = field<u8>((u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0x98);
                    if (color == 1 || color == 2 || color == 3) {
                        record.mColor = field<u8>((u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0x98);
                        goto L3C;
                    }
                }
                record.mColor = noColor;
            L3C:;
                sMenuMgr->setPinRecord(isLight, i, &record);
                i++;
            } while (i < 0x14);
        }
    }
}
