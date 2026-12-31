#include "Actor/ActorModel.hpp"
#include "Types.hpp"

void ActorModel::setScale(f32 scale)
{
    mFlags |= 0x40000000;
    mScale.x = scale;
    mScale.y = scale;
    mScale.z = scale;
}
