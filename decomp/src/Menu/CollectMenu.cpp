#include "Menu/CollectMenu.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/CollectContents.hpp"
#include "Menu/CollectLoadState.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadCallback.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/BackgroundThread.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006A54F0;
extern s32 data_006A54F4;
extern s32 data_006F0FF0;
extern u8 data_006F252C[];
extern u8 data_006F7BE4[];

void CollectMenu::updateWait()
{
    if (!mIsClosing) {
        CollectContents* contents = mContents;
        if (contents->mLoadState == cCollectLoadState_Ready && (u8)contents->mState == 0 && (u8)contents->mNextState == 0) {
            contents->mFlags |= 2;
            setWindowFocusEnabled(sWindowFocusMgr, true);
            mContents->mNextState = 1;
        }
        AnimTouchButton* closeButton = mCloseButton;
        if (!closeButton->mIsDecideStarted) {
            if (closeButton->mIsDecided) {
                playSE(sead::SafeString("SE_S_COLLECT_DISAPPEAR"), NULL);
                mIsClosing = true;
                return;
            }
        } else {
            mCloseButton->playSE(sead::SafeString("SE_S_COLLECT_CLOSE_DECIDE"), NULL);
        }
        CollectContents* contents2 = mContents;
        if ((u8)contents2->mState == 3 && (u8)contents2->mNextState == 3 && hasWindowFocus(sWindowFocusMgr, this)) {
            u8 padIndex = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 2) != 0) {
                mCloseButton->playSE(sead::SafeString("SE_S_COLLECT_CLOSE_DECIDE"), NULL);
                SoundHandle seHandle;
                playSE(sead::SafeString("SE_S_COLLECT_DISAPPEAR"), &seHandle);
                seHandle.setStartDelay(0xA);
                mIsClosing = true;
            }
        }
    }
}

void CollectMenu::startWait()
{
    LayoutWidget::startWait();
    AnimTouchButton* closeButton = mCloseButton;
    if ((u8)closeButton->mState == 0 && (u8)closeButton->mNextState == 0) closeButton->mNextState = 1;
}

void CollectMenu::startIn()
{
    InOutWidget::startIn();
    mContents->startLoad();
    CollectContents* contents = mContents;
    contents->mFlags &= ~2;
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, false);
    addWidget(mCloseButton);
    addWidget(mContents);
    playSE(sead::SafeString("SE_S_COLLECT_APPEAR"), NULL);
    mIsClosing = false;
}

void CollectMenu::startOut()
{
    InOutWidget::startOut();
    setWindowFocusEnabled(sWindowFocusMgr, false);
    mCloseButton->requestClose();
    mContents->requestClose();
}

void CollectMenu::onHidden()
{
    InOutWidget::onHidden();
    AnimTouchButton* closeButton = mCloseButton;
    if ((u8)closeButton->mState != 0 || (u8)closeButton->mNextState != 0) {
        closeButton->onHidden();
        closeButton->mNextState = 0;
        closeButton->mState = 0;
    }
    removeWidget(mCloseButton);
    CollectContents* contents = mContents;
    if ((u8)contents->mState != 0 || (u8)contents->mNextState != 0) {
        contents->onHidden();
        contents->mNextState = 0;
        contents->mState = 0;
    }
    removeWidget(mContents);
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    sMenuMgr->destroyTopWindow();
}

CollectMenu::CollectMenu()
    : LayoutWindow(3)
{
    mCloseButton = NULL;
    mContents = NULL;
    mIsClosing = false;
    ((void (*)(s32, s32, s32))data_006F0FF0)((s32)this, (s32)&sCollectMenuLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    mCloseButton = new AnimTouchButton(layout, "L_Close_00");
    void* contents = operator new(0x150);
    if (contents) {
        new (contents) CollectContents();
        s32 callbackFunction = data_006A54F0;
        s32 callbackOffset = data_006A54F4;
        field<s32>(contents, 0x13C) = (s32)contents;
        field<s32>(contents, 0x140) = callbackFunction;
        field<s32>(contents, 0x144) = callbackOffset;
        field<s32>(contents, 0x138) = (s32)data_006F7BE4;
        field<s32>(contents, 0x14C) = 0;
    }
    mContents = (CollectContents*)contents;
    mFlags |= 64;
    mPriority = 0x44;
}

void CollectContents::load()
{
    sLayoutArchiveMgr->load(1, mHeap);
    sead::Heap* heap = mHeap;
    heap->adjust();
}

void CollectContents::startLoad()
{
    BackgroundLoadRequest request;
    sead::Heap* captureHeap = sTaskRender->mCaptureHeap;
    captureHeap->freeAll();
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("UICollect"), captureHeap, -1, false);
    mHeap = expHeap;
    BackgroundLoadThread* thread = new (expHeap, 4) BackgroundLoadThread(mHeap, 0x17, 0);
    mLoadThread = (BackgroundThread*)thread;
    vcall<void>(thread, 0x14);
    s32 index = 0;
    s32 count = 0;
    do {
        mIcons[index] = NULL;
        count += 2;
        mIcons[index + 1] = NULL;
        index += 2;
    } while (count < 0x1A);
    new (&request) sead::SafeString((const char*)data_006C57E0);
    request.mLoadArg.mInstanceHeap = NULL;
    request.mLoadArg.mLoadDataHeap = NULL;
    request.mLoadArg.mInstanceAlignment = 32;
    request.mLoadArg.mLoadDataAlignment = 0;
    request.mLoadArg.mLoadDataBufferSize = 0;
    request.mLoadArg.mFactory = NULL;
    request.mLoadArg.mFolder.mStringTop = "World";
    request.mLoadArg.mLevel = 7;
    request.mLoadArg.mArchive = 4;
    request.mLoadArg.mLoadDataBuffer = NULL;
    request.mLoadArg.mDevice = NULL;
    request.mLoadArg.mDivSize = 0;
    request.mLoadArg.unk36 = 0;
    field<s32>(&request, 0x2C) = (s32)data_006F5988;
    request.mLoadArg.mCopiesData = false;
    request.mLoadArg.mIsUnlisted = false;
    request.mCallback = (BackgroundLoadCallback*)&mLoadDelegate;
    ((BackgroundLoadThread*)mLoadThread)->request(&request);
    mLoadState = cCollectLoadState_Loading;
}

void MenuMgr::destroyTopWindow()
{
    LayoutWindow* window = mTopSlot.mWindow;
    if (window) {
        if ((u8)window->mState != 0 || (u8)window->mNextState != 0) {
            window->requestClose();
            mTopSlot.mWindow->skipOut();
            if (!mTopSlot.mWindow) return;
        }
        sead::Heap* heap = mTopSlot.mHeap;
        if (heap) heap->freeAll();
        mTopSlot.mWindow = NULL;
        mTopSlot.mIndex = -1;
    }
}
