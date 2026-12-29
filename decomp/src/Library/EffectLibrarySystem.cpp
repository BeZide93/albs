#include "Library/EmitterCommands.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Gfx/WBufferCommands.hpp"
#include "Library/Effect/Primitive.hpp"
#include "Library/Effect/PrimitiveBuffer.hpp"
#include "Library/Effect/ResEmitterSetData.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibraryConfig.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectShaderProgram.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EffectVramCopy.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterCompactCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/FrameBufferAccess.hpp"
#include "Library/Gfx/InterleaveInfo.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/GxLowVram.hpp"
#include "Library/LinearTextureFormat.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/NngxRequests.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleEmission.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Library/VramArea.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_003CD2E0();
void func_003CD328();
void func_003E7050();
void func_003F8660();
extern u8 data_006EFDAC[];
extern u8 data_006EFDD4[];
extern u8 data_006EFDE4[];
extern u8 data_006EFE0C[];
extern u8 data_006EFE34[];
extern u8 data_006EFE88[];

// From -1 to 1.
static f32 nextRatio(sead::Random& random)
{
    return random.getF32() * 2.0f - 1.0f;
}

void nw::eft::createRandomVectors(nw::eft::Heap* heap)
{
    const s32 cVectorNum = 512;

    sead::Random random;
    random.init(12345679);
    sRandomVectors = vcall<sead::Vector3f*>(heap, 0x8, cVectorNum * sizeof(sead::Vector3f), 0x80);
    sRandomNormals = vcall<sead::Vector3f*>(heap, 0x8, cVectorNum * sizeof(sead::Vector3f), 0x80);
    for (s32 i = 0; i < cVectorNum; ++i) {
        sead::Vector3f& vector = sRandomVectors[i];
        vector.x = nextRatio(random);
        vector.y = nextRatio(random);
        vector.z = nextRatio(random);

        sead::Vector3f& normal = sRandomNormals[i];
        normal.x = nextRatio(random);
        normal.y = nextRatio(random);
        normal.z = nextRatio(random);
        f32 inverseLength = 1.0f / __builtin_sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        normal.x *= inverseLength;
        normal.y *= inverseLength;
        normal.z *= inverseLength;
    }
}

void nw::eft::createWaveTable(nw::eft::Heap* heap)
{
    void* table = heap->alloc(0x200, 128);
    void* entry = table;
    s32 i = 0;
    s32 remaining = 128;
    sWaveTable = (f32*)table;
    do {
        s32 angle = radToAngle((f32)i * 0.0078125f * 2.0f * 3.14159f);
        remaining--;
        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
        i++;
        field<f32>(entry, 0x0) = 0.5f + (sinCosSample->mCos + sinCosSample->mCosStep * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.5f;
        entry = (u8*)entry + 0x4;
    } while (remaining != 0);
}

nw::eft::EmitterCommands::EmitterCommands()
{
    mHeap = NULL;
    unk34 = 0;
    field<u8>(this, 0x35) = 0;
    unk36 = 0;
    unk37 = 0;
    mVertexColorIndex = 0;
    mConstantColorIndex = 1;
    mChildVertexColorIndex = 0;
    mChildConstantColorIndex = 1;
    mCommands[0] = NULL;
    mCommandSizes[0] = 0;
    mCommandCapacities[0] = 0;
    field<s32>(this, 0x28) = 0;
    mHasPrimitive[0] = false;
    mCommands[1] = NULL;
    mCommandSizes[1] = 0;
    mCommandCapacities[1] = 0;
    field<s32>(this, 0x2C) = 0;
    mHasPrimitive[1] = false;
}

nw::eft::EmitterCommands::~EmitterCommands()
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

bool nw::eft::ParticleBuffers::transferToVram(nngx::Cmdlist* cmdlist, s32 place)
{
    void* allocator;
    s32 deallocator[2];
    s32 area;
    void* vramMemory;
    u8* usedIndices;
    s32 isDone;
    s32 indexArea;
    void* vramIndexMemory;
    void* vramQuads = mVramQuads;
    if (vramQuads) {
        nw::eft::freeVram(vramQuads, 0x102);
        mVramQuads = NULL;
    }
    u8* vramStripeIndices = mVramStripeIndices;
    if (vramStripeIndices) {
        nw::eft::freeVram(vramStripeIndices, 0x102);
        mVramStripeIndices = NULL;
    }
    nw::eft::ParticleQuads* quads = mQuads;
    flushDataCache(quads, 0x2B0);
    if (place == 1) {
        nngxGetAllocator(&allocator, (void**)deallocator);
        area = 0x20000;
    } else {
        if (place != 2) goto L3D;
        nngxGetAllocator(&allocator, (void**)deallocator);
        area = 0x30000;
    }
    vramMemory = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(area, 0x102, 0, 0x2B0);
    if (!cmdlist) {
        nngxAddVramDmaCommand(quads, vramMemory, 0x2B0);
    } else {
        nngx::addVramDmaRequest(cmdlist, quads, vramMemory, 0x2B0);
    }
    quads = (nw::eft::ParticleQuads*)vramMemory;
L3D:;
    mVramQuads = quads;
    if (quads) {
        u8* stripeIndices = mStripeIndices;
        flushDataCache(stripeIndices, 0x24);
        if (place == 1) {
            nngxGetAllocator(&allocator, (void**)deallocator);
            indexArea = 0x20000;
        } else {
            if (place != 2) {
                usedIndices = stripeIndices;
                goto L4C;
            }
            nngxGetAllocator(&allocator, (void**)deallocator);
            indexArea = 0x30000;
        }
        vramIndexMemory = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(indexArea, 0x102, 0, 0x24);
        usedIndices = (u8*)vramIndexMemory;
        if (!cmdlist) {
            nngxAddVramDmaCommand(stripeIndices, vramIndexMemory, 0x24);
        } else {
            nngx::addVramDmaRequest(cmdlist, stripeIndices, vramIndexMemory, 0x24);
        }
    L4C:;
        mVramStripeIndices = usedIndices;
        if (usedIndices) {
            isDone = 1;
            return isDone;
        }
        void* vramQuads2 = mVramQuads;
        if (vramQuads2) {
            nw::eft::freeVram(vramQuads2, 0x102);
            mVramQuads = NULL;
        }
    }
    isDone = 0;
    return isDone;
}

// Makes the corners of eight quads and the drawing orders, and writes ahead the commands that draw them.
bool nw::eft::ParticleBuffers::initialize(nw::eft::Heap* heap, nngx::Cmdlist* cmdlist, s32 place)
{
    s32 commandBuffer[525];
    s32 bf8[50];
    s32 remaining;
    bool v;
    u32* p5;
    u32* p8;
    f32 x;
    if (mIsInitialized) {
        v = true;
    } else {
        mHeap = heap;
        v = (s32)heap->alloc(0x2B0, 128);
        mQuads = (nw::eft::ParticleQuads*)v;
        if (v) {
            s32 i = 0;
            do {
                s32 v3 = i * 3;
                s32 cornerZ = i * 0xA;
                s32 quad = i;
                s32 v6 = i << 2;
                i++;
                s32 topLeft = (s32)((u8*)mQuads + v3 * 16);
                field<f32>(topLeft, 0x0) = -0.5f;
                field<f32>(topLeft, 0x4) = 0.5f;
                field<f32>(topLeft, 0x8) = (f32)cornerZ;
                s32 topRight = (s32)((u8*)mQuads + v3 * 16 + 0xC);
                field<f32>(topRight, 0x0) = 0.5f;
                field<f32>(topRight, 0x4) = 0.5f;
                field<f32>(topRight, 0x8) = (f32)cornerZ;
                s32 bottomLeft = (s32)((u8*)mQuads + v3 * 16 + 0x18);
                field<f32>(bottomLeft, 0x0) = -0.5f;
                field<f32>(bottomLeft, 0x4) = -0.5f;
                field<f32>(bottomLeft, 0x8) = (f32)cornerZ;
                s32 bottomRight = (s32)((u8*)mQuads + v3 * 16 + 0x24);
                field<f32>(bottomRight, 0x8) = (f32)cornerZ;
                field<f32>(bottomRight, 0x0) = 0.5f;
                field<f32>(bottomRight, 0x4) = -0.5f;
                sead::Vector2f* vector2f = &mQuads->mTexCoords[quad * 4];
                vector2f->x = 0.0f;
                vector2f->y = 0.0f;
                sead::Vector2f* vector2f2 = &mQuads->mTexCoords[quad * 4 + 1];
                vector2f2->x = 1.0f;
                vector2f2->y = 0.0f;
                sead::Vector2f* vector2f3 = &mQuads->mTexCoords[quad * 4 + 2];
                vector2f3->x = 0.0f;
                vector2f3->y = 1.0f;
                sead::Vector2f* vector2f4 = &mQuads->mTexCoords[quad * 4 + 3];
                vector2f4->x = 1.0f;
                vector2f4->y = 1.0f;
                mQuads->mIndices[v3 * 2] = v6;
                s32 v11 = (quad << 2) + 2;
                field<u8>(mQuads, (0x280 | 0x280 >> 9) + v3 * 2) = v11;
                s32 v12 = (quad << 2) + 1;
                mQuads->mIndices[v3 * 2 + 2] = v12;
                mQuads->mIndices[v3 * 2 + 3] = v12;
                mQuads->mIndices[v3 * 2 + 4] = v11;
                field<u8>(mQuads, (0x284 | 3 >> 1) + v3 * 2) = (quad << 2) + 3;
            } while (i < 8);
            nw::eft::Heap* heap2 = mHeap;
            void* p = heap2->alloc(0x24, 128);
            void* p2 = p;
            mStripeIndices = (u8*)p;
            if (!p2) {
                nw::eft::ParticleQuads* quads = mQuads;
                if (quads) {
                    nw::eft::Heap* heap3 = mHeap;
                    heap3->free(quads);
                    mQuads = NULL;
                }
                v = false;
            } else {
                s32 j = 0;
                s32 v16 = (s32)((u8*)p2 + 0x1);
                s32 v17 = (s32)((u8*)p2 + 0x2);
                s32 v18 = (s32)((u8*)p2 + 0x12);
                s32 v19 = (s32)((u8*)p2 + 0x13);
                s32 v20 = (s32)((u8*)p2 + 0x14);
                field<s32>(commandBuffer, 0x0) = 6;
                do {
                    s32 v21 = j * 3;
                    remaining = field<s32>(commandBuffer, 0x0) - 1;
                    field<s32>(commandBuffer, 0x0) = remaining;
                    field<u8>(p, 0x0) = j * 0xC;
                    p = (u8*)p + 0x3;
                    field<u8>(v16, 0x0) = (v21 << 2) + 4;
                    v16 += 3;
                    field<u8>(v17, 0x0) = (v21 << 2) + 8;
                    v17 += 3;
                    field<u8>(v18, 0x0) = v21;
                    v18 += 3;
                    field<u8>(v19, 0x0) = v21 + 1;
                    v19 += 3;
                    j++;
                    field<u8>(v20, 0x0) = v21 + 2;
                    v20 += 3;
                } while (remaining != 0);
                v = transferToVram(cmdlist, place);
                if (v) {
                    field<u8>(bf8, 0xB8) = 0;
                    field<u8>(bf8, 0xB9) = 1;
                    field<u8>(bf8, 0xBB) = 0xFF;
                    field<s32>(bf8, 0xBC) = 0;
                    field<u8>(bf8, 0xBA) = 0;
                    mQuadVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 0xB);
                    field<u8>(bf8, 0xBA) = 1;
                    mQuadVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 7);
                    field<u8>(bf8, 0xBA) = 0;
                    field<s32>(bf8, 0x34) = (s32)&mStripeVertex;
                    mStripeVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 1);
                    s32 quadBase = (u32)nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000)) >> 3 << 3;
                    mQuadIndexStream.mAddress = nngxGetPhysicalAddr((u8*)mVramQuads + 0x280);
                    mQuadIndexStream.mIsByte = 1;
                    mQuadIndexStream.mCount = 0x30;
                    commandBuffer[0] = 1;
                    commandBuffer[1] = 0xF0245 | 0xF0245 >> 0xF;
                    commandBuffer[2] = mQuadIndexStream.mAddress - quadBase;
                    commandBuffer[3] = 0xF0227;
                    commandBuffer[4] = 0x30;
                    commandBuffer[5] = 0xF0228;
                    commandBuffer[6] = 0;
                    commandBuffer[7] = 0xF0245;
                    commandBuffer[8] = 1;
                    commandBuffer[9] = 0xF022F;
                    commandBuffer[10] = 1;
                    commandBuffer[11] = 0xF0245;
                    commandBuffer[12] = 1;
                    commandBuffer[13] = 0xF0231;
                    commandBuffer[14] = 0;
                    commandBuffer[15] = 0x8025E;
                    commandBuffer[16] = 0;
                    commandBuffer[17] = 0x8025E;
                    nw::eft::Heap* heap4 = mHeap;
                    if (mBatchCommands.mHeap != heap4) mBatchCommands.mHeap = heap4;
                    if (mBatchCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap5 = mBatchCommands.mHeap;
                        if (heap5) {
                            u32* commands = mBatchCommands.mCommands;
                            if (commands) {
                                heap5->free(commands);
                                mBatchCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap6 = mBatchCommands.mHeap;
                            mBatchCommands.mCommands = (u32*)heap6->alloc(0x48, 128);
                            mBatchCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum = mBatchCommands.mCommandNum;
                    if (commandNum != 0) {
                        u32* commands2 = mBatchCommands.mCommands;
                        if (commands2) memcpy(commands2, commandBuffer, commandNum << 2);
                    }
                    nw::eft::Heap* heap7 = mHeap;
                    if (mPartialBatchCommands.mHeap != heap7) mPartialBatchCommands.mHeap = heap7;
                    if (mPartialBatchCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap8 = mPartialBatchCommands.mHeap;
                        if (heap8) {
                            u32* commands3 = mPartialBatchCommands.mCommands;
                            if (commands3) {
                                heap8->free(commands3);
                                mPartialBatchCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap9 = mPartialBatchCommands.mHeap;
                            mPartialBatchCommands.mCommands = (u32*)heap9->alloc(0x48, 128);
                            mPartialBatchCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum2 = mPartialBatchCommands.mCommandNum;
                    if (commandNum2 != 0) {
                        u32* commands4 = mPartialBatchCommands.mCommands;
                        if (commands4) memcpy(commands4, commandBuffer, commandNum2 << 2);
                    }
                    s32 stripeBase = (u32)nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000)) >> 3 << 3;
                    s32 stripeIndexAddress = nngxGetPhysicalAddr(&mVramStripeIndices[18]);
                    mStripeIndexStream.mCount = 0x12;
                    mStripeIndexStream.mAddress = stripeIndexAddress;
                    mStripeIndexStream.mIsByte = 1;
                    commandBuffer[0] = 1;
                    commandBuffer[1] = 0xF025F;
                    commandBuffer[2] = stripeIndexAddress - stripeBase;
                    commandBuffer[3] = 0xF0227;
                    commandBuffer[4] = 0x12;
                    commandBuffer[5] = 0xF0228;
                    commandBuffer[6] = 0;
                    commandBuffer[7] = 0xF0245;
                    commandBuffer[8] = 1;
                    commandBuffer[9] = 0xF022F;
                    commandBuffer[10] = 1;
                    commandBuffer[11] = 0xF0245;
                    commandBuffer[12] = 1;
                    commandBuffer[13] = 0xF0231;
                    commandBuffer[14] = 0;
                    commandBuffer[15] = 0x8025E;
                    commandBuffer[16] = 0;
                    commandBuffer[17] = 0x8025E;
                    nw::eft::Heap* heap10 = mHeap;
                    if (mStripeCommands.mHeap != heap10) mStripeCommands.mHeap = heap10;
                    if (mStripeCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap11 = mStripeCommands.mHeap;
                        if (heap11) {
                            u32* commands5 = mStripeCommands.mCommands;
                            if (commands5) {
                                heap11->free(commands5);
                                mStripeCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap12 = mStripeCommands.mHeap;
                            mStripeCommands.mCommands = (u32*)heap12->alloc(0x48, 128);
                            mStripeCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum3 = mStripeCommands.mCommandNum;
                    if (commandNum3 != 0) {
                        u32* commands6 = mStripeCommands.mCommands;
                        if (commands6) memcpy(commands6, commandBuffer, commandNum3 << 2);
                    }
                    nw::eft::Heap* heap13 = mHeap;
                    if (mPartialStripeCommands.mHeap != heap13) mPartialStripeCommands.mHeap = heap13;
                    if (mPartialStripeCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap14 = mPartialStripeCommands.mHeap;
                        if (heap14) {
                            u32* commands7 = mPartialStripeCommands.mCommands;
                            if (commands7) {
                                heap14->free(commands7);
                                mPartialStripeCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap15 = mPartialStripeCommands.mHeap;
                            mPartialStripeCommands.mCommands = (u32*)heap15->alloc(0x48, 128);
                            mPartialStripeCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum4 = mPartialStripeCommands.mCommandNum;
                    if (commandNum4 != 0) {
                        u32* commands8 = mPartialStripeCommands.mCommands;
                        if (commands8) memcpy(commands8, commandBuffer, commandNum4 << 2);
                    }
                    new ((void*)((s32)bf8 + 0x38)) nn::gr::RenderState();
                    field<u8>(bf8, 0x38) = 0;
                    u32* command = writeBufferAccess((nn::gr::FrameBufferAccess*)((s32)bf8 + 0xB4), writeBlend((nn::gr::RenderState*)((s32)bf8 + 0x38), (u32*)commandBuffer, true), true);
                    for (s32 k = 0; k < 0xC; k++) {
                        s32 v60 = k * 3;
                        if (mQuadVertex.mInterleaveInfos[k].mAddress == 0) {
                            *command = 0;
                            p5 = &command[1];
                            *p5 = v60 + 0x205 | 0xF0000;
                        } else {
                            *command = 0;
                            command[1] = v60 + 0x203 | (s32)0x802F0000;
                            command[2] = 0;
                            p5 = &command[3];
                            *p5 = 0;
                        }
                        command = &p5[1];
                        if (mQuadVertex.mConstAttributes[k].mDimension != 0) {
                            *command = k;
                            command[1] = (s32)(s32)0x803F0232;
                            command[2] = 0;
                            command[3] = 0;
                            command[4] = 0;
                            command[5] = 0;
                            command = &command[6];
                        }
                    }
                    s32 endCommandNum = (s32)((u8*)command + -(s32)commandBuffer) >> 2;
                    nw::eft::Heap* heap16 = mHeap;
                    if (mEndCommands.mHeap != heap16) mEndCommands.mHeap = heap16;
                    if (mEndCommands.mCommandNum != endCommandNum) {
                        nw::eft::Heap* heap17 = mEndCommands.mHeap;
                        if (heap17) {
                            u32* commands9 = mEndCommands.mCommands;
                            if (commands9) {
                                heap17->free(commands9);
                                mEndCommands.mCommands = NULL;
                            }
                            if (endCommandNum != 0) {
                                nw::eft::Heap* heap18 = mEndCommands.mHeap;
                                mEndCommands.mCommands = (u32*)heap18->alloc(endCommandNum << 2, 128);
                            }
                            mEndCommands.mCommandNum = endCommandNum;
                        }
                    }
                    s32 commandNum5 = mEndCommands.mCommandNum;
                    if (commandNum5 != 0) {
                        u32* commands10 = mEndCommands.mCommands;
                        if (commands10) memcpy(commands10, commandBuffer, commandNum5 << 2);
                    }
                    new ((void*)((s32)bf8 + 0x38)) nn::gr::RenderState();
                    field<u8>(bf8, 0x38) = 0;
                    u32* stripeCommand = writeBufferAccess((nn::gr::FrameBufferAccess*)((s32)bf8 + 0xB4), writeBlend((nn::gr::RenderState*)((s32)bf8 + 0x38), (u32*)commandBuffer, true), true);
                    s32 v70 = field<s32>(bf8, 0x34);
                    for (s32 m = 0; m < 0xC; m++) {
                        s32 v71 = m * 3;
                        if (field<s32>(v70, m * 112 + 0x160) == 0) {
                            *stripeCommand = 0;
                            p8 = &stripeCommand[1];
                            *p8 = v71 + 0x205 | 0xF0000;
                        } else {
                            *stripeCommand = 0;
                            stripeCommand[1] = v71 + 0x203 | (s32)0x802F0000;
                            stripeCommand[2] = 0;
                            p8 = &stripeCommand[3];
                            *p8 = 0;
                        }
                        stripeCommand = &p8[1];
                        if (field<u8>(v70, m * 20 + 0x6A0) != 0) {
                            *stripeCommand = m;
                            stripeCommand[1] = (s32)(s32)0x803F0232;
                            stripeCommand[2] = 0;
                            stripeCommand[3] = 0;
                            stripeCommand[4] = 0;
                            stripeCommand[5] = 0;
                            stripeCommand = &stripeCommand[6];
                        }
                    }
                    s32 stripeEndCommandNum = (s32)((u8*)stripeCommand + -(s32)commandBuffer) >> 2;
                    nw::eft::Heap* heap19 = mHeap;
                    if (mStripeEndCommands.mHeap != heap19) mStripeEndCommands.mHeap = heap19;
                    if (mStripeEndCommands.mCommandNum != stripeEndCommandNum) {
                        nw::eft::Heap* heap20 = mStripeEndCommands.mHeap;
                        if (heap20) {
                            u32* commands11 = mStripeEndCommands.mCommands;
                            if (commands11) {
                                heap20->free(commands11);
                                mStripeEndCommands.mCommands = NULL;
                            }
                            if (stripeEndCommandNum != 0) {
                                nw::eft::Heap* heap21 = mStripeEndCommands.mHeap;
                                mStripeEndCommands.mCommands = (u32*)heap21->alloc(stripeEndCommandNum << 2, 128);
                            }
                            mStripeEndCommands.mCommandNum = stripeEndCommandNum;
                        }
                    }
                    s32 commandNum6 = mStripeEndCommands.mCommandNum;
                    if (commandNum6 != 0) {
                        u32* commands12 = mStripeEndCommands.mCommands;
                        if (commands12) memcpy(commands12, commandBuffer, commandNum6 << 2);
                    }
                    mIsInitialized = true;
                    return true;
                }
            }
        }
    }
    return v;
}

void nw::eft::System::initialize(nw::eft::Heap* heap, nw::eft::Config* config)
{
    s32 commands[25];
    s32 setIndex;
    void* emitterSets;
    mHeap = heap;
    mResourceNum = config->mResourceNum;
    s32 emitterNum = config->mEmitterNum;
    mEmitterNum = emitterNum;
    s32 particleNum = config->mParticleNum;
    mParticleNum = particleNum;
    s32 emitterSetNum = config->mEmitterSetNum;
    mEmitterSetNum = emitterSetNum;
    s32 stripeNum = config->mStripeNum;
    field<s32>(commands, 0x60) = (s32)&mStripeNum;
    mStripeNum = stripeNum;
    mEmitterMask = emitterNum - 1;
    mParticleMask = particleNum - 1;
    mEmitterSetMask = emitterSetNum - 1;
    mFreeEmitterNum = emitterNum;
    mCurrentEmitter = 0;
    mStripeMask = stripeNum - 1;
    mCurrentParticle = 0;
    mCurrentStripe = 0;
    mCalculatedEmitterNum = 0;
    unk470 = 0;
    mDrawnEmitterNum = 0;
    unk468 = 0;
    mDrawnStripeVertexNum = 0;
    unk47C = 0;
    mDrawnStripeNum = 0;
    mCreateId = 0;
    mCurrentEmitterSet = 0;
    mActiveEmitterSetNum = 0;
    field<s32>(this, 0x4B8) = -1;
    field<s32>(this, 0x4BC) = -1;
    __aeabi_memclr((void*)mEmitterGroups, 0x100);
    __aeabi_memclr((void*)mEmitterSetGroupHeads, 0x100);
    __aeabi_memclr((void*)mEmitterSetGroupTails, 0x100);
    __aeabi_memclr((void*)mStripeGroups, 0x100);
    nw::eft::createRandomVectors(mHeap);
    nw::eft::Heap* heap2 = mHeap;
    void* resourcesMemory = heap2->alloc((mResourceNum << 2) + 64, 128);
    mResourcesMemory = resourcesMemory;
    mResources = (nw::eft::Resource**)resourcesMemory;
    __aeabi_memclr(resourcesMemory, (mResourceNum << 2) + 64);
    s32 emitterSetNum2 = mEmitterSetNum;
    nw::eft::Heap* heap3 = mHeap;
    void* emitterSetsMemory = heap3->alloc(emitterSetNum2 * 0x288 + 32, 128);
    mEmitterSetsMemory = emitterSetsMemory;
    s32 emitterSetNum3 = mEmitterSetNum;
    if (!emitterSetsMemory) {
        emitterSets = NULL;
    } else {
        __aeabi_vec_ctor_nocookie_nodtor(emitterSetsMemory, (void*)&func_003E7050, 0x288, emitterSetNum3);
        emitterSets = emitterSetsMemory;
    }
    mEmitterSets = (nw::eft::EmitterSet*)emitterSets;
    s32 emitterSetNum4 = mEmitterSetNum;
    if (emitterSetNum4 <= 0) {
        setIndex = 0;
    } else {
        setIndex = emitterSetNum4 & 1;
        if (setIndex == 1) field<s32>(emitterSets, 0x0) = (s32)this;
    }
    while (mEmitterSetNum > setIndex) {
        s32 v17 = setIndex * 0x51;
        setIndex += 2;
        field<s32>(mEmitterSets, v17 * 8) = (s32)this;
        field<s32>(mEmitterSets, v17 * 8 + 0x288) = (s32)this;
    }
    nw::eft::Heap* heap4 = mHeap;
    mEmitters = (nw::eft::EmitterInstance*)heap4->alloc(mEmitterNum * 0x2B0, 128);
    for (s32 i = 0; mEmitterNum > i; i++) {
        mEmitters[i].mCalc = NULL;
        new (commands) nw::eft::EmitterCommands();
        memcpy(&mEmitters[i].mCommands, commands, 0x60);
        (((nw::eft::EmitterCommands*)(nw::eft::EmitterCommands*)commands))->~EmitterCommands();
    }
    nw::eft::Heap* heap5 = mHeap;
    mParticles = (nw::eft::Particle*)heap5->alloc(mParticleNum * 0x158, 128);
    nw::eft::Heap* heap6 = mHeap;
    mAlphaAnims = (nw::eft::AlphaAnim*)heap6->alloc(mParticleNum << 4, 128);
    s32 particleNum2 = mParticleNum;
    nw::eft::Heap* heap7 = mHeap;
    mScaleAnims = (nw::eft::ScaleAnim*)heap7->alloc(particleNum2 * 0x18, 128);
    s32 j = 0;
    if (mParticleNum > 0) {
        do {
            s32 v26 = j * 3;
            s32 v27 = (j * 0x2B << 3) + 0x60;
            mParticles[j].mData = NULL;
            s32 v28 = (j * 0x2B << 3) + 0x6C;
            nw::eft::AlphaAnim* alphaAnim = &mAlphaAnims[j];
            j++;
            field<s32>(mParticles, v27) = (s32)alphaAnim;
            field<s32>(mParticles, v28) = (s32)((u8*)mScaleAnims + v26 * 8);
        } while (mParticleNum > j);
    }
    nw::eft::Heap* heap8 = mHeap;
    void* simpleCalc = heap8->alloc(0x24, 128);
    mSimpleCalcMemory = simpleCalc;
    if (simpleCalc) {
        field<s32>(simpleCalc, 0x0) = (s32)data_006EFDAC;
        field<s32>(simpleCalc, 0x4) = (s32)data_006EFDD4;
        field<s32>(simpleCalc, 0x8) = 0;
        field<s32>(simpleCalc, 0x10) = 0;
        field<s32>(simpleCalc, 0x14) = 0;
        field<u8>(simpleCalc, 0x18) = 0;
        field<u8>(simpleCalc, 0x19) = 0;
        field<f32>(simpleCalc, 0x20) = 0.0f;
        sEmitterCalcSystem = this;
        field<s32>(simpleCalc, 0x0) = (s32)data_006EFDE4;
    }
    mEmitterCalcs[0] = (nw::eft::EmitterCalc*)simpleCalc;
    nw::eft::Heap* heap9 = mHeap;
    void* complexCalc = heap9->alloc(0x24, 128);
    mComplexCalcMemory = complexCalc;
    if (complexCalc) {
        void* p8 = complexCalc;
        field<s32>(complexCalc, 0x0) = (s32)data_006EFDAC;
        field<s32>(complexCalc, 0x4) = (s32)data_006EFDD4;
        field<s32>(complexCalc, 0x8) = 0;
        field<s32>(complexCalc, 0x10) = 0;
        field<s32>(complexCalc, 0x14) = 0;
        field<u8>(complexCalc, 0x18) = 0;
        field<u8>(complexCalc, 0x19) = 0;
        field<f32>(complexCalc, 0x20) = 0.0f;
        sEmitterCalcSystem = this;
        complexCalc = p8;
        field<s32>(p8, 0x0) = (s32)data_006EFE34;
    }
    mEmitterCalcs[1] = (nw::eft::EmitterCalc*)complexCalc;
    nw::eft::Heap* heap10 = mHeap;
    void* compactCalc = heap10->alloc(0x24, 128);
    mCompactCalcMemory = compactCalc;
    if (compactCalc) {
        field<s32>(compactCalc, 0x0) = (s32)data_006EFDAC;
        field<s32>(compactCalc, 0x4) = (s32)data_006EFDD4;
        field<s32>(compactCalc, 0x8) = 0;
        field<s32>(compactCalc, 0x10) = 0;
        field<s32>(compactCalc, 0x14) = 0;
        field<u8>(compactCalc, 0x18) = 0;
        field<u8>(compactCalc, 0x19) = 0;
        field<f32>(compactCalc, 0x20) = 0.0f;
        sEmitterCalcSystem = this;
        field<s32>(compactCalc, 0x0) = (s32)data_006EFE0C;
    }
    mCompactEmitterCalc = (nw::eft::EmitterCalc*)compactCalc;
    nw::eft::createWaveTable(mHeap);
    nw::eft::Heap* heap11 = mHeap;
    mStripes = (nw::eft::ParticleStripe*)heap11->alloc(mStripeNum * 0x5880, 128);
    s32 v35 = field<s32>(field<s32>(commands, 0x60), 0x0);
    s32 v36 = v35;
    s32 v37 = 0;
    if (v36 > v37) {
        s32 k = 0;
        do {
            s32 v38 = k * 0xB1;
            v35--;
            v36 = v35 + 1;
            v37 = 1;
            k++;
            field<s32>(mStripes, v38 * 128 + 0x5814) = 0;
            field<s32>(mStripes, v38 * 128 + 0x4) = 0;
            field<s32>(mStripes, v38 * 128 + 0x8) = 0;
            field<s32>(mStripes, v38 * 128 + 0x587C) = 0;
        } while (v36 != v37);
    }
    mDrawCallbacks[0] = NULL;
    mDrawCallbacks[1] = NULL;
    mDrawCallbacks[2] = NULL;
    mDrawCallbacks[3] = NULL;
    mDrawCallbacks[4] = NULL;
    mDrawCallbacks[5] = NULL;
    mDrawCallbacks[6] = NULL;
    mDrawCallbacks[7] = NULL;
    mTextureVramPlace = config->mTextureVramPlace;
    mPrimitiveVramPlace = config->mPrimitiveVramPlace;
    mBufferVramPlace = config->mBufferVramPlace;
    mCmdlist = config->mCmdlist;
    nw::eft::Heap* heap12 = mHeap;
    nw::eft::ParticleBuffers* sParticleBuffers2 = sParticleBuffers;
    if (((s32)heap12 | (s32)sParticleBuffers2) != 0 && !sParticleBuffers2) {
        void* newBuffers = heap12->alloc(0x1118, 4);
        if (newBuffers) {
            field<s32>(newBuffers, 0x0) = 0;
            field<u8>(newBuffers, 0x4) = 0;
            field<s32>(newBuffers, 0x8) = 0;
            field<s32>(newBuffers, 0xC) = 0;
            new ((u8*)newBuffers + 0x10) nw::eft::CommandBuffer();
            new ((u8*)newBuffers + 0x1C) nw::eft::CommandBuffer();
            new ((u8*)newBuffers + 0x28) nw::eft::CommandBuffer();
            __aeabi_vec_ctor_nocookie_nodtor((u8*)newBuffers + 0x34, (void*)&func_003F8660, 0xC, 0x1E);
            field<u8>(newBuffers, 0x19C) = 0;
            field<u8>(newBuffers, 0x19D) = 1;
            field<u8>(newBuffers, 0x19E) = 0xFF;
            field<u8>(newBuffers, 0x19F) = 0xFF;
            field<s32>(newBuffers, 0x1A0) = 0;
            field<u8>(newBuffers, 0x1A4) = 0;
            field<u8>(newBuffers, 0x1A5) = 1;
            field<u8>(newBuffers, 0x1A6) = 0xFF;
            field<u8>(newBuffers, 0x1A7) = 0xFF;
            field<s32>(newBuffers, 0x1A8) = 0;
            field<u8>(newBuffers, 0x1AC) = 0;
            field<u8>(newBuffers, 0x1AD) = 1;
            field<u8>(newBuffers, 0x1AE) = 0xFF;
            field<u8>(newBuffers, 0x1AF) = 0xFF;
            field<s32>(newBuffers, 0x1B0) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)newBuffers + 0x314, (void*)&func_003CD328, 0x70, 0xC);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)newBuffers + 0x854, (void*)&func_003CD2E0, 0x14, 0xC);
            s32 quadVertex = (s32)((u8*)newBuffers + 0x1B4);
            field<s32>(newBuffers, 0x1B4) = 0;
            __aeabi_memclr((u8*)newBuffers + 0x1B8, 0x150);
            s32 m = 0;
            do {
                field<u8>(quadVertex, m + 0x154) = 0;
                ((nn::gr::InterleaveInfo*)(quadVertex + (m * 7 << 4) + 0x160))->clear();
                s32 v50 = m * 5;
                m++;
                s32 v51 = quadVertex + (v50 << 2);
                field<u8>(v51, 0x6A0) = 0;
                field<f32>(v51, 0x6A4) = 0.0f;
                field<f32>(v51, 0x6A8) = 0.0f;
                field<f32>(v51, 0x6AC) = 0.0f;
                field<f32>(v51, 0x6B0) = 0.0f;
            } while ((u32)m < 0xC);
            field<s32>(quadVertex, 0x790) = 0;
            field<s32>(quadVertex, 0x794) = 0;
            field<u8>(quadVertex, 0x798) = 0;
            field<s32>(quadVertex, 0x79C) = 0;
            field<s32>(quadVertex, 0x7A0) = 0;
            new ((void*)(quadVertex + 0x7A4)) nw::eft::CommandBuffer();
            new ((void*)(quadVertex + 0x7B0)) nw::eft::CommandBuffer();
            new ((void*)(quadVertex + 0x7BC)) nw::eft::CommandBuffer();
            field<s32>(quadVertex, 0x7C8) = 0;
            field<s32>(quadVertex, 0x7CC) = 0;
            field<u8>(quadVertex, 0x7D0) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((void*)(quadVertex + 0x934), (void*)&func_003CD328, 0x70, 0xC);
            __aeabi_vec_ctor_nocookie_nodtor((void*)(quadVertex + 0xE74), (void*)&func_003CD2E0, 0x14, 0xC);
            field<s32>(quadVertex, 0x7D4) = 0;
            __aeabi_memclr((void*)(quadVertex + 0x7D8), 0x150);
            s32 n = 0;
            do {
                field<u8>(quadVertex, n + 0x928) = 0;
                ((nn::gr::InterleaveInfo*)(quadVertex + (n * 7 << 4) + 0x934))->clear();
                s32 v60 = n * 5;
                n++;
                s32 v61 = quadVertex + (v60 << 2) + 0x7D4;
                field<u8>(v61, 0x6A0) = 0;
                field<f32>(v61, 0x6A4) = 0.0f;
                field<f32>(v61, 0x6A8) = 0.0f;
                field<f32>(v61, 0x6AC) = 0.0f;
                field<f32>(v61, 0x6B0) = 0.0f;
            } while ((u32)n < 0xC);
            newBuffers = (void*)(quadVertex - 0x1B4);
        }
        sParticleBuffers = (nw::eft::ParticleBuffers*)newBuffers;
    }
    sParticleBuffers->initialize(mHeap, mCmdlist, (u8)mBufferVramPlace);
    mIsInitialized = true;
}

nw::eft::System::System(nw::eft::Config* config)
{
    mIsInitialized = false;
    if (config->getHeap()) initialize(config->getHeap(), config);
}

nw::eft::CommandBuffer::CommandBuffer()
{
    mCommands = NULL;
    mCommandNum = 0;
    mHeap = NULL;
}

// Makes what an effect file needs to be used: shader programs, models, textures in VRAM, and the list of emitter sets.
void nw::eft::Resource::initialize(nw::eft::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, nw::eft::ResourceVramConfig* vramConfig)
{
    nngx::Cmdlist* cmdlist;
    void* data4;
    nw::eft::PrimitiveBuffer* primitiveBuffer;
    void* data7;
    nw::eft::PrimitiveBuffer* primitiveBuffer2;
    nw::eft::ResourceVramConfig* config = vramConfig;
    mSystem = system;
    mShaderPrograms = NULL;
    mHeap = heap;
    mShaderProgramNum = 0;
    mPrimitives = NULL;
    mPrimitiveNum = 0;
    mResourceId = resourceId;
    mHeader = header;
    mNameTable = (const char*)((u8*)header + header->mNameTableOffset);
    mTextureTable = (u8*)((u8*)header + header->mTextureTableOffset);
    if (header->mEmitterSetNum != 0) {
        if (!config) {
            mTextureVramPlace = system->mTextureVramPlace;
            mPrimitiveVramPlace = system->mPrimitiveVramPlace;
            cmdlist = system->mCmdlist;
        } else {
            mTextureVramPlace = config->mTexturePlace;
            mPrimitiveVramPlace = config->mPrimitivePlace;
            cmdlist = config->mCmdlist;
        }
        mCmdlist = cmdlist;
        s32 shaderTable = (s32)((u8*)header + header->mShaderTableOffset);
        s32 shaderProgramNum = field<s32>(shaderTable, 0x0);
        s32 shaderProgramOffset = field<s32>(shaderTable, 0x10);
        mShaderProgramNum = shaderProgramNum;
        nw::eft::ResShaderProgram* programData = (nw::eft::ResShaderProgram*)(shaderProgramOffset + shaderTable);
        nw::eft::ResShaderProgram* commandTable = &programData[shaderProgramNum];
        mShaderPrograms = (nw::eft::ShaderProgram**)heap->alloc(shaderProgramNum << 2, 128);
        s32 i = 0;
        if (mShaderProgramNum != 0) {
            do {
                void* p = heap->alloc(16, 128);
                if (p) new (p) nw::eft::ShaderProgram();
                mShaderPrograms[i] = (nw::eft::ShaderProgram*)p;
                ((nw::eft::ShaderProgram*)p)->init((u32*)((u8*)commandTable + programData->mCommandsOffset), programData);
                i++;
                programData = (nw::eft::ResShaderProgram*)((u8*)programData + 0x2C);
            } while ((u32)mShaderProgramNum > (u32)i);
        }
        s32 primitiveTable = (s32)((u8*)header + mHeader->mPrimitiveTableOffset);
        s32 primitiveNum = field<s32>(primitiveTable, 0x0);
        s32 v11 = primitiveTable + field<s32>(primitiveTable, 0x8);
        mPrimitiveNum = primitiveNum;
        s32 primitiveBuffers = v11 + primitiveNum * 0x50;
        if (primitiveNum != 0) {
            mPrimitives = (nw::eft::Primitive**)heap->alloc(primitiveNum << 2, 128);
            for (s32 j = 0; (u32)mPrimitiveNum > (u32)j; j++) {
                void* newPrimitive = heap->alloc(0x810, 128);
                if (newPrimitive) {
                    field<s32>(newPrimitive, 0x8) = 0;
                    field<s32>(newPrimitive, 0xC) = 0;
                    field<s32>(newPrimitive, 0x10) = 0;
                    field<s32>(newPrimitive, 0x14) = 0;
                    field<s32>(newPrimitive, 0x18) = 0;
                    field<s32>(newPrimitive, 0x1C) = 0;
                    field<s32>(newPrimitive, 0x20) = 0;
                    field<s32>(newPrimitive, 0x24) = 0;
                    field<s32>(newPrimitive, 0x28) = 0;
                    field<s32>(newPrimitive, 0x2C) = 0;
                    field<s32>(newPrimitive, 0x30) = 0;
                    field<s32>(newPrimitive, 0x34) = 0;
                    field<s32>(newPrimitive, 0x38) = 0;
                    field<s32>(newPrimitive, 0x3C) = 0;
                    field<s32>(newPrimitive, 0x40) = 0;
                    field<s32>(newPrimitive, 0x44) = 0;
                    field<s32>(newPrimitive, 0x48) = 0;
                    field<s32>(newPrimitive, 0x4C) = 0;
                    field<s32>(newPrimitive, 0x50) = 0;
                    field<s32>(newPrimitive, 0x54) = 0;
                    __aeabi_vec_ctor_nocookie_nodtor((u8*)newPrimitive + 0x1C8, (void*)&func_003CD328, 0x70, 0xC);
                    __aeabi_vec_ctor_nocookie_nodtor((u8*)newPrimitive + 0x708, (void*)&func_003CD2E0, 0x14, 0xC);
                    s32 vertex = (s32)((u8*)newPrimitive + 0x68);
                    field<s32>(newPrimitive, 0x68) = 0;
                    __aeabi_memclr((u8*)newPrimitive + 0x6C, 0x150);
                    s32 k = 0;
                    do {
                        field<u8>(vertex, k + 0x154) = 0;
                        ((nn::gr::InterleaveInfo*)(vertex + (k * 7 << 4) + 0x160))->clear();
                        s32 v21 = k * 5;
                        k++;
                        s32 v22 = vertex + (v21 << 2);
                        field<u8>(v22, 0x6A0) = 0;
                        field<f32>(v22, 0x6A4) = 0.0f;
                        field<f32>(v22, 0x6A8) = 0.0f;
                        field<f32>(v22, 0x6AC) = 0.0f;
                        field<f32>(v22, 0x6B0) = 0.0f;
                    } while ((u32)k < 0xC);
                    field<s32>(vertex, 0x790) = 0;
                    field<s32>(vertex, 0x794) = 0;
                    field<u8>(vertex, 0x798) = 0;
                    field<u8>(vertex, -0x68) = 0;
                    field<s32>(vertex, -0x64) = 0;
                    field<s32>(vertex, -0x10) = 0;
                    field<s32>(vertex, -0xC) = 0;
                    field<s32>(vertex, -0x8) = 0;
                    field<s32>(vertex, -0x4) = 0;
                    field<s32>(vertex, 0x79C) = 0;
                    field<u8>(vertex, 0x7A0) = 0;
                    field<u8>(vertex, 0x7A1) = 0;
                    newPrimitive = (void*)(vertex - 0x68);
                    field<s32>(vertex, 0x7A4) = 0;
                }
                nn::fnd::DateTimeParameters* colors = NULL;
                s32 primitiveData = v11 + j * 0x50;
                mPrimitives[j] = (nw::eft::Primitive*)newPrimitive;
                s32 v24 = field<s32>(primitiveData, 0x18);
                nn::fnd::DateTimeParameters* colorSize = colors;
                nn::fnd::DateTimeParameters* positions = (nn::fnd::DateTimeParameters*)(field<s32>(primitiveData, 0x8) + primitiveBuffers);
                s32 indices = field<s32>(primitiveData, 0x48) + primitiveBuffers;
                nn::fnd::DateTimeParameters* texCoords = (nn::fnd::DateTimeParameters*)(field<s32>(primitiveData, 0x28) + primitiveBuffers);
                void* p5 = newPrimitive;
                if (v24 != 0) {
                    colors = (nn::fnd::DateTimeParameters*)(v24 + primitiveBuffers);
                    s32 v26 = field<s32>(primitiveData, 0x14);
                    s32 v27 = (u32)field<s32>(primitiveData, 0x0) / (u32)field<s32>(primitiveData, 0x4);
                    if ((s32)((u32)field<s32>(primitiveData, 0x10) / (u32)v26) != 1 || v27 == 1) {
                        colorSize = (nn::fnd::DateTimeParameters*)field<s32>(primitiveData, 0x1C);
                    } else {
                        colorSize = (nn::fnd::DateTimeParameters*)(v26 * v27 << 2);
                        field<u8>(p5, 0x809) = 1;
                    }
                }
                s32 primitiveVramPlace = mPrimitiveVramPlace;
                nw::eft::Primitive* primitives = mPrimitives[j];
                if (primitiveVramPlace != 1 && primitiveVramPlace != 2) primitiveVramPlace = 0;
                primitives->mVramPlace = primitiveVramPlace;
                mPrimitives[j]->mCmdlist = mCmdlist;
                s32 indexNum4 = field<s32>(primitiveData, 0x40);
                s32 positionSize = field<s32>(primitiveData, 0xC);
                s32 v30 = field<s32>(primitiveData, 0x2C);
                s32 v31 = field<s32>(primitiveData, 0x4C);
                nw::eft::Primitive* primitive = mPrimitives[j];
                if (positions && texCoords && indices != 0) {
                    primitive->mIsInitialized = true;
                    primitive->mIndexNum = indexNum4;
                    primitive->mPositions.mSize = positionSize;
                    void* p6 = heap->alloc(positionSize, 128);
                    primitive->mPositions.mData = p6;
                    primitive->mPositions.mComponentNum = 3;
                    memcpy(p6, positions, positionSize);
                    u8 vramPlace = primitive->mVramPlace;
                    if (vramPlace == 0) {
                        primitive->mUsedPositions = p6;
                    } else {
                        nngx::Cmdlist* cmdlist2 = primitive->mCmdlist;
                        primitive->mPositions.mVramData = NULL;
                        void* p7 = nw::eft::copyToVram(primitive->mPositions.mData, primitive->mPositions.mSize, vramPlace, 0x102, cmdlist2, false);
                        void* data = primitive->mPositions.mData;
                        primitive->mPositions.mVramData = p7;
                        if (p7 == data) {
                            p7 = data;
                            primitive->mPositions.mVramData = NULL;
                        }
                        primitive->mUsedPositions = p7;
                    }
                    void* data2 = primitive->mPositions.mData;
                    if (data2) flushDataCache(data2, primitive->mPositions.mSize);
                    if (!colors) {
                        s32 v38 = primitive->mIndexNum << 4;
                        primitive->mColors.mSize = v38;
                        void* p8 = heap->alloc(v38, 128);
                        primitive->mColors.mData = p8;
                        primitive->mColors.mComponentNum = 4;
                        s32 indexNum = primitive->mIndexNum;
                        if (indexNum != 0) {
                            s32 v40 = (s32)((u8*)p8 + 0x4);
                            s32 v41 = (s32)((u8*)p8 + 0x8);
                            void* p9 = p8;
                            s32 v42 = (s32)((u8*)p8 + 0xC);
                            do {
                                field<f32>(p9, 0x0) = 1.0f;
                                field<f32>(v40, 0x0) = 1.0f;
                                field<f32>(v41, 0x0) = 1.0f;
                                field<f32>(v42, 0x0) = 1.0f;
                                indexNum--;
                                p9 = (u8*)p9 + 0x10;
                                v40 += 16;
                                v41 += 16;
                                v42 += 16;
                            } while (indexNum != 0);
                        }
                        u8 vramPlace2 = primitive->mVramPlace;
                        if (vramPlace2 == 0) {
                            primitive->mUsedColors = p8;
                        } else {
                            nngx::Cmdlist* cmdlist3 = primitive->mCmdlist;
                            primitive->mColors.mVramData = NULL;
                            void* p10 = nw::eft::copyToVram(primitive->mColors.mData, primitive->mColors.mSize, vramPlace2, 0x102, cmdlist3, false);
                            void* data3 = primitive->mColors.mData;
                            primitive->mColors.mVramData = p10;
                            if (p10 == data3) {
                                p10 = data3;
                                primitive->mColors.mVramData = NULL;
                            }
                            primitive->mUsedColors = p10;
                        }
                        data4 = primitive->mColors.mData;
                        primitiveBuffer = &primitive->mColors;
                        if (!data4) goto L1AF;
                    } else {
                        primitive->mColors.mSize = (s32)colorSize;
                        void* p11 = heap->alloc((s32)colorSize, 128);
                        primitive->mColors.mData = p11;
                        primitive->mColors.mComponentNum = 4;
                        if (!primitive->mHasSingleColor) {
                            memcpy(p11, colors, (s32)colorSize);
                        } else {
                            void* p12 = p11;
                            s32 v47 = 0;
                            if (colorSize) {
                                do {
                                    void* p13 = p12;
                                    v47 += 16;
                                    field<s32>(p13, 0x0) = colors->mYear;
                                    p12 = (u8*)p12 + 0x10;
                                    field<s32>(p13, 0x4) = field<s32>(colors, 0x4);
                                    field<s32>(p13, 0x8) = field<s32>(colors, 0x8);
                                    field<s32>(p13, 0xC) = field<s32>(colors, 0xC);
                                } while ((u32)(s32)colorSize > (u32)v47);
                            }
                        }
                        u8 vramPlace3 = primitive->mVramPlace;
                        if (vramPlace3 == 0) {
                            primitive->mUsedColors = p11;
                        } else {
                            nngx::Cmdlist* cmdlist4 = primitive->mCmdlist;
                            primitive->mColors.mVramData = NULL;
                            void* p14 = nw::eft::copyToVram(primitive->mColors.mData, primitive->mColors.mSize, vramPlace3, 0x102, cmdlist4, false);
                            void* data5 = primitive->mColors.mData;
                            primitive->mColors.mVramData = p14;
                            if (p14 == data5) {
                                p14 = data5;
                                primitive->mColors.mVramData = NULL;
                            }
                            primitive->mUsedColors = p14;
                        }
                        data4 = primitive->mColors.mData;
                        primitiveBuffer = &primitive->mColors;
                        if (!data4) goto L1AF;
                    }
                    flushDataCache(data4, primitiveBuffer->mSize);
                L1AF:;
                    if (!texCoords || v30 == 0) {
                        s32 v51 = primitive->mIndexNum << 3;
                        primitive->mTexCoords.mSize = v51;
                        void* p15 = heap->alloc(v51, 128);
                        primitive->mTexCoords.mData = p15;
                        primitive->mTexCoords.mComponentNum = 2;
                        s32 indexNum2 = primitive->mIndexNum;
                        if (indexNum2 != 0) {
                            s32 v53 = (s32)((u8*)p15 + -0x8);
                            s32 v54 = (s32)((u8*)p15 + -0x4);
                            if ((indexNum2 & 1) != 0) {
                                v53 += 8;
                                v54 += 8;
                                field<f32>(v53, 0x0) = 1.0f;
                                field<f32>(v54, 0x0) = 1.0f;
                            }
                            s32 indexNum3 = primitive->mIndexNum;
                            s32 v55 = (u32)indexNum3 >> 1;
                            if (v55 != 0) {
                                do {
                                    field<f32>(v53, 0x8) = 1.0f;
                                    v53 += 16;
                                    field<f32>(v54, 0x8) = 1.0f;
                                    v54 += 16;
                                    field<f32>(v53, 0x0) = 1.0f;
                                    v55--;
                                    field<f32>(v54, 0x0) = 1.0f;
                                } while (v55 != 0);
                            }
                        }
                        u8 vramPlace4 = primitive->mVramPlace;
                        if (vramPlace4 == 0) {
                            primitive->mUsedTexCoords = p15;
                        } else {
                            nngx::Cmdlist* cmdlist5 = primitive->mCmdlist;
                            primitive->mTexCoords.mVramData = NULL;
                            void* p16 = nw::eft::copyToVram(primitive->mTexCoords.mData, primitive->mTexCoords.mSize, vramPlace4, 0x102, cmdlist5, false);
                            void* data6 = primitive->mTexCoords.mData;
                            primitive->mTexCoords.mVramData = p16;
                            if (p16 == data6) {
                                p16 = data6;
                                primitive->mTexCoords.mVramData = NULL;
                            }
                            primitive->mUsedTexCoords = p16;
                        }
                        data7 = primitive->mTexCoords.mData;
                        primitiveBuffer2 = &primitive->mTexCoords;
                        if (!data7) goto L215;
                    } else {
                        primitive->mTexCoords.mSize = v30;
                        void* p17 = heap->alloc(v30, 128);
                        primitive->mTexCoords.mData = p17;
                        primitive->mTexCoords.mComponentNum = 2;
                        memcpy(p17, texCoords, v30);
                        u8 vramPlace5 = primitive->mVramPlace;
                        if (vramPlace5 == 0) {
                            primitive->mUsedTexCoords = p17;
                        } else {
                            nngx::Cmdlist* cmdlist6 = primitive->mCmdlist;
                            primitive->mTexCoords.mVramData = NULL;
                            void* p18 = nw::eft::copyToVram(primitive->mTexCoords.mData, primitive->mTexCoords.mSize, vramPlace5, 0x102, cmdlist6, false);
                            void* data8 = primitive->mTexCoords.mData;
                            primitive->mTexCoords.mVramData = p18;
                            if (p18 == data8) {
                                p18 = data8;
                                primitive->mTexCoords.mVramData = NULL;
                            }
                            primitive->mUsedTexCoords = p18;
                        }
                        data7 = primitive->mTexCoords.mData;
                        primitiveBuffer2 = &primitive->mTexCoords;
                        if (!data7) goto L215;
                    }
                    flushDataCache(data7, primitiveBuffer2->mSize);
                L215:;
                    if (indices != 0 && v31 != 0) {
                        primitive->mIndices.mSize = indexNum4 << 1;
                        void* data9 = heap->alloc(indexNum4 << 1, 128);
                        primitive->mIndices.mData = data9;
                        primitive->mIndices.mComponentNum = 1;
                        if (indexNum4 != 0) {
                            s32 v64 = indices - 4;
                            s32 v65 = (s32)((u8*)data9 + -0x2);
                            if ((indexNum4 & 1) != 0) {
                                s32 v66 = field<s32>(v64, 0x4);
                                v64 += 4;
                                field<u16>(v65, 0x2) = v66;
                                v65 += 2;
                            }
                            s32 v67 = (u32)indexNum4 >> 1;
                            if (v67 != 0) {
                                do {
                                    v67--;
                                    field<u16>(v65, 0x2) = field<s32>(v64, 0x4);
                                    s32 v68 = field<s32>(v64, 0x8);
                                    v64 += 8;
                                    field<u16>(v65, 0x4) = v68;
                                    v65 += 4;
                                } while (v67 != 0);
                            }
                        }
                        u8 vramPlace6 = primitive->mVramPlace;
                        if (vramPlace6 != 0) {
                            nngx::Cmdlist* cmdlist7 = primitive->mCmdlist;
                            primitive->mIndices.mVramData = NULL;
                            void* p19 = nw::eft::copyToVram(primitive->mIndices.mData, primitive->mIndices.mSize, vramPlace6, 0x102, cmdlist7, false);
                            data9 = primitive->mIndices.mData;
                            primitive->mIndices.mVramData = p19;
                            if (p19 != data9) {
                                data9 = p19;
                            } else {
                                primitive->mIndices.mVramData = NULL;
                            }
                        }
                        primitive->mUsedIndices = data9;
                    }
                }
            }
        }
        nw::eft::Heap* heap2 = mHeap;
        mEmitterSets = (nw::eft::ResEmitterSet*)heap2->alloc(mHeader->mEmitterSetNum * 0xF << 2, 128);
        s32 setIndex = 0;
        config = (nw::eft::ResourceVramConfig*)mHeader->mEmitterSetNum;
        if ((s32)config > 0) {
            do {
                nw::eft::ResEmitterSet* resEmitterSet = &mEmitterSets[setIndex];
                s32 setData = (s32)((u8*)mHeader + setIndex * 28 + 0x48);
                resEmitterSet->mHeader = (nw::eft::ResEmitterSetData*)setData;
                const char* setName = &mNameTable[field<s32>(setData, 0x8)];
                field<s32>(setData, 0xC) = (s32)setName;
                nw::eft::ResEmitterSetData* header2 = resEmitterSet->mHeader;
                resEmitterSet->mName = setName;
                s32 emitterNum = header2->mEmitterNum;
                resEmitterSet->mEmitterNum = emitterNum;
                resEmitterSet->mUserData = header2->mUserData;
                field<u8>(resEmitterSet, 0x24) = 0;
                resEmitterSet->mShaderPrograms = mShaderPrograms;
                resEmitterSet->mShaderProgramNum = mShaderProgramNum;
                resEmitterSet->mPrimitives = mPrimitives;
                resEmitterSet->mPrimitiveNum = mPrimitiveNum;
                s32 emitterTableOffset = header2->mEmitterTableOffset;
                if (emitterTableOffset == 0) {
                    resEmitterSet->mEmitters = NULL;
                } else {
                    s32 m = 0;
                    resEmitterSet->mEmitters = (nw::eft::ResEmitter*)((u8*)header + emitterTableOffset);
                    if (emitterNum > 0) {
                        do {
                            nw::eft::ResEmitter* resEmitter = &resEmitterSet->mEmitters[m];
                            s32 dataOffset = resEmitter->mDataOffset;
                            if (dataOffset == 0) {
                                resEmitter->mData = NULL;
                            } else {
                                resEmitter->mData = (nw::eft::EmitterData*)((u8*)header + dataOffset);
                                field<s32>(header, dataOffset + 0x3C) = (s32)&mNameTable[field<s32>(header, dataOffset + 0x38)];
                                nw::eft::EmitterData* data10 = resEmitter->mData;
                                s32 nativeSize = data10->mTextures[0].mNativeSize;
                                if (nativeSize <= 0) {
                                    if (data10->mTextures[0].mOriginalSize > 0) {
                                        u8* p21 = &mTextureTable[data10->mTextures[0].mOriginalOffset];
                                        void* p22 = heap->alloc(data10->mTextures[0].mWidth * data10->mTextures[0].mHeight * (data10->mTextures[0].mFormat == 2 ? 4 : 3), 128);
                                        data10->mTextures[0].mImage = NULL;
                                        LinearTextureFormat v74 = nw::eft::getLinearTextureFormat(data10->mTextures[0].mFormat);
                                        bool v76 = convertLinearTexture(v74, data10->mTextures[0].mWidth, data10->mTextures[0].mHeight, p21, p22);
                                        if (v76) {
                                            data10->mTextures[0].mImage = p22;
                                        } else {
                                            heap->free(p22);
                                        }
                                    }
                                } else {
                                    u8* p23 = &mTextureTable[data10->mTextures[0].mNativeOffset];
                                    u8 textureVramPlace = mTextureVramPlace;
                                    if (textureVramPlace == 1 || textureVramPlace == 2) p23 = (u8*)nw::eft::copyToVram(p23, nativeSize, textureVramPlace, 0x101, mCmdlist, false);
                                    data10->mTextures[0].mImage = p23;
                                }
                                nw::eft::EmitterData* data11 = resEmitter->mData;
                                s32 nativeSize2 = data11->mTextures[1].mNativeSize;
                                if (nativeSize2 <= 0) {
                                    if (data11->mTextures[1].mOriginalSize > 0) {
                                        u8* p24 = &mTextureTable[data11->mTextures[1].mOriginalOffset];
                                        void* p25 = heap->alloc(data11->mTextures[1].mWidth * data11->mTextures[1].mHeight * (data11->mTextures[1].mFormat == 2 ? 4 : 3), 128);
                                        data11->mTextures[1].mImage = NULL;
                                        LinearTextureFormat v82 = nw::eft::getLinearTextureFormat(data11->mTextures[1].mFormat);
                                        bool v84 = convertLinearTexture(v82, data11->mTextures[1].mWidth, data11->mTextures[1].mHeight, p24, p25);
                                        if (v84) {
                                            data11->mTextures[1].mImage = p25;
                                        } else {
                                            heap->free(p25);
                                        }
                                    }
                                } else {
                                    u8* p26 = &mTextureTable[data11->mTextures[1].mNativeOffset];
                                    u8 textureVramPlace2 = mTextureVramPlace;
                                    if (textureVramPlace2 == 1 || textureVramPlace2 == 2) p26 = (u8*)nw::eft::copyToVram(p26, nativeSize2, textureVramPlace2, 0x101, mCmdlist, false);
                                    data11->mTextures[1].mImage = p26;
                                }
                                nw::eft::EmitterData* data12 = resEmitter->mData;
                                if (data12->mType == 1 && (s32)(data12->mChildFlags & 1) != 0) {
                                    s32 nativeSize3 = data12->mChildTexture.mNativeSize;
                                    if (nativeSize3 <= 0) {
                                        if (data12->mChildTexture.mOriginalSize > 0) {
                                            u8* p27 = &mTextureTable[data12->mChildTexture.mOriginalOffset];
                                            void* p28 = heap->alloc(data12->mChildTexture.mWidth * data12->mChildTexture.mHeight * (data12->mChildTexture.mFormat == 2 ? 4 : 3), 128);
                                            data12->mChildTexture.mImage = NULL;
                                            LinearTextureFormat v90 = nw::eft::getLinearTextureFormat(data12->mChildTexture.mFormat);
                                            bool v92 = convertLinearTexture(v90, data12->mChildTexture.mWidth, data12->mChildTexture.mHeight, p27, p28);
                                            if (v92) {
                                                data12->mChildTexture.mImage = p28;
                                            } else {
                                                heap->free(p28);
                                            }
                                        }
                                    } else {
                                        u8* p29 = &mTextureTable[data12->mChildTexture.mNativeOffset];
                                        u8 textureVramPlace3 = mTextureVramPlace;
                                        if (textureVramPlace3 == 1 || textureVramPlace3 == 2) p29 = (u8*)nw::eft::copyToVram(p29, nativeSize3, textureVramPlace3, 0x101, mCmdlist, false);
                                        data12->mChildTexture.mImage = p29;
                                    }
                                }
                                nw::eft::EmitterData* data13 = resEmitter->mData;
                                if (data13->mAnimNum != 0) data13->mAnims = (s32)((u8*)header + mHeader->mAnimTableOffset + data13->mAnimsOffset);
                                s32 firstTextureCommand = 0;
                                s32 secondTextureCommand = firstTextureCommand;
                                s32 materialCommandTable = (s32)((u8*)header + mHeader->mMaterialCommandTableOffset);
                                s32 materialCommands = resEmitter->mData->mMaterialCommandsOffset + materialCommandTable;
                                mMaterialCommands = materialCommandTable;
                                resEmitterSet->mTextures = materialCommandTable;
                                if (field<u8>(materialCommands, 0x0) == 0x4D && field<u8>(materialCommands, 0x1) == 0x41 && field<u8>(materialCommands, 0x2) == 0x54 && field<u8>(materialCommands, 0x3) == 0x43) {
                                    firstTextureCommand = field<s8>(materialCommands, 0x4);
                                    secondTextureCommand = field<s8>(materialCommands, 0x8);
                                }
                                field<s32>(materialCommands, firstTextureCommand * 4 + 0x8) = (u32)nngxGetPhysicalAddr(resEmitter->mData->mTextures[0].mImage) >> 3;
                                void* image = resEmitter->mData->mTextures[1].mImage;
                                if (image) field<s32>(materialCommands, secondTextureCommand * 4 + 0x8) = (u32)nngxGetPhysicalAddr(image) >> 3;
                                nw::eft::EmitterData* data14 = resEmitter->mData;
                                if (data14->mType == 1 && (s32)(data14->mChildFlags & 1) != 0) {
                                    s32 childMaterialCommandsOffset = data14->mChildMaterialCommandsOffset;
                                    if (field<u8>(childMaterialCommandsOffset, materialCommandTable) == 0x4D && field<u8>(childMaterialCommandsOffset, materialCommandTable + 0x1) == 0x41 && field<u8>(childMaterialCommandsOffset, materialCommandTable + 0x2) == 0x54 && field<u8>(childMaterialCommandsOffset, materialCommandTable + 0x3) == 0x43) firstTextureCommand = field<s8>(childMaterialCommandsOffset, materialCommandTable + 0x4);
                                    field<s32>(childMaterialCommandsOffset, materialCommandTable + firstTextureCommand * 4 + 0x4) = (u32)nngxGetPhysicalAddr(data14->mChildTexture.mImage) >> 3;
                                }
                            }
                            m++;
                        } while (resEmitterSet->mEmitterNum > m);
                    }
                }
                field<s32>(resEmitterSet, 0x10) = (s32)resEmitterSet->mHeader;
                field<s32>(resEmitterSet, 0x14) = (s32)resEmitterSet->mEmitters;
                field<s32>(resEmitterSet, 0x18) = resEmitterSet->mEmitterNum;
                field<s32>(resEmitterSet, 0x1C) = resEmitterSet->mUserData;
                setIndex++;
                config = (nw::eft::ResourceVramConfig*)setIndex;
            } while (mHeader->mEmitterSetNum > (s32)config);
        }
    }
}

void nw::eft::Resource::finalize(nw::eft::Heap* heap)
{
    s32 i = 0;
    nw::eft::ResHeader* header = mHeader;
    nw::eft::Heap* usedHeap = heap ? heap : mHeap;
    if (header->mEmitterSetNum > 0) {
        do {
            nw::eft::ResEmitterSet* resEmitterSet = &mEmitterSets[i];
            for (s32 j = 0; resEmitterSet->mHeader->mEmitterNum > j; j++) {
                nw::eft::ResEmitter* resEmitter = &resEmitterSet->mEmitters[j];
                nw::eft::EmitterData* data = resEmitter->mData;
                void* image = data->mTextures[0].mImage;
                if (image) {
                    s32 v = data->mTextures[0].mNativeSize == 0 ? 1 : 0;
                    if (v == 0) {
                        u32 v2 = nn::gxlow::getVramStartAddress(0x20000);
                        if (((u32)v2 <= (u32)(s32)image && (u32)(s32)image < (u32)nn::gxlow::getVramEndAddress(0x20000)) || ((u32)nn::gxlow::getVramStartAddress(0x30000) <= (u32)(s32)image && (u32)(s32)image < (u32)nn::gxlow::getVramEndAddress(0x30000))) nw::eft::freeVram(data->mTextures[0].mImage, 0x101);
                    } else {
                        usedHeap->free(image);
                    }
                    data->mTextures[0].mImage = NULL;
                }
                nw::eft::EmitterData* data2 = resEmitter->mData;
                void* image2 = data2->mTextures[1].mImage;
                if (image2) {
                    s32 v7 = data2->mTextures[1].mNativeSize == 0 ? 1 : 0;
                    if (v7 == 0) {
                        u32 v8 = nn::gxlow::getVramStartAddress(0x20000);
                        if (((u32)v8 <= (u32)(s32)image2 && (u32)(s32)image2 < (u32)nn::gxlow::getVramEndAddress(0x20000)) || ((u32)nn::gxlow::getVramStartAddress(0x30000) <= (u32)(s32)image2 && (u32)(s32)image2 < (u32)nn::gxlow::getVramEndAddress(0x30000))) nw::eft::freeVram(data2->mTextures[1].mImage, 0x101);
                    } else {
                        usedHeap->free(image2);
                    }
                    data2->mTextures[1].mImage = NULL;
                }
                nw::eft::EmitterData* data3 = resEmitter->mData;
                if (data3->mType == 1 && (s32)(data3->mChildFlags & 1) != 0) {
                    void* image3 = data3->mChildTexture.mImage;
                    if (image3) {
                        s32 v13 = data3->mChildTexture.mNativeSize == 0 ? 1 : 0;
                        if (v13 == 0) {
                            u32 v14 = nn::gxlow::getVramStartAddress(0x20000);
                            if (((u32)v14 <= (u32)(s32)image3 && (u32)(s32)image3 < (u32)nn::gxlow::getVramEndAddress(0x20000)) || ((u32)nn::gxlow::getVramStartAddress(0x30000) <= (u32)(s32)image3 && (u32)(s32)image3 < (u32)nn::gxlow::getVramEndAddress(0x30000))) nw::eft::freeVram(data3->mChildTexture.mImage, 0x101);
                        } else {
                            usedHeap->free(image3);
                        }
                        data3->mChildTexture.mImage = NULL;
                    }
                }
            }
            i++;
        } while (mHeader->mEmitterSetNum > i);
    }
    for (s32 k = 0; (u32)mShaderProgramNum > (u32)k; k++) {
        mShaderPrograms[k]->finalize(usedHeap);
        usedHeap->free(mShaderPrograms[k]);
    }
    usedHeap->free(mShaderPrograms);
    nw::eft::ResEmitterSet* emitterSets = mEmitterSets;
    if (emitterSets) {
        usedHeap->free(emitterSets);
        mEmitterSets = NULL;
    }
    if (mPrimitives) {
        for (s32 m = 0; (u32)mPrimitiveNum > (u32)m; m++) {
            nw::eft::Primitive* primitive = mPrimitives[m];
            void* positionData = primitive->mPositions.mData;
            if (positionData) {
                usedHeap->free(positionData);
                primitive->mPositions.mData = NULL;
            }
            void* vramPositionData = primitive->mPositions.mVramData;
            if (vramPositionData) {
                nw::eft::freeVram(vramPositionData, 0x102);
                primitive->mPositions.mVramData = NULL;
            }
            void* colorData = primitive->mColors.mData;
            if (colorData) {
                usedHeap->free(colorData);
                primitive->mColors.mData = NULL;
            }
            void* vramColorData = primitive->mColors.mVramData;
            if (vramColorData) {
                nw::eft::freeVram(vramColorData, 0x102);
                primitive->mColors.mVramData = NULL;
            }
            void* texCoordData = primitive->mTexCoords.mData;
            if (texCoordData) {
                usedHeap->free(texCoordData);
                primitive->mTexCoords.mData = NULL;
            }
            void* vramTexCoordData = primitive->mTexCoords.mVramData;
            if (vramTexCoordData) {
                nw::eft::freeVram(vramTexCoordData, 0x102);
                primitive->mTexCoords.mVramData = NULL;
            }
            void* indexData = primitive->mIndices.mData;
            if (indexData) {
                usedHeap->free(indexData);
                primitive->mIndices.mData = NULL;
            }
            void* vramIndexData = primitive->mIndices.mVramData;
            if (vramIndexData) {
                nw::eft::freeVram(vramIndexData, 0x102);
                primitive->mIndices.mVramData = NULL;
            }
            primitive->mIndexNum = 0;
            primitive->mIsInitialized = false;
            primitive->mUsedPositions = NULL;
            primitive->mUsedColors = NULL;
            primitive->mUsedTexCoords = NULL;
            field<s32>(primitive, 0x64) = 0;
            primitive->mUsedIndices = NULL;
            usedHeap->free(mPrimitives[m]);
        }
        usedHeap->free(mPrimitives);
    }
    mSystem = NULL;
}

nw::eft::Resource::Resource(nw::eft::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, nw::eft::ResourceVramConfig* vramConfig)
{
    field<s32>(this, 0x0) = (s32)data_006EFE88;
    mTextureVramPlace = 0;
    mPrimitiveVramPlace = 0;
    mCmdlist = NULL;
    initialize(heap, header, resourceId, system, vramConfig);
}

void nw::eft::freeVram(void* address, s32 use)
{
    void* deallocator;
    void* allocator;
    s32 area;
    if ((u32)nn::gxlow::getVramStartAddress(0x20000) <= (u32)(s32)address && (u32)(s32)address < (u32)nn::gxlow::getVramEndAddress(0x20000)) {
        area = 0x20000;
    } else {
        if ((u32)nn::gxlow::getVramStartAddress(0x30000) > (u32)(s32)address || (u32)(s32)address >= (u32)nn::gxlow::getVramEndAddress(0x30000)) return;
        area = 0x30000;
    }
    if (nngx::isInitialized()) {
        nngxGetAllocator(&allocator, &deallocator);
        s32 free = (s32)deallocator;
        if (free != 0) ((void (*)(s32, s32, s32, s32))free)(area, use, 0, (s32)address);
    }
}

bool nngx::isInitialized()
{
    return sIsGxInitialized;
}
