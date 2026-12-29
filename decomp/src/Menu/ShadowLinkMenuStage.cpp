#include "Layout/LayoutWindow.hpp"
#include "Menu/SRCRecordListWindow.hpp"
#include "Menu/SRCSettingBottom.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCShadowLinkInfo.hpp"
#include "Menu/SRCSignBoard.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "System/Heap.hpp"

void ShadowLinkMenu::prepareStage()
{
    bool needsSetting = mNeedsSetting;
    unk13 = 0;
    if (needsSetting == 1 || mNeedsShadowLinkInfo == 1) {
        mRecordList = new SRCRecordListWindow();
    }
    if (mNeedsSetting) {
        SRCSettingTop* settingTop = new SRCSettingTop();
        mSettingTop = settingTop;
        ((LayoutWindow*)settingTop)->addToDrawList(2);
        SRCSettingBottom* settingBottom = new SRCSettingBottom();
        mSettingBottom = settingBottom;
        ((LayoutWindow*)settingBottom)->addToDrawList(4);
        mNeedsSetting = false;
    }
    if (mNeedsSignBoard) {
        mSignBoard = new SRCSignBoard();
        mNeedsSignBoard = false;
    }
    if (mNeedsShadowLinkInfo) {
        mShadowLinkInfo = new SRCShadowLinkInfo();
        mNeedsShadowLinkInfo = false;
    }
}
