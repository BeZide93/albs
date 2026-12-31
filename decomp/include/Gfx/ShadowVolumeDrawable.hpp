#pragma once

#include "Gfx/Drawable.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CommandWriter;
class ModelData;
struct S_002C35A4_0;
class ShadowMgr;
class ShadowVolumeDrawable;
class WorldRenderer;
namespace sead { class BoundBox3f; }

// 0x14 bytes, as far as is known
struct S_002C35A4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Draws the front or the back faces of all volumes in one list of ShadowMgr into the stencil.
// 0x98 bytes, as far as is known
class ShadowVolumeDrawable : public Drawable
{
public:
    SEAD_RTTI_OVERRIDE(ShadowVolumeDrawable, Drawable);
    ShadowVolumeDrawable(ShadowMgr* owner, ModelData* model, bool isFront, s8 listKind); // 005189DC
    virtual bool draw(s32 pass, CommandWriter* writer); // 00518694 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual bool isDrawnIn(s32 pass); // 0058D680 v10

    ShadowMgr* mOwner; // 8C
    ModelData* mModel; // 90
    bool mIsFront; // 94
    bool mIsVisible; // 95
    s8 mListKind; // 96
    u8 unk97[0x1];
};

bool isBoxInView(WorldRenderer* view, sead::BoundBox3f* box); // 0051E740
