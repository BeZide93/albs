#include "Actor/Item/ObjFairy.hpp"
#include "Math/Vector.hpp"

void ObjFairy::executeCarry()
{
    chase(&mHeightOffset, -0.8f, 0.1f);
}
