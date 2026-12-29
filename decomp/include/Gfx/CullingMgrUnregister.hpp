#pragma once

#include "Gfx/LayoutArchiveMgr.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

class ActorModel;
namespace sead { class Heap; }

// Looks which models, and which parts of large models, can be seen. Two buffers take turns: while one is worked on by another thread, the result of the other one is used.
// 0xb908 bytes, as far as is known
class CullingMgr
{
public:
    void initialize(sead::Heap* heap); // 00232CA8
    bool beginFrame(Frustum* frustum, bool isThreaded); // 00232D34
    void submitParts(ActorModel* model, s32 index); // 002330A4
    static void createInstance(sead::Heap* heap); // 002330F8
    void cullParts(ActorModel* model, s32 index); // 002331F0
    void submitModel(ActorModel* model, s32 index); // 002333F4
    void cullModel(ActorModel* model, s32 index); // 00233450
    s32 registerParts(ActorModel* model, sead::Heap* heap, sead::Heap* secondHeap); // 002335E0
    void request(); // 00233828
    void cullOtherBuffer(); // 00232F40
    void unregisterParts(s32 index); // 00232C04

    u8 unk0[0x10];
    CullingBuffer mBuffers[2]; // 10
    u8 mBufferIndex; // B848
    u8 unkB849[0x3];
    Frustum mFrustum; // B84C
    u32 mFrame; // B8C8
    sead::CriticalSection mEntryLock; // B8CC
    u8 unkB8E0[0x8];
    sead::CriticalSection mIndexLock; // B8E8
    u8 unkB8FC[0x8];
    bool mIsThreaded; // B904
    u8 unkB905[0x3];
};
