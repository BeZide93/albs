#include "Gfx/H3dMaterialState.hpp"

#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/MaterialHookArg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sConstantColorRegisters[6];

void ConstantColorHook::apply(MaterialHookArg* arg)
{
    u32 constantAssignment = arg->mState->mConstantAssignment;
    for (s32 i = 0; i < 6; i++) {
        s32 offset = i * 5;
        if (field<u8>(this, offset + 0x3D) != 0) {
            for (s32 j = 0; j < 6; j++) {
                if ((lsr(constantAssignment, j << 2) & 0xF) == i) {
                    CommandWriter* writer = arg->mWriter;
                    s32 color = field<s32>(this, offset + 0x39);
                    u32* current = writer->mCurrent;
                    s32 registerBits = (u16)sConstantColorRegisters[j] + 3;
                    *current = color & 0xFFFFFF | (u32)color >> 0x18 << 0x18;
                    current[1] = registerBits | 0xF0000;
                    writer->mCurrent = &current[2];
                }
            }
        }
    }
}
