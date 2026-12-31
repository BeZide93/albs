#pragma once

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class AnimData;
class GetItemParam;
class H3dModel;
class ModelData;
class ModelResource;
class StageLocation;

// The models and animations of the player and of what they hold. The items' models are loaded again when an item's level has changed.
// 0x434 bytes
class PlayerModelResources : public sead::IDisposer
{
public:
    PlayerModelResources(); // 00346538
    ~PlayerModelResources(); // 00346B20
    virtual bool loadItemModels(); // 00345F20 v08
    bool isStageAnim(s32 anim, StageLocation* location); // 00345C54
    ModelResource* loadItemModel(s32 item, s32 level); // 005532D8
    bool loadStageAnims(); // 003459C8
    ModelData* getItemModel(s32 item, s32 level, s32 index); // 005532B4
    ModelData* findItemModel(s32 item, s32 level, const char* name); // 00553288

    H3dModel* mModels[32]; // 10
    H3dModel* mSilhouetteModels[32]; // 90
    AnimData* mAnims[176]; // 110
    u8* mGetItemByaml; // 3D0
    GetItemParam* mGetItemParams; // 3D4
    s32 mItemLevels[11]; // 3D8
    ModelResource* mItemResources[11]; // 404
    s8 mClothes; // 430
    u8 unk431[0x3];
};
