#include "Actor/Npc/NpcHinox.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::eft::EmitterSet::EmitterSet()
{
    mEmitterNum = 0;
    mCreatedEmitterNum = 0;
    mCreateId = 0;
    mColor.x = 0.0f;
    mColor.y = 0.0f;
    s32 index = 0;
    mColor.z = 0.0f;
    mAlpha = 1.0f;
    s32 clearedNum = 0;
    mEmissionPoints = NULL;
    mParticleRotation.x = 0.0f;
    mParticleRotation.y = 0.0f;
    mParticleRotation.z = 0.0f;
    do {
        clearedNum += 2;
        s32 v3 = (s32)((u8*)this + index * 4 + 0x4);
        mEmitters[index] = NULL;
        index += 2;
        field<s32>(v3, 0x10) = 0;
    } while ((u32)clearedNum < 16);
}
