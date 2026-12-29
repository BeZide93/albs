#include "Library/ParticleDrawEndPrimitive.hpp"

#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::eft::drawPrimitiveWithDirectionRotation(nw::eft::Particle* particle)
{
    f32 x = particle->mWorldDirection.x;
    f32 y = particle->mWorldDirection.y;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionZ = particle->mWorldDirection.z;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionX = x;
    sCommands2->mRotationW = 0.0f;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::writePrimitive(particle);
}

void nw::eft::drawPrimitiveWithDirectionRotationMatrix(nw::eft::Particle* particle)
{
    f32 x;
    f32 y = particle->mWorldDirection.y;
    f32 z = particle->mWorldDirection.z;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionX = particle->mWorldDirection.x;
    sCommands2->mDirectionZ = z;
    sCommands2->mDirectionY = y;
    sCommands2->mRotationW = 0.0f;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::writePrimitive(particle);
}

void nw::eft::EmitterCommands::finalize()
{
    if (mHeap) {
        s32 i = 0;
        s32 v = i;
        do {
            u32* commands = mCommands[i];
            if (commands) {
                nw::eft::Heap* heap = mHeap;
                heap->free(commands);
                u32** p = &mCommands[i];
                p[2] = (u32*)v;
                p[4] = (u32*)v;
                mCommands[i] = (u32*)v;
            }
            s32 v4 = (s32)((u8*)this + i);
            i++;
            field<u8>(v4, 0x38) = v;
        } while (i < 2);
        mHeap = (nw::eft::Heap*)v;
    }
}
