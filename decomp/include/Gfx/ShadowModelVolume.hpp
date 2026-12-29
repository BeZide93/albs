#pragma once

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CommandWriter;
class H3dSkeletonState;
class ModelData;
struct S_C_006E6310_A8;
struct S_C_006E6310_A8_50;
struct S_C_006E6310_A8_50_8;
class ShaderEntry;
class ShadowModelVolume;

// 0xc bytes, as far as is known
struct S_C_006E6310_A8_50
{
    u8 unk0[0x8];
    S_C_006E6310_A8_50_8* unk8; // 8
};

// 0x134 bytes, as far as is known
struct S_C_006E6310_A8
{
    u8 unk0[0x24];
    H3dSkeletonState* unk24; // 24
    u8 unk28[0x8];
    u8 unk30; // 30
    u8 unk31[0x1f];
    S_C_006E6310_A8_50* unk50; // 50
    u8 unk54[0xb0];
    sead::Matrix34f unk104; // 104
};

// 0x48 bytes, as far as is known
struct S_C_006E6310_A8_50_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
};

// A shadow whose shape is a model of the actor's own.
// 0xac bytes
class ShadowModelVolume : public ShadowVolume
{
public:
    ShadowModelVolume(u8 kind); // 00388008
    ~ShadowModelVolume(); // 00388028
    virtual void draw(CommandWriter* writer, ShaderEntry* shader, ModelData* model); // 00387E58 v10

};
