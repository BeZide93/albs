#include "Effect/ResourceBufferRemove.hpp"

#include "Sound/ResourceBuffer.hpp"
#include "Types.hpp"

// Removes all if the index is negative.
void xlink::ResourceBuffer::remove(s32 index)
{
    if (index >= 0) {
        void** resources = mResources;
        if (resources[index]) resources[index] = NULL;
        return;
    }
    s32 i = 0;
    if (mResourceNum > 0) {
        do {
            void** resources2 = mResources;
            void* resources22 = resources2[i];
            void** p = &resources2[i];
            i++;
            if (resources22) *p = NULL;
        } while (mResourceNum > i);
    }
}
