#include "Cutscene/DemoActorShadow.hpp"

#include "Actor/Object/ObjEyeBall.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Gfx/ShadowVolume.hpp"

void DemoActor::setShadowVisible(bool isVisible)
{
    mShadowVolume->setVisible(isVisible);
}
