#include "Effect/Emitter.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/PrintfState.hpp"
#include "Effect/EventArgELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTextureInit.hpp"
#include "Gfx/Vector4f.hpp"
#include "Heap/Heap.hpp"
#include "Library/Effect/Primitive.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectRotationColorUpdate.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EffectTextureUpdate.hpp"
#include "Library/EffectVelocityUpdate.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/InterleaveInfo.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleEmission.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/RuntimeFloat.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern f32 data_006A6D38;
extern f32 data_006A6D3C;
extern f32 data_006A6D40;
extern f32 data_006A6D44;

// The random numbers that all emitters share.
sead::Random* nw::eft::getRandom()
{
    return &sEffectRandom;
}

nw::eft::EmitterInstance* nw::eft::System::allocEmitter(u8 groupId)
{
    s32 count = 0;
    nw::eft::EmitterInstance* emitters = mEmitters;
    s32 index = mEmitterMask;
    for (;;) {
        s32 v = mCurrentEmitter + 1 & index;
        mCurrentEmitter = v;
        if (!emitters[v].mCalc) break;
        count++;
        if (mEmitterNum > count) continue;
        return NULL;
    }
    s32 emitter = mCurrentEmitter * 0x2B;
    s32 group = (s32)((u8*)emitters + emitter * 16);
    if ((s32)((u8*)emitters + emitter * 16) == 0) return NULL;
    s32 head = (s32)((u8*)this + groupId * 4);
    s32 v5 = field<s32>(head, 0x20);
    if (v5 == 0) {
        field<s32>(head, 0x20) = group;
        field<s32>(group, 0xD0) = 0;
    } else {
        field<s32>(v5, 0xCC) = group;
        field<s32>(group, 0xD0) = field<s32>(head, 0x20);
        field<s32>(head, 0x20) = group;
    }
    field<s32>(group, 0xCC) = 0;
    mFreeEmitterNum--;
    return (nw::eft::EmitterInstance*)group;
}

nw::eft::EmitterSet* nw::eft::System::allocEmitterSet(nw::eft::Handle* handle)
{
    nw::eft::EmitterSet* emitterSets = mEmitterSets;
    s32 count = mEmitterSetMask;
    s32 index = 0;
    for (;;) {
        s32 v2 = mCurrentEmitterSet + 1 & count;
        mCurrentEmitterSet = v2;
        if (emitterSets[v2].mEmitterNum == 0) break;
        index++;
        if (mEmitterSetNum > index) continue;
        handle->mEmitterSet = NULL;
        return NULL;
    }
    s32 result = mCurrentEmitterSet;
    s32 v3 = result * 0x51;
    s32 v4 = (s32)((u8*)emitterSets + v3 * 8);
    handle->mEmitterSet = (nw::eft::EmitterSet*)v4;
    if ((s32)((u8*)emitterSets + v3 * 8) == 0) return NULL;
    return (nw::eft::EmitterSet*)v4;
}

static nw::eft::Primitive* findPrimitive(const nw::eft::ResEmitterSet& emitterSet, s32 index)
{
    for (u32 i = 0; i < (u32)emitterSet.mPrimitiveNum; i++) {
        if (emitterSet.mPrimitives[i] != NULL && i == index) return emitterSet.mPrimitives[i];
    }
    return NULL;
}

static nn::gr::BindSymbol attributeSymbol(u8 index)
{
    nn::gr::BindSymbol symbol;
    symbol.mShaderType = 0;
    symbol.mSymbolType = 1;
    symbol.mStart = index;
    symbol.mEnd = index;
    symbol.mName = NULL;
    return symbol;
}

// Makes the commands that draw a particle or a child (kind 1) as a model.
static void makePrimitiveCommands(nw::eft::EmitterInstance* emitter, s32 kind)
{
    nw::eft::Primitive* primitive = emitter->mPrimitives[kind];
    nn::gr::Vertex& vertex = primitive->mVertex;
    if (primitive->mUsedPositions != NULL) vertex.enableAttribute(attributeSymbol(0), nngxGetPhysicalAddr(primitive->mUsedPositions), 11);
    if (primitive->mUsedColors != NULL) {
        vertex.enableAttribute(attributeSymbol(2), nngxGetPhysicalAddr(primitive->mUsedColors), 15);
    } else {
        const sead::Vector4f white = { 1.0f, 1.0f, 1.0f, 1.0f };
        vertex.enableAttribute(attributeSymbol(2), 4, white);
    }
    if (primitive->mUsedTexCoords != NULL) vertex.enableAttribute(attributeSymbol(1), nngxGetPhysicalAddr(primitive->mUsedTexCoords), 7);
    if (primitive->mUsedIndices != NULL) {
        primitive->mIndexStream.mAddress = nngxGetPhysicalAddr(primitive->mUsedIndices);
        primitive->mIndexStream.mIsByte = false;
        primitive->mIndexStream.mCount = primitive->mIndexNum;
    }

    u32 commands[630];
    memset(commands, 0, sizeof(commands));
    if (vertex.mCommandSize == 0) vertex.mCommandSize = vertex.makeFullCommand(vertex.mCommand) - vertex.mCommand;
    const s32 vertexCommandNum = vertex.mCommandSize;
    memcpy(commands, vertex.mCommand, vertexCommandNum * sizeof(u32));
    const s32 commandNum = vertex.makeDrawCommand(&commands[vertexCommandNum], primitive->mIndexStream) - commands;
    emitter->mCommands.allocate(commandNum, kind);
    emitter->mCommands.copyFrom(commands, commandNum, kind);
}

void nw::eft::System::initializeEmitter(nw::eft::EmitterInstance* emitter, nw::eft::EmitterData* data, s32 resourceId, s32 emitterSetId, u32 seed, bool keepsCreateId)
{
    // -1: all emitters of the set begin with the same number, 0: each with one of its own.
    sead::Random* random = nw::eft::getRandom();
    u32 start = data->mRandomSeed;
    if (start == -1) {
        start = seed;
    } else if (start == 0) {
        start = random->getU32();
    }
    emitter->mVelocityRandomIndex = start;
    emitter->mPositionRandomIndex = start >> 16;
    emitter->mRandom = start;
    if (!keepsCreateId) emitter->mCreateId = mCreateId;

    emitter->init(data);
    emitter->mCalc = (emitter->mData->mFlags & 0x400000) != 0 ? mCompactEmitterCalc : mEmitterCalcs[emitter->mData->mType];
    emitter->mController->setFollowType(data->mFollowType);

    emitter->mShaderPrograms[0] = mResources[resourceId]->getShaderProgram(emitterSetId, emitter->mData->mShaderIndex);
    emitter->mCommands.init(mHeap);
    if (data->mDrawsParent) {
        const s32 textures = mResources[resourceId]->mEmitterSets[emitterSetId].mTextures;
        emitter->mCommands.setTexture((nw::eft::ResTexture*)&data->unk150, textures + data->mMaterialCommandsOffset + 12, 0);
    }
    nw::eft::EmitterData* ownData = emitter->mData;
    if (ownData->mType == 1 && (ownData->mChildFlags & 1) != 0) {
        emitter->mShaderPrograms[1] = mResources[resourceId]->getShaderProgram(emitterSetId, ownData->mChildShaderIndex);
        const s32 textures = mResources[resourceId]->mEmitterSets[emitterSetId].mTextures;
        emitter->mCommands.setTexture((nw::eft::ResTexture*)&ownData->unk70C, textures + ownData->mChildMaterialCommandsOffset + 8, 1);
    }
    emitter->updateResInfo();

    emitter->mPrimitives[0] = NULL;
    ownData = emitter->mData;
    if (ownData->mMeshType == 1) {
        emitter->mPrimitives[0] = findPrimitive(mResources[resourceId]->mEmitterSets[emitterSetId], ownData->mPrimitiveIndex);
        emitter->mCommands.setHasPrimitive(true, 0);
        if (emitter->mPrimitives[0] != NULL && emitter->mShaderPrograms[0] != NULL) makePrimitiveCommands(emitter, 0);
    }

    emitter->mPrimitives[1] = NULL;
    ownData = emitter->mData;
    if (ownData->mType == 1 && (ownData->mChildFlags & 1) != 0 && ownData->mChildMeshType == 1) {
        emitter->mPrimitives[1] = findPrimitive(mResources[resourceId]->mEmitterSets[emitterSetId], ownData->mChildPrimitiveIndex);
        emitter->mCommands.setHasPrimitive(true, 1);
        if (emitter->mPrimitives[1] != NULL && emitter->mShaderPrograms[1] != NULL) makePrimitiveCommands(emitter, 1);
    }
}

void nw::eft::System::addEmitterSetToDrawList(nw::eft::EmitterSet* emitterSet, u8 groupId)
{
    s32 group = (s32)((u8*)this + groupId * 4);
    if (field<s32>(group, 0x120) == 0) {
        field<s32>(group, 0x120) = (s32)emitterSet;
        emitterSet->mPrev = NULL;
        emitterSet->mNext = NULL;
    } else {
        field<s32>(field<s32>(group, 0x220), 0x278) = (s32)emitterSet;
        s32 v2 = field<s32>(group, 0x220);
        emitterSet->mNext = NULL;
        emitterSet->mPrev = (nw::eft::EmitterSet*)v2;
    }
    field<s32>(group, 0x220) = (s32)emitterSet;
}

// Prints a floating-point number for printf: %f, %e and %g.
s32 _printf_fp_dec(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_fp_dec_real(state, conversion, args);
}

void nn::gr::Vertex::enableAttribute(const nn::gr::BindSymbol& symbol, s32 address, u8 dataType)
{
    s32 v;
    u8 start = symbol.mStart;
    switch (dataType) {
    case 0: case 1:
        v = 1;
        break;
    case 2: case 4: case 5:
        v = 2;
        break;
    case 3: case 6: case 12: case 13:
        v = 4;
        break;
    case 7: case 14:
        v = 8;
        break;
    case 8: case 9:
        v = 3;
        break;
    case 10:
        v = 6;
        break;
    case 11:
        v = 0xC;
        break;
    case 15:
        v = 16;
        break;
    default:
        v = 0;
        break;
    }
    disableAttribute(start);
    nn::gr::InterleaveInfo* interleaveInfo = NULL;
    s32 v4 = (s32)interleaveInfo;
    do {
        if (mInterleaveInfos[v4].mAddress == 0) {
            interleaveInfo = &mInterleaveInfos[v4];
            break;
        }
        v4++;
    } while (v4 < 0xC);
    mIsAttributeEnabled[start] = 1;
    interleaveInfo->mAddress = address;
    interleaveInfo->mDataTypes[0] = dataType;
    s32 i = 0;
    interleaveInfo->mRegisters[0] = start;
    s32 j = 0xB;
    s32 v5 = i;
    interleaveInfo->mSizes[0] = v;
    do {
        s32 v6 = (s32)((u8*)interleaveInfo + i * 4);
        j--;
        field<s32>(v6, 0x14) = v5;
        i++;
        field<s32>(v6, 0x44) = -1;
    } while (j != 0);
    mCommandSize = v5;
}

// The same value for every vertex.
void nn::gr::Vertex::enableAttribute(const nn::gr::BindSymbol& symbol, u8 dimension, const sead::Vector4f& value)
{
    u8 start = symbol.mStart;
    disableAttribute(start);
    s32 v3 = (s32)((u8*)this + start * 20);
    mIsAttributeEnabled[start] = 1;
    field<u8>(v3, 0x6A0) = dimension;
    f32 x = data_006A6D3C;
    f32 x2 = data_006A6D40;
    f32 x3 = data_006A6D44;
    field<f32>(v3, 0x6A4) = dimension == 0 ? data_006A6D38 : value.x;
    field<f32>(v3, 0x6A8) = dimension <= 1 ? x : value.y;
    field<f32>(v3, 0x6AC) = dimension <= 2 ? x2 : value.z;
    field<f32>(v3, 0x6B0) = dimension <= 3 ? x3 : value.w;
    mCommandSize = 0;
}

void nw::eft::EmitterCommands::copyFrom(void* commands, s32 size, s32 index)
{
    u32** p = &mCommands[index];
    if ((u32)(s32)p[4] < (u32)size) return;
    p[2] = (u32*)size;
    memcpy(mCommands[index], commands, size << 2);
}

void nw::eft::EmitterCommands::setHasPrimitive(bool hasPrimitive, s32 index)
{
    mHasPrimitive[index] = hasPrimitive;
}

void nw::eft::EmitterCommands::setTexture(nw::eft::ResTexture* texture, s32 address, s32 index)
{
    u32** p = &mCommands[index];
    p[6] = (u32*)address;
    p[8] = (u32*)texture->unk4;
    mUsesRotation[index] = texture->unkC;
    mUsesDirection[index] = texture->unkD;
    mSkipsMatrix[index] = texture->unkE;
    if (index == 0) mIsStripe = texture->unkF;
    p[22] = (u32*)texture->unk14;
    p[10] = (u32*)texture->unk18;
    if (index != 0) {
        unk37 = texture->unk1D;
        mChildVertexColorIndex = texture->unk20;
        mChildConstantColorIndex = texture->unk24;
        return;
    }
    unk34 = texture->unk1C;
    unk36 = texture->unk1D;
    mVertexColorIndex = texture->unk20;
    mConstantColorIndex = texture->unk24;
}

void nw::eft::EmitterCommands::allocate(s32 size, s32 index)
{
    nw::eft::Heap* heap = mHeap;
    if (heap) {
        u32* commands = mCommands[index];
        u32** p = &mCommands[index];
        if (commands) {
            heap->free(commands);
            mCommands[index] = NULL;
            p[2] = NULL;
            p[4] = NULL;
        }
        p[2] = NULL;
        p[4] = (u32*)size;
        nw::eft::Heap* heap2 = mHeap;
        mCommands[index] = (u32*)heap2->alloc(size << 2, 128);
    }
}

void nw::eft::EmitterCommands::init(nw::eft::Heap* heap)
{
    nw::eft::Heap* heap2 = mHeap;
    if (heap2) {
        u32* commands = mCommands[0];
        if (commands) heap2->free(commands);
        u32* commands2 = mCommands[1];
        if (commands2) {
            nw::eft::Heap* heap3 = mHeap;
            heap3->free(commands2);
        }
    }
    mCommands[0] = NULL;
    mCommandSizes[0] = 0;
    mCommandCapacities[0] = 0;
    mHasPrimitive[0] = false;
    mCommands[1] = NULL;
    mCommandSizes[1] = 0;
    mCommandCapacities[1] = 0;
    mHasPrimitive[1] = false;
    mHeap = heap;
}

nw::eft::EmitterInstance* nw::eft::EmitterInstance::init(nw::eft::EmitterData* data)
{
    f32 x;
    f32 m;
    mData = data;
    mFrame = 0;
    mIntervalTimer = 0;
    mParticleNum = 0;
    mChildNum = 0;
    mAnimFlags = 0;
    s32 random = mRandom;
    s32 randomInterval = data->mRandomInterval;
    mRandom = random * 0x41C64E6D + 0x3039;
    mInterval = data->mInterval - (random * (randomInterval >> 0x1F) + (randomInterval * 0 + (s32)(((s64)((u64)(u32)random * (u32)randomInterval)) >> 32)));
    mFade = 1.0f;
    mFollowType = data->mFollowType;
    mParticles = NULL;
    mChildren = NULL;
    mLastParticle = NULL;
    mLastChild = NULL;
    mAnims = data->mAnims;
    mEmissionRest = 0.0f;
    field<u8>(this, 0x230) = 0;
    mShaderPrograms[0] = NULL;
    mShaderPrograms[1] = NULL;
    mPrimitives[0] = NULL;
    mPrimitives[1] = NULL;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mLocalMatrixRT, &sIdentityMtx34);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mLocalMatrixSRT, &sIdentityMtx34);
    m = mMatrixRT.m[0][3];
    f32 m2 = mMatrixRT.m[1][3];
    f32 m3 = mMatrixRT.m[2][3];
    mLeftDistance = 0.0f;
    mDrawnParticleNum = 0;
    mDrawnChildNum = 0;
    mStripeVertexNum = 0;
    mPrevPosition.x = m;
    mPrevPosition.y = m2;
    mPrevPosition.z = m3;
    initMatrix();
    selectVariant();
    return this;
}

// 0: particles stay tied to the emitter's matrices; otherwise each keeps a copy from the moment it appears.
void nw::eft::EmitterController::setFollowType(s32 followType)
{
    mEmitter->mFollowType = followType;
}

nw::eft::ShaderProgram* nw::eft::Resource::getShaderProgram(s32 emitterSetId, s32 index)
{
    return mEmitterSets[emitterSetId].mShaderPrograms[index];
}

u32* nn::gr::Vertex::makeDrawCommand(u32* command, const nn::gr::IndexStream& stream)
{
    s32 v = (s32)(stream.mIsByte != 0 ? NULL : (void*)(s32)0x80000000);
    u32 sVramStartAddress82 = sVramStartAddress8;
    s32 address = stream.mAddress;
    *command = 1;
    command[1] = 0xF025F;
    command[2] = v | address + (-sVramStartAddress82 << 3);
    command[3] = 0xF0227;
    command[4] = stream.mCount;
    command[5] = 0xF0228;
    command[6] = 0;
    command[7] = 0x10245;
    command[8] = 1;
    command[9] = 0xF022F;
    command[10] = 1;
    command[11] = 0x10245;
    command[12] = 1;
    command[13] = 0xF0231;
    command[14] = 0;
    command[15] = 0x8025E;
    command[16] = 0;
    command[17] = 0x8025E;
    return &command[18];
}

u32* nn::gr::Vertex::makeFullCommand(u32* command)
{
    s32 b78[21];
    s32 v22;
    s32 v26;
    s32 v29;
    s32 v33;
    s32 v36;
    s32 v40;
    command[1] = 0xB02B9;
    command[3] = 0x10242;
    command[4] = 0;
    b78[4] = (s32)command;
    b78[5] = (s32)&command[2];
    s32 v = 0;
    command[5] = 0xF02BB;
    command[6] = 0;
    command[7] = (0x10242 >> 16) + 0xF02BB;
    s32 i = 0;
    u32 sVramStartAddress82 = sVramStartAddress8;
    b78[16] = (s32)&command[10];
    b78[10] = (s32)&command[11];
    command[8] = sVramStartAddress82;
    b78[17] = (s32)&command[9];
    command[10] = 0;
    u32* p = &command[12];
    s32 v2 = i;
    b78[11] = (s32)&command[11];
    b78[18] = sVramStartAddress82;
    do {
        s32 v3 = (s32)((u8*)this + v2 * 112);
        if (field<s32>(v3, 0x160) != 0) {
            s32 j = 0;
            s32 v4 = j;
            s32 v5 = j;
            s32 v6 = 1;
            i++;
            b78[0] = j;
            b78[1] = j;
            do {
                switch (field<u8>(v3, j + 0x164) - 2) {
                case 0: case 4: case 8: case 12:
                    v4 = v4 + 1 & ~1;
                    if (v6 < 2) v6 = 2;
                    break;
                case 1: case 5: case 9: case 13:
                    v4 = v4 + 3 & ~3;
                    if (v6 < 4) v6 = 4;
                    break;
                case 2: case 3: case 6: case 7: case 10: case 11: default:
                    break;
                }
                s32 v7 = v3 + (j << 2) + 0x160;
                b78[15] = v7;
                s32 v8 = field<s32>(v7, 0x10);
                if (v8 == 0) break;
                v4 += v8;
                s32 v9 = j >> 0x1F;
                if (field<s32>(b78[15], 0x40) < 0) {
                    s32 v10 = j + ((u32)v9 >> 0x1D);
                    b78[(v10 >> 3)] = b78[(v10 >> 3)] | lsl((s32)((u32)v8 >> 2) + 0xB, (j - (v10 & ~7)) * 4);
                } else {
                    s32 v11 = j + ((u32)v9 >> 0x1D);
                    b78[(v11 >> 3)] = b78[(v11 >> 3)] | lsl(v, (j - (v11 & ~7)) * 4);
                    s32 v12 = v + ((u32)(v >> 0x1F) >> 0x1D);
                    s32 v13 = b78[16];
                    u8 v14 = field<u8>(v3, j + 0x164);
                    s32 v15 = (v - (v12 & ~7)) * 4;
                    s32 v16 = field<s32>(v13, (v12 >> 3) * 4);
                    b78[8] = v15;
                    field<s32>(v13, (v12 >> 3) * 4) = v16 | lsl(v14, v15);
                    s32 v17 = v & ~7;
                    v++;
                    s32 v18 = field<s32>(command, v17 + 0x10) & ~lsl(0xF, b78[8]);
                    field<s32>(command, v17 + 0x10) = v18;
                    field<s32>(command, v17 + 0x10) = v18 | lsl(field<s32>(b78[15], 0x40), b78[8]);
                }
                j++;
                v5++;
            } while ((u32)j < 0xC);
            *p = field<s32>(v3, 0x160) + (-b78[18] << 3);
            p[1] = b78[0];
            p[2] = (v4 + v6 - 1 & ~(v6 - 1)) << 16 | v5 << 0x1C | b78[1];
            p = &p[3];
        }
        v2++;
    } while ((u32)v2 < 0xC);
    field<s32>(b78[17], 0x0) = i * 0x300000 + 0x200000 | (s32)0x800F0200;
    if ((i & 1) != 0) {
        *p = 0;
        p = &p[1];
    }
    s32 k = 0xB;
    do {
        s32 v19 = (s32)((u8*)this + k * 20);
        if (field<u8>(v19, 0x6A0) != 0) {
            *p = v;
            p[1] = (s32)(s32)0x803F0232;
            u32* p2 = &p[2];
            s32 v20 = field<s32>(v19, 0x6AC);
            s32 v21 = v20 & 0x7FFFFFFF;
            if (v21 != 0) {
                v21 = (s32)((u32)(v20 << 1) >> 0x18) - 64;
                if (v21 < 0) {
                    v22 = (u32)v20 >> 0x1F << 0x17;
                    goto LC8;
                }
            }
            v22 = (u32)(v20 << 9) >> 16 | v21 << 16 | (u32)v20 >> 0x1F << 0x17;
        LC8:;
            s32 v23 = (u32)(v22 << 8) >> 0x18;
            s32 v24 = field<s32>(v19, 0x6B0);
            s32 v25 = v24 & 0x7FFFFFFF;
            if (v25 != 0) {
                v25 = (s32)((u32)(v24 << 1) >> 0x18) - 64;
                if (v25 < 0) {
                    v26 = (u32)v24 >> 0x1F << 0x17;
                    goto LDA;
                }
            }
            v26 = (u32)(v24 << 9) >> 16 | v25 << 16 | (u32)v24 >> 0x1F << 0x17;
        LDA:;
            *p2 = v23 | v26 << 8;
            s32 v27 = field<s32>(v19, 0x6AC);
            s32 v28 = v27 & 0x7FFFFFFF;
            if (v28 != 0) {
                v28 = (s32)((u32)(v27 << 1) >> 0x18) - 64;
                if (v28 < 0) {
                    v29 = (u32)v27 >> 0x1F << 0x17;
                    goto LEC;
                }
            }
            v29 = (u32)(v27 << 9) >> 16 | v28 << 16 | (u32)v27 >> 0x1F << 0x17;
        LEC:;
            s32 v30 = v29 << 16;
            s32 v31 = field<s32>(v19, 0x6A8);
            s32 v32 = v31 & 0x7FFFFFFF;
            if (v32 != 0) {
                v32 = (s32)((u32)(v31 << 1) >> 0x18) - 64;
                if (v32 < 0) {
                    v33 = (u32)v31 >> 0x1F << 0x17;
                    goto LFD;
                }
            }
            v33 = (u32)(v31 << 9) >> 16 | v32 << 16 | (u32)v31 >> 0x1F << 0x17;
        LFD:;
            p2[1] = (u16)((u32)v33 >> 8) | v30 & (-0x10000);
            s32 v34 = field<s32>(v19, 0x6A4);
            s32 v35 = v34 & 0x7FFFFFFF;
            if (v35 != 0) {
                v35 = (s32)((u32)(v34 << 1) >> 0x18) - 64;
                if (v35 < 0) {
                    v36 = (u32)v34 >> 0x1F << 0x17;
                    goto L110;
                }
            }
            v36 = (u32)(v34 << 9) >> 16 | v35 << 16 | (u32)v34 >> 0x1F << 0x17;
        L110:;
            s32 v37 = v36 & 0xFFFFFF;
            s32 v38 = field<s32>(v19, 0x6A8);
            s32 v39 = v38 & 0x7FFFFFFF;
            if (v39 != 0) {
                v39 = (s32)((u32)(v38 << 1) >> 0x18) - 64;
                if (v39 < 0) {
                    v40 = (u32)v38 >> 0x1F << 0x17;
                    goto L121;
                }
            }
            v40 = (u32)(v38 << 9) >> 16 | v39 << 16 | (u32)v38 >> 0x1F << 0x17;
        L121:;
            p2[2] = v37 | v40 << 0x18;
            p2[3] = 0;
            p = &p2[4];
            s32 v41 = v + ((u32)(v >> 0x1F) >> 0x1D) & ~7;
            s32 v42 = (s32)((u8*)command + v41 + 0x10);
            s32 v43 = (v - v41) * 4;
            field<s32>(v42, 0x0) = field<s32>(v42, 0x0) & ~lsl(0xF, v43) | lsl(k, v43);
            s32 v44 = b78[10];
            s32 v45 = v + 16;
            v++;
            field<s32>(v44, 0x0) |= lsl(1, v45);
        }
        k--;
    } while (k >= 0);
    field<s32>(b78[4], 0x0) = v - 1 | (s32)0xA0000000;
    field<s32>(b78[5], 0x0) = v - 1;
    field<s32>(b78[11], 0x0) = field<s32>(b78[11], 0x0) | (v << 0x1C) + (s32)(s32)0xF0000000;
    return p;
}

// Takes a double apart for the decimal conversion: exponent and mantissa.
// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _d2e_norm_op1(u32 exponent, u32 high, u32 low) __asm__("func_00114690");
VALUE_IN_REGS extern BtodNumber _btod_d2e(u32 high, u32 low) __asm__("func_001138B4");

VALUE_IN_REGS BtodNumber _btod_d2e(u32 high, u32 low)
{
    u32 exponent = high >> 20 & 0x7FF;
    BtodNumber number = { (high & 0x80000000) | exponent, high << 11 | low >> 21, low << 11 };
    if ((high << 1 | low) != 0) {
        number.mExponent += 0x3FFF - 0x3FF;
        number.mHigh |= 0x80000000;                                          // the highest digit, which a double leaves out
    }
    if (exponent == 0) return _d2e_norm_op1(number.mExponent, number.mHigh, number.mLow);
    if (exponent == 0x7FF) number.mExponent |= 0x40000000;
    return number;
}

void nn::gr::Vertex::disableAttribute(s32 index)
{
    s32 v2;
    s32 j;
    if (mIsAttributeEnabled[index] != 0) {
        s32 v = (s32)((u8*)this + index * 20);
        mCommandSize = 0;
        if (field<u8>(v, 0x6A0) != 0) {
            field<u8>(v, 0x6A0) = 0;
            mIsAttributeEnabled[index] = 0;
        } else {
            s32 i = 0;
            for (;;) {
                v2 = (s32)((u8*)this + i * 112);
                if (field<s32>(v2, 0x160) != 0) {
                    j = 0;
                    while (field<s32>(v2, j * 4 + 0x1A0) != index) {
                        j++;
                        if ((u32)j >= 0xC) goto L3E;
                    }
                    mInterleaveInfos[i].mRegisters[j] = -1;
                    mIsAttributeEnabled[index] = 0;
                    if (field<s32>(v2, 0x160) == 0) return;
                L21_1:;
                    for (s32 v3 = 0; (u32)v3 < 0xC; v3 += 2) {
                        s32 v4 = v2 + (v3 << 2) + 0x160;
                        if (field<s32>(v4, 0x40) != -1 || field<s32>(v4, 0x44) != -1) return;
                    }
                    field<s32>(v2, 0x160) = 0;
                    field<s32>(v2, 0x170) = 0;
                    field<s32>(v2, 0x174) = 0;
                    field<s32>(v2, 0x178) = 0;
                    field<s32>(v2, 0x17C) = 0;
                    field<s32>(v2, 0x180) = 0;
                    field<s32>(v2, 0x184) = 0;
                    field<s32>(v2, 0x188) = 0;
                    field<s32>(v2, 0x18C) = 0;
                    field<s32>(v2, 0x190) = 0;
                    field<s32>(v2, 0x194) = 0;
                    field<s32>(v2, 0x198) = 0;
                    field<s32>(v2, 0x19C) = 0;
                    return;
                }
            L3E:;
                i++;
                if ((u32)i >= 0xC) return;
            }
            mInterleaveInfos[i].mRegisters[j] = -1;
            mIsAttributeEnabled[index] = 0;
            if (field<s32>(v2, 0x160) != 0) goto L21_1;
        }
    }
}

s32 nngxGetPhysicalAddr(void* address)
{
    return func_001139FC((sead::Heap*)address);
}

// The physical address for one in linear memory, VRAM or DSP memory; 0 for any other.
s32 func_001139FC(sead::Heap* a0)
{
    s32 v = 0;
    if ((u32)(s32)((u8*)a0 + -0x14000000) < 0x8000000) {
        v = (s32)((u8*)a0 + 0xC000000);
    } else if ((u32)(s32)((u8*)a0 + -0x1F000000) < 0x600000 || (s32)((u8*)a0 + -0x10000000) == 0xF600000) {
        v = (s32)((u8*)a0 + -0x7000000);
    }
    return v;
}

// Takes over what depends on the emitter's data.
void nw::eft::EmitterInstance::updateResInfo()
{
    f32 x;
    f32 y;
    f32 z;
    s32 i = 0;
    nw::eft::EmitterData* data = mData;
    mFollowType = data->mFollowType;
    mEmissionRate = data->mEmissionRate;
    mParticleLife = (f32)data->mParticleLife;
    mOutwardSpeed = data->mOutwardSpeed;
    mDirectionSpeed = data->mDirectionSpeed;
    mColor.a = data->mAlpha;
    mColor.r = data->mColor.x;
    mColor.g = data->mColor.y;
    mColor.b = data->mColor.z;
    mSubColor = data->mSubColor;
    mVolumeScale = data->mVolumeScale;
    mParticleScale.x = 1.0f;
    mParticleScale.y = 1.0f;
    mScale = data->mScale;
    mRotation = data->mRotation;
    mPosition = data->mPosition;
    mScale.x = data->mScale.x + mRandomScale.x;
    mScale.y = data->mScale.y + mRandomScale.y;
    mScale.z = data->mScale.z + mRandomScale.z;
    mRotation.x = data->mRotation.x + mRandomRotation.x;
    mRotation.y = data->mRotation.y + mRandomRotation.y;
    mRotation.z = data->mRotation.z + mRandomRotation.z;
    mPosition.x = data->mPosition.x + mRandomPosition.x;
    mPosition.y = data->mPosition.y + mRandomPosition.y;
    mPosition.z = data->mPosition.z + mRandomPosition.z;
    mUpdateFlags = i;
    mChildUpdateFlags = i;
    mUpdateFlags = data->mUpdateFlags;
    s32 anims = mAnims;
    if (anims != 0) {
        s32 v = anims + 8;
        mAnimNum = i;
        if (field<s32>(anims, 0x4) != 0) {
            do {
                mAnimCurves[mAnimNum] = (nw::eft::EmitterAnimCurve*)v;
                mAnimNum++;
                if (field<s32>(v, 0x8) == 8) mAnimFlags |= 1;
                if (field<s32>(v, 0x8) == 5) mAnimFlags |= 2;
                s32 v2 = field<s32>(v, 0x8);
                if (v2 == 8 || v2 == 5 || v2 == 2) mAnimFlags |= 4;
                i++;
                v += field<s32>(v, 0x10);
            } while ((u32)field<s32>(mAnims, 0x4) > (u32)i);
        }
    }
    nw::eft::EmitterData* data2 = mData;
    if (data2->mType != 0 && (s32)(data2->mChildFlags & 1) != 0) mChildUpdateFlags = data2->mChildParticleFlags;
    x = mScale.x;
    f32 x2 = mRotation.x * 683565248.0f;
    y = mScale.y;
    z = mScale.z;
    f32 x3 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    f32 y3 = mRotation.y;
    f32 z3 = mRotation.z;
    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)(s32)(s64)(x2) >> 0x18)];
    f32 x4 = (f32)(u32)((s32)(s64)(x2) & 0xFFFFFF) * 5.9604645e-8f;
    f32 x5 = sinCosSample->mSin + sinCosSample->mSinStep * x4;
    f32 x6 = sinCosSample->mCos + sinCosSample->mCosStep * x4;
    s32 v3 = radToAngle(y3);
    nw::eft::SinCosSample* sinCosSample2 = &sEffectSinCosTable[((u32)v3 >> 0x18)];
    f32 x7 = (f32)(u32)(v3 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x8 = sinCosSample2->mSin + sinCosSample2->mSinStep * x7;
    f32 x9 = sinCosSample2->mCos + sinCosSample2->mCosStep * x7;
    s32 v4 = radToAngle(z3);
    nw::eft::SinCosSample* sinCosSample3 = &sEffectSinCosTable[((u32)v4 >> 0x18)];
    f32 x10 = (f32)(u32)(v4 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x11 = sinCosSample3->mCos + sinCosSample3->mCosStep * x10;
    f32 x12 = sinCosSample3->mSin + sinCosSample3->mSinStep * x10;
    mLocalMatrixSRT.m[0][0] = x9 * x11 * x;
    mLocalMatrixSRT.m[1][0] = x9 * x12 * x;
    mLocalMatrixSRT.m[2][0] = -(x * x8);
    mLocalMatrixSRT.m[0][1] = y * (x5 * x8 * x11 - x6 * x12);
    mLocalMatrixSRT.m[1][1] = y * (x6 * x11 + x5 * x8 * x12);
    mLocalMatrixSRT.m[2][1] = x5 * x9 * y;
    mLocalMatrixSRT.m[0][2] = (x5 * x12 + x6 * x11 * x8) * z;
    mLocalMatrixSRT.m[1][2] = (x8 * (x6 * x12) - x5 * x11) * z;
    mLocalMatrixSRT.m[2][2] = x6 * x9 * z;
    mLocalMatrixSRT.m[0][3] = x3;
    mLocalMatrixSRT.m[1][3] = y2;
    mLocalMatrixSRT.m[2][3] = z2;
    nw::eft::SinCosSample* sinCosSample4 = &sEffectSinCosTable[((u32)(s32)(s64)(x2) >> 0x18)];
    f32 x13 = (f32)(u32)((s32)(s64)(x2) & 0xFFFFFF) * 5.9604645e-8f;
    f32 x14 = sinCosSample4->mSin + sinCosSample4->mSinStep * x13;
    f32 x15 = sinCosSample4->mCos + sinCosSample4->mCosStep * x13;
    s32 v5 = radToAngle(y3);
    nw::eft::SinCosSample* sinCosSample5 = &sEffectSinCosTable[((u32)v5 >> 0x18)];
    f32 x16 = (f32)(u32)(v5 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x17 = sinCosSample5->mSin + sinCosSample5->mSinStep * x16;
    f32 x18 = sinCosSample5->mCos + sinCosSample5->mCosStep * x16;
    s32 v6 = radToAngle(z3);
    nw::eft::SinCosSample* sinCosSample6 = &sEffectSinCosTable[((u32)v6 >> 0x18)];
    f32 x19 = (f32)(u32)(v6 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x20 = sinCosSample6->mSin + sinCosSample6->mSinStep * x19;
    f32 x21 = sinCosSample6->mCos + sinCosSample6->mCosStep * x19;
    mLocalMatrixRT.m[0][0] = x18 * x21;
    mLocalMatrixRT.m[1][0] = x18 * x20;
    mLocalMatrixRT.m[2][0] = -x17;
    mLocalMatrixRT.m[0][1] = x14 * x17 * x21 - x15 * x20;
    mLocalMatrixRT.m[1][1] = x15 * x21 + x14 * x17 * x20;
    mLocalMatrixRT.m[2][1] = x14 * x18;
    mLocalMatrixRT.m[0][2] = x14 * x20 + x15 * x21 * x17;
    mLocalMatrixRT.m[1][2] = x17 * (x15 * x20) - x14 * x21;
    mLocalMatrixRT.m[2][2] = x15 * x18;
    mLocalMatrixRT.m[0][3] = x3;
    mLocalMatrixRT.m[1][3] = y2;
    mLocalMatrixRT.m[2][3] = z2;
    selectVariant();
}

// Finds out what the emitter's particles need, to choose the shader and the calculation for them.
void nw::eft::EmitterInstance::selectVariant()
{
    f32 x;
    s32 v = 0;
    nw::eft::EmitterData* data = mData;
    s32 updateFlags = data->mUpdateFlags;
    s32 v2 = (u32)(updateFlags & 4) >> 2;
    s32 v3 = (u32)(updateFlags & 0x100) >> 8;
    s32 v4 = (u32)(updateFlags & 0x200) >> 9;
    s32 v5 = (u32)(updateFlags & 0x2000) >> 0xD;
    if (data->mTextureAnims[0].mScrollVelocity.x != 0.0f || data->mTextureAnims[0].mScrollVelocity.y != 0.0f || data->mTextureAnims[0].mScaleVelocity.x != 0.0f || data->mTextureAnims[0].mScaleVelocity.y != 0.0f || data->mTextureAnims[0].mRotationVelocity != 0.0f) v = 1;
    x = data->mGravity.x;
    s32 velocityResistance = bits(data->mVelocityResistance);
    s32 v6 = 0;
    s32 followType = mFollowType;
    s32 v7 = 0;
    s32 v8 = v2 & ~v3;
    f32 x2 = x;
    f32 x3 = 0.0f;
    if (x2 == x3) {
        x = data->mGravity.y;
        x2 = x;
        x3 = 0.0f;
        if (x2 == x3) x = data->mGravity.z;
    }
    mRotationColorUpdate = cEffectRotationColorUpdate_None;
    s32 v9 = v3 & ~v2;
    if (x2 != x3 || x != 0.0f) v6 = 1;
    if (velocityResistance != 0x3F800000) v7 = 1;
    s32 v10 = followType == 2 ? 1 : 0;
    s32 v11 = v8 & ~v4;
    if (v11 != 0) mRotationColorUpdate = cEffectRotationColorUpdate_Rotation;
    s32 v12 = (((u32)followType >= 2) != 0);
    s32 v13 = v9 & ~v4;
    if (v13 != 0) mRotationColorUpdate = cEffectRotationColorUpdate_Color;
    s32 v14 = v4 & ~(v2 | v3);
    if (v14 != 0) mRotationColorUpdate = cEffectRotationColorUpdate_SubColor;
    s32 v15 = ((v12 != 0) != 0);
    s32 v16 = v3 & v2 & ~v4;
    if (v16 != 0) mRotationColorUpdate = cEffectRotationColorUpdate_RotationColor;
    if ((v8 & v4) != 0) mRotationColorUpdate = cEffectRotationColorUpdate_RotationSubColor;
    s32 v17 = ((v15 != 0) != 0);
    if ((v4 & v9) != 0) mRotationColorUpdate = cEffectRotationColorUpdate_BothColors;
    s32 v18 = (v17 != 0);
    s32 v19 = v5 & ~v;
    mTextureUpdate = cEffectTextureUpdate_None;
    if (v19 != 0) mTextureUpdate = cEffectTextureUpdate_Pattern;
    s32 v20 = v & ~v5;
    if (v20 != 0) mTextureUpdate = cEffectTextureUpdate_Scroll;
    s32 v21 = v & v5;
    s32 v22 = ((v18 != 0) != 0);
    if (v21 != 0) mTextureUpdate = cEffectTextureUpdate_PatternScroll;
    s32 v23 = v6 & ~v7;
    s32 v24 = v23 & ~v10;
    mVelocityUpdate = cEffectVelocityUpdate_None;
    s32 v25 = v7 & ~v6;
    if (v24 != 0) mVelocityUpdate = cEffectVelocityUpdate_Gravity;
    s32 v26 = ((v22 != 0) != 0);
    s32 v27 = v25 & ~v10;
    if (v27 != 0) mVelocityUpdate = cEffectVelocityUpdate_Resistance;
    s32 v28 = v10 & ~(v6 | v7);
    s32 v29 = v6 & v7;
    if (v28 != 0) mVelocityUpdate = cEffectVelocityUpdate_Follow;
    if ((v29 & ~v10) != 0) mVelocityUpdate = cEffectVelocityUpdate_GravityResistance;
    if ((v23 & v10) != 0) mVelocityUpdate = cEffectVelocityUpdate_GravityFollow;
    if ((v25 & v10) != 0) mVelocityUpdate = cEffectVelocityUpdate_ResistanceFollow;
    if ((v10 & v29) != 0) mVelocityUpdate = cEffectVelocityUpdate_All;
    mUpdatesDirection = false;
    mHasAlphaAnim = false;
    mHasScaleAnim = false;
    if ((data->mUpdateFlags & 16) != 0) mUpdatesDirection = true;
    if ((data->mUpdateFlags & 128) != 0) mHasAlphaAnim = true;
    if ((data->mUpdateFlags & 64) != 0) mHasScaleAnim = true;
}

// Makes the emitter's own matrices, with a random share of rotation and position.
void nw::eft::EmitterInstance::initMatrix()
{
    f32 x;
    f32 x2;
    s32 flags = mAnimFlags;
    mRandomScale.x = 0.0f;
    mRandomScale.y = 0.0f;
    mRandomScale.z = 0.0f;
    if ((flags & 2) == 0) {
        s32 random = mRandom;
        s32 v = random * 0x41C64E6D + 0x3039;
        mRandom = v;
        nw::eft::EmitterData* data = mData;
        s32 v2 = v * 0x41C64E6D + 0x3039;
        mRandomRotation.x = ((f32)(u32)random * 2.3283064e-10f * 2.0f - 1.0f) * data->mRandomRotation.x;
        mRandom = v2;
        mRandomRotation.y = ((f32)(u32)v * 2.3283064e-10f * 2.0f - 1.0f) * data->mRandomRotation.y;
        mRandom = v2 * 0x41C64E6D + 0x3039;
        x = ((f32)(u32)v2 * 2.3283064e-10f * 2.0f - 1.0f) * data->mRandomRotation.z;
    } else {
        x = 0.0f;
        mRandomRotation.x = x;
        mRandomRotation.y = x;
    }
    mRandomRotation.z = x;
    if ((flags & 1) == 0) {
        s32 random2 = mRandom;
        s32 v3 = random2 * 0x41C64E6D + 0x3039;
        mRandom = v3;
        nw::eft::EmitterData* data2 = mData;
        s32 v4 = v3 * 0x41C64E6D + 0x3039;
        mRandomPosition.x = ((f32)(u32)random2 * 2.3283064e-10f * 2.0f - 1.0f) * data2->mRandomPosition.x;
        mRandom = v4;
        mRandomPosition.y = ((f32)(u32)v3 * 2.3283064e-10f * 2.0f - 1.0f) * data2->mRandomPosition.y;
        mRandom = v4 * 0x41C64E6D + 0x3039;
        x2 = ((f32)(u32)v4 * 2.3283064e-10f * 2.0f - 1.0f) * data2->mRandomPosition.z;
    } else {
        x2 = 0.0f;
        mRandomPosition.x = x2;
        mRandomPosition.y = x2;
    }
    mRandomPosition.z = x2;
    sead::Vector3f* vector3f = &mData->mScale;
    f32 scaleX = vector3f->x + 0.0f;
    f32 scaleZ = vector3f->z + 0.0f;
    sead::Vector3f* vector3f2 = &mData->mRotation;
    f32 scaleY = vector3f->y + 0.0f;
    f32 rotationX = vector3f2->x + mRandomRotation.x;
    f32 rotationY = vector3f2->y + mRandomRotation.y;
    sead::Vector3f* vector3f3 = &mData->mPosition;
    f32 rotationZ = vector3f2->z + mRandomRotation.z;
    f32 positionZ = vector3f3->z + mRandomPosition.z;
    f32 positionX = vector3f3->x + mRandomPosition.x;
    f32 x11 = vector3f3->y + mRandomPosition.y;
    s32 v5 = radToAngle(rotationX);
    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)v5 >> 0x18)];
    f32 x12 = (f32)(u32)(v5 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x13 = sinCosSample->mSin + sinCosSample->mSinStep * x12;
    f32 x14 = sinCosSample->mCos + sinCosSample->mCosStep * x12;
    s32 v6 = radToAngle(rotationY);
    nw::eft::SinCosSample* sinCosSample2 = &sEffectSinCosTable[((u32)v6 >> 0x18)];
    f32 x15 = (f32)(u32)(v6 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x16 = sinCosSample2->mSin + sinCosSample2->mSinStep * x15;
    f32 x17 = sinCosSample2->mCos + sinCosSample2->mCosStep * x15;
    s32 v7 = radToAngle(rotationZ);
    nw::eft::SinCosSample* sinCosSample3 = &sEffectSinCosTable[((u32)v7 >> 0x18)];
    f32 x18 = (f32)(u32)(v7 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x19 = sinCosSample3->mCos + sinCosSample3->mCosStep * x18;
    f32 x20 = sinCosSample3->mSin + sinCosSample3->mSinStep * x18;
    mLocalMatrixSRT.m[0][0] = x17 * x19 * scaleX;
    mLocalMatrixSRT.m[1][0] = x17 * x20 * scaleX;
    mLocalMatrixSRT.m[2][0] = -(scaleX * x16);
    mLocalMatrixSRT.m[0][1] = scaleY * (x13 * x16 * x19 - x14 * x20);
    mLocalMatrixSRT.m[1][1] = scaleY * (x14 * x19 + x13 * x16 * x20);
    mLocalMatrixSRT.m[2][1] = x13 * x17 * scaleY;
    mLocalMatrixSRT.m[0][2] = (x13 * x20 + x14 * x19 * x16) * scaleZ;
    mLocalMatrixSRT.m[1][2] = (x16 * (x14 * x20) - x13 * x19) * scaleZ;
    mLocalMatrixSRT.m[2][2] = x14 * x17 * scaleZ;
    mLocalMatrixSRT.m[0][3] = positionX;
    mLocalMatrixSRT.m[1][3] = x11;
    mLocalMatrixSRT.m[2][3] = positionZ;
    s32 v8 = radToAngle(rotationX);
    nw::eft::SinCosSample* sinCosSample4 = &sEffectSinCosTable[((u32)v8 >> 0x18)];
    f32 x21 = (f32)(u32)(v8 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x22 = sinCosSample4->mSin + sinCosSample4->mSinStep * x21;
    f32 x23 = sinCosSample4->mCos + sinCosSample4->mCosStep * x21;
    s32 v9 = radToAngle(rotationY);
    nw::eft::SinCosSample* sinCosSample5 = &sEffectSinCosTable[((u32)v9 >> 0x18)];
    f32 x24 = (f32)(u32)(v9 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x25 = sinCosSample5->mSin + sinCosSample5->mSinStep * x24;
    f32 x26 = sinCosSample5->mCos + sinCosSample5->mCosStep * x24;
    s32 v10 = radToAngle(rotationZ);
    nw::eft::SinCosSample* sinCosSample6 = &sEffectSinCosTable[((u32)v10 >> 0x18)];
    f32 x27 = (f32)(u32)(v10 & 0xFFFFFF) * 5.9604645e-8f;
    f32 x28 = sinCosSample6->mSin + sinCosSample6->mSinStep * x27;
    f32 x29 = sinCosSample6->mCos + sinCosSample6->mCosStep * x27;
    mLocalMatrixRT.m[0][0] = x26 * x29;
    mLocalMatrixRT.m[1][0] = x26 * x28;
    mLocalMatrixRT.m[2][0] = -x25;
    mLocalMatrixRT.m[0][1] = x22 * x25 * x29 - x23 * x28;
    mLocalMatrixRT.m[1][1] = x23 * x29 + x22 * x25 * x28;
    mLocalMatrixRT.m[2][1] = x22 * x26;
    mLocalMatrixRT.m[0][2] = x22 * x28 + x23 * x29 * x25;
    mLocalMatrixRT.m[1][2] = x25 * (x23 * x28) - x22 * x29;
    mLocalMatrixRT.m[2][2] = x23 * x26;
    mLocalMatrixRT.m[0][3] = positionX;
    mLocalMatrixRT.m[1][3] = x11;
    mLocalMatrixRT.m[2][3] = positionZ;
}

// The C library's __ARM_fpclassify: whether a double is zero, normal, infinite and so on.
s32 __ARM_fpclassify(s32 low, s32 high)
{
    s32 v = low | high * 0x1000;
    if (v != 0) v = 4;
    if ((s32)((u32)(high << 1) >> 0x15) != 0) v |= 1;
    if (0x7FF == (s32)((u32)(high << 1) >> 0x15)) v |= 2;
    if (v == 1) v = 5;
    return v;
}
