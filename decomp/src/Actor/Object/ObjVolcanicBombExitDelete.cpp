#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Types.hpp"

void ObjVolcanicBomb::exitDelete(s32 next)
{
    reportLanded();
}
