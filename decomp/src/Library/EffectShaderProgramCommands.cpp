#include "Library/EffectShaderProgramCommands.hpp"

#include "Effect/Emitter.hpp"
#include "Library/EffectShaderProgram.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/GxLowVram.hpp"
#include "Library/S_00716270_C.hpp"
#include "Types.hpp"

// The commands contain the addresses of the corners all particles share, which are only known now. Billboard types 5 and 6 are stripes.
void nw::eft::ShaderProgram::setCommands(u32* commands, nw::eft::ResShaderProgram* resource)
{
    if (commands && resource->mCommandNum != 0) {
        s32 vramAddress = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
        u8 billboardType = resource->mBillboardType;
        s32 baseAddress = (u32)vramAddress >> 3;
        s32 v4 = billboardType;
        s32 v5 = 5;
        if (v4 != v5) {
            v4 = billboardType;
            v5 = 6;
        }
        u32* vertexAddress = &commands[resource->mVertexAddressIndex];
        nw::eft::ParticleBuffers* sParticleBuffers2 = sParticleBuffers;
        if (v4 == v5) {
            *vertexAddress = nngxGetPhysicalAddr(sParticleBuffers2->mVramStripeIndices) + (-baseAddress << 3);
        } else {
            *vertexAddress = nngxGetPhysicalAddr(sParticleBuffers2->mVramQuads) + (-baseAddress << 3);
            s32 secondVertexAddressIndex = resource->mSecondVertexAddressIndex;
            if (secondVertexAddressIndex != 0) commands[secondVertexAddressIndex] = nngxGetPhysicalAddr((u8*)sParticleBuffers->mVramQuads + 0x180) + (-baseAddress << 3);
        }
        mCommands = commands;
        mCommandNum = resource->mCommandNum;
        mIsCommandsExternal = true;
    }
}

void nw::eft::ShaderProgram::finalize(nw::eft::Heap* heap)
{
    freeCommands(heap);
}

void nw::eft::ShaderProgram::freeCommands(nw::eft::Heap* heap)
{
    u32* commands = mCommands;
    if (!commands || mCommandNum == 0 || mIsCommandsExternal) return;
    heap->free(commands);
}
