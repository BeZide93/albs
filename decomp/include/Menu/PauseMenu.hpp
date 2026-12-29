#pragma once

#include "Gfx/Viewport.hpp"
#include "Menu/TextMenu.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// 0x1f4 bytes
class PauseMenu : public sead::IDisposer
{
public:
    PauseMenu(); // 003303D4
    ~PauseMenu(); // 003306A0
    void draw(); // 00330390

    TextMenu mMenu; // 10
    sead::Viewport mViewport; // 1D8
    bool mIsVisible; // 1F0
    u8 unk1F1[0x3];
};
