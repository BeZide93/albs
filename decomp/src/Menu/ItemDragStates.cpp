#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemDragTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ItemDrag::enterEnd()
{

}

void ItemDrag::enterDrag()
{
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 1;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void ItemDrag::enterDrop()
{
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 1;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void ItemDrag::enterIdle()
{
    AnimLayout* layout = mLayout;
    layout->setPaneVisible(layout->mLayout->mRootPane, 0);
}

void ItemDrag::enterPick()
{
    sead::Vector3f position;
    f32 x;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 targetY = mTargetY;
    position.x = mTargetX;
    position.y = targetY;
    position.z = 0.0f;
    rootPane->setTranslate(&position);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    mLayout->setPaneVisible(rootPane, 1);
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 0;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void ItemDrag::executeEnd()
{

}

void ItemDrag::executeDrag()
{
    sead::Vector3f position;
    if (isWindowTouched(sWindowFocusMgr)) {
        s32 touchPosition = (s32)((u8*)sWindowFocusMgr + 0x10);
        f32 touchY = field<f32>(touchPosition, 0x4);
        nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
        position.x = field<f32>(touchPosition, 0x0);
        position.y = touchY;
        position.z = 0.0f;
        rootPane->setTranslate(&position);
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
}

void ItemDrag::executeDrop()
{
    f32 positionX;
    f32 positionY;
    sead::Vector3f position;
    f32 x;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    s32 y = bits(rootPane->mTranslate.y);
    positionX = rootPane->mTranslate.x;
    positionY = flt(y);
    s32 isArrivedX = chaseRate(&positionX, mTargetX, 0.4f, 1.0f, 32.0f);
    s32 isArrived = isArrivedX & chaseRate(&positionY, mTargetY, 0.4f, 1.0f, 32.0f);
    f32 newY = positionY;
    nw::lyt::Pane* rootPane2 = mLayout->mLayout->mRootPane;
    position.x = positionX;
    position.y = newY;
    position.z = 0.0f;
    rootPane2->setTranslate(&position);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    if (isArrived != 0) mStateMachine.change(cState_End);
}

void ItemDrag::executeIdle()
{

}

void ItemDrag::executePick()
{
    f32 positionX;
    f32 positionY;
    sead::Vector3f position;
    f32 x;
    if (isWindowTouched(sWindowFocusMgr)) {
        nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
        s32 y = bits(rootPane->mTranslate.y);
        positionX = rootPane->mTranslate.x;
        positionY = flt(y);
        s32 touchPosition = (s32)((u8*)sWindowFocusMgr + 0x10);
        chaseRate(&positionX, field<f32>(touchPosition, 0x0), 0.25f, 1.0f, 32.0f);
        chaseRate(&positionY, field<f32>(touchPosition, 0x4), 0.25f, 1.0f, 32.0f);
        nw::lyt::Pane* rootPane2 = mLayout->mLayout->mRootPane;
        f32 newY = positionY;
        position.x = positionX;
        position.y = newY;
        position.z = 0.0f;
        rootPane2->setTranslate(&position);
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
    AnimLayout* layout2 = mLayout;
    s16 index = mStateAnim.mIndex;
    AnimLayoutTrack* track = layout2->mTracks;
    if ((u32)layout2->mTrackNum > (u32)index) track = &track[index];
    if (!track->mIsLoop) {
        f32 frame = track->mFrame;
        if (!(track->mRate >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != track->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Drag);
    }
}
