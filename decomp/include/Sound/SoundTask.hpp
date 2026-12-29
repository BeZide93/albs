#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/TaskState.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class Task; } } }

// A piece of loading that the task thread does while the game goes on.
// 0x1c bytes, as far as is known
class nw::snd::internal::Task
{
public:
    Task(); // 00413788
    virtual ~Task(); // 004137D4 v00
    virtual void execute() = 0; // v08

    nw::ut::internal::LinkListNode mLink; // 4
    nn::os::LightEvent mFinishedEvent; // C
    TaskState mState; // 14
    u8 unk15[0x3];
    u32 mId; // 18
};
