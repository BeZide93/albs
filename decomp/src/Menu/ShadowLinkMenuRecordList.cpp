#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Menu/SRCRecordListWindow.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Minigame/ShadowLinkBattleParts.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void ShadowLinkMenu::openRecordList()
{
    SRCRecordListWindow* recordList = mRecordList;
    if (recordList && (u8)recordList->mState == 0 && (u8)recordList->mNextState == 0) {
        recordList->setMedals(&sShadowLinkMgr->mMedals[0]);
        mRecordList->mNextState = 1;
    }
}
