#include "Menu/TextMenuParts.hpp"

#include "Gfx/TextWriter.hpp"
#include "Input/Controller.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/ControllerMgrInstance.hpp"
#include "Input/ControllerWrapper.hpp"
#include "Menu/StringIterator.hpp"
#include "Menu/TextMenu.hpp"
#include "Menu/TextMenuPage.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern u8 sTextMenuPadConfig[6];
extern s32 data_0079DCB8;

sead::FontBase* sead::TextWriter::getDefaultFont()
{
    sead::FontBase* sDefaultFont2 = sDefaultFont;
    if (!sDefaultFont2) sDefaultFont2 = sFallbackFont;
    return sDefaultFont2;
}

void sead::ControllerWrapper::setPadConfig(s32 bitNum, u8* config, bool enablesStickCross)
{
    if (bitNum > 32) return;
    mBase.mPadBitNum = bitNum;
    memcpy((void*)mPadConfig, config, bitNum);
    mBase.mLeftStickCrossStartBit = -1;
    mBase.mRightStickCrossStartBit = -1;
    if (enablesStickCross) {
        for (s32 i = 0; i < bitNum; i++) {
            u8 config2 = config[i];
            if (config2 == 0x14) {
                mBase.mLeftStickCrossStartBit = i;
            } else if (config2 == 0x18) {
                mBase.mRightStickCrossStartBit = i;
            }
        }
    }
    s32 j = 0;
    mBase.mTouchKeyBit = -1;
    if (bitNum > 0) {
        while (config[j] != 0xF) {
            j++;
            if (bitNum <= j) return;
        }
        mBase.mTouchKeyBit = j;
    }
}

void TextMenu::draw()
{
    if (!mIsVisible || !mCurrentPage) return;
    if (data_0079DCB8 == 0) {
        sead::FontBase* defaultFont = sead::TextWriter::getDefaultFont();
        if (defaultFont) data_0079DCB8 = (s32)defaultFont;
    }
    TextMenuPage* currentPage = mCurrentPage;
    currentPage->draw();
}

TextMenu::TextMenu()
{
    mPages.mStartEnd.mNext = &mPages.mStartEnd;
    mPages.mCount = 0;
    mPages.mStartEnd.mPrev = &mPages.mStartEnd;
    mPageNodeOffset = -1;
    mHistory.mStartEnd.mNext = &mHistory.mStartEnd;
    mHistory.mCount = 0;
    mHistory.mStartEnd.mPrev = &mHistory.mStartEnd;
    mHistoryNodeOffset = -1;
    mCurrentPage = NULL;
    mIsVisible = true;
    mViewport = NULL;
    unk1C0 = 0;
    mDrawer = &sDefaultTextMenuDrawer;
    mPageNodeOffset = 16;
    mHistoryNodeOffset = 0x18;
    sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
    if (sControllerMgr2) {
        s32 controllerNum = sControllerMgr2->mControllers.mPtrNum;
        if (controllerNum > 0) {
            if (controllerNum != 0) sControllerMgr2 = (sead::ControllerMgr*)sControllerMgr2->mControllers.mPtrs;
            mController.registerWith(controllerNum != 0 ? (sead::Controller*)field<s32>(sControllerMgr2, 0x0) : NULL, true);
        }
    }
    mController.setPadConfig(6, &sTextMenuPadConfig[0], false);
    mController.mBase.setPadRepeat(3, 0, 0);
    mController.mBase.setPadRepeat(0x3C, 0x1E, 5);
    if (data_0079DCB8 == 0) {
        sead::FontBase* defaultFont = sead::TextWriter::getDefaultFont();
        if (defaultFont) data_0079DCB8 = (s32)defaultFont;
    }
}

TextMenu::~TextMenu()
{

}
