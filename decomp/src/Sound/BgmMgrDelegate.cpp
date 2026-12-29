#include "Sound/BgmMgrDelegate.hpp"

#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Types.hpp"

extern u8 data_006A3718[];

BgmMgrDelegate::BgmMgrDelegate()
{
    mObject = NULL;
    copy<2>(&mFunction, (void*)data_006A3718);
}

void BgmMgrDelegate::invoke()
{
    BgmMgr* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return;
        }
        pcall<void>(object, &mFunction);
    }
}
