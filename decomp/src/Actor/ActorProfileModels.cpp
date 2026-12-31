#include "Actor/ActorProfile.hpp"
#include "Types.hpp"

void ActorProfile::clearModels()
{
    s32 index = 0;
    s32 count = 0;
    do {
        mModelResources[index] = NULL;
        count += 2;
        mModelResources[index + 1] = NULL;
        index += 2;
    } while (count < 32);
}
