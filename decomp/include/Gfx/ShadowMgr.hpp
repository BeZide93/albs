#pragma once

#include "Gfx/ShadowModelBounds.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Types.hpp"

class ActorModel;
class Drawable;
class ModelData;
class ModelResource;
namespace sead { class Heap; }

// The volumes of the shadows are drawn into the stencil, their front and their back, and then a plane over the whole screen darkens what is inside.
// 0x154 bytes, as far as is known
class ShadowMgr
{
public:
    static ShadowMgr* createInstance(sead::Heap* heap); // 001B8DCC
    void initialize(); // 001B8EDC
    void calc(); // 001B9410
    void clear(); // 001B966C
    ModelData* getModel(s32 index, ModelResource* resource); // 001B9374

    u8 unk0[0x10];
    ModelData* mModels[8]; // 10
    ModelData* mFrontModel; // 30
    ModelData* mBackModel; // 34
    ShadowModelBounds mModelBounds[8]; // 38
    sead::OffsetListHead mVolumeLists[2]; // 118
    ActorModel* mPlane; // 138
    ActorModel* mPlane2; // 13C
    Drawable* mFrontDrawable; // 140
    Drawable* mBackDrawable; // 144
    Drawable* mFrontDrawable2; // 148
    Drawable* mBackDrawable2; // 14C
    bool mIsInitialized; // 150
    bool mIsHidden; // 151
    u8 unk152[0x2];
};
