#include "Actor/ActorShapeTableGet.hpp"

#include "Actor/Object/MassPot.hpp"
#include "System/StaticArrays5.hpp"
#include "Types.hpp"

ActorShapeParam* ActorShapeTable::getShape(s32 index)
{
    return (u32)index < 4 ? &mShapes[index] : &sDefaultShapeParam;
}
