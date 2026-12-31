#include "Layout/Widget.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Widget::updateLayout()
{

}

// Called in every frame while the widget waits.
void Widget::updateWait()
{

}

bool Widget::isInDone()
{
    return true;
}

void Widget::startWait()
{

}

void Widget::startIn()
{

}

bool Widget::isOutDone()
{
    return true;
}

void Widget::startOut()
{

}

bool Widget::isInCancelDone()
{
    return true;
}

void Widget::startInCancel()
{

}

void Widget::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{

}

// States: 0 hidden, 1 appearing, 2 going away before it had appeared, 3 waiting, 4 disappearing.
void Widget::update()
{
    s8 state = mState;
    if (state != 0 || (u8)mNextState != 0) {
        mPrevState = state;
        if (state != 1) {
            if (state == 2) {
                if (!isInCancelDone()) goto L36;
            } else {
                if (state == 3) {
                    updateWait();
                    goto L36;
                }
                if (state != 4 || !isOutDone()) goto L36;
            }
            onHidden();
            mNextState = 0;
            mState = 0;
            return;
        }
        if (isInDone() && (u8)mNextState != 2) mNextState = 3;
    L36:;
        s8 nextState = mNextState;
        if (mState != nextState) {
            if (nextState == 1) {
                startIn();
            } else if (nextState == 2) {
                startInCancel();
            } else if (nextState == 3) {
                startWait();
            } else if (nextState == 4) {
                startOut();
            }
            mState = (u8)mNextState;
        }
    }
}

void Widget::onHidden()
{

}

Widget::Widget()
{
    unk4 = 0;
    unk8 = 0;
    mPrevState = 0;
    mState = 0;
    mNextState = 0;
    mPriority = 128;
    mWindow = NULL;
    mTouchArea = NULL;
    mFlags = 3;
}

// Returns true if something in the layout changed.
bool AnimLayout::apply()
{
    s32 v4;
    s32 v5;
    s32 v6;
    u8 flags2;
    u8 flags;
    s32 i = 0;
    mFlags &= ~5;
    s32 trackNum = mTrackNum;
    AnimLayoutTrack* tracks = mTracks;
    if (trackNum != 0) {
        s32 v = i;
        do {
            s32 v2 = i * 7;
            s32 v3 = (s32)((u8*)tracks + v2 * 8);
            if (field<u8>(v3, 0x35) != 0) {
                f32 x = field<f32>(field<s32>(tracks, v2 * 8 + 0x10), 0x10);
                if (field<u8>(tracks, v2 * 8 + 0x34) != 0 || field<f32>(v3, 0x30) != x) {
                    mFlags |= 1;
                    v4 = field<s32>(tracks, v2 * 8 + 0x10);
                    v5 = field<s32>(field<s32>(v4, 0x0), 0x10);
                    v6 = 1;
                } else {
                    v4 = field<s32>(v3, 0x10);
                    v5 = field<s32>(field<s32>(v4, 0x0), 0x10);
                    v6 = 0;
                }
                ((void (*)(s32, s32))v5)(v4, v6);
                tracks[i].mIsChanged = v;
                field<f32>(tracks, i * 56 + 0x30) = x;
            }
            i++;
        } while (i != trackNum);
    }
    if (field<s32>(this, 0x10) != 0) {
        flags = mFlags;
        if ((flags & 4) == 0) return (u32)(mFlags & 4) >> 2;
    } else {
        if ((mFlags & 1) == 0) {
            flags2 = mFlags;
            if ((flags2 & 2) != 0) goto L46;
        } else {
            GameLayout* layout = mLayout;
            layout->animate();
            if (field<s32>(this, 0x10) != 0) {
                flags = mFlags;
                if ((flags & 4) != 0) goto L4A_1;
                return (u32)(mFlags & 4) >> 2;
            }
            flags2 = mFlags;
            if ((flags2 & 2) != 0) goto L46;
        }
        if ((flags2 & 1) == 0) {
            flags = mFlags;
            if ((flags & 4) != 0) goto L4A_1;
            return (u32)(mFlags & 4) >> 2;
        }
    L46:;
        mFlags = flags2 | 4;
        flags = mFlags;
        if ((flags & 4) == 0) return (u32)(mFlags & 4) >> 2;
    }
L4A_1:;
    AnimLayout* parent = mParent;
    if (parent && (flags & 8) != 0) {
        parent->mFlags |= 2;
        AnimLayout* parent2 = parent->mParent;
        if (parent2) parent2->markChanged();
    }
    return (u32)(mFlags & 4) >> 2;
}

void LayoutWidget::init(const sead::SafeString& name, LayoutTextSearcher* textSearcher)
{
    AnimLayout* p = new AnimLayout();
    mLayout = p;
    (p)->load(name, textSearcher);
}

void AnimLayout::markChanged()
{
    AnimLayout* self = this;
    do {
        self->mFlags |= 2;
        self = self->mParent;
    } while (self);
}

void AnimLayout::advance()
{
    s32 trackNum = mTrackNum;
    AnimLayoutTrack* tracks = mTracks;
    for (s32 v = 0; v != trackNum; v++) {
        AnimLayoutTrack* animLayoutTrack = &tracks[v];
        if (animLayoutTrack->mIsPlaying) {
            if (!animLayoutTrack->mIsLoop) {
                f32 frame = animLayoutTrack->mFrame;
                if (!(animLayoutTrack->mRate >= 0.0f)) {
                    if (!(frame <= 0.0f)) goto L25;
                } else if (frame != animLayoutTrack->mEndFrame) {
                    goto L25;
                }
                nw::lyt::AnimTransformBasic* transform = animLayoutTrack->mTransform;
                transform->setEnabled(false);
                animLayoutTrack->mIsPlaying = false;
                goto L4B;
            }
        L25:;
            f32 frame2 = animLayoutTrack->mFrame;
            f32 rate = animLayoutTrack->mRate;
            bool isLoop = animLayoutTrack->mIsLoop;
            animLayoutTrack->mPrevFrame = frame2;
            f32 x5 = frame2 + rate;
            animLayoutTrack->mFrame = x5;
            f32 endFrame = animLayoutTrack->mEndFrame;
            if (!isLoop) {
                if (x5 > endFrame) {
                    animLayoutTrack->mFrame = endFrame;
                } else {
                    if (!(x5 > 0.0f)) x5 = 0.0f;
                    animLayoutTrack->mFrame = x5;
                }
            } else if (!(x5 > endFrame)) {
                if (x5 < 0.0f) {
                    s32 v4 = animLayoutTrack->mLoopCount + 1;
                    animLayoutTrack->mFrame = x5 + endFrame;
                    animLayoutTrack->mLoopCount = v4;
                }
            } else {
                s32 v5 = animLayoutTrack->mLoopCount + 1;
                animLayoutTrack->mFrame = x5 - endFrame;
                animLayoutTrack->mLoopCount = v5;
            }
            animLayoutTrack->mTransform->mFrame = animLayoutTrack->mFrame;
        }
    L4B:;
    }
}

void AnimLayout::stopAll()
{
    s32 trackNum = mTrackNum;
    AnimLayoutTrack* tracks = mTracks;
    s32 v = 0;
    if (trackNum != 0) {
        do {
            AnimLayoutTrack* animLayoutTrack = &tracks[v];
            nw::lyt::AnimTransformBasic* transform = animLayoutTrack->mTransform;
            transform->setEnabled(false);
            v++;
            animLayoutTrack->mIsPlaying = false;
        } while (v != trackNum);
    }
}

AnimLayout::AnimLayout()
{
    mLayout = NULL;
    mParent = NULL;
    mTrackNum = 0;
    mTracks = NULL;
    field<s32>(this, 0x10) = 0;
    mShareGroups.mStartEnd.mNext = &mShareGroups.mStartEnd;
    mShareGroups.mCount = 0;
    mShareGroups.mStartEnd.mPrev = &mShareGroups.mStartEnd;
    mShareGroupsOffset = -1;
    mFlags = 0;
    mShareGroupsOffset = 0;
}

// Moves the animations on and queues the layout for drawing if it changed.
void LayoutWidget::updateLayout()
{
    bool v = isActive();
    if (v) {
        AnimLayout* layout = mLayout;
        s32 v3 = 0;
        if (layout) {
            s32 flags = mFlags;
            if (flags << 0x1C >= 0) {
                bool v4 = layout->apply();
                AnimLayout* layout2 = mLayout;
                if (v4) v3 = 1;
                layout2->advance();
            }
        }
        LayoutWindow* window = mWindow;
        s32 v8 = window && (window->mDrawLayer & 0x18) != 0 ? 1 : 0;
        if (v3 != 0) {
            AnimLayout* layout3 = mLayout;
            sead::PtrArrayImpl* ptrArrayImpl = &sLayoutMgr->mDirtyLayouts;
            if ((u32)v8 < 2) ptrArrayImpl = (sead::PtrArrayImpl*)((u8*)ptrArrayImpl + v8 * 652);
            s32 ptrNum = ptrArrayImpl->mPtrNum;
            if (ptrNum < ptrArrayImpl->mPtrNumMax) {
                ptrArrayImpl->mPtrs[ptrNum] = layout3;
                ptrArrayImpl->mPtrNum++;
            }
        }
    }
}

void LayoutWidget::startIn()
{
    mFlags = mFlags & ~4 | 32;
}

void LayoutWidget::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s32 flags = mFlags;
        if ((flags & 4) == 0 && (flags & 16) == 0 && field<s32>(layout, 0x10) == 0) {
            GameLayout* layout2 = layout->mLayout;
            if (layout2) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout2, drawInfo));
        }
    }
}

bool Widget::isActive()
{
    s32 v;
    if ((mFlags & 1) == 0) {
        s8 nextState = mNextState;
        if (nextState != 1) {
            s8 state = mState;
            if (state != 1 && nextState != 4 && state != 4) {
                v = 0;
                return v;
            }
        }
    }
    v = 1;
    return v;
}
