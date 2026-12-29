#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Types.hpp"

void ObjBowOfLight::executeAppear()
{
    u16 appearTimer = mAppearTimer;
    if (appearTimer <= 0x3C) {
        mModel->mAlpha = ((f32)(u32)appearTimer - 0.0f) / 60.0f;
        mAppearTimer++;
    }
}
