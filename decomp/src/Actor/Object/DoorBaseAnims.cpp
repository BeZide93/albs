#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Types.hpp"

void DoorBase::playSubAnim(s32 index)
{
    AnimRequest request(index, 0xA, false);
    mSubAnimator->play(&request);
}
