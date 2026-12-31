#include "Camera/AreaFixedAngleCamera.hpp"

#include "Actor/Actor.hpp"

bool AreaFixedAngleCamera::isInRange()
{
    return Actor::isInRange();
}

void AreaFixedAngleCamera::calc()
{
    if (unk40C == 0) unk40C = 1;
}

AreaFixedAngleCamera::~AreaFixedAngleCamera()
{

}
