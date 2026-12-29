#include "Menu/ItemSelectBalloonParts.hpp"

#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemSelectBalloon::startIn()
{
    InOutWidget::startIn();
    mText.requestIn();
}

bool ItemSelectBalloon::isOutDone()
{
    bool isDone = InOutWidget::isOutDone();
    if ((u8)mText.mState != 0 || (u8)mText.mNextState != 0) isDone = false;
    return isDone;
}

void ItemSelectBalloon::startOut()
{
    InOutWidget::startOut();
    mText.requestClose();
    mFlags |= 64;
}

void ItemSelectBalloon::startInCancel()
{
    InOutWidget::startInCancel();
    mText.requestClose();
    mFlags |= 64;
}

void ItemSelectBalloon::setPlace(sead::Vector2f* position, bool isButtonY)
{
    sead::Vector3f translate;
    f32 x;
    f32 y = position->y;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    translate.x = position->x;
    translate.y = y;
    translate.z = 0.0f;
    rootPane->setTranslate(&translate);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = !isButtonY ? 2 : 3;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
}

void ItemSelectBalloon::onHidden()
{
    mText.skipOut();
    mFlags &= ~64;
    InOutWidget::onHidden();
}

ItemSelectBalloon::ItemSelectBalloon()
    : LayoutWindow(0)
{
    s32 layoutName[3];
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mDecidePane = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ItemSelectBaloonB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "InOut", NULL);
    layout->addTrack(1, "Decide", NULL);
    layout->addTrack(2, "XBtn", NULL);
    layout->addTrack(3, "YBtn", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 1;
    mDecideAnim.mMode = 0;
    mDecidePane = layout->findPane("B_Decide_00");
    addWidget(&mText);
    mPriority = 0x47;
}
