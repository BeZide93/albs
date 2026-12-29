#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Gfx/AnimBindingSlot.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Animator::loadResource_00169688(s32 index, const sead::SafeString& name, ModelResource* resource)
{
    AnimData* animData = resource->findAnim(name, 0);
    if (!animData) {
        AnimData** resources = mResources;
        if ((u32)mResourceNum > (u32)index) resources = &resources[index];
        *resources = NULL;
        return;
    }
    if (mType < 0) mType = animData->mAnimation->mType;
    AnimData** resources2 = mResources;
    if ((u32)mResourceNum > (u32)index) resources2 = &resources2[index];
    *resources2 = animData;
}

// Does nothing if the same animations are playing already; tells whether they were started.
bool Animator::playIfChanged(AnimRequest* request)
{
    Animator* self = this;
    s32 v9;
    Animator* animator = self;
    s32 trackNum = request->mTrackNum;
    if (trackNum != 0) {
        AnimTrack* trackNum2 = (AnimTrack*)animator->mTrackNum;
        f32 x = 1.0f;
        if (!trackNum2) {
            animator->mWeightStep = x;
            animator->mPrevWeight = 0.0f;
        } else {
            if ((u32)(s32)trackNum2 == (u32)trackNum) {
                s32 i = 0;
                if ((s32)trackNum2 <= 0) goto L27;
                AnimRequestTrack* tracks = request->mTracks;
                s32 trackNum3 = animator->mTrackNum;
                AnimTrack* tracks2 = animator->mTracks;
                for (;;) {
                    s32 anim = ((u32)trackNum3 > (u32)i ? &tracks2[i] : tracks2)->mAnim;
                    AnimRequestTrack* animRequestTrack = (u32)trackNum > (u32)i ? &tracks[i] : tracks;
                    if (anim != animRequestTrack->mAnim) break;
                    i++;
                    if (trackNum3 <= i) goto L27;
                }
            }
            f32 prevWeight = animator->mPrevWeight;
            if (!(prevWeight <= 0.0f) && prevWeight >= 0.5f) {
                s32 j = 0;
                if ((s32)trackNum2 > 0) {
                    do {
                        trackNum2 = (AnimTrack*)animator->mTrackNum;
                        AnimTrack* animTrack = (u32)(s32)trackNum2 > (u32)j ? &animator->mTracks[j] : animator->mTracks;
                        if (animTrack->mSlotIndex >= 0) {
                            AnimTrack* tracks3 = animator->mTracks;
                            s32 slotNum = animator->mSlotNum;
                            if ((u32)(s32)trackNum2 > (u32)j) tracks3 = &tracks3[j];
                            AnimBindingSlot* slots = animator->mSlots;
                            trackNum2 = (AnimTrack*)tracks3->mSlotIndex;
                            if ((u32)slotNum > (u32)(s32)trackNum2) {
                                trackNum2 = (AnimTrack*)((s32)trackNum2 * 5);
                                slots = (AnimBindingSlot*)((u8*)slots + (s32)trackNum2 * 4);
                            }
                            slots->mIsUsed = false;
                        }
                        j++;
                    } while (animator->mTrackNum > j);
                }
            } else {
                for (s32 k = 0; animator->mPrevTrackNum > k; k++) {
                    s32 prevTrackNum = animator->mPrevTrackNum;
                    AnimTrack* animTrack2 = (u32)prevTrackNum > (u32)k ? &animator->mPrevTracks[k] : animator->mPrevTracks;
                    if (animTrack2->mSlotIndex >= 0) {
                        AnimTrack* prevTracks = animator->mPrevTracks;
                        s32 slotNum2 = animator->mSlotNum;
                        if ((u32)prevTrackNum > (u32)k) prevTracks = &prevTracks[k];
                        AnimBindingSlot* slots2 = animator->mSlots;
                        s8 slotIndex = prevTracks->mSlotIndex;
                        if ((u32)slotNum2 > (u32)slotIndex) slots2 = &slots2[slotIndex];
                        slots2->mIsUsed = false;
                    }
                }
                s32 trackNum4 = animator->mTrackNum;
                memcpy(animator->mPrevTracks, animator->mTracks, trackNum4 * 0x28);
                if ((u32)animator->mPrevTrackNumMax >= (u32)trackNum4) animator->mPrevTrackNum = trackNum4;
                animator->mPrevWeight = x;
            }
            if (!request->mKeepsPrevMoving) {
                s32 m = 0;
                if (animator->mPrevTrackNum > 0) {
                    do {
                        s32 prevTrackNum2 = animator->mPrevTrackNum;
                        s32 v3 = prevTrackNum2;
                        s32 v4 = m;
                        if ((u32)v3 > (u32)v4) {
                            trackNum2 = animator->mPrevTracks;
                            prevTrackNum2 = m * 5;
                        }
                        m++;
                        field<f32>((u32)v3 > (u32)v4 ? (u8*)trackNum2 + prevTrackNum2 * 8 : (u8*)(animator->mPrevTracks), 0x10) = 0.0f;
                    } while (animator->mPrevTrackNum > m);
                }
            }
            s32 blendFrames = request->mBlendFrames;
            if (blendFrames > 0) x = x / (f32)blendFrames;
            self = animator;
            animator->mWeightStep = x;
        }
        animator->mTrackNum = 0;
        self->startTracks(request);
        if (animator->mEventPlayer) {
            AnimTrack* tracks4 = animator->mTracks;
            animator->mEventPlayer->play(tracks4->mResource->mAnimation->mName, tracks4->mFrame);
        }
        v9 = 1;
        goto LA3;
    }
L27:;
    v9 = 0;
LA3:;
    animator->mRequest.mTrackNum = 0;
    return v9;
}
