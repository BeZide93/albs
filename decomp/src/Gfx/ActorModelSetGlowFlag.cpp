#include "Actor/ActorModel.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ActorModel::setGlowFlag(bool isOn)
{
    s32 i = 0;
    if (mMaterialStates->mNum != 0) {
        do {
            s32 offset = i * 0x11;
            i++;
            s32 state = (s32)((u8*)mMaterialStates->mStates + offset * 20);
            u16 flags = field<u16>(state, 0x0);
            field<u16>(state, 0x0) = isOn ? flags | 0x400 : flags & ~0x400;
        } while ((u32)mMaterialStates->mNum > (u32)i);
    }
}
