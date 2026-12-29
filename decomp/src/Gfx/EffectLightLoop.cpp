#include "Gfx/EffectLightLoop.hpp"

#include "Actor/Object/ObjFirePillar.hpp"

void EffectLight::executeLoop()
{
    bool isSetByEffect = mIsSetByEffect;
    mIsOff = true;
    if (isSetByEffect) return;
    mStateMachine.change(3);
}
