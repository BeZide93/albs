#pragma once

#include "Input/ControllerBase.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class Controller; }
namespace sead { class ControllerWrapperBase; }

// Nintendo's sead::ControllerWrapperBase: a controller's state with the buttons in an order of its own.
// 0x150 bytes, as far as is known
class sead::ControllerWrapperBase : public sead::IDisposer
{
public:
    ControllerWrapperBase(); // 0049823C
    ~ControllerWrapperBase(); // 00498290
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void calc(u32 prevHold, bool wasPointerOn) = 0; // v10
    virtual void setIdle(); // 0048F3D8 v14
    virtual bool isIdle(); // 00498234 v18
    void unregister(); // 0049816C
    void registerWith(sead::Controller* controller, bool copiesRepeat); // 004981A4

    sead::ControllerBase mBase; // 10
    sead::Controller* mController; // 140
    bool mIsEnabled; // 144
    u8 unk145[0x3];
    sead::ListNode mListNode; // 148
};
