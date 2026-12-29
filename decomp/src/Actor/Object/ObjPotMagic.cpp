#include "Actor/Object/ObjPotMagic.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjGtEvSwordB.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/AnimBindingSlot.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void Animator::play(AnimRequest* request)
{
    Animator* self = this;
    s32 string[3];
    s32 r2;
    sead::SafeString* safeString;
    f32 frame;
    Animator* animator2;
    Animator* animator = self;
    s32 trackNum = request->mTrackNum;
    if (trackNum != 0) {
        s32 trackNum2 = animator->mTrackNum;
        f32 x = 1.0f;
        if (trackNum2 == 0) {
            animator2 = animator;
            animator->mPrevWeight = 0.0f;
            animator->mWeightStep = x;
        } else {
            if (trackNum2 == trackNum) {
                s32 i = 0;
                if (trackNum2 > 0) {
                    AnimRequestTrack* tracks = request->mTracks;
                    AnimTrack* tracks2 = animator->mTracks;
                    s32 trackNum3 = animator->mTrackNum;
                    do {
                        s32 anim = ((u32)trackNum3 > (u32)i ? &tracks2[i] : tracks2)->mAnim;
                        r2 = ((u32)trackNum > (u32)i ? &tracks[i] : tracks)->mAnim;
                        if (anim != r2) goto L78;
                        i++;
                    } while (trackNum3 > i);
                }
                s32 n = 0;
                if (trackNum > 0) {
                    do {
                        AnimRequestTrack* tracks4 = request->mTracks;
                        s32 trackNum5 = animator->mTrackNum;
                        if ((u32)request->mTrackNum > (u32)n) tracks4 = &tracks4[n];
                        f32 endFrame = tracks4->mEndFrame;
                        AnimTrack* animTrack3 = (u32)trackNum5 > (u32)n ? &animator->mTracks[n] : animator->mTracks;
                        if (endFrame < 0.0f) endFrame = animTrack3->mResource->mAnimation->mFrameNum;
                        animTrack3->mEndFrame = endFrame;
                        s32 loops = tracks4->mLoops;
                        s32 v7 = loops;
                        if (v7 == 0) loops = 0;
                        if (v7 >= 0) {
                            if (v7 == 0) goto L4C;
                        } else {
                            loops = animTrack3->mResource->mAnimation->mFlags & 1;
                            if (loops == 0) goto L4C;
                        }
                        loops = 1;
                    L4C:;
                        animTrack3->mIsLoop = loops;
                        f32 startFrame = tracks4->mStartFrame;
                        f32 speed = tracks4->mSpeed;
                        if (!(speed >= 0.0f) && startFrame == 0.0f) {
                            f32 endFrame2 = animTrack3->mEndFrame;
                            animTrack3->mPrevFrame = endFrame2;
                            animTrack3->mFrame = endFrame2;
                        } else {
                            animTrack3->mPrevFrame = startFrame;
                            animTrack3->mFrame = startFrame;
                        }
                        animTrack3->mSpeed = speed;
                        animTrack3->mLoopNum = 0;
                        animTrack3->mIsFrameSet = true;
                        animTrack3->mIsNew = true;
                        n++;
                        animTrack3->mWeight = tracks4->mWeight;
                    } while (request->mTrackNum > n);
                }
                self = (Animator*)animator->mEventPlayer;
                if (!self) goto LF1;
                safeString = ((sead::SafeString*)string);
                frame = animator->mTracks->mFrame;
                goto L6D;
            }
        L78:;
            f32 prevWeight = animator->mPrevWeight;
            if (!(prevWeight <= 0.0f) && prevWeight >= 0.5f) {
                s32 j = 0;
                if (trackNum2 > 0) {
                    do {
                        r2 = animator->mTrackNum;
                        AnimTrack* animTrack = (u32)r2 > (u32)j ? &animator->mTracks[j] : animator->mTracks;
                        if (animTrack->mSlotIndex >= 0) {
                            AnimTrack* tracks3 = animator->mTracks;
                            s32 slotNum = animator->mSlotNum;
                            if ((u32)r2 > (u32)j) tracks3 = &tracks3[j];
                            AnimBindingSlot* slots = animator->mSlots;
                            r2 = tracks3->mSlotIndex;
                            if ((u32)slotNum > (u32)r2) {
                                r2 *= 5;
                                slots = (AnimBindingSlot*)((u8*)slots + r2 * 4);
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
                            r2 = (s32)animator->mPrevTracks;
                            prevTrackNum2 = m * 5;
                        }
                        m++;
                        field<f32>((u32)v3 > (u32)v4 ? (void*)(r2 + (prevTrackNum2 << 3)) : animator->mPrevTracks, 0x10) = 0.0f;
                    } while (animator->mPrevTrackNum > m);
                }
            }
            s32 blendFrames = request->mBlendFrames;
            if (blendFrames > 0) x = x / (f32)blendFrames;
            animator2 = animator;
            animator->mWeightStep = x;
        }
        animator->mTrackNum = 0;
        animator2->startTracks(request);
        self = (Animator*)animator->mEventPlayer;
        if (!self) goto LF1;
        safeString = ((sead::SafeString*)string);
        frame = animator->mTracks->mFrame;
    L6D:;
        new (((sead::SafeString*)string)) sead::SafeString(animator->mTracks->mResource->mAnimation->mName);
        animator->mEventPlayer->play(*safeString, frame);
    }
LF1:;
    animator->mRequest.mTrackNum = 0;
}

void Animator::setFrame(f32 frame, f32 speed)
{
    s32 i = 0;
    if (mTrackNum <= 0) return;
    do {
        AnimTrack* tracks = mTracks;
        if ((u32)mTrackNum > (u32)i) tracks = &tracks[i];
        f32* p = &tracks->mFrame;
        if (!(speed >= 0.0f) && frame == 0.0f) {
            f32 p2 = p[3];
            p[1] = p2;
            *p = p2;
        } else {
            p[1] = frame;
            *p = frame;
        }
        i++;
        p[2] = speed;
        p[4] = 0.0f;
        tracks->mIsFrameSet = true;
        tracks->mIsNew = true;
    } while (mTrackNum > i);
}

void ObjPotMagic::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void Animator::apply(ActorModel* model, s32 a2)
{
    H3dAnimFrame h3dAnimFrame3;
    H3dAnimFrame h3dAnimFrame2;
    H3dAnimFrame h3dAnimFrame;
    AnimBindingSlot* slots;
    AnimBindingSlot* slots2;
    s32 k;
    AnimTrack* prevTracks;
    s32 v = a2;
    s32 type = mType;
    if (type == 0) {
        f32 prevWeight = mPrevWeight;
        if (prevWeight > 0.0f) {
            a2 = 0x3C23D70A;
            f32 x = prevWeight - mWeightStep;
            mPrevWeight = x;
            if (bits(x) <= a2) mPrevWeight = 0.0f;
        }
    }
    if (mPrevWeight > 0.0f && type == 0) {
        AnimTrack* prevTrackNum = (AnimTrack*)mPrevTrackNum;
        for (s32 i = 0; (s32)prevTrackNum > i; i++) {
            AnimTrack* animTrack = prevTrackNum;
            s32 v2 = i;
            f32 prevWeight2 = mPrevWeight;
            if ((u32)(s32)animTrack > (u32)v2) prevTrackNum = &mPrevTracks[i];
            if ((u32)(s32)animTrack <= (u32)v2) {
                prevTrackNum = mPrevTracks;
                prevTracks = mPrevTracks;
            } else {
                prevTracks = &mPrevTracks[i];
            }
            f32 x2 = prevTrackNum->mWeight * prevWeight2;
            H3dAnimation* animation = prevTracks->mResource->mAnimation;
            s8 slotIndex = prevTracks->mSlotIndex;
            if ((u32)mSlotNum > (u32)slotIndex) {
                a2 = (s32)&mSlots[slotIndex];
                slots = &mSlots[slotIndex];
            } else {
                a2 = (s32)mSlots;
                slots = mSlots;
            }
            AnimKeyCaches* animKeyCaches = &slots->mKeyCaches;
            if (animation->mType == cH3dAnimType_Skeletal) {
                if ((*animation->mElements)->mPrimitive == cH3dAnimPrimitive_Matrix) {
                    H3dSkeletonState* skeletonState = model->mSkeletonState;
                    AnimKeyCache* caches = animKeyCaches->mCaches;
                    h3dAnimFrame2.mFrame = prevTracks->mFrame;
                    h3dAnimFrame2.mCaches = caches;
                    applySkeletalAnim(animation, skeletonState, (AnimBinding*)a2, &h3dAnimFrame2);
                } else {
                    H3dSkeletonState* skeletonState2 = model->mSkeletonState;
                    AnimKeyCache* caches2 = animKeyCaches->mCaches;
                    h3dAnimFrame.mFrame = prevTracks->mFrame;
                    h3dAnimFrame.mCaches = caches2;
                    blendSkeletalAnim(animation, skeletonState2, &model->mBlendWeights, (AnimBinding*)a2, x2, &h3dAnimFrame);
                }
            }
            prevTrackNum = (AnimTrack*)mPrevTrackNum;
        }
        s32 trackNum = mTrackNum;
        f32 x11 = 1.0f - mPrevWeight;
        for (s32 j = 0; trackNum > j; j++) {
            s32 v7 = trackNum;
            s32 v8 = j;
            AnimTrack* tracks = mTracks;
            if ((u32)v7 > (u32)v8) {
                a2 = j * 5;
                tracks = &tracks[j];
            }
            AnimTrack* tracks2 = mTracks;
            f32 weight = tracks->mWeight;
            if ((u32)v7 > (u32)v8) tracks2 = (AnimTrack*)((u8*)tracks2 + a2 * 8);
            H3dAnimation* animation2 = tracks2->mResource->mAnimation;
            s8 slotIndex2 = tracks2->mSlotIndex;
            if ((u32)mSlotNum > (u32)slotIndex2) {
                a2 = (s32)&mSlots[slotIndex2];
                slots2 = &mSlots[slotIndex2];
            } else {
                a2 = (s32)mSlots;
                slots2 = mSlots;
            }
            AnimKeyCaches* animKeyCaches2 = &slots2->mKeyCaches;
            if (animation2->mType == cH3dAnimType_Skeletal) {
                if ((*animation2->mElements)->mPrimitive == cH3dAnimPrimitive_Matrix) {
                    f32 caches3 = flt((s32)animKeyCaches2->mCaches);
                    H3dSkeletonState* h3dSkeletonState = model->mSkeletonState;
                    h3dAnimFrame3.mFrame = tracks2->mFrame;
                    (f32&)h3dAnimFrame3.mCaches = caches3;
                    applySkeletalAnim(animation2, h3dSkeletonState, (AnimBinding*)a2, &h3dAnimFrame3);
                } else {
                    f32 caches4 = flt((s32)animKeyCaches2->mCaches);
                    H3dSkeletonState* skeletonState3 = model->mSkeletonState;
                    h3dAnimFrame.mFrame = tracks2->mFrame;
                    (f32&)h3dAnimFrame.mCaches = caches4;
                    blendSkeletalAnim(animation2, skeletonState3, &model->mBlendWeights, (AnimBinding*)a2, weight * x11, &h3dAnimFrame);
                }
            }
            trackNum = mTrackNum;
        }
        model->mBlendWeights.normalizeTransforms(model->mSkeletonState);
        k = 0;
        s32 v15 = model->mBlendWeights.mValueNum - 1;
        do {
            s32 v16 = k;
            k++;
            field<f32>(model->mBlendWeights.mWeights, v16 * 4) = 0.0f;
        } while ((u32)k <= (u32)v15);
    } else {
        k = mTrackNum;
        s32 m = 0;
        if (k > 0) {
            do {
                AnimTrack* animTrack2 = (u32)mTrackNum <= (u32)m ? mTracks : &mTracks[m];
                f32 prevFrame = animTrack2->mPrevFrame;
                bool isFrameSet = animTrack2->mIsFrameSet;
                s32 v17 = prevFrame != animTrack2->mFrame ? 1 : 0;
                if (!isFrameSet) animTrack2->mIsFrameSet = v17;
                if ((animTrack2->mIsFrameSet | v) != 0) {
                    s8 slotIndex3 = animTrack2->mSlotIndex;
                    s32 slotNum = mSlotNum;
                    AnimData* resource = animTrack2->mResource;
                    AnimBindingSlot* slots3 = mSlots;
                    H3dAnimation* animation3 = resource->mAnimation;
                    if ((u32)slotNum > (u32)slotIndex3) slots3 = &slots3[slotIndex3];
                    AnimBindingSlot* animBindingSlot = slots3;
                    H3dAnimType type2 = animation3->mType;
                    AnimKeyCaches* animKeyCaches3 = &((u32)slotNum > (u32)slotIndex3 ? &mSlots[slotIndex3] : mSlots)->mKeyCaches;
                    if (type2 == cH3dAnimType_Skeletal) {
                        AnimKeyCache* caches5 = animKeyCaches3->mCaches;
                        H3dSkeletonState* skeletonState4 = model->mSkeletonState;
                        h3dAnimFrame.mFrame = animTrack2->mFrame;
                        h3dAnimFrame.mCaches = caches5;
                        applySkeletalAnim(animation3, skeletonState4, &animBindingSlot->mBinding, &h3dAnimFrame);
                    } else if (type2 == cH3dAnimType_Material) {
                        AnimBindingSlot* animBindingSlot2 = (u32)slotNum > (u32)slotIndex3 ? &mSlots[slotIndex3] : mSlots;
                        if (animBindingSlot2->mIsMaterial) {
                            resource->markAnimatedMaterials(model);
                            s8 slotIndex4 = animTrack2->mSlotIndex;
                            ((u32)mSlotNum > (u32)slotIndex4 ? &mSlots[slotIndex4] : mSlots)->mIsMaterial = false;
                        }
                        applyMaterialAnim(animation3, model->mMaterialStates, &animBindingSlot->mBinding, &animTrack2->mResource->mTextures, animTrack2->mFrame, prevFrame, animKeyCaches3);
                    } else if (type2 == cH3dAnimType_Visibility) {
                        applyVisibilityAnim(animation3, (S_00522F44*)&model->mNodeVisibility, &animBindingSlot->mBinding, animTrack2->mFrame);
                    }
                    animTrack2->mIsFrameSet = v17;
                }
                m++;
            } while (mTrackNum > m);
        }
    }
}

void Animator::setRequest(AnimRequest* request)
{
    Animator* self = this;
    Animator* animator = self;
    s32 trackNum = request->mTrackNum;
    if (trackNum != 0) {
        memcpy(animator->mRequest.mTracks, request->mTracks, trackNum * 0x18);
        if ((u32)trackNum <= (u32)animator->mRequest.mTrackNumMax) animator->mRequest.mTrackNum = trackNum;
        animator->mRequest.mBlendFrames = request->mBlendFrames;
        self = (Animator*)request->mKeepsPrevMoving;
        animator->mRequest.mKeepsPrevMoving = (s32)self;
    }
}

void Animator::startTracks(AnimRequest* request)
{
    AnimTrack* animTrack;
    s32 trackNum = request->mTrackNum;
    for (s32 i = 0; trackNum > i; i++) {
        AnimRequestTrack* entry = (u32)trackNum > (u32)i ? &request->mTracks[i] : request->mTracks;
        s32 anim = entry->mAnim;
        if (anim >= 0) {
            AnimData* resource = *((u32)mResourceNum > (u32)anim ? &mResources[anim] : mResources);
            if (resource) {
                s32 trackNum2 = mTrackNum;
                if (trackNum2 >= mTrackNumMax) {
                    animTrack = NULL;
                } else {
                    animTrack = &mTracks[trackNum2];
                    mTrackNum = trackNum2 + 1;
                }
                animTrack->mAnim = entry->mAnim;
                animTrack->mResource = resource;
                f32* frames = &animTrack->mFrame;
                f32 endFrame = entry->mEndFrame;
                if (endFrame < 0.0f) endFrame = resource->mAnimation->mFrameNum;
                frames[3] = endFrame;
                s32 isLoop = entry->mLoops;
                s32 v = isLoop;
                if (v == 0) isLoop = 0;
                if (v >= 0) {
                    if (v == 0) goto L39;
                } else {
                    isLoop = resource->mAnimation->mFlags & 1;
                    if (isLoop == 0) goto L39;
                }
                isLoop = 1;
            L39:;
                field<u8>(frames, 0x14) = isLoop;
                f32 frame = entry->mStartFrame;
                f32 speed = entry->mSpeed;
                if (!(speed >= 0.0f) && frame == 0.0f) {
                    f32 p22 = frames[3];
                    frames[1] = p22;
                    *frames = p22;
                } else {
                    frames[1] = frame;
                    *frames = frame;
                }
                frames[2] = speed;
                frames[4] = 0.0f;
                animTrack->mIsFrameSet = true;
                animTrack->mIsNew = true;
                s32 slot = 0;
                animTrack->mWeight = entry->mWeight;
                if (mSlotNum > 0) {
                    AnimBindingSlot* slots = mSlots;
                    s32 slotNum = mSlotNum;
                    for (;;) {
                        AnimBindingSlot* animBindingSlot = (u32)slotNum > (u32)slot ? &slots[slot] : slots;
                        if (!animBindingSlot->mIsUsed) break;
                        slot++;
                        if (slotNum <= slot) goto L60;
                    }
                    animTrack->mSlotIndex = slot;
                    AnimBindingSlot* slots2 = mSlots;
                    if ((u32)mSlotNum > (u32)slot) slots2 = &slots2[slot];
                    s32* r0_3 = &mSlotNum;
                    slots2->mIsUsed = true;
                    s32 v3 = mSlotNum;
                    s32 v4 = slot;
                    if ((u32)v3 > (u32)v4) r0_3 = (s32*)(r0_3[1] + slot * 0x14);
                    H3dAnimation* animation = resource->mAnimation;
                    if ((u32)v3 <= (u32)v4) r0_3 = (s32*)r0_3[1];
                    H3dAnimType type = animation->mType;
                    if (type != cH3dAnimType_Material) type = cH3dAnimType_Skeletal;
                    field<u8>(r0_3, 0x11) = type;
                    AnimBindingSlot* animBindingSlot2 = (u32)mSlotNum <= (u32)slot ? mSlots : &mSlots[slot];
                    s32 j = 0;
                    if (resource->mBinding.mNum != 0) {
                        do {
                            s32 k = 0;
                            s32 indices = resource->mBinding.mIndices[j];
                            if (mExcludedBoneNum > 0) {
                                u16* excludedBones = mExcludedBones;
                                s32 excludedBoneNum = mExcludedBoneNum;
                                for (;;) {
                                    u16* p3 = (u32)excludedBoneNum > (u32)k ? &excludedBones[k] : excludedBones;
                                    if (*p3 == indices) break;
                                    k++;
                                    if (excludedBoneNum <= k) goto L9A;
                                }
                                indices = 0xFFFF;
                            }
                        L9A:;
                            u16* p4 = &animBindingSlot2->mBinding.mIndices[j];
                            j++;
                            *p4 = indices;
                        } while ((u32)resource->mBinding.mNum > (u32)j);
                    }
                    AnimBindingSlot* slots3 = mSlots;
                    if ((u32)mSlotNum > (u32)slot) slots3 = &slots3[slot];
                    slots3->mKeyCaches.clear();
                }
            }
        }
    L60:;
        trackNum = request->mTrackNum;
    }
}

void ObjPotMagic::enterWait()
{

}

void ObjPotMagic::executeWait()
{
    if (!mHasMixStopped) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2 && sEventMgr2->isFlagOn(0x37E)) {
            mHasMixStopped = true;
            Animator* animator = mAnimator;
            if (animator) {
                AnimTrack* tracks = animator->mTracks;
                if (tracks->mFrame != 0.0f) {
                    tracks->mFrame = 0.0f;
                    tracks->mIsFrameSet = true;
                }
            }
        }
    }
}

ObjPotMagic::ObjPotMagic(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector;
    AnimRequest animRequest;
    s32 b30;
    f32 x;
    s32 v33;
    s32 v34;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mShape = createShape(0);
    mBody = new CollisionBody();
    mHasMixStopped = false;
    mModelResource = mProfile->mModelResources[0];
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(1, false);
    mAnimator->loadResource(0, "mix", mModelResource);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->apply(mModel, 0);
    mBody->mShape = mShape;
    b30 = mId;
    mBody->setOwner(&b30);
    mBody->mRoom = (u16)mRoom;
    vector = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &vector);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    f32 x41 = vector.y + 0.5f;
    shape->mPosition.x = vector.x;
    shape->mPosition.y = x41;
    shape->mPosition.z = vector.z;
    shape->update();
    sCollisionMgr->addStaticBody(mBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjPotMagic::enterWait, &ObjPotMagic::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjPotMagic>::Exit* exit = mStateMachine.mExit;
        if (field<s32>(exit, state * 8) == 0) {
            s32 v23 = field<s32>(exit, state * 8 + 0x4);
            if ((v23 & 1) == 0 || v23 == 0) goto L12E;
        }
        (mStateMachine.mOwner->*exit[state])(0);
    }
L12E:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v26 = field<s32>(this, 0x418);
        vcall<void>(v26, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v26, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjPotMagic>::Enter* enter = mStateMachine.mEnter;
    s32 v31 = field<s32>(enter, state3 * 8);
    if (v31 == 0) {
        s32 v32 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v32 & 1) == 0 || v32 == 0) goto L158;
    }
    v33 = field<s32>(enter, state3 * 8 + 0x4);
    v34 = (s32)((u8*)mStateMachine.mOwner + (v33 >> 1));
    if ((v33 & 1) != 0) v31 = field<s32>(v31, field<s32>(v34, 0x0));
    ((void (*)(s32))v31)(v34);
L158:;
    mFlags |= 2;
}

ObjPotMagic::~ObjPotMagic()
{

}

void nn::math::MatrixToQuaternion(sead::Quatf* out, sead::Matrix34f* matrix)
{
    f32 m = matrix->m[0][0];
    f32 m2 = matrix->m[1][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[2][1];
    f32 m5 = matrix->m[1][2];
    f32 m6 = matrix->m[0][2];
    f32 m7 = matrix->m[2][0];
    f32 m8 = matrix->m[1][0];
    f32 m9 = matrix->m[0][1];
    f32 x = m + m2 + m3;
    if (x > 0.0f) {
        f32 x8 = __builtin_sqrtf(x + 1.0f);
        f32 x9 = 0.5f / x8;
        out->w = x8 * 0.5f;
        out->x = (m4 - m5) * x9;
        out->y = (m6 - m7) * x9;
        out->z = (m8 - m9) * x9;
        return;
    }
    if (!(m2 > m)) {
        if (!(m3 > m)) {
            f32 x2 = __builtin_sqrtf(m - (m2 + m3) + 1.0f);
            f32 x3 = x2 * 0.5f;
            if (x2 != 0.0f) x2 = 0.5f / x2;
            out->x = x3;
            out->y = (m9 + m8) * x2;
            out->z = (m6 + m7) * x2;
            out->w = (m4 - m5) * x2;
            return;
        }
    } else if (!(m3 > m2)) {
        f32 x6 = __builtin_sqrtf(m2 - (m3 + m) + 1.0f);
        f32 x7 = x6 * 0.5f;
        if (x6 != 0.0f) x6 = 0.5f / x6;
        out->y = x7;
        out->w = (m6 - m7) * x6;
        out->z = (m5 + m4) * x6;
        out->x = (m8 + m9) * x6;
        return;
    }
    f32 x4 = __builtin_sqrtf(m3 - (m + m2) + 1.0f);
    f32 x5 = x4 * 0.5f;
    if (x4 != 0.0f) x4 = 0.5f / x4;
    out->z = x5;
    out->w = (m8 - m9) * x4;
    out->x = (m7 + m6) * x4;
    out->y = (m4 + m5) * x4;
}

void nn::math::QuaternionToMatrix(sead::Matrix34f* out, sead::Quatf* quat, bool clearsTranslation)
{
    f32 x = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 x2 = 2.0f / (x * x + y * y + z * z + w * w);
    f32 x3 = y * (y * x2);
    f32 x4 = x * (x * x2);
    f32 x5 = z * (z * x2);
    f32 x6 = y * (z * x2);
    f32 x7 = w * (x * x2);
    f32 x8 = w * (y * x2);
    f32 x9 = x * (y * x2);
    f32 x10 = w * (z * x2);
    f32 x11 = x * (z * x2);
    if (clearsTranslation) {
        out->m[0][3] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][3] = 0.0f;
    }
    out->m[0][0] = 1.0f - (x3 + x5);
    out->m[1][0] = x9 + x10;
    out->m[1][1] = 1.0f - (x4 + x5);
    out->m[1][2] = x6 - x7;
    out->m[2][0] = x11 - x8;
    out->m[2][1] = x6 + x7;
    out->m[2][2] = 1.0f - (x4 + x3);
    out->m[0][1] = x9 - x10;
    out->m[0][2] = x11 + x8;
}

void AnimKeyCaches::clear()
{
    s32 i = 0;
    if (mNum == 0) return;
    do {
        mCaches[i].mStartFrame = 0.0f;
        s32 v = (i << 5) + 4;
        mCaches[i].mEndFrame = 0.0f;
        AnimKeyCache* animKeyCache = &mCaches[i];
        i++;
        animKeyCache->mKey = NULL;
        field<s32>(mCaches, v) = 0;
    } while ((u32)mNum > (u32)i);
}

void applyVisibilityAnim(H3dAnimation* animation, S_00522F44* visibility, AnimBinding* binding, f32 frame)
{
    s32 v4;
    for (s32 i = 0; (u32)animation->mElementNum > (u32)i; i++) {
        if (binding->mIndices[i] != 0xFFFF) {
            H3dAnimElement* elements = animation->mElements[i];
            if ((u32)(s32)elements->mCurves[3] == (u32)1) {
                if ((field<u8>(elements->mCurves[2], 0x0) & 1) == 0) goto L36;
            } else {
                f32 x = ((H3dCurve*)&elements->mFlags)->wrapFrame(frame);
                f32 x4 = x - flt(elements->mFlags);
                if (flt((s32)elements->mCurves[0]) != x4) {
                    if ((field<u8>(elements->mCurves[2], ((u32)toUInt(x4) >> 3)) & lsl(1, toUInt(x4) & 7)) == 0) goto L36;
                } else {
                    s32 v3 = (s32)((u8*)elements->mCurves[3] + -0x1);
                    if ((field<u8>(elements->mCurves[2], ((u32)v3 >> 3)) & lsl(1, v3 & 7)) == 0) goto L36;
                }
            }
            v4 = 1;
            goto L37;
        L36:;
            v4 = 0;
        L37:;
            if (elements->mTarget != (H3dAnimTarget)47) {
                visibility->unk8 = v4;
            } else {
                const char* p = visibility->unk0;
                u16 indices = binding->mIndices[i];
                char p2 = p[(indices >> 3)];
                s32 v5 = lsl(1, indices & 7);
                ((char*)p)[(indices >> 3)] = v4 != 0 ? p2 | v5 : p2 & ~v5;
            }
        }
    }
}

void H3dAnimElement::evaluateBakedBoneTransform(H3dBoneTransform* out, f32 frame)
{
    sead::Quatf quatf;
    u32 flags2;
    H3dCurve* curves;
    f32 m;
    u32 flags = mFlags;
    if ((s32)(flags & 32) != 0) {
        flags2 = out->mFlags;
    } else {
        if ((s32)(flags & 4) == 0) {
            mCurves[0]->evaluateBakedVector3(&out->mScale, frame);
        } else {
            copy<3>(&out->mScale, mCurves[0]);
        }
        flags2 = out->mFlags & ~0x2800000;
        out->mFlags = flags2;
    }
    out->mFlags = flags2 & ~0xC000000;
    u32 flags3 = mFlags;
    if ((s32)(flags3 & 16) == 0) {
        if ((s32)(flags3 & 2) != 0) {
            curves = mCurves[1];
        } else {
            mCurves[1]->evaluateBakedQuat(&quatf, frame);
            curves = (H3dCurve*)&quatf;
        }
        if ((s32)(mFlags & 8) == 0) {
            nn::math::QuaternionToMatrix(&out->mMatrix, (sead::Quatf*)curves, true);
        } else {
            m = out->mMatrix.m[0][3];
            f32 m2 = out->mMatrix.m[1][3];
            f32 m3 = out->mMatrix.m[2][3];
            nn::math::QuaternionToMatrix(&out->mMatrix, (sead::Quatf*)curves, true);
            out->mMatrix.m[0][3] = m;
            out->mMatrix.m[1][3] = m2;
            out->mMatrix.m[2][3] = m3;
        }
    }
    u32 flags4 = mFlags;
    if ((s32)(flags4 & 8) == 0) {
        H3dCurve* curves2 = mCurves[2];
        if ((s32)(flags4 & 1) == 0) {
            curves2->evaluateBakedVector3((sead::Vector3f*)&quatf, frame);
            curves2 = (H3dCurve*)&quatf;
        }
        out->mMatrix.m[0][3] = curves2->mStartFrame;
        out->mMatrix.m[1][3] = curves2->mEndFrame;
        out->mMatrix.m[2][3] = field<f32>(curves2, 0x8);
    }
}

// A bone that blended to no rotation at all gets the identity.
bool H3dBoneTransform::normalize(f32 scaleWeight, f32 rotationWeight, f32 translationWeight)
{
    sead::Quatf quatf;
    f32 m;
    f32 y;
    f32 z;
    f32 x;
    if (scaleWeight != 0.0f) {
        y = mScale.y;
        z = mScale.z;
        x = mScale.x / scaleWeight;
        mFlags &= ~0x2800000;
        mScale.x = x;
        mScale.y = y / scaleWeight;
        mScale.z = z / scaleWeight;
    }
    if (translationWeight != 0.0f) {
        m = mMatrix.m[1][3];
        f32 m2 = mMatrix.m[2][3];
        f32 x2 = mMatrix.m[0][3] / translationWeight;
        mFlags &= ~0xC000000;
        mMatrix.m[0][3] = x2;
        mMatrix.m[1][3] = m / translationWeight;
        mMatrix.m[2][3] = m2 / translationWeight;
    }
    if (rotationWeight != 0.0f) {
        mFlags &= ~0xC000000;
        f32 m3 = mMatrix.m[0][0];
        f32 m4 = mMatrix.m[0][1];
        f32 m5 = mMatrix.m[0][2];
        f32 m6 = mMatrix.m[1][0];
        f32 x3 = m3 * m3 + m4 * m4 + m5 * m5 + m6 * m6;
        if (x3 == 0.0f) {
            mMatrix.m[0][0] = 1.0f;
            mMatrix.m[0][1] = 0.0f;
            mMatrix.m[0][2] = 0.0f;
            mMatrix.m[1][0] = 0.0f;
            mMatrix.m[1][1] = 1.0f;
            mMatrix.m[1][2] = 0.0f;
            mMatrix.m[2][0] = 0.0f;
            mMatrix.m[2][1] = 0.0f;
            mMatrix.m[2][2] = 1.0f;
            return false;
        }
        f32 x4 = 1.0f / __builtin_sqrtf(x3);
        quatf.x = m3 * x4;
        quatf.w = m6 * x4;
        quatf.y = m4 * x4;
        quatf.z = m5 * x4;
        f32 m7 = mMatrix.m[0][3];
        f32 m8 = mMatrix.m[1][3];
        f32 m9 = mMatrix.m[2][3];
        nn::math::QuaternionToMatrix(&mMatrix, &quatf, true);
        mMatrix.m[0][3] = m7;
        mMatrix.m[1][3] = m8;
        mMatrix.m[2][3] = m9;
    }
    return true;
}

bool H3dBlendWeights::normalizeTransforms(H3dSkeletonState* skeleton)
{
    H3dBlendWeight* weights;
    s32 v;
    s32 v3;
    H3dBoneTransform* transforms;
    u32 flags;
    H3dBoneTransform* h3dBoneTransform;
L0_0:;
    s32 i = 0;
    if (skeleton->mTransformNum != 0) goto LB;
    goto L8;
LB:;
    weights = mWeights;
    v = i * 3;
    if (skeleton->mTransforms[i].normalize(field<f32>(weights, v * 4), field<f32>(weights, v * 4 + 0x4), field<f32>(weights, v * 4 + 0x8))) goto L19_1;
    goto L1B;
L19_1:;
    v3 = 1;
    goto L1C;
L1B:;
    v3 = 0;
L1C:;
    transforms = skeleton->mTransforms;
    flags = transforms[i].mFlags;
    h3dBoneTransform = &transforms[i];
    i++;
    h3dBoneTransform->mFlags = flags | 2;
    if ((u32)skeleton->mTransformNum > (u32)i) goto L9;
    goto L24;
L9:;
    if (v3 == 0) goto L1B;
    goto LB;
L24:;
    return v3;
L8:;
    return true;
}

void H3dCurve::evaluateBakedQuat(sead::Quatf* out, f32 frame)
{
    f32 x = wrapFrame(frame);
    f32 x4 = x - mStartFrame;
    f32 x5 = x4 - (f32)(u32)toUInt(x4);
    if (x5 == 0.0f) {
        s32 v7 = field<s32>(this, 0xC) + (toUInt(x4) << 4);
        f32 x13 = field<f32>(v7, 0x0);
        f32 x14 = field<f32>(v7, 0x4);
        f32 x15 = field<f32>(v7, 0x8);
        out->w = field<f32>(v7, 0xC);
        out->x = x13;
        out->y = x14;
        out->z = x15;
        return;
    }
    s32 v3 = field<s32>(this, 0xC);
    if (mEndFrame == x4) {
        s32 v6 = (toUInt(x4) << 4) + v3 + 16;
        f32 x10 = field<f32>(v6, 0xC);
        f32 x11 = field<f32>(v6, 0x4);
        f32 x12 = field<f32>(v6, 0x8);
        out->x = field<f32>(v6, 0x0);
        out->w = x10;
        out->y = x11;
        out->z = x12;
        return;
    }
    s32 v4 = (toUInt(x4) << 4) + v3 + 16;
    s32 v5 = v3 + (toUInt(x4) << 4);
    f32 x6 = field<f32>(v5, 0x0);
    out->x = x6 + x5 * (field<f32>(v4, 0x0) - x6);
    f32 x7 = field<f32>(v5, 0x4);
    out->y = x7 + x5 * (field<f32>(v4, 0x4) - x7);
    f32 x8 = field<f32>(v5, 0x8);
    out->z = x8 + x5 * (field<f32>(v4, 0x8) - x8);
    f32 x9 = field<f32>(v5, 0xC);
    out->w = x9 + x5 * (field<f32>(v4, 0xC) - x9);
}

void H3dCurve::evaluateBakedVector3(sead::Vector3f* out, f32 frame)
{
    f32 x = wrapFrame(frame);
    f32 x4 = x - mStartFrame;
    f32 x5 = x4 - (f32)(u32)toUInt(x4);
    if (x5 == 0.0f) {
        s32 v8 = field<s32>(this, 0xC) + toUInt(x4) * 0xC;
        f32 x11 = field<f32>(v8, 0x0);
        f32 x12 = field<f32>(v8, 0x4);
        out->z = field<f32>(v8, 0x8);
        out->x = x11;
        out->y = x12;
        return;
    }
    s32 v3 = field<s32>(this, 0xC);
    s32 v4 = toUInt(x4) * 3;
    if (mEndFrame == x4) {
        s32 v7 = (v4 << 2) + v3 + 0xC;
        f32 x9 = field<f32>(v7, 0x0);
        f32 x10 = field<f32>(v7, 0x4);
        out->z = field<f32>(v7, 0x8);
        out->x = x9;
        out->y = x10;
        return;
    }
    s32 v5 = v3 + (v4 << 2);
    s32 v6 = (v4 << 2) + v3 + 0xC;
    f32 x6 = field<f32>(v5, 0x0);
    out->x = x6 + x5 * (field<f32>(v6, 0x0) - x6);
    f32 x7 = field<f32>(v5, 0x4);
    out->y = x7 + x5 * (field<f32>(v6, 0x4) - x7);
    f32 x8 = field<f32>(v5, 0x8);
    out->z = x8 + x5 * (field<f32>(v6, 0x8) - x8);
}

void applySkeletalAnim(H3dAnimation* animation, H3dSkeletonState* skeleton, AnimBinding* binding, H3dAnimFrame* frame)
{
    H3dAnimFrame h3dAnimFrame;
    f32 frame2 = frame->mFrame;
    H3dAnimPrimitive primitive = (*animation->mElements)->mPrimitive;
    if (primitive == (H3dAnimPrimitive)4) {
        f32 caches = flt((s32)frame->mCaches);
        for (s32 i = 0; (u32)animation->mElementNum > (u32)i; i++) {
            u16 indices = binding->mIndices[i];
            if (indices != 0xFFFF) {
                H3dAnimElement* elements = animation->mElements[i];
                H3dBoneTransform* h3dBoneTransform = &skeleton->mTransforms[indices];
                h3dAnimFrame.mFrame = frame2;
                (f32&)h3dAnimFrame.mCaches = caches;
                elements->evaluateBoneTransformCached(h3dBoneTransform, &h3dAnimFrame);
                H3dBoneTransform* transforms = skeleton->mTransforms;
                transforms[indices].mFlags |= 2;
            }
        }
    } else {
        s32 elementNum = animation->mElementNum;
        s32 j = 0;
        if (primitive == (H3dAnimPrimitive)7) {
            if (elementNum != 0) {
                do {
                    u16 indices2 = binding->mIndices[j];
                    if (indices2 != 0xFFFF) {
                        animation->mElements[j]->evaluateBakedBoneTransform(&skeleton->mTransforms[indices2], frame2);
                        H3dBoneTransform* transforms2 = skeleton->mTransforms;
                        transforms2[indices2].mFlags |= 2;
                    }
                    j++;
                } while ((u32)animation->mElementNum > (u32)j);
            }
        } else if (elementNum != 0) {
            do {
                u16 indices3 = binding->mIndices[j];
                if (indices3 != 0xFFFF) {
                    sead::Matrix34f* matrix34f = &skeleton->mMatrices[indices3];
                    u32* p = &animation->mElements[j]->mFlags;
                    f32 x9 = ((H3dCurve*)p)->wrapFrame(frame2);
                    u32 p2 = p[3];
                    s32 v7 = toUInt(x9);
                    if (flt(p[1]) == x9) v7++;
                    nn::math::MTX34Copy(matrix34f, (sead::Matrix34f*)(p2 + v7 * 0x30));
                }
                j++;
            } while ((u32)animation->mElementNum > (u32)j);
        }
    }
}

void blendSkeletalAnim(H3dAnimation* animation, H3dSkeletonState* skeleton, H3dBlendWeights* weights, AnimBinding* binding, f32 weight, H3dAnimFrame* frame)
{
    H3dAnimFrame h3dAnimFrame;
    f32 x;
    f32 frame2 = frame->mFrame;
    if ((*animation->mElements)->mPrimitive == (H3dAnimPrimitive)4) {
        f32 caches = flt((s32)frame->mCaches);
        for (s32 i = 0; (u32)animation->mElementNum > (u32)i; i++) {
            u16 indices = binding->mIndices[i];
            if (indices != 0xFFFF) {
                H3dAnimElement* elements = animation->mElements[i];
                H3dBoneTransform* h3dBoneTransform = &skeleton->mTransforms[indices];
                if ((s32)(elements->mFlags & 0x70000) == 0 && weights->mWeights[indices].mScale == 0.0f) {
                    h3dBoneTransform->mScale.x = 0.0f;
                    h3dBoneTransform->mScale.y = 0.0f;
                    h3dBoneTransform->mScale.z = 0.0f;
                }
                if ((s32)(elements->mFlags & 0x380000) == 0 && weights->mWeights[indices].mRotation == 0.0f) {
                    h3dBoneTransform->mMatrix.m[0][0] = 0.0f;
                    h3dBoneTransform->mMatrix.m[0][1] = 0.0f;
                    h3dBoneTransform->mMatrix.m[0][2] = 0.0f;
                    h3dBoneTransform->mMatrix.m[1][0] = 0.0f;
                }
                if ((s32)(elements->mFlags & 0x1C00000) == 0 && weights->mWeights[indices].mTranslation == 0.0f) {
                    h3dBoneTransform->mMatrix.m[0][3] = 0.0f;
                    h3dBoneTransform->mMatrix.m[1][3] = 0.0f;
                    h3dBoneTransform->mMatrix.m[2][3] = 0.0f;
                }
                h3dAnimFrame.mFrame = frame2;
                (f32&)h3dAnimFrame.mCaches = caches;
                elements->blendBoneTransform(h3dBoneTransform, &h3dAnimFrame, weight);
                if ((s32)(elements->mFlags & 0x70000) == 0) {
                    H3dBlendWeight* h3dBlendWeight = &weights->mWeights[indices];
                    h3dBlendWeight->mScale += weight;
                }
                if ((s32)(elements->mFlags & 0x380000) == 0) {
                    f32* p = &weights->mWeights[indices].mRotation;
                    *p += weight;
                }
                if ((s32)(elements->mFlags & 0x1C00000) == 0) {
                    f32* p2 = &weights->mWeights[indices].mTranslation;
                    *p2 += weight;
                }
            }
        }
    } else {
        for (s32 j = 0; (u32)animation->mElementNum > (u32)j; j++) {
            u16 indices2 = binding->mIndices[j];
            if (indices2 != 0xFFFF) {
                H3dAnimElement* elements2 = animation->mElements[j];
                H3dBoneTransform* h3dBoneTransform2 = &skeleton->mTransforms[indices2];
                if ((s32)(elements2->mFlags & 32) == 0) {
                    if (weights->mWeights[indices2].mScale != 0.0f) {
                        if ((s32)(elements2->mFlags & 16) != 0) {
                            if ((s32)(elements2->mFlags & 8) != 0) goto LAE;
                            goto LA3;
                        }
                    } else {
                        h3dBoneTransform2->mScale.x = 0.0f;
                        h3dBoneTransform2->mScale.y = 0.0f;
                        h3dBoneTransform2->mScale.z = 0.0f;
                        if ((s32)(elements2->mFlags & 16) != 0) {
                            if ((s32)(elements2->mFlags & 8) != 0) goto LAE;
                            goto LA3;
                        }
                    }
                } else if ((s32)(elements2->mFlags & 16) != 0) {
                    if ((s32)(elements2->mFlags & 8) != 0) goto LAE;
                    goto LA3;
                }
                if (weights->mWeights[indices2].mRotation != 0.0f) {
                    if ((s32)(elements2->mFlags & 8) != 0) goto LAE;
                } else {
                    h3dBoneTransform2->mMatrix.m[0][0] = 0.0f;
                    h3dBoneTransform2->mMatrix.m[0][1] = 0.0f;
                    h3dBoneTransform2->mMatrix.m[0][2] = 0.0f;
                    h3dBoneTransform2->mMatrix.m[1][0] = 0.0f;
                    if ((s32)(elements2->mFlags & 8) != 0) goto LAE;
                }
            LA3:;
                if (weights->mWeights[indices2].mTranslation == 0.0f) {
                    h3dBoneTransform2->mMatrix.m[0][3] = 0.0f;
                    h3dBoneTransform2->mMatrix.m[1][3] = 0.0f;
                    h3dBoneTransform2->mMatrix.m[2][3] = 0.0f;
                }
            LAE:;
                elements2->blendBakedBoneTransform(h3dBoneTransform2, frame2, weight);
                if ((s32)(elements2->mFlags & 32) == 0) {
                    H3dBlendWeight* h3dBlendWeight2 = &weights->mWeights[indices2];
                    h3dBlendWeight2->mScale += weight;
                }
                if ((s32)(elements2->mFlags & 16) == 0) {
                    f32* p3 = &weights->mWeights[indices2].mRotation;
                    *p3 += weight;
                }
                if ((s32)(elements2->mFlags & 8) == 0) {
                    f32* p4 = &weights->mWeights[indices2].mTranslation;
                    *p4 += weight;
                }
            }
        }
    }
}

void H3dAnimElement::evaluateBoneTransformCached(H3dBoneTransform* out, H3dAnimFrame* frame)
{
    f32 curves;
    s32 v;
    f32 x;
    f32 curves2;
    f32 curves3;
    u32 flags2;
    f32 curves4;
    f32 curves5;
    f32 curves6;
    f32 curves7;
    f32 curves8;
    f32 curves9;
    F2 q1;
    F2 q2;
    F2 q3;
    F2 q4;
    F2 q5;
    F2 q6;
    F2 q7;
    F2 q8;
    F2 q9;
    u32 flags = mFlags;
    if ((s32)(flags & 0x70000) != 0) {
        flags2 = out->mFlags;
    } else {
        if ((s32)(flags & 64) != 0) {
            curves = flt((s32)mCurves[0]);
        } else {
            q1 = mCurves[0]->evaluateCached(frame->mCaches, frame->mFrame);
            curves = q1.v[0];
        }
        out->mScale.x = curves;
        if ((s32)(mFlags & 128) != 0) {
            curves2 = flt((s32)mCurves[1]);
        } else {
            q2 = mCurves[1]->evaluateCached(frame->mCaches, frame->mFrame);
            curves2 = q2.v[0];
        }
        out->mScale.y = curves2;
        if ((s32)(mFlags & 0x100) != 0) {
            curves3 = flt((s32)mCurves[2]);
        } else {
            q3 = mCurves[2]->evaluateCached(frame->mCaches, frame->mFrame);
            curves3 = q3.v[0];
        }
        u32 flags3 = out->mFlags;
        out->mScale.z = curves3;
        flags2 = flags3 & ~0x2800000;
        out->mFlags = flags2;
    }
    out->mFlags = flags2 & ~0xC000000;
    u32 flags4 = mFlags;
    if ((s32)(flags4 & 0x380000) == 0) {
        if ((s32)(flags4 & 0x200) != 0) {
            curves4 = flt((s32)mCurves[3]);
        } else {
            q4 = mCurves[3]->evaluateCached(frame->mCaches, frame->mFrame);
            curves4 = q4.v[0];
        }
        f32 x13 = curves4;
        if ((s32)(mFlags & 0x400) != 0) {
            curves5 = flt((s32)mCurves[4]);
        } else {
            q5 = mCurves[4]->evaluateCached(frame->mCaches, frame->mFrame);
            curves5 = q5.v[0];
        }
        f32 x17 = curves5;
        if ((s32)(mFlags & 0x800) != 0) {
            curves6 = flt((s32)mCurves[5]);
        } else {
            q6 = mCurves[5]->evaluateCached(frame->mCaches, frame->mFrame);
            curves6 = q6.v[0];
        }
        nn::math::RotationXYZToMatrix(&out->mMatrix, false, x13 * 40.743664f, x17 * 40.743664f, curves6 * 40.743664f);
    }
    u32 flags5 = mFlags;
    if ((s32)(flags5 & 0x1C00000) == 0) {
        if ((s32)(flags5 & 0x2000) != 0) {
            curves7 = flt((s32)mCurves[6]);
        } else {
            q7 = mCurves[6]->evaluateCached(frame->mCaches, frame->mFrame);
            curves7 = q7.v[0];
        }
        out->mMatrix.m[0][3] = curves7;
        if ((s32)(mFlags & 0x4000) != 0) {
            curves8 = flt((s32)mCurves[7]);
        } else {
            q8 = mCurves[7]->evaluateCached(frame->mCaches, frame->mFrame);
            curves8 = q8.v[0];
        }
        out->mMatrix.m[1][3] = curves8;
        if ((s32)(mFlags & 0x8000) != 0) {
            curves9 = flt((s32)mCurves[8]);
        } else {
            q9 = mCurves[8]->evaluateCached(frame->mCaches, frame->mFrame);
            curves9 = q9.v[0];
        }
        out->mMatrix.m[2][3] = curves9;
    }
}

void H3dAnimElement::blendBoneTransform(H3dBoneTransform* out, H3dAnimFrame* frame, f32 weight)
{
    sead::Matrix34f matrix;
    sead::Quatf quatf;
    f32 curves;
    f32 curves7;
    f32 curves8;
    s32 v;
    f32 x;
    f32 curves9;
    f32 curves2;
    f32 curves3;
    f32 curves4;
    f32 curves5;
    f32 curves6;
    f32 m;
    F2 q1;
    F2 q2;
    F2 q3;
    F2 q4;
    F2 q5;
    F2 q6;
    F2 q7;
    F2 q8;
    F2 q9;
    u32 flags = mFlags;
    if ((s32)(flags & 0x70000) == 0) {
        if ((s32)(flags & 64) != 0) {
            curves = flt((s32)mCurves[0]);
        } else {
            q1 = mCurves[0]->evaluateCached(frame->mCaches, frame->mFrame);
            curves = q1.v[0];
        }
        f32 x4 = curves;
        if ((s32)(mFlags & 128) != 0) {
            curves2 = flt((s32)mCurves[1]);
        } else {
            q2 = mCurves[1]->evaluateCached(frame->mCaches, frame->mFrame);
            curves2 = q2.v[0];
        }
        f32 x8 = curves2;
        if ((s32)(mFlags & 0x100) != 0) {
            curves3 = flt((s32)mCurves[2]);
        } else {
            q3 = mCurves[2]->evaluateCached(frame->mCaches, frame->mFrame);
            curves3 = q3.v[0];
        }
        f32 x12 = out->mScale.y + x8 * weight;
        f32 x13 = out->mScale.z + curves3 * weight;
        out->mScale.x = out->mScale.x + x4 * weight;
        out->mScale.y = x12;
        out->mScale.z = x13;
    }
    u32 flags2 = mFlags;
    if ((s32)(flags2 & 0x380000) == 0) {
        if ((s32)(flags2 & 0x200) != 0) {
            curves4 = flt((s32)mCurves[3]);
        } else {
            q4 = mCurves[3]->evaluateCached(frame->mCaches, frame->mFrame);
            curves4 = q4.v[0];
        }
        f32 x17 = curves4;
        if ((s32)(mFlags & 0x400) != 0) {
            curves5 = flt((s32)mCurves[4]);
        } else {
            q5 = mCurves[4]->evaluateCached(frame->mCaches, frame->mFrame);
            curves5 = q5.v[0];
        }
        f32 x21 = curves5;
        if ((s32)(mFlags & 0x800) != 0) {
            curves6 = flt((s32)mCurves[5]);
        } else {
            q6 = mCurves[5]->evaluateCached(frame->mCaches, frame->mFrame);
            curves6 = q6.v[0];
        }
        nn::math::RotationXYZToMatrix(&matrix, false, x17 * 40.743664f, x21 * 40.743664f, curves6 * 40.743664f);
        nn::math::MatrixToQuaternion(&quatf, &matrix);
        m = out->mMatrix.m[0][0];
        f32 x33 = quatf.x;
        f32 m2 = out->mMatrix.m[0][1];
        f32 m3 = out->mMatrix.m[0][2];
        f32 x34 = weight;
        f32 m4 = out->mMatrix.m[1][0];
        if (m * x33 + m2 * quatf.y + m3 * quatf.z + m4 * quatf.w < 0.0f) x34 = -x34;
        out->mMatrix.m[0][0] = m + x33 * x34;
        out->mMatrix.m[0][1] = m2 + quatf.y * x34;
        out->mMatrix.m[0][2] = m3 + quatf.z * x34;
        out->mMatrix.m[1][0] = m4 + quatf.w * x34;
    }
    u32 flags3 = mFlags;
    if ((s32)(flags3 & 0x1C00000) == 0) {
        if ((s32)(flags3 & 0x2000) != 0) {
            curves7 = flt((s32)mCurves[6]);
        } else {
            q7 = mCurves[6]->evaluateCached(frame->mCaches, frame->mFrame);
            curves7 = q7.v[0];
        }
        f32 x38 = curves7;
        if ((s32)(mFlags & 0x4000) != 0) {
            curves8 = flt((s32)mCurves[7]);
        } else {
            q8 = mCurves[7]->evaluateCached(frame->mCaches, frame->mFrame);
            curves8 = q8.v[0];
        }
        f32 x42 = curves8;
        if ((s32)(mFlags & 0x8000) != 0) {
            curves9 = flt((s32)mCurves[8]);
        } else {
            q9 = mCurves[8]->evaluateCached(frame->mCaches, frame->mFrame);
            curves9 = q9.v[0];
        }
        f32 x46 = out->mMatrix.m[1][3] + x42 * weight;
        f32 x47 = out->mMatrix.m[2][3] + curves9 * weight;
        out->mMatrix.m[0][3] = out->mMatrix.m[0][3] + x38 * weight;
        out->mMatrix.m[1][3] = x46;
        out->mMatrix.m[2][3] = x47;
    }
}

s32 H3dAnimElement::evaluateFloat(f32* out, f32 frame)
{
    f32 curves;
    u32 flags = mFlags;
    if ((s32)(flags & 0x100) == 0) {
        if ((s32)(flags & 1) == 0) {
            curves = mCurves[0]->evaluate(frame);
        } else {
            curves = flt((s32)mCurves[0]);
        }
        *out = curves;
    }
    return ~(mFlags & 0xF00) << 8;
}

s32 H3dAnimElement::evaluateVector3(sead::Vector3f* out, f32 frame)
{
    f32 x;
    for (s32 i = 0; i < 3; i++) {
        u32 flags = mFlags;
        if ((s32)(flags & lsl(0x100, i)) == 0) {
            s32 v = (s32)((u8*)this + i * 4);
            if ((s32)(flags & lsl(1, i)) != 0) {
                x = field<f32>(v, 0xC);
            } else {
                x = ((H3dCurve*)field<s32>(v, 0xC))->evaluate(frame);
            }
            field<f32>(out, i * 4) = x;
        }
    }
    return ~(mFlags & 0xF00) << 8;
}

void H3dAnimElement::blendBakedBoneTransform(H3dBoneTransform* out, f32 frame, f32 weight)
{
    sead::Quatf quatf;
    f32 x;
    f32 m;
    u32 flags3;
    u32 flags = mFlags;
    if ((s32)(flags & 32) == 0) {
        H3dCurve* curves = mCurves[0];
        if ((s32)(flags & 4) == 0) {
            curves->evaluateBakedVector3((sead::Vector3f*)&quatf, frame);
            curves = (H3dCurve*)&quatf;
        }
        out->mScale.x = out->mScale.x + curves->mStartFrame * weight;
        out->mScale.y = out->mScale.y + curves->mEndFrame * weight;
        out->mScale.z = out->mScale.z + field<f32>(curves, 0x8) * weight;
    }
    u32 flags2 = mFlags;
    if ((s32)(flags2 & 16) != 0) {
        flags3 = mFlags;
        if ((s32)(flags3 & 8) != 0) return;
    } else {
        H3dCurve* curves2 = mCurves[1];
        if ((s32)(flags2 & 2) == 0) {
            curves2->evaluateBakedQuat(&quatf, frame);
            curves2 = (H3dCurve*)&quatf;
        }
        m = out->mMatrix.m[0][0];
        f32 startFrame = curves2->mStartFrame;
        f32 m2 = out->mMatrix.m[0][1];
        f32 m3 = out->mMatrix.m[0][2];
        f32 x7 = weight;
        f32 m4 = out->mMatrix.m[1][0];
        if (m * startFrame + m2 * curves2->mEndFrame + m3 * field<f32>(curves2, 0x8) + m4 * field<f32>(curves2, 0xC) < 0.0f) x7 = -x7;
        out->mMatrix.m[0][0] = m + startFrame * x7;
        out->mMatrix.m[0][1] = m2 + curves2->mEndFrame * x7;
        out->mMatrix.m[0][2] = m3 + field<f32>(curves2, 0x8) * x7;
        out->mMatrix.m[1][0] = m4 + field<f32>(curves2, 0xC) * x7;
        flags3 = mFlags;
        if ((s32)(flags3 & 8) != 0) return;
    }
    H3dCurve* curves3 = mCurves[2];
    if ((s32)(flags3 & 1) == 0) {
        curves3->evaluateBakedVector3((sead::Vector3f*)&quatf, frame);
        curves3 = (H3dCurve*)&quatf;
    }
    out->mMatrix.m[0][3] = out->mMatrix.m[0][3] + curves3->mStartFrame * weight;
    out->mMatrix.m[1][3] = out->mMatrix.m[1][3] + curves3->mEndFrame * weight;
    out->mMatrix.m[2][3] = out->mMatrix.m[2][3] + field<f32>(curves3, 0x8) * weight;
}
