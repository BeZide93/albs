#pragma once

#include "Layout/GameDrawVisitor.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class KclData;
class KclResource;
struct S_004331F4;
namespace sead { class Heap; }

// 0x3c bytes, as far as is known
struct S_004331F4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    u8 unk14[0x24];
    f32 unk38; // 38
};

// A KCL file: triangles for collisions with an octree to find them.
// 0xec bytes
class KclResource : public GameResource
{
public:
    SEAD_RTTI_OVERRIDE(KclResource, GameResource);
    KclResource(); // 004335D4
    ~KclResource(); // 00433684
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 004331F4 v18
    virtual void unbind(); // 004331CC v20

    KclData* mData; // B4
    s32 mPositionsOffset; // B8
    s32 mNormalsOffset; // BC
    s32 mPrismsOffset; // C0
    s32 mBlocksOffset; // C4
    s32 mPrismNodeNum; // C8
    sead::ListNode* mPrismNodes; // CC
    sead::Vector3f mMin; // D0
    sead::Vector3f mMax; // DC
    f32 mSphereRadiusSq; // E8
};
