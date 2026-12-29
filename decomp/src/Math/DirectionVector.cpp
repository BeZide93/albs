#include "Math/DirectionVector.hpp"

#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

void getDirectionVector4(s32 direction, sead::Vector3f* out)
{
    sead::Vector3f* vector = &sDirectionVectors4[direction];
    out->x = vector->x;
    out->y = vector->y;
    out->z = vector->z;
}

void getDirectionVector(s32 direction, sead::Vector3f* out)
{
    sead::Vector3f* vector = &sDirectionVectors[direction];
    out->x = vector->x;
    out->y = vector->y;
    out->z = vector->z;
}

s32 getActorExtraNameIndex(const sead::SafeString& name)
{
    s32 extraName[2];
    s32 isFound;
    s32 i = 0;
    s32 notFound = i;
    for (;;) {
        getActorExtraName(((sead::SafeString*)extraName), i);
        if (((sead::SafeString*)extraName)->isEqual(name)) {
            isFound = 1;
        } else {
            isFound = notFound;
        }
        if (isFound != 0) break;
        i++;
        if (i >= 0x55) return -1;
    }
    return i;
}
