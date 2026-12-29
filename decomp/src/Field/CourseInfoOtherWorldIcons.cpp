#include "Actor/AreaLoad.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Menu/MapIcon.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

s32 CourseInfo::getOtherWorldIcons(sead::PtrArrayImpl* outIcons, StageLocation* location)
{
    s32 ptrNum;
    if (outIcons) {
        s32 i = 0;
        outIcons->mPtrNum = i;
        if ((u32)(location->mCourse - 9) > 0xC) {
            MapIcon* icons = mOtherWorldIcons.mIcons;
            if (icons) {
                s32 num = mOtherWorldIcons.mNum;
                if (num != 0) {
                    for (;;) {
                        MapIcon* mapIcon = &icons[i];
                        if ((s32)(mapIcon->mKindFlags & 0x40000000) == 0 && (mapIcon->mFlagNums[0] == 0 || mapIcon->isFlagOn(0)) && !icons[i].isFlagOn(1)) {
                            ptrNum = outIcons->mPtrNum;
                            if (ptrNum >= outIcons->mPtrNumMax) break;
                            outIcons->mPtrs[ptrNum] = &icons[i];
                            outIcons->mPtrNum++;
                        }
                        i++;
                        if (i == num) return outIcons->mPtrNum;
                    }
                    return ptrNum;
                }
            }
            return outIcons->mPtrNum;
        }
    }
    return 0;
}
