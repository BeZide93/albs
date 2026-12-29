#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class EffectCallback;
class EffectNameTable;
namespace nw { namespace eft { class System; } }
namespace sead { class Heap; }
namespace xlink { class CreateArgELink; }
namespace xlink { class ErrorMgr; }
namespace xlink { class EventELink; }
namespace xlink { class ResourceBuffer; }
namespace xlink { class SystemELink; }
namespace xlink { class UserInstanceELink; }
namespace xlink { class UserResourceNodeELink; }

// Nintendo's effect link: plays the effects that a data file gives for a name.
// 0x40 bytes
class xlink::SystemELink
{
public:
    virtual void vf00();
    SystemELink(nw::eft::System* effectSystem, sead::Heap* heap, s32 a3, s32 eventNum); // 004A3B28
    xlink::EventELink* allocEvent(); // 001112A8
    void addError(u8 type, xlink::UserResourceNodeELink* user, const char* format, ...); // 0011130C
    void addResource(void* resource); // 004A2650
    void removeResource(s32 index); // 004A26A8
    xlink::UserInstanceELink* createUser(xlink::CreateArgELink* arg, sead::Heap* heap); // 004A3968
    void clearError(xlink::UserResourceNodeELink* user); // 004A3954

    sead::ListImpl mUserResources; // 4
    s32 mUserResourcesOffset; // 10
    xlink::EventELink* mEvents; // 14
    s32 mEventNum; // 18
    s32 mNextEvent; // 1C
    nw::eft::System* mEffectSystem; // 20
    xlink::ErrorMgr* mErrorMgr; // 24
    EffectNameTable* mGroupNames; // 28
    xlink::ResourceBuffer* mResourceBuffer; // 2C
    s32 unk30; // 30
    u8 unk34[0x4];
    EffectCallback* mCallback; // 38
    u8 unk3C; // 3C
    u8 unk3D[0x3];
};
