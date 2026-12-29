#include "Field/CourseInfoKinSta.hpp"

#include "Field/CourseInfoKinStaFound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CourseInfo::setKinStaFound(s32 kinSta)
{
    mKinStaFlags[((u32)kinSta >> 5)] = mKinStaFlags[((u32)kinSta >> 5)] | lsl(1, kinSta & 0x1F);
    s32 area = (s16)mKinStaAreas[kinSta];
    s32* restNum = mKinStaNums;
    if ((u32)mAreaNum > (u32)area) restNum = &restNum[area];
    (*restNum)--;
}
