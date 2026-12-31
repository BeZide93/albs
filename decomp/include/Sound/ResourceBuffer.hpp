#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace xlink { class ResUserHeaderELink; }
namespace xlink { class ResUserHeaderSLink; }
namespace xlink { class ResourceBuffer; }
namespace xlink { class SystemELink; }
namespace xlink { class SystemSLink; }

// The files that a system of the library takes its data from. A free place is null.
// 0x10 bytes, as far as is known
class xlink::ResourceBuffer
{
public:
    s32 add(void* resource); // 004A2658
    s32 addForSound(void* resource); // 004A6CD4
    void remove(s32 index); // 004A26B0
    xlink::ResUserHeaderSLink* searchSoundUser(const char* name); // 00581850
    xlink::ResUserHeaderELink* searchUser(const char* name); // 005810A4
    xlink::ResourceBuffer* initialize(xlink::SystemELink* system, sead::Heap* heap, s32 resourceNum); // 004A2704
    xlink::ResourceBuffer* initializeForSound(xlink::SystemSLink* system, sead::Heap* heap, s32 resourceNum); // 004A6D24

    u8 unk0[0x4];
    s32 mResourceNum; // 4
    void** mResources; // 8
    xlink::SystemELink* mSystem; // C
};
