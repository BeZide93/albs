#include "Actor/ActorModel.hpp"
#include "Actor/Object/MojWindowSunlight.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MojWindowSunlight::executeBroken()
{

}

void MojWindowSunlight::executeBreaking()
{
    s32 color[2];
    f32 alpha;
    if (mFadeTimer.mTime >= mFadeTimer.mDuration) mStateMachine.change(cState_Broken);
    u32 duration = mFadeTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mFadeTimer.mTime;
        if ((s32)time != 0) {
            alpha = duration <= time ? 1.0f : (f32)(u32)time * mFadeTimer.mRate;
            goto L1B;
        }
    }
    alpha = 0.0f;
L1B:;
    s32 i = 0;
    for (;;) {
        ActorModel* model = mModel;
        if (model->mMaterialStates->mNum <= i) break;
        u32* constantColor = model->getConstantColor(i, 1);
        field<s32>(color, 0x0) = *constantColor;
        field<u8>(color, 0x3) = toInt(alpha * 255.0f);
        mModel->setConstantColor(i, 1, (u32*)color);
        i++;
    }
    u32 time2 = mFadeTimer.mTime;
    if (time2 < mFadeTimer.mDuration) mFadeTimer.mTime = (s32)time2 + 1;
}
