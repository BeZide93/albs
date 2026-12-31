#pragma once

#include "Types.hpp"

class AnimLayout;
class AnimLayoutTrack;

// One of the animations of a layout, as a widget controls it.
// 0xc bytes, as far as is known
class LayoutAnim
{
public:
    LayoutAnim(); // 00231994
    AnimLayoutTrack* play(f32 rate); // 002317C0
    void showLastFrame(); // 00231524
    void showFirstFrame(); // 002313DC
    void stop(); // 00231448
    void finish(); // 00231340
    void setFrame(f32 frame); // 002316CC
    bool isPlaying(); // 00532C78
    bool isDone(); // 00532BA0
    void setFrame(s32 frame); // 0023194C
    s32 getFrame(); // 00532C2C
    f32 getRate(); // 00532B54
    void setRate(f32 rate); // 00231488

    u16 mMode; // 0
    s16 mIndex; // 2
    f32 mFrame; // 4
    AnimLayout* mLayout; // 8
};
