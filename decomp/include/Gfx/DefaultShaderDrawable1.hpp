#pragma once

#include "Gfx/Drawable.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CommandWriter;

// Draws in layer 1 what is entered in the lists of DefaultShaderMgr, for passes 0 and 5; nothing in the game enters anything.
// 0x90 bytes, as far as is known
class DefaultShaderDrawable1 : public Drawable
{
public:
    SEAD_RTTI_OVERRIDE(DefaultShaderDrawable1, Drawable);
    virtual bool draw(s32 pass, CommandWriter* writer); // 002C21E0 v08

    u8 unk8C[0x4];
};
