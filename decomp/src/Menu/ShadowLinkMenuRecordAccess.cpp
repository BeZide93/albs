#include "Menu/SRCRecordListWindow.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Types.hpp"

bool ShadowLinkMenu::isRecordListDone()
{
    SRCRecordListWindow* recordList = mRecordList;
    return recordList && ((u8)recordList->mState != 0 || (u8)recordList->mNextState != 0) ? 0 : 1;
}
