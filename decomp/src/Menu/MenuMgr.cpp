#include "Layout/SharedWindowEntry.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern SharedWindowEntry sMessageWindowEntries[17];
extern SharedWindowEntry sBottomWindowEntries[6];
extern SharedWindowEntry sTopWindowEntries[4];

MenuMgr::MenuMgr()
{
    mMessageSlot.mTable = NULL;
    mMessageSlot.mHeap = NULL;
    mMessageSlot.mWindow = NULL;
    mMessageSlot.mIndex = -1;
    mMessageSlot.mString.mText = NULL;
    mMessageSlot.mString.mFile = NULL;
    mMessageSlot.mString.mIndex = -1;
    mMessageSlot.mString.mSize = 0;
    mMessageSlot.mNumbers[0] = 0;
    mMessageSlot.mNumbers[1] = 0;
    mMessageSlot.mNumbers[2] = 0;
    mMessageSlot.mNumbers[3] = 0;
    mMessageSlot.mEntryNum = 0x11;
    mMessageSlot.mEntries = &sMessageWindowEntries[0];
    mBottomSlot.mTable = NULL;
    mBottomSlot.mHeap = NULL;
    mBottomSlot.mWindow = NULL;
    mBottomSlot.mIndex = -1;
    mBottomSlot.mEntryNum = 6;
    mBottomSlot.mEntries = (void*)sBottomWindowEntries;
    mTopSlot.mTable = NULL;
    mTopSlot.mHeap = NULL;
    mTopSlot.mWindow = NULL;
    mTopSlot.mIndex = -1;
    mTopSlot.mEntryNum = 4;
    mTopSlot.mEntries = (void*)sTopWindowEntries;
    mMainSystemBase = NULL;
    mScreenB = NULL;
    mBottomScreen = NULL;
    mDemoSkipButton = NULL;
    mPinMenuWindow = NULL;
    mLinkChecker = NULL;
    mRaceGoalIcon = NULL;
    mSelectFrame = NULL;
    mItemSelectBalloon = NULL;
    mMaskKinstaButton = NULL;
    mMainGameScene = NULL;
    mItemShortCut = NULL;
    mPauseWindow = NULL;
    mGameOver = NULL;
    mWipe = NULL;
    mGuideWindow = NULL;
    mFloorNumber = NULL;
    mDungeonName = NULL;
    mDemoAButton = NULL;
    mSelectPowerUp = NULL;
    mAnalogTimer = NULL;
    mMiniGameText = NULL;
    mStadium = NULL;
    mStadiumBottom = NULL;
    mGiriGiriResult = NULL;
    mDigitalTimer = NULL;
    mSellKimo = NULL;
    mEpilogue = NULL;
    mShadowLinkMenu = NULL;
    mCounterDisplay = NULL;
    mSpeakerKind = cSpeakerKind_None;
    __aeabi_memclr(&mSaveData, 0x200);
    mShownRupeeNum = 0;
    unk33C = 0;
    mHasMessageLostFocus = false;
    mFlags = 0;
    mCreateFlags = 0;
    __aeabi_memclr(&mSaveData, 0x200);
}

void MenuMgr::vf00()
{

}
