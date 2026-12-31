#include "Actor/Object/MassTileIceUnit.hpp"

#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MassTileIceState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_0069E864;
extern s32 data_0069E868;
extern f32 data_0069E86C;
extern f32 data_0069E870;

MassTileIceUnit::MassTileIceUnit()
{
    mTouchDelegate.mOwner = NULL;
    s32 touchAdjust = data_0069E868;
    mTouchDelegate.mFunction[0] = data_0069E864;
    mTouchDelegate.mFunction[1] = touchAdjust;
    mContactDelegate.mOwner = NULL;
    f32 contactAdjust = data_0069E870;
    (f32&)mContactDelegate.mFunction[0] = data_0069E86C;
    (f32&)mContactDelegate.mFunction[1] = contactAdjust;
    mModel = NULL;
    mBody = NULL;
    mAnimator = NULL;
    mShape = NULL;
    mHeight = 0.0f;
    mState = cMassTileIceState_Whole;
    mTimer = 0x3C;
    mIndex = 0;
    mIsSteppedOn = false;
    mIsMelted = false;
    mIsBroken = false;
    mIsFrozen = false;
    mHidesBelowPlayer = false;
}

void MassTileIceTouchDelegate::invoke(s32* actorId, bool isTouching)
{
    MassTileIceUnit* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)actorId, isTouching);
    }
}
