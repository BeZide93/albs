#include "Layout/LayoutAnimFrame.hpp"

#include "Gfx/WorldCapture.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void LayoutAnim::setFrame(s32 frame)
{
    LayoutAnim* self = this;
    AnimLayout* layout = self->mLayout;
    if (layout) {
        self = (LayoutAnim*)self->mIndex;
        if ((s32)self >= 0) {
            AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)(s32)self ? &layout->mTracks[(s32)self] : layout->mTracks;
            animLayoutTrack->mFrame = (f32)frame;
            self = (LayoutAnim*)animLayoutTrack->mTransform;
            field<f32>(self, 0x10) = (f32)frame;
        }
    }
}

LayoutAnim::LayoutAnim()
{
    mMode = 0;
    mIndex = -1;
    mFrame = 0.0f;
    mLayout = NULL;
}

void WorldCapture::adjustHeap()
{
    sead::Heap* heap = mHeap;
    heap->adjust();
}
