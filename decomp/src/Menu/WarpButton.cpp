#include "Menu/WarpButtonParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/WarpButton.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void WarpButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void WarpButton::startWait()
{
    LayoutWidget::startWait();
    TouchArea* touchArea = mTouchArea;
    if (touchArea) {
        s32 touchPane = (s32)mTouchPane;
        touchArea->mPane = (nw::lyt::Pane*)touchPane;
        if (touchPane != 0) touchPane = 1;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = touchPane != 0 ? flags | 64 : flags & ~64;
        mTouchArea->reset();
        TouchArea* touchArea2 = mTouchArea;
        touchArea2->mFlags &= ~2;
    }
}

void WarpButton::startIn()
{
    InOutWidget::startIn();
    mShineAnim.showFirstFrame();
    mStateMachine.change(cState_Wait);
}

void WarpButton::update()
{
    f32 x;
    Widget::update();
    AnimLayout* layout = mLayout;
    if (layout) {
        f32 targetX = mPosition.x;
        f32 targetY = mPosition.y;
        nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
        f32 y2 = rootPane->mTranslate.y;
        if (rootPane->mTranslate.x != targetX || y2 != targetY) {
            rootPane->mTranslate.x = targetX;
            rootPane->mTranslate.y = targetY;
            rootPane->mTranslate.z = 0.0f;
            rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
        }
    }
}

void WarpButton::onHidden()
{
    mIndex = -1;
    InOutWidget::onHidden();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mTouchArea->reset();
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~2;
    mIsSelected = false;
    mIsTouched = false;
    mFrames = 0;
}

WarpButton::WarpButton()
    : mMessageFile(""), mMessageLabel("")
{
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mShineAnim.mMode = 0;
    mShineAnim.mIndex = -1;
    mShineAnim.mFrame = 0.0f;
    mShineAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mIndex = -1;
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
    mTouchPane = NULL;
    mIsSelected = false;
    mIsTouched = false;
    mIsTouchCanceled = false;
    mBalloon = NULL;
    mScroll = 0;
    mLayout = new AnimLayout();
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_DungeonWind) {
        if (course > cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L1AB;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto L1AB;
        }
        init(sWarpButtonDarkLayoutName, NULL);
        goto L4A;
    }
L1AB:;
    init(sWarpButtonLightLayoutName, NULL);
L4A:;
    AnimLayout* layout = mLayout;
    layout->createTracks(0xA);
    layout->addTrack(0, "TouchOnInactive", NULL);
    layout->addTrack(1, "KeyOnInactive", NULL);
    layout->addTrack(2, "DecideInactive", NULL);
    layout->addTrack(3, "TouchOnActive", NULL);
    layout->addTrack(4, "KeyOnActive", NULL);
    layout->addTrack(5, "InShine", NULL);
    layout->addTrack(6, "DecideActive", NULL);
    layout->addTrack(7, "CancelActive", NULL);
    layout->addTrack(8, "Out", NULL);
    layout->addTrack(9, "In", NULL);
    mInLayout = layout;
    mInAnim = 9;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 8;
    mOutMode = 0;
    mShineAnim.mLayout = layout;
    mShineAnim.mIndex = 5;
    mShineAnim.mMode = 0;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    mTouchPane = layout->findPane("B_WarpBtn_00");
    TouchArea* touchArea2 = mTouchArea;
    s32 isTouchable = 0;
    if (isTouchable != 0) isTouchable = 1;
    touchArea2->mPane = NULL;
    u16 flags = touchArea2->mFlags;
    touchArea2->mFlags = isTouchable != 0 ? flags | 64 : flags & ~64;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &WarpButton::enterWait, &WarpButton::executeWait, NULL);
    mStateMachine.registerState(cState_KeyOn, "cState_KeyOn", &WarpButton::enterKeyOn, &WarpButton::executeKeyOn, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &WarpButton::enterDecide, &WarpButton::executeDecide, NULL);
    mStateMachine.registerState(cState_Selected, "cState_Selected", &WarpButton::enterSelected, &WarpButton::executeSelected, NULL);
    mStateMachine.registerState(cState_WarpDecide, "cState_WarpDecide", &WarpButton::enterWarpDecide, &WarpButton::executeWarpDecide, NULL);
    mStateMachine.registerState(cState_Cancel, "cState_Cancel", &WarpButton::enterCancel, &WarpButton::executeCancel, NULL);
}
