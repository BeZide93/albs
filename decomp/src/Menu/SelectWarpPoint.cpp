#include "Menu/SelectWarpPointParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Viewport.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Menu/SelectWarpPointArrow.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void SelectWarpPoint::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    u16* p = &sMenuMgr->mFlags;
    *p |= 4;
}

bool SelectWarpPoint::isInDone()
{
    u16* p = &sMenuMgr->mFlags;
    *p |= 4;
    return InOutWidget::isInDone();
}

void SelectWarpPoint::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Wait);
    SelectWarpPointArrow* leftArrow = mLeftArrow;
    if ((u8)leftArrow->mState == 0 && (u8)leftArrow->mNextState == 0) leftArrow->mNextState = 1;
    addWidget(mLeftArrow);
    SelectWarpPointArrow* rightArrow = mRightArrow;
    if ((u8)rightArrow->mState == 0 && (u8)rightArrow->mNextState == 0) rightArrow->mNextState = 1;
    addWidget(mRightArrow);
    mIsClosingArrows = false;
    *((char16*)mNextPointName.mStringTop) = 0;
}

void SelectWarpPoint::executeDecide()
{

}

void SelectWarpPoint::startOut()
{
    InOutWidget::startOut();
    SelectWarpPointArrow* leftArrow = mLeftArrow;
    if ((u8)leftArrow->mState == 3 && (u8)leftArrow->mNextState == 3) leftArrow->requestOut();
    SelectWarpPointArrow* rightArrow = mRightArrow;
    if ((u8)rightArrow->mState != 3 || (u8)rightArrow->mNextState != 3) return;
    rightArrow->requestOut();
}

void SelectWarpPoint::executeTouchIn()
{
    if (!mNameAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void SelectWarpPoint::updateNameViewport()
{
    sead::Matrix34f matrix;
    f32 x;
    f32 x10;
    nw::lyt::Pane* areaPane = mAreaPane;
    if (!areaPane) return;
    nn::math::MTX34Copy(&matrix, &areaPane->mGlobalMtx);
    nw::lyt::Pane* areaPane2 = mAreaPane;
    f32 centerY = matrix.m[1][3];
    f32 halfHeight = areaPane2->mSize.y * matrix.m[1][1] * 0.5f;
    f32 x6 = areaPane2->mSize.x * matrix.m[0][0] * 0.5f;
    if (centerY + halfHeight > -120.0f) {
        if (centerY - halfHeight > -120.0f) {
            f32 m2 = matrix.m[0][3];
            f32 x7 = centerY - halfHeight + 120.0f;
            f32 x8 = m2 + (x6 + 200.0f);
            f32 x9 = m2 - x6 + 200.0f;
            x10 = centerY + (halfHeight + 120.0f);
            f32 x11 = x10;
            if (!(x9 < x8)) {
                mNameViewport.mMin.x = x8;
                mNameViewport.mMax.x = x9;
            } else {
                mNameViewport.mMin.x = x9;
                mNameViewport.mMax.x = x8;
            }
            if (!(x7 < x11)) {
                mNameViewport.mMin.y = x10;
                mNameViewport.mMax.y = x7;
                return;
            }
            mNameViewport.mMin.y = x7;
        } else {
            f32 m3 = matrix.m[0][3];
            x10 = centerY + (halfHeight + 120.0f);
            f32 x12 = m3 + (x6 + 200.0f);
            f32 x13 = m3 - x6 + 200.0f;
            f32 x14 = x10;
            if (x13 < x12) {
                mNameViewport.mMin.x = x13;
                mNameViewport.mMax.x = x12;
            } else {
                mNameViewport.mMin.x = x12;
                mNameViewport.mMax.x = x13;
            }
            if (!(0.0f < x14)) {
                mNameViewport.mMin.y = x10;
                mNameViewport.mMax.y = 0.0f;
                return;
            }
            mNameViewport.mMin.y = 0.0f;
        }
        mNameViewport.mMax.y = x10;
        return;
    }
    f32 x15 = mNameViewport.mMax.x;
    f32 x16 = mNameViewport.mMin.x;
    f32 x17 = (x15 - x16) * 0.0f;
    f32 x18 = (x16 + x15) * 0.5f;
    mNameViewport.mMin.x = x18 - x17;
    mNameViewport.mMax.x = x18 + x17;
}

void SelectWarpPoint::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    f32 x;
    if (mLayout) {
        s32 flags = mFlags;
        if ((flags & 4) == 0 && (flags & 16) == 0) {
            updateNameViewport();
            if (!(mNameViewport.mMin.x > mNameViewport.mMax.x) && !(mNameViewport.mMin.y > mNameViewport.mMax.y)) {
                GameTextBox* leftNameText = mLeftNameText;
                if (leftNameText) {
                    u8 leftFlags = leftNameText->mFlags;
                    if ((leftFlags & 1) != 0) leftNameText->mFlags = leftFlags & 0xFE;
                }
                GameTextBox* rightNameText = mRightNameText;
                if (rightNameText) {
                    u8 rightFlags = rightNameText->mFlags;
                    if ((rightFlags & 1) != 0) rightNameText->mFlags = rightFlags & 0xFE;
                }
                AnimLayout* layout = mLayout;
                if (field<s32>(layout, 0x10) == 0) {
                    GameLayout* layout2 = layout->mLayout;
                    if (layout2) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout2, drawInfo));
                }
                sead::Viewport viewport(sCurrentFrameBuffer);
                mNameViewport.applyScissor();
                GameTextBox* leftNameText2 = mLeftNameText;
                AnimLayout* layout3 = mLayout;
                if (leftNameText2) {
                    u8 leftFlags2 = leftNameText2->mFlags;
                    if ((leftFlags2 & 1) == 0) {
                        leftNameText2->mFlags = leftFlags2 & 0xFE | 1;
                        layout3->mFlags |= 2;
                    }
                }
                GameTextBox* rightNameText2 = mRightNameText;
                AnimLayout* layout4 = mLayout;
                if (rightNameText2) {
                    u8 rightFlags2 = rightNameText2->mFlags;
                    if ((rightFlags2 & 1) == 0) {
                        rightNameText2->mFlags = rightFlags2 & 0xFE | 1;
                        layout4->mFlags |= 2;
                    }
                }
                AnimLayout* layout5 = mLayout;
                if (field<s32>(layout5, 0x10) == 0) {
                    GameLayout* layout6 = layout5->mLayout;
                    if (layout6) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout6, drawInfo));
                }
                viewport.applyScissor();
                return;
            }
            LayoutWidget::draw(drawer, drawInfo);
            sead::ListNode* next = mWidgets.mStartEnd.mNext;
            s32 widgetsOffset = mWidgetsOffset;
            for (;;) {
                s32 widget = (s32)((u8*)next + -widgetsOffset);
                if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
                if ((field<s32>(widget, 0x18) & 2) != 0) vcall<void>(widget, 0x10, (s32)drawer, (s32)drawInfo);
                next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
            }
        }
    }
}

void SelectWarpPoint::onHidden()
{
    InOutWidget::onHidden();
    mIsClosingArrows = false;
    mPointName.format(L"");
    mPrevPointName.format(L"");
    GameTextBox* leftNameText = mLeftNameText;
    s32 v7 = mPointName.calcLength();
    const char16* p = mPointName.cstr();
    leftNameText->setString(p, 0, (u16)v7);
    GameTextBox* rightNameText = mRightNameText;
    s32 v10 = mPointName.calcLength();
    const char16* p2 = mPointName.cstr();
    rightNameText->setString(p2, 0, (u16)v10);
    SelectWarpPointArrow* leftArrow = mLeftArrow;
    if ((u8)leftArrow->mState != 0 || (u8)leftArrow->mNextState != 0) {
        leftArrow->onHidden();
        leftArrow->mNextState = 0;
        leftArrow->mState = 0;
    }
    removeWidget(mLeftArrow);
    SelectWarpPointArrow* rightArrow = mRightArrow;
    if ((u8)rightArrow->mState != 0 || (u8)rightArrow->mNextState != 0) {
        rightArrow->onHidden();
        rightArrow->mNextState = 0;
        rightArrow->mState = 0;
    }
    removeWidget(mRightArrow);
}

void SelectWarpPoint::executeWait()
{
    if (mIsClosingArrows) {
        SelectWarpPointArrow* leftArrow = mLeftArrow;
        if ((u8)leftArrow->mStateMachine.mState == cState_Wait && (u8)mRightArrow->mStateMachine.mState == cState_Wait) {
            leftArrow->requestClose();
            mRightArrow->requestClose();
            mIsClosingArrows = false;
        }
    }
}

// The pane as a text box of the game, or NULL if it is none.
static GameTextBox* toGameTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sGameTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

SelectWarpPoint::SelectWarpPoint()
    : LayoutWindow(0),
      mLeftNameText(NULL),
      mRightNameText(NULL),
      mPointName(L""),
      mPrevPointName(L""),
      mAreaPane(NULL),
      mNextPointName(L""),
      mLeftArrow(NULL),
      mRightArrow(NULL),
      mIsClosingArrows(false)
{
    sAreTextCommandsDynamic = true;
    init(sSelectWarpPointName, NULL);

    AnimLayout* layout = mLayout;
    layout->createTracks(7);
    layout->addTrack(0, "Out", NULL);
    layout->addTrack(1, "In", NULL);
    layout->addTrack(2, "ScrollR", NULL);
    layout->addTrack(3, "ScrollL", NULL);
    layout->addTrack(4, "TouchOut", NULL);
    layout->addTrack(5, "TouchIn", NULL);
    layout->addTrack(6, "Decide", NULL);
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 6;
    mDecideAnim.mMode = 0;

    mLeftNameText = toGameTextBox(layout->findPane("T_WarpPointNameL_00"));
    mRightNameText = toGameTextBox(layout->findPane("T_WarpPointNameR_00"));
    mAreaPane = layout->findPane("N_Area_00");
    mLeftArrow = new SelectWarpPointArrow(layout, "L_ArrowL_00", 0x660000);
    mRightArrow = new SelectWarpPointArrow(layout, "L_ArrowR_00", 0x990000);

    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SelectWarpPoint::enterWait, &SelectWarpPoint::executeWait, NULL);
    mStateMachine.registerState(cState_ScrollRight, "cState_ScrollRight", &SelectWarpPoint::enterScrollRight, &SelectWarpPoint::executeScrollRight, NULL);
    mStateMachine.registerState(cState_ScrollLeft, "cState_ScrollLeft", &SelectWarpPoint::enterScrollLeft, &SelectWarpPoint::executeScrollLeft, NULL);
    mStateMachine.registerState(cState_TouchOut, "cState_TouchOut", &SelectWarpPoint::enterTouchOut, &SelectWarpPoint::executeTouchOut, NULL);
    mStateMachine.registerState(cState_TouchIn, "cState_TouchIn", &SelectWarpPoint::enterTouchIn, &SelectWarpPoint::executeTouchIn, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &SelectWarpPoint::enterDecide, &SelectWarpPoint::executeDecide, NULL);
    mPriority = 80;
    sAreTextCommandsDynamic = false;
}
