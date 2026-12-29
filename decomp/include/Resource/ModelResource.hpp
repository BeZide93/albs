#pragma once

#include "Layout/GameDrawVisitor.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimData;
class H3dResource;
class ModelData;
namespace sead { class Heap; }

// A bch file: its models and animations, and where in video memory its data is.
// 0x120 bytes
class ModelResource : public GameResource, public sead::IDisposer
{
public:
    SEAD_RTTI_OVERRIDE(ModelResource, GameResource);
    ModelResource(); // 00234700
    ~ModelResource(); // 002347C8
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 00233F4C v18
    virtual void reload(sead::Heap* heap); // 0023387C v1C
    virtual void unbind(); // 003FD0C0 v20
    AnimData* findAnim(const sead::SafeString& name, s32 type); // 00533304
    ModelData* findModel(const sead::SafeString& name); // 00533400
    s32 findModelIndex(const sead::SafeString& name); // 005330BC

    H3dResource* mH3dResource; // C4
    sead::PtrArray<ModelResource> mModels; // C8
    sead::PtrArrayImpl mAnims; // D4
    ModelResource* mTextureResource; // E0
    H3dSections mSections; // E4
    s32 unk10C; // 10C
    void* mRawDataSource; // 110
    void* mRawExtSource; // 114
    void* mCommandSource; // 118
    bool mIsInVram; // 11C
    bool mCleansUpOnDelete; // 11D
    u8 unk11E[0x2];
};
