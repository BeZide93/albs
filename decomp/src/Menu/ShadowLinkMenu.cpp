#include "Menu/ShadowLinkMenu.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

ShadowLinkMenu::ShadowLinkMenu()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mNeedsSetting = false;
    mNeedsSignBoard = false;
    mNeedsShadowLinkInfo = false;
    unk13 = 0;
    mSettingTop = NULL;
    mSettingBottom = NULL;
    mJudge = NULL;
    mMainSystemBase = NULL;
    mStart = NULL;
    mSignBoard = NULL;
    mShadowLinkInfo = NULL;
    mRecordList = NULL;
    mResult = NULL;
    mMedalWindow = NULL;
    mTimeUp = NULL;
    unk40 = NULL;
    mResultTimeUp = NULL;
}

ShadowLinkMenu::~ShadowLinkMenu()
{

}
