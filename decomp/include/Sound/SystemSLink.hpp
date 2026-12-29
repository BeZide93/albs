#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00110EE8_24;
namespace sead { class Heap; }
namespace xlink { class CreateArgSLink; }
namespace xlink { class EventSLink; }
namespace xlink { class ResourceBuffer; }
namespace xlink { class SystemSLink; }
namespace xlink { class UserInstanceSLink; }

// Nintendo's sound link: plays the sounds that a data file gives for a name.
// 0x28 bytes
class xlink::SystemSLink
{
public:
    virtual void vf00();
    SystemSLink(sead::Heap* heap); // 004A7548
    xlink::EventSLink* allocEvent(); // 00110FA0
    void addResource(void* resource); // 004A6CCC
    xlink::UserInstanceSLink* createUser(xlink::CreateArgSLink* arg, sead::Heap* heap); // 004A72F4
    void destroyUser(xlink::UserInstanceSLink* user); // 004A74D8
    s32 findSoundId(const char* name); // 00581924

    sead::ListImpl mUserResources; // 4
    s32 mUserResourcesOffset; // 10
    xlink::EventSLink* mEvents; // 14
    s32 mEventNum; // 18
    s32 mNextEvent; // 1C
    xlink::ResourceBuffer* mResourceBuffer; // 20
    S_00110EE8_24* mCallback; // 24
};
