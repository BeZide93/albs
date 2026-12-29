#include "Sound/ResourceBuffer.hpp"
#include "Types.hpp"

// The same as add; the sound library has its own copy.
s32 xlink::ResourceBuffer::addForSound(void* resource)
{
    void** p;
    s32 resourceNum = mResourceNum;
    s32 i = 0;
    if (resourceNum > 0) {
        void** resources = mResources;
        for (;;) {
            p = &resources[i];
            if (!*p) break;
            i++;
            if (resourceNum <= i) return -1;
        }
        *p = resource;
        return i;
    }
    return -1;
}
