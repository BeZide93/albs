#include "Gfx/FilterMgrExtra.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/CompareText.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FilterMgr::suspendExtraFilter(bool isScrollingOnly, s32 frames)
{
    GlassFilter* currentExtraFilter = mCurrentExtraFilter;
    if (!currentExtraFilter || (isScrollingOnly && !currentExtraFilter->mIsScrolling)) return;
    if (frames < 0) frames = 0x1E;
    mSuspendedExtraFilter = currentExtraFilter;
    hideExtraFilters(frames);
}

void FilterMgr::startExtraFilter(const sead::SafeString& name, sead::Color4u8* color, s32 frames)
{
    AnimRequest request;
    s32 previousHeap;
    GlassFilter* filter;
    s32 v16;
    const char* resourceName;
    GlassFilter** p;
    s32 i = 0;
    s32 v = i;
    for (;;) {
        p = &mExtraFilters[safeIndex(v, 2)];
        if (*p) {
            i++;
            ModelResource* resource = mExtraFilters[safeIndex(v, 2)]->mResource;
            if (!resource) {
                resourceName = NULL;
            } else {
                resourceName = resource->mName.cstr();
            }
            bool v2 = name.isEqual(resourceName);
            s32 v3 = v2 ? 1 : 0;
            if (v3 != 0) {
                filter = mExtraFilters[safeIndex(v, 2)];
                if (!filter) break;
                goto L8B;
            }
        }
        v++;
        if (v < 2) continue;
        break;
    L8B:;
        s32 frameNum = frames > 0 ? frames : (!mCurrentExtraFilter ? 1 : 0x1E);
        GlassFilter* suspendedExtraFilter = mSuspendedExtraFilter;
        mCurrentExtraFilter = filter;
        if (suspendedExtraFilter) mSuspendedExtraFilter = filter;
        GlassFilter* glassFilter_ = mGlassFilter;
        if ((!glassFilter_->mIsVisible || ((u32)glassFilter_->mFrame < (u32)glassFilter_->mFrameNum && glassFilter_->mTargetColor[3] == 0)) && !mSuspendedExtraFilter) {
            hideExtraFilters(frameNum);
            if (!color) {
                s32 v15 = field<s32>(filter, 0x14);
                filter->mFrameNum = frameNum;
                field<s32>(filter, 0x10) = v15;
                v16 = 0;
                if (frameNum == 0) goto LB8;
            } else {
                s32 v17 = field<s32>(color, 0x0);
                field<s32>(filter, 0x14) = v17;
                filter->mFrameNum = frameNum;
                field<s32>(filter, 0x10) = v17;
                v16 = 0;
                if (frameNum == 0) goto LB8;
            }
            filter->mRate = 1.0f / (f32)(u32)frameNum;
            goto LBE;
        LB8:;
            filter->mRate = 0.0f;
        LBE:;
            filter->mFrame = v16;
            filter->mIsEnabled = true;
            Animator* animator = filter->mAnimator;
            if (animator && animator->mResourceNum > 0) {
                request.mTrackNumMax = 3;
                request.mTracks = &request.mTrackBuffer[0];
                request.mBlendFrames = 0xA;
                request.mKeepsPrevMoving = false;
                request.mTrackNum = 1;
                request.mTrackBuffer[0].mAnim = 0;
                request.mTrackBuffer[0].mStartFrame = 0.0f;
                request.mTrackBuffer[0].mSpeed = 1.0f;
                request.mTrackBuffer[0].mEndFrame = -1.0f;
                request.mTrackBuffer[0].mWeight = 1.0f;
                request.mTrackBuffer[0].mLoops = -1;
                filter->mAnimator->playIfChanged(&request);
                return;
            }
        } else if (color) {
            field<s32>(filter, 0x14) = field<s32>(color, 0x0);
        }
        return;
    }
    if (i == 2) {
        s32 j = 1;
        do {
            GlassFilter** p3 = &mExtraFilters[safeIndex(j, 2)];
            if (!(*p3)->mIsVisible || j == 0) {
                GlassFilter* oldFilter = mExtraFilters[safeIndex(j, 2)];
                sead::Heap* heap = oldFilter->mHeap;
                heap->destroy();
                oldFilter->mHeap = NULL;
                deleteObject(mExtraFilters[safeIndex(j, 2)]);
                i = j;
                mExtraFilters[safeIndex(j, 2)] = NULL;
            }
            j--;
        } while (j >= 0);
    }
    sead::Heap* heap2 = mHeap;
    if (!heap2) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap2);
    }
    void* newFilter = operator new(0x38);
    if (!newFilter) {
        filter = NULL;
    } else {
        new (newFilter) GlassFilter();
        filter = (GlassFilter*)newFilter;
    }
    mExtraFilters[safeIndex(i, 2)] = filter;
    mExtraFilters[safeIndex(i, 2)]->load(name, mHeap);
    if (previousHeap == 1) goto L8B;
    sHeapMgr->setCurrentHeap((sead::Heap*)previousHeap);
    goto L8B;
}

void FilterMgr::resumeExtraFilter(s32 frames)
{
    FilterMgr* self = this;
    GlassFilter* suspendedExtraFilter = self->mSuspendedExtraFilter;
    if (suspendedExtraFilter) {
        GlassFilter* glassFilter = self->mGlassFilter;
        if (!glassFilter->mIsVisible || ((u32)glassFilter->mFrameNum > (u32)glassFilter->mFrame && glassFilter->mTargetColor[3] == 0)) {
            if (frames < 0) frames = 0x1E;
            s32 color = field<s32>(suspendedExtraFilter, 0x14);
            suspendedExtraFilter->mFrameNum = frames;
            field<s32>(suspendedExtraFilter, 0x10) = color;
            if (frames == 0) {
                suspendedExtraFilter->mRate = 0.0f;
            } else {
                suspendedExtraFilter->mRate = 1.0f / (f32)(u32)frames;
            }
            suspendedExtraFilter->mFrame = 0;
            suspendedExtraFilter->mIsEnabled = true;
        }
        GlassFilter* suspendedExtraFilter2 = self->mSuspendedExtraFilter;
        self = (FilterMgr*)&self->mCurrentExtraFilter;
        self->unk0 = (s32)suspendedExtraFilter2;
        field<s32>(self, 0x4) = 0;
    }
}

void FilterMgr::endExtraFilter(s32 frames)
{
    if (frames < 0) frames = 0x1E;
    hideExtraFilters(frames);
    mCurrentExtraFilter = NULL;
}

void FilterMgr::hideExtraFilters(s32 frames)
{
    s32 i = 0;
    s32 v = i;
    do {
        GlassFilter** p = &mExtraFilters[safeIndex(i, 2)];
        if (*p) {
            GlassFilter** p2 = &mExtraFilters[safeIndex(i, 2)];
            if ((*p2)->mIsVisible) {
                GlassFilter* filter = mExtraFilters[safeIndex(i, 2)];
                if ((u32)filter->mFrame >= (u32)filter->mFrameNum || filter->mTargetColor[3] != 0) {
                    GlassFilter* fadingFilter = mExtraFilters[safeIndex(i, 2)];
                    fadingFilter->mTargetColor[3] = v;
                    fadingFilter->mFrameNum = frames;
                    if (frames == 0) {
                        fadingFilter->mRate = 0.0f;
                    } else {
                        fadingFilter->mRate = 1.0f / (f32)(u32)frames;
                    }
                    fadingFilter->mFrame = 0;
                    fadingFilter->mIsEnabled = true;
                }
            }
        }
        i++;
    } while (i < 2);
}

void FilterMgr::showGlassFilter(bool isInstant)
{
    s32 hideFrames;
    if (isInstant) {
        hideFrames = 1;
    } else {
        if (mIsGlassFilterOff) return;
        GlassFilter* glassFilter = mGlassFilter;
        if (glassFilter->mIsVisible || (u32)glassFilter->mFrame < (u32)glassFilter->mFrameNum) return;
        hideFrames = 0x1E;
    }
    hideExtraFilters(hideFrames);
    GlassFilter* glassFilter2 = mGlassFilter;
    s32 frameNum = isInstant ? 1 : 0x1E;
    s32 color = field<s32>(glassFilter2, 0x14);
    glassFilter2->mFrameNum = frameNum;
    field<s32>(glassFilter2, 0x10) = color;
    if (frameNum == 0) {
        glassFilter2->mRate = 0.0f;
    } else {
        glassFilter2->mRate = 1.0f / (f32)(u32)frameNum;
    }
    glassFilter2->mFrame = 0;
    glassFilter2->mIsEnabled = true;
}
