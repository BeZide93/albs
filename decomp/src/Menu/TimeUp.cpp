#include "Menu/TimeUp.hpp"

#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void TimeUp::updateWait()
{
    getFramesLeft();
    if (mIndex != 5) {
        s32 framesLeft7 = getFramesLeft();
        mAnim.setFrame((mIndex * 0xF << 2) - framesLeft7);
        return;
    }
    if (mAnim.isPlaying()) return;
    requestOut();
}

void TimeUp::show(s16 index)
{
    mAnim.stop();
    f32 layout = flt((s32)mLayout);
    s32 animMode = getAnimMode(index);
    (f32&)mAnim.mLayout = layout;
    mAnim.mIndex = index;
    mAnim.mMode = animMode;
    mAnim.play(1.0f);
    s32 index2 = mIndex;
    if ((u32)index2 < 6) {
        nw::lyt::Pane* oldPane = mPicturePanes.unsafeAt(index2);
        if (oldPane) {
            u8 oldFlags = oldPane->mFlags;
            if ((oldFlags & 1) != 0) oldPane->mFlags = oldFlags & 0xFE;
        }
    }
    if ((u32)index < 6) {
        AnimLayout* layout2 = mLayout;
        nw::lyt::Pane* newPane = mPicturePanes.unsafeAt(index);
        if (newPane) {
            u8 newFlags = newPane->mFlags;
            if ((newFlags & 1) == 0) {
                newPane->mFlags = newFlags & 0xFE | 1;
                layout2->mFlags |= 2;
            }
        }
    }
    mIndex = index;
}

void TimeUp::startIn()
{
    InOutWidget::startIn();
    mIndex = 6;
}

void TimeUp::startOut()
{
    InOutWidget::startOut();
    for (s32 i = 0; i < 6; i++) {
        if ((u32)i < 6) {
            nw::lyt::Pane* pane = mPicturePanes.unsafeAt(i);
            if (pane) {
                u8 flags = pane->mFlags;
                if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
            }
        }
    }
}

TimeUp::TimeUp()
    : LayoutWindow(0)
{
    s32 i = 0;
    mAnim.mMode = i;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = (AnimLayout*)i;
    mPicturePanes.mPtrNum = i;
    mPicturePanes.mPtrNumMax = i;
    mPicturePanes.ptrs() = (nw::lyt::Pane**)i;
    ((sead::PtrArrayImpl*)&mPicturePanes)->setBuffer(6, (void*)mPicturePaneBuffer);
    mIndex = 6;
    init(sTimeUpName, (LayoutTextSearcher*)i);
    AnimLayout* layout = mLayout;
    layout->createTracks(6);
    do {
        GameLayout* layout2 = layout->mLayout;
        layout->addTrack(i, sTimeUpTAnimNames[i], layout2->mGroupContainer->findGroupByName(sTimeUpTPaneNames[i].cstr()));
        nw::lyt::Pane* pane = layout->findPane(sTimeUpTPicturePaneNames[i]);
        mPicturePanes.pushBack(pane);
        if (pane) {
            u8 flags = pane->mFlags;
            if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
        }
        i++;
    } while (i < 6);
    mPriority = 64;
    addToDrawList(2);
}

s32 TimeUp::getAnimMode(s32 index)
{
    return index != 5 ? 1 : 0;
}
