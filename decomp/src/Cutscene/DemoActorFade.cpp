#include "Cutscene/DemoActorFade.hpp"

#include "Actor/ActorModel.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void DemoActor::updateFade()
{
    if (mIsFading) {
        f32 rate = 0.0f;
        s32 frame = mFadeFrame + 1;
        mFadeFrame = frame;
        f32 frameNum = (f32)mFadeFrameNum;
        if (frameNum != rate) rate = 1.0f * ((f32)frame - rate) / frameNum + rate;
        f32 fadeStart = mFadeStart;
        mFade = fadeStart + (mFadeEnd - fadeStart) * rate;
        ActorModel* model = mModel;
        model->setDrawAlpha(0, 0.0f);
        mIsFading = mFadeFrame != mFadeFrameNum ? 1 : 0;
    }
}

void DemoActor::createShadowVolume(s32 shape, sead::Vector3f* size)
{
    f32 x;
    void* shadowVolume_ = operator new(0xA8);
    if (shadowVolume_) new (shadowVolume_) ShadowVolume((u8)shape);
    mShadowVolume = (ShadowVolume*)shadowVolume_;
    if (shadowVolume_) {
        field<s32>(shadowVolume_, 0x94) = bits(size->x);
        field<s32>(shadowVolume_, 0x98) = bits(size->y);
        field<s32>(shadowVolume_, 0x9C) = bits(size->z);
        field<u8>(shadowVolume_, 0xA0) = 1;
    }
}
