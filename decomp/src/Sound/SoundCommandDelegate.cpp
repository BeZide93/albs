#include "Sound/SoundCommandDelegate.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006A3878[];

SoundCommandDelegate::SoundCommandDelegate()
{
    mObject = 0;
    copy<2>(&mFunction, (void*)data_006A3878);
}

void SoundCommandDelegate::invoke(s32 param)
{
    s32 object = mObject;
    if (object != 0) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return;
        }
        pcall<void>(object, &mFunction, param);
    }
}
